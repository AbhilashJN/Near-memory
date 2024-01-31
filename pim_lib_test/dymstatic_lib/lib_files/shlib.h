#ifndef __LIBSH_H__
#define __LIBSH_H__

#include "libr.h"
#include "structs.h"
#include "test_funcs.h"
sem_t func_semaphore;

extern int n;

#define WRAP_FUNCTION(func, resultType) \
    void* func##_pim(void* a, void* b, void* c) { \
        Function_Params params; \
        params.a = a; \
        params.b = b; \
        params.result = c; \
        params.result_type = resultType; \
        FunctionEntry function_entry = {#func, func}; \
        execute_wrapped_function(function_entry, &params); \
    }

#define WRAP_FUNCTION_KNN(func, resultType) \
    void* func##_pim(void* a, void* b, void* c, void* d, void* e) { \
        Function_Params params; \
        params.a = a; \
        params.b = b; \
        params.c = c; \
        params.d = d; \
        params.result = e; \
        params.result_type = resultType; \
        FunctionEntry_knn function_entry = {#func, func}; \
        execute_wrapped_function_knn(function_entry, &params); \
    }

#define WRAP_FUNCTION_MM(func, resultType) \
    void* func##_pim(float *matrix_a, float *matrix_b, float *matrix_result, int matrix_size, int batch_size, int process_num) { \
        Function_Params_mm params; \
        params.a = matrix_a; \
        params.b = matrix_b; \
        params.result = matrix_result; \
        params.batch_size = batch_size; \
        params.matrix_size = matrix_size; \
        params.process_num = process_num; \
        params.result_type = resultType; \
        FunctionEntry_mm function_entry = {#func, func}; \
        execute_wrapped_function_mm(function_entry, &params); \
    }

// #define WRAP_FUNCTION_SINGLE_RETURN(func) \
//     int func##_pim(const void* a, const void* b) { \
//         Function_Params params; \
//         params.a = a; \
//         params.b = b; \
//         params.result = (int*)malloc(sizeof(int)); \
//         FunctionEntry function_entry = {#func, func}; \
//         execute_wrapped_function(function_entry, &params); \
//         return params.result; \
//     }

#define WRAP_FUNCTION_SINGLE_RETURN_64(func, result_type) \
    void* func##_pim(int64_t* a, int64_t b) { \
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

#define WRAP_ALLOC_FUNCTION(func, resultType) \
    void* func##_shared(int size) { \
        Function_Params params; \
        params.size = size; \
        params.result_type = resultType; \
        FunctionEntry_alloc function_entry = {#func, func}; \
        return execute_wrapped_alloc_function(function_entry, &params); \
    }

WRAP_FUNCTION(result_add, INT)
WRAP_FUNCTION(result_mul, INT)
WRAP_FUNCTION(result_min, INT)
// WRAP_FUNCTION_SINGLE_RETURN(dcmp)
WRAP_FUNCTION_MM(multiplyMatrices, FLOAT)
// WRAP_FUNCTION_KNN(knn_search_distributed, UNKNOWN)
WRAP_ALLOC_FUNCTION(allocate_space_mm, INT)
WRAP_ALLOC_FUNCTION(generate_matrix, FLOAT)
WRAP_ALLOC_FUNCTION(allocate_space, INT64_T)
WRAP_FUNCTION_SINGLE_RETURN_64(int64_cas, INT)
WRAP_FUNCTION_SINGLE_RETURN_64(int64_casval, INT64_T)
WRAP_FUNCTION_SINGLE_RETURN_64(int64_fetch_add, INT64_T)


/* old macros */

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

// #define WRAP_ALLOC_FUNCTION(func, resultType) \
//     void* func##_shared(int size) { \
//         Function_Params params; \
//         params.size = size; \
//         params.result_type = resultType; \
//         FunctionEntry_alloc function_entry = {#func, func}; \
//         return execute_wrapped_alloc_function(function_entry, &params); \
//     }

// Macro to create wrapper functions for any function ending with "_pim"
// #define WRAP_FUNCTION(func) \
//     void* func##_pim(int* a, int* b) { \
//         Function_Params params; \
//         params.a = a; \
//         params.b = b; \
//         params.result = (int*)malloc(n * sizeof(int)); \
//         FunctionEntry function_entry = {#func, func}; \
//         execute_wrapped_function(function_entry, &params); \
//         return params.result; \
//     }

// #define WRAP_FUNCTION_SINGLE_RETURN(func) \
//     void* func##_pim(const void* a, const void* b) { \
//         Function_Params params; \
//         params.a = a; \
//         params.b = b; \
//         params.result = (int*)malloc(sizeof(int)); \
//         FunctionEntry function_entry = {#func, func}; \
//         execute_wrapped_function_old(function_entry, &params); \
//         return params.result; \
//     }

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

/* old wappers */
// WRAP_FUNCTION(result_add)
// WRAP_FUNCTION(result_mul)
// WRAP_FUNCTION(result_min)
// WRAP_FUNCTION_SINGLE_RETURN_BIT(bfs_bottom_up_step, INT64_T)

#endif