#ifndef __LIBR_H__
#define __LIBR_H__

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/mman.h>
#include <semaphore.h>

#include "structs.h"
// #include "test_funcs.h"

extern int n; // Declare n as an external variable

void execute_wrapped_function(FunctionEntry function, Function_Params* params);
void execute_wrapped_function_old(FunctionEntry function, Function_Params* params);
// void execute_wrapped_function_old_bit(FunctionEntry_diff_bit function, Function_Params_diff* params);
void execute_wrapped_function_old_64(FunctionEntry_diff function, Function_Params_diff* params);
void* execute_wrapped_alloc_function(FunctionEntry_alloc function, Function_Params* params);

#endif