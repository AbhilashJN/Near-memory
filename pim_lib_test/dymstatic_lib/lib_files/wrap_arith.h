#ifndef __WRAPARITH_H__
#define __WRAPARITH_H__

#include "structs.h"
#include "test_funcs.h"

extern int p;
extern int n;

WRAP_FUNCTION(result_add, INT)
WRAP_FUNCTION(result_mul, INT)
WRAP_FUNCTION(result_min, INT)

WRAP_ALLOC_FUNCTION(allocate_space, INT64_T)

#endif