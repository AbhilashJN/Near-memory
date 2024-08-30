#pragma once
#include <stdint.h>     // uintptr_t
#include <stdint.h>     // uintptr_t
#include <stdio.h>


void open_cma_device(void);
void close_cma_device(void);


/**
 * @brief Tries to allocate a pyhiscally continuous piece of memory of size size
 * @param size The size you try to allocate (should be a multiple of the kernel page size)
 * @return A userspace pointer to the allocated area
 *
 * @warning There is no automatic cleanup
 */
void* malloc_contiguous(const size_t size);

/**
 * Frees the earlier 
 */
int free_contiguous(void *const ptr, size_t size);



void *reuse_malloc_contiguous(const size_t size);

int reuse_free_contiguous(void *const ptr);



// Init CMA regions list to 0
void init_cma_regions_list();

// void free_all_cmas();

#ifdef DBG_PRINT
#define DEBUG_PRINT(...) printf(__VA_ARGS__)
#else
#define DEBUG_PRINT(...)
#endif

