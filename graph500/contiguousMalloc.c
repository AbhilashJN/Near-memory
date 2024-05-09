// System include files
#include <string.h>     // strerror
#include <stdio.h>      // printf etc
#include <errno.h>      // Errno
#include <fcntl.h>      // Open
#include <unistd.h>     // Close
#include <sys/ioctl.h>  // ioctl
#include <sys/mman.h>   // mmap

// User include files
#include "cma_malloc.h"
#include "contiguousMalloc.h"
#define PG_SIZE 4096
#define DEBUG
#ifdef DEBUG
    #define DEBUGPRINT 1
#else
    #define DEBUGPRINT 0
#endif //DEBUG

#define maybe_printf(fmt, ...) do { if (DEBUGPRINT) fprintf(stderr, fmt, __VA_ARGS__); } while (0)

struct cma_space_request_struct cma_regions[1024];
int cma_region_count = 0;

struct cma_space_request_struct *find_cma_region(uintptr_t ptr)
{
    for (int i = 0; i < cma_region_count; i++)
    {
        if (cma_regions[i].kern_addr == ptr)
        {
            struct cma_space_request_struct *res;
            res = malloc(sizeof(struct cma_space_request_struct));

            res->kern_addr = cma_regions[i].kern_addr;
            res->real_addr = cma_regions[i].real_addr;
            res->size = cma_regions[i].size;
            return res;
        }
    }
    return NULL;
}

size_t page_align_size(size_t size)
{
    size_t rem = size % PG_SIZE;
    if (rem == 0)
    {
        return size;
    }

    // printf("rem %lu, original size %lu, aligned size %lu\n", rem, size, size - rem + PG_SIZE);

    return size - rem + PG_SIZE;
}

void *mallocContiguous(const size_t size, uintptr_t *const phys_addr)
{
    const size_t aligned_size = page_align_size(size);

    struct cma_space_request_struct req = {
        .size = aligned_size};
    int fd = open(CMA_MALLOC_DEVICE_COMPLETE_FILENAME, O_RDWR);
    if (fd < 0)
    {
        maybe_printf("Open failed! Error: %d (%s)\n", errno, strerror(errno));
        return NULL;
    }
    if (ioctl(fd, CMA_MALLOC_ALLOC, &req) != 0)
    {
        maybe_printf("ioctl CMA_MALLOC_ALLOC failed: %d (%s)\n", errno, strerror(errno));
        return NULL;
    }
    // We have everything, map the kernel address to userspace and be done!
    *phys_addr = req.real_addr;
    void *map_addr = mmap(
        NULL,
        aligned_size,
        PROT_READ | PROT_WRITE,
        MAP_SHARED,
        fd,
        req.real_addr);
    if (map_addr == MAP_FAILED)
    {
        maybe_printf("mmap failed: %d (%s)\n", errno, strerror(errno));
        return NULL;
    }
    if (close(fd))
    {
        maybe_printf("Closing the file descriptor failed: %d (%s)", errno, strerror(errno));
    }

    // keep track of allocated cma region mapped to userspace, to make freeing it easier
    cma_regions[cma_region_count].size = req.size;
    cma_regions[cma_region_count].kern_addr = map_addr;
    cma_regions[cma_region_count].real_addr = req.real_addr;
    cma_region_count++;

    // printf("allocated region of size %lu at phys addr %lu\n", req.size, req.real_addr);

    DEBUG_PRINT("cma regions allocated count %d\n", cma_region_count);

    return map_addr;
}

int freeContiguous(void *const ptr)
{
    // The kernel module requires only the physical address to release the contiguous memory
    struct cma_space_request_struct *req = find_cma_region(ptr);
    if (req == NULL)
    {
        maybe_printf("Could not find CMA region at this address %d (%s)\n", errno, strerror(errno));
        return -1;
    }
    // printf("freeing region of size %lu from phys addr %lu\n", req->size, req->real_addr);

    if (munmap(ptr, req->size) != 0)
    {
        maybe_printf("Munmap failed: %d (%s)\n", errno, strerror(errno));
        return -1;
    }
    int fd = open(CMA_MALLOC_DEVICE_COMPLETE_FILENAME, O_RDWR);
    if (fd < 0){
        maybe_printf("Open failed! Error: %d (%s)\n", errno, strerror(errno));
        return -1;
    }
    // printf("req addr %lu\n", req->real_addr);
    if (ioctl(fd, CMA_MALLOC_FREE, req) != 0)
    {
        maybe_printf("ioctl CMA_MALLOC_FREE failed: %d(%s)\n", errno, strerror(errno));
        return -1;
    }

    DEBUG_PRINT("freed cma region\n");

    close(fd);
    return 0;
}
