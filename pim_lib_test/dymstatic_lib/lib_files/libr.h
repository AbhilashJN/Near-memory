#ifndef __LIBR_H__
#define __LIBR_H__

#ifndef _GNU_SOURCE
    #define _GNU_SOURCE
#endif

#include <pthread.h>

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/mman.h>
#include <semaphore.h>

#include "structs.h"

extern int p;
extern int n;

void* execute_wrapped_function(FunctionEntry function, Function_Params* params);
void* execute_wrapped_function_mm(FunctionEntry_mm function, Function_Params_mm* params);
void* execute_wrapped_function_knn(FunctionEntry_knn function, Function_Params* params);
void execute_wrapped_function_pipe(FunctionEntry_diff function, Function_Params* params);
void execute_wrapped_function_old_pipe(FunctionEntry_diff function, Function_Params* params);
// void execute_wrapped_function_old_bit(FunctionEntry_diff_bit function, Function_Params_diff* params);
void execute_wrapped_function_old_64(FunctionEntry_diff function, Function_Params_diff* params);
void* execute_wrapped_alloc_function(FunctionEntry_alloc function, Function_Params* params);

#endif