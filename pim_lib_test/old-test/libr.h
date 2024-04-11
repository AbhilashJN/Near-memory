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
#include "structs.h"
// #include "shlib.h"

extern int n; // Declare n as an external variable



void execute_wrapped_function(FunctionEntry function, Function_Params* params);
void execute_wrapped_function_mm(FunctionEntry_mm function, Function_Params_mm* params);
// void execute_wrapped_nsh_function(FunctionEntry function, Function_Params* params);
void* execute_wrapped_alloc_function(FunctionEntry_alloc function, Function_Params* params);

#endif