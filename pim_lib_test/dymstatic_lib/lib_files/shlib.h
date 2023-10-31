#ifndef __LIBSH_H__
#define __LIBSH_H__

#include "libr.h"
#include "structs.h"
#include "test_funcs.h"
// #include "../../graph500/graph500.h"
sem_t func_semaphore;

//60-100 ns to the dram
extern int n;

// Macro to create wrapper functions for any function ending with "_pim"
#define WRAP_FUNCTION(func) \
    int* func##_pim(int* a, int* b) { \
        Function_Params params; \
        params.a = a; \
        params.b = b; \
        params.result = (int*)malloc(n * sizeof(int)); \
        FunctionEntry function_entry = {#func, func}; \
        execute_wrapped_function(function_entry, &params); \
        return params.result; \
    }

#define WRAP_FUNCTION_SINGLE_RETURN(func) \
    int func##_pim(const void* a, const void* b) { \
        Function_Params params; \
        params.a = a; \
        params.b = b; \
        params.result = (int*)malloc(sizeof(int)); \
        FunctionEntry function_entry = {#func, func}; \
        execute_wrapped_function_old(function_entry, &params); \
        return params.result; \
    }



// #define WRAP_FUNCTION_SINGLE_RETURN_64(func, result_type) \
//     int64_t func##_pim(int64_t* a, int64_t b) { \
//         Function_Params_diff params; \
//         int64_t return_value; \
//         params.a = a; \
//         params.b = b; \
//         params.result_t = result_type; \
//         params.i = 0; \
//         params.resultmp = (int64_t*)mmap(NULL, 10*sizeof(int64_t), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0); \
//         FunctionEntry_diff function_entry = {#func, func}; \
//         execute_wrapped_function_old_64(function_entry, &params); \
//         return_value = params.resultmp[0]; \
//         return return_value; \
//     }

#define WRAP_FUNCTION_SINGLE_RETURN_64(func, result_type) \
    int64_t func##_pim(int64_t* a, int64_t b) { \
        Function_Params_diff params; \
        int64_t return_value; \
        params.a = a; \
        params.b = b; \
        params.result_t = result_type; \
        params.i = 0; \
        params.resultmp = (int64_t*)mmap(NULL, 10 * sizeof(int64_t), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0); \
        FunctionEntry_diff function_entry = {#func, func}; \
        execute_wrapped_function_old_64(function_entry, &params); \
        return_value = params.resultmp[0]; \
        return return_value; \
    }

// #define WRAP_FUNCTION_SINGLE_RETURN_BIT(func, result_type) \
//     int64_t func##_pim(int64_t* a, bitmap_t* b, bitmap_t* c) { \
//         Function_Params_diff params; \
//         int64_t return_value; \
//         params.a = a; \
//         params.b1 = b; \
//         params.b2 = c; \
//         params.result_t = result_type; \
//         params.i = 1; \
//         params.resultmp = (int64_t*)mmap(NULL, 10 * sizeof(int64_t), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0); \
//         FunctionEntry_diff_bit function_entry = {#func, func}; \
//         execute_wrapped_function_old_bit(function_entry, &params); \
//         return_value = params.resultmp[1]; \
//         return return_value; \
//     }

#define WRAP_ALLOC_FUNCTION(func, resultType) \
    void* func##_shared(int size) { \
        Function_Params params; \
        params.size = size; \
        params.result_type = resultType; \
        FunctionEntry_alloc function_entry = {#func, func}; \
        return execute_wrapped_alloc_function(function_entry, &params); \
    }


// WRAP_FUNCTION(result_add)
// WRAP_FUNCTION(result_mul)
// WRAP_FUNCTION(result_min)
// WRAP_FUNCTION_SINGLE_RETURN(dcmp)
WRAP_ALLOC_FUNCTION(allocate_space, INT64_T)
WRAP_FUNCTION_SINGLE_RETURN_64(int64_cas, INT)
WRAP_FUNCTION_SINGLE_RETURN_64(int64_casval, INT64_T)
WRAP_FUNCTION_SINGLE_RETURN_64(int64_fetch_add, INT64_T)
// WRAP_FUNCTION_SINGLE_RETURN_BIT(bfs_bottom_up_step, INT64_T)


#endif