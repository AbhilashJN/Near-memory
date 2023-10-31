#ifndef __LIBSH_H__
#define __LIBSH_H__

// #include "libr.h"
#include "libr.h"
#include "structs.h"
#include "test_funcs.h"

//60-100 ns to the dram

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
// WRAP_FUNCTION(result_addn)
// WRAP_FUNCTION(result_muln)
// WRAP_FUNCTION(result_minn)
// WRAP_FUNCTION_SINGLE_RETURN(dcmp)
WRAP_FUNCTION_MM(multiplyMatrices, FLOAT)
WRAP_ALLOC_FUNCTION(allocate_space, INT)
WRAP_ALLOC_FUNCTION(generate_matrix, FLOAT)

#endif