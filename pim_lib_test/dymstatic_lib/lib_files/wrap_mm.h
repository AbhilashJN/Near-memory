#ifndef __WRAPMM_H__
#define __WRAPMM_H__

#include "structs.h"
#include "test_funcs.h"

// WRAP_FUNCTION_SINGLE_RETURN(dcmp)
WRAP_FUNCTION_MM(multiplyMatrices, FLOAT)
WRAP_ALLOC_FUNCTION(allocate_space_mm, INT)
WRAP_ALLOC_FUNCTION(generate_matrix, FLOAT)

#endif