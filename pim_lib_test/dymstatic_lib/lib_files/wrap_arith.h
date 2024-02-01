#ifndef __WRAPARITH_H__
#define __WRAPARITH_H__

#include "structs.h"
#include "test_funcs.h"

WRAP_FUNCTION(result_add, INT)
WRAP_FUNCTION(result_mul, INT)
WRAP_FUNCTION(result_min, INT)
// WRAP_FUNCTION_SINGLE_RETURN(dcmp)
WRAP_FUNCTION_MM(multiplyMatrices, FLOAT)
WRAP_ALLOC_FUNCTION(allocate_space_mm, INT)
WRAP_ALLOC_FUNCTION(generate_matrix, FLOAT)
WRAP_ALLOC_FUNCTION(allocate_space, INT64_T)

#endif