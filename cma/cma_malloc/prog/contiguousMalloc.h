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
void* mallocContiguous(const size_t size, uintptr_t* const phys_addr);

/**
 * Frees the earlier 
 */
int freeContiguous(void *const ptr);

// Init CMA regions list to 0
void initCMARegionsList();

void open_cma_device();
void close_cma_device();

// check if an existing CMA region can be reused, else allocate new one.
/**
 * @brief Tries to allocate a pyhiscally continuous piece of memory of size size
 * @param size The size you try to allocate (should be a multiple of the kernel page size)
 * @param phys_addr The physical address of the allocated area is defined here
 * @return A userspace pointer to the allocated area
 *
 * @warning There is no automatic cleanup
 */
void *reuseMallocContiguous(const size_t size, uintptr_t *const phys_addr, int region_num);

// mark CMA region as available for reuse.
void reuseFreeContiguous(void *const ptr);





#ifdef DBG_PRINT
#define DEBUG_PRINT(...) printf(__VA_ARGS__)
#else
#define DEBUG_PRINT(...)
#endif

