#ifndef __WRAPG_H__
#define __WRAPG_H__

#include "structs.h"
#include "test_funcs.h"

WRAP_ALLOC_FUNCTION(allocate_space, INT64_T)
WRAP_FUNCTION_SINGLE_RETURN_64(int64_cas, INT)
WRAP_FUNCTION_SINGLE_RETURN_64(int64_casval, INT64_T)
WRAP_FUNCTION_SINGLE_RETURN_64(int64_fetch_add, INT64_T)

#endif