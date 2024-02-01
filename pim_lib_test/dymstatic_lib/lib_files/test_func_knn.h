#ifndef __TEST_FUNCS_KNN__
#define __TEST_FUNCS_KNN__

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <assert.h>
#include <alloca.h>

#include <unistd.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/ipc.h>
#include <sys/types.h>
#include <sys/mman.h>
#include <sys/time.h>
#include <immintrin.h> 
#include <emmintrin.h>
#include <omp.h>

extern int n;
#define FP float

struct KNN_Pair **knn_search_distributed(matrix_t *local_data, int k,
                                         int prev_task, int next_task,
                                         int tasks_num);
                                         
#endif