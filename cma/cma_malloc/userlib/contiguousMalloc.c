// System include files
#include <string.h>     // strerror
#include <stdio.h>      // printf etc
#include <errno.h>      // Errno
#include <fcntl.h>      // Open
#include <unistd.h>     // Close
#include <sys/ioctl.h>  // ioctl
#include <sys/mman.h>   // mmap
#include <stdint.h>     // uintptr_t
#include<pthread.h>     // mutex


// User include files
#include "../shared/cma_malloc.h"
#include "contiguousMalloc.h"


#define PG_SIZE 4096
#define MAX_NUM_CMA_REGIONS 1024000

pthread_mutex_t cma_regions_lock;


struct cma_region_struct cma_regions[MAX_NUM_CMA_REGIONS];
int cma_region_count = 0;
int cma_fd = -1;


struct cma_region_struct *find_cma_region(uintptr_t ptr)
{
    for (int i = 0; i < cma_region_count; i++)
    {
        if (cma_regions[i].user_addr == ptr)
        {
            return &cma_regions[i];
        }
    }
    return NULL;
}

// size_t page_align_size(size_t size)
// {
//     size_t rem = size % PG_SIZE;
//     if (rem == 0)
//     {
//         return size;
//     }

//     // printf("rem %lu, original size %lu, aligned size %lu\n", rem, size, size - rem + PG_SIZE);

//     return size - rem + PG_SIZE;
// }

void open_cma_device(){
    cma_fd = open(CMA_MALLOC_DEVICE_COMPLETE_FILENAME, O_RDWR);
    printf("cma fd value %d\n",cma_fd);
}

void close_cma_device(){
    close(cma_fd);
    printf("cma device closed\n");

}


void *malloc_contiguous(const size_t size)
{
    void *addr = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, cma_fd, 0);
    DEBUG_PRINT("mmap addr %p\n",addr);
    if(addr==NULL){
        return NULL;
    }

    pthread_mutex_lock(&cma_regions_lock);
    cma_regions[cma_region_count].size = size;
    cma_regions[cma_region_count].user_addr = (uintptr_t)addr;
    cma_regions[cma_region_count].in_use = 1;
    cma_region_count++;
    pthread_mutex_unlock(&cma_regions_lock);

    return addr;
}

int free_contiguous(void *const ptr, size_t size)
{
    // The kernel module requires only the physical address to release the contiguous memory
    // struct cma_region_struct *reg = find_cma_region((uintptr_t) ptr);
    // if (reg == NULL)
    // {
    //     DEBUG_PRINT("Could not find CMA region at this address %d (%s)\n", errno, strerror(errno));
    //     return -1;
    // }

    if (munmap(ptr, size) != 0)
    {
        printf("Munmap failed: %d (%s)\n", errno, strerror(errno));
        return -1;
    }
    
    // reg->in_use=0;

    return 0;
}



void *reuse_malloc_contiguous(const size_t size)
{

    for (int i = 0; i < cma_region_count; i++)
    {
        if (cma_regions[i].size == size && cma_regions[i].in_use == 0)
        {
            DEBUG_PRINT("found region with size %u\n", size);
            cma_regions[i].in_use = 1;
            return cma_regions[i].user_addr;
        }
    }

    return malloc_contiguous(size);
}


int reuse_free_contiguous(void *const ptr)
{
    pthread_mutex_lock(&cma_regions_lock);
    struct cma_region_struct *req = find_cma_region(ptr);
    if (req == NULL)
    {
        DEBUG_PRINT("Could not find CMA region at this address %d (%s)\n", errno, strerror(errno));
        return -1;
    }

    DEBUG_PRINT("marking region with size %u as reusable\n", req->size);

    req->in_use = 0;
    pthread_mutex_unlock(&cma_regions_lock);
}


void init_cma_regions_list()
{
    printf("init cma list\n");
    memset(cma_regions, 0, sizeof(struct cma_region_struct) * MAX_NUM_CMA_REGIONS);
}

// void free_all_cmas()
// {
//     for (int i = 0; i < MAX_NUM_CMA_REGIONS; i++)
//     {
//         if (cma_regions[i].size > 0 && cma_regions[i].user_addr != 0 && cma_regions[i].in_use)
//         {
//             munmap((void*)cma_regions[i].user_addr, cma_regions[i].size);
//         }
//     }

//     DEBUG_PRINT("all regions freed\n");
// }
