#pragma once
#include <stdint.h>     // uintptr_t
#include <stdint.h>     // uintptr_t
#include <stdio.h>
/**
 * @brief Tries to allocate a pyhiscally continuous piece of memory of size size
 * @param size The size you try to allocate (should be a multiple of the kernel page size)
 * @param phys_addr The physical address of the allocated area is defined here
 * @return A userspace pointer to the allocated area
 *
 * @warning There is no automatic cleanup
 */
void* malloc_contiguous(const size_t size, uintptr_t* const phys_addr);

/**
 * Frees the earlier 
 */
int free_contiguous(void *const ptr);

// Init CMA regions list to 0
void init_cma_regions_list();

// check if an existing CMA region can be reused, else allocate new one.
/**
 * @brief Tries to allocate a pyhiscally continuous piece of memory of size size
 * @param size The size you try to allocate (should be a multiple of the kernel page size)
 * @param phys_addr The physical address of the allocated area is defined here
 * @return A userspace pointer to the allocated area
 *
 * @warning There is no automatic cleanup
 */
void *reuse_malloc_contiguous(const size_t size, uintptr_t *const phys_addr);

// mark CMA region as available for reuse.
int reuse_free_contiguous(void *const ptr);

void free_all_cmas();

#ifdef DBG_PRINT
#define DEBUG_PRINT(...) printf(__VA_ARGS__)
#else
#define DEBUG_PRINT(...)
#endif

