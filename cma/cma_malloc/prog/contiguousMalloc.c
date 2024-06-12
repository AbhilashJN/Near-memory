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

#define MAX_NUM_CMA_REGIONS 7
struct cma_region_struct cma_regions[MAX_NUM_CMA_REGIONS];
int cma_region_count = 0;
int cma_fd = -1;

struct cma_region_struct *find_cma_region(uintptr_t ptr)
{
    for (int i = 0; i < cma_region_count; i++)
    {
        if (cma_regions[i].kern_addr == ptr)
        {
            return &cma_regions[i];
        }
    }
    return NULL;
}

struct cma_region_struct *find_cma_region_by_size(size_t sz)
{
    for (int i = 0; i < cma_region_count; i++)
    {
        if (cma_regions[i].size == sz)
        {
            return &cma_regions[i];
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


void open_cma_device(){
    cma_fd = open(CMA_MALLOC_DEVICE_COMPLETE_FILENAME, O_RDWR);
    printf("cma fd value %d\n",cma_fd);
}

void close_cma_device(){
    close(cma_fd);
}

void *mallocContiguous(const size_t size, uintptr_t *const phys_addr)
{
    const size_t aligned_size = page_align_size(size);

    struct cma_space_request_struct req = {
        .size = aligned_size};

    int fd = cma_fd;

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
    // if (close(fd))
    // {
    //     maybe_printf("Closing the file descriptor failed: %d (%s)", errno, strerror(errno));
    // }

    // keep track of allocated cma region mapped to userspace, to make freeing it easier
    cma_regions[cma_region_count].size = req.size;
    cma_regions[cma_region_count].kern_addr = map_addr;
    cma_regions[cma_region_count].real_addr = req.real_addr;
    cma_regions[cma_region_count].in_use = 1;
    cma_region_count++;

    // printf("allocated region of size %lu at phys addr %lu\n", req.size, req.real_addr);

    DEBUG_PRINT("cma regions allocated count %d\n", cma_region_count);

    return map_addr;
}

int freeContiguous(void *const ptr)
{
    // The kernel module requires only the physical address to release the contiguous memory
    struct cma_region_struct *reg = find_cma_region(ptr);
    if (reg == NULL)
    {
        maybe_printf("Could not find CMA region at this address %d (%s)\n", errno, strerror(errno));
        return -1;
    }

    struct cma_space_request_struct req = {
        .kern_addr = reg->kern_addr,
        .real_addr = reg->real_addr,
        .size = reg->size};

    // printf("freeing region of size %lu from phys addr %lu\n", req->size, req->real_addr);

    if (munmap(ptr, req.size) != 0)
    {
        maybe_printf("Munmap failed: %d (%s)\n", errno, strerror(errno));
        return -1;
    }
    int fd = cma_fd;
    if (fd < 0)
    {
        maybe_printf("Open failed! Error: %d (%s)\n", errno, strerror(errno));
        return -1;
    }
    // printf("req addr %lu\n", req->real_addr);
    if (ioctl(fd, CMA_MALLOC_FREE, &req) != 0)
    {
        maybe_printf("ioctl CMA_MALLOC_FREE failed: %d(%s)\n", errno, strerror(errno));
        return -1;
    }

    memset(reg, 0, sizeof(struct cma_region_struct));

    DEBUG_PRINT("freed cma region\n");

    // close(fd);
    return 0;
}

void *reuseMallocContiguous(const size_t size, uintptr_t *const phys_addr, int region_num)
{
    if(region_num<cma_region_count){
        cma_regions[region_num-1].in_use=1;
        return cma_regions[region_num-1].kern_addr;
    }

    // for (int i = 0; i < cma_region_count; i++)
    // {
    //     if (cma_regions[i].size == size && cma_regions[i].in_use == 0)
    //     {
    //         DEBUG_PRINT("found region with size %u\n", size);
    //         cma_regions[i].in_use = 1;
    //         return cma_regions[i].kern_addr;
    //     }
    // }

    return mallocContiguous(size, phys_addr);
}

void reuseFreeContiguous(void *const ptr)
{
    // struct cma_region_struct *req = find_cma_region(ptr);
    // if (req == NULL)
    // {
    //     maybe_printf("Could not find CMA region at this address %d (%s)\n", errno, strerror(errno));
    //     return -1;
    // }

    // DEBUG_PRINT("marking region with size %u as reusable\n", req->size);

    // req->in_use = 0;
}

void initCMARegionsList()
{
    memset(cma_regions, 0, sizeof(struct cma_space_request_struct) * MAX_NUM_CMA_REGIONS);
}

void freeAllCMAs()
{
    for (int i = 0; i < MAX_NUM_CMA_REGIONS; i++)
    {
        if (cma_regions[i].size > 0 && cma_regions[i].kern_addr != NULL)
        {
            freeContiguous(cma_regions[i].kern_addr);
        }
    }

    DEBUG_PRINT("all regions freed\n");
}