#ifndef __TEST_FUNCS__
#define __TEST_FUNCS__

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
// #include <mpi.h>
// #include "test_func_knn.h"

extern int n;
#define FP float

// typedef struct {
// 	double **data;             // Actual data of the matrix.
// 	int32_t rows;              // Rows counter of the matrix.
// 	int32_t cols;              // Columns counter of the matrix.
//     int32_t chunk_offset;      // Offset of this matrix, in its container
//                                // array, if it belongs to any.
// } matrix_t;


static int64_t maxvtx, nv, sz;
static int64_t * restrict xoff; /* Length 2*nv+2 */
static int64_t * restrict xadjstore; /* Length MINVECT_SIZE + (xoff[nv] == nedge) */
static int64_t * restrict xadj;

#define XOFF(k) (xoff[2*(k)])
#define XENDOFF(k) (xoff[1+2*(k)])

static void display_result_matrix(const FP*, const int);
void display_result(const int* );

static void assign_value(int* a, int* b){
    for (int i = 0; i < n; i++) {
        a[i] = i+1;
        b[i] = i+1;
    }
}
static void assign_value_mm_result(FP* matrix, int m){
    for (int i = 0; i < m * m; i++) {
        matrix[i] = 0.0;
    }
}

static void assign_value_mm(FP* matrix_a, FP* matrix_b, int m){
    double value = 1.0;
    for (int i = 0; i < m * m; i++) {
        
        // matrix_a[i] = ((FP)rand() / RAND_MAX) * m;
        // matrix_b[i] = ((FP)rand() / RAND_MAX) * m;
        // #if DEBUG_LEVEL > 1
            matrix_a[i] = value;
            // value += 6.5;
            matrix_b[i] = value;
            

        // #endif
    }
}

static float getdetlatimeofday(struct timeval *begin, struct timeval *end)
{
    return (end->tv_sec + end->tv_usec * 1.0 / 1000000) -
           (begin->tv_sec + begin->tv_usec * 1.0 / 1000000);
}

int* allocate_space_mm(int size){
    int* tmp = (int*)malloc(size * sizeof(int));
    return tmp;
}

static  FP* generate_matrix(int matrix_size){
    FP* matrix = (FP* ) malloc(matrix_size * matrix_size * sizeof(FP));
    return matrix;
}

// struct KNN_Pair **knn_search_distributed(matrix_t *local_data, int k,
//                                          int prev_task, int next_task,
//                                          int tasks_num);

void multiplyMatrices(FP *matrix_a, FP *matrix_b, FP *matrix_result, 
                      int chunk_row, int chunk_col, int chunk_size, int matrix_size, int BLOCK_SIZE) {

    //compute the end position to save time
    int chunk_row_end = chunk_row + chunk_size;
    int chunk_col_end = chunk_col + chunk_size;
    //boundry handler, hope is working well
    if(chunk_row_end > matrix_size || chunk_row_end + chunk_size > matrix_size)
        chunk_row_end = matrix_size;
    if(chunk_col_end > matrix_size || chunk_col_end + chunk_size > matrix_size)
        chunk_col_end = matrix_size;
    
    for (int bi = chunk_row; bi < chunk_row_end; bi += BLOCK_SIZE) {
        for (int bj = chunk_col; bj < chunk_col_end; bj += BLOCK_SIZE) {
            for (int bk = 0; bk < matrix_size; bk += BLOCK_SIZE) {
                for (int i = bi; i < bi + BLOCK_SIZE && i < chunk_row_end; i++) {
                    for (int j = bj; j < bj + BLOCK_SIZE && j < chunk_col_end; j++) {
                        FP tmp = 0;
                        int pos = i * matrix_size;
                        for (int k = bk; k < bk + BLOCK_SIZE && k < matrix_size; k++) {
                            tmp += matrix_a[pos + k] * matrix_b[k * matrix_size + j];
                        }
                        matrix_result[pos + j] += tmp;
                    }
                }
            }
        }
    }
    // display_result_matrix(matrix_result, matrix_size);
}

void* multiplyMatrices_pipe(float *matrix_a, float *matrix_b, float *matrix_result, 
                      int chunk_row, int chunk_col, int chunk_size, int matrix_size, int BLOCK_SIZE) {

    float* child_result = (float*)malloc(matrix_size * matrix_size * sizeof(float));
    //compute the end position to save time, no obvious change
    int chunk_row_end = chunk_row + chunk_size;
    int chunk_col_end = matrix_size;
    //this is useless, already done in main, cause is pipeline, nevertheless need the rest of the function to know the size
    if(chunk_row_end > matrix_size || chunk_row_end + chunk_size > matrix_size)
        chunk_row_end = matrix_size;
    
    
    for (int bi = chunk_row; bi < chunk_row_end; bi += BLOCK_SIZE) {
        for (int bj = chunk_col; bj < chunk_col_end; bj += BLOCK_SIZE) {
            for (int bk = 0; bk < matrix_size; bk += BLOCK_SIZE) {
                for (int i = bi; i < bi + BLOCK_SIZE && i < chunk_row_end; i++) {
                    for (int j = bj; j < bj + BLOCK_SIZE && j < chunk_col_end; j++) {
                        float tmp = 0;
                        //compute the intermediate position to save k-1 times of computation inside the loop, don't affect much in time
                        int pos = i * matrix_size;
                        for (int k = bk; k < bk + BLOCK_SIZE && k < matrix_size; k++) {
                            tmp += matrix_a[pos + k] * matrix_b[k * matrix_size + j];
                        }
                        matrix_result[pos + j] += tmp;
                    }
                }
            }
        }
    }

}

void multiplyMatrices_sh_unroll(float *matrix_a, float *matrix_b, float *matrix_result, 
                         int chunk_row, int chunk_col, int chunk_size, int matrix_size, int BLOCK_SIZE) {

    int chunk_row_end = chunk_row + chunk_size;
    int chunk_col_end = chunk_col + chunk_size;

    for (int bi = chunk_row; bi < chunk_row_end; bi += BLOCK_SIZE) {
        for (int bj = chunk_col; bj < chunk_col_end; bj += BLOCK_SIZE) {
            for (int bk = 0; bk < matrix_size; bk += BLOCK_SIZE) {
                for (int i = bi; i < bi + BLOCK_SIZE && i < chunk_row_end; i++) {
                    for (int j = bj; j < bj + BLOCK_SIZE && j < chunk_col_end; j++) {
                        float tmp0 = 0, tmp1 = 0, tmp2 = 0, tmp3 = 0;
                        // int tmp4 = 0, tmp5 = 0, tmp6 = 0, tmp7 = 0, tmp8 = 0, tmp9 = 0;
                        int pos = i * matrix_size;
                        
                        // Loop unrolling with a factor of 10, doesn't perform well, however a little bit better than factor of 4, probably because of the size
                        for (int k = bk; k < bk + BLOCK_SIZE && k < matrix_size; k += 4) {
                            tmp0 += matrix_a[pos + k] * matrix_b[k * matrix_size + j];
                            tmp1 += matrix_a[pos + k + 1] * matrix_b[(k + 1) * matrix_size + j];
                            tmp2 += matrix_a[pos + k + 2] * matrix_b[(k + 2) * matrix_size + j];
                            tmp3 += matrix_a[pos + k + 3] * matrix_b[(k + 3) * matrix_size + j];
                            // tmp4 += matrix_a[pos + k + 4] * matrix_b[(k + 4) * matrix_size + j];
                            // tmp5 += matrix_a[pos + k + 5] * matrix_b[(k + 5) * matrix_size + j];
                            // tmp6 += matrix_a[pos + k + 6] * matrix_b[(k + 6) * matrix_size + j];
                            // tmp7 += matrix_a[pos + k + 7] * matrix_b[(k + 7) * matrix_size + j];
                            // tmp8 += matrix_a[pos + k + 8] * matrix_b[(k + 8) * matrix_size + j];
                            // tmp9 += matrix_a[pos + k + 9] * matrix_b[(k + 9) * matrix_size + j];

                        }
                        //unroll it, also the result
                        tmp0 += tmp1;
                        tmp2 += tmp3;
                        // tmp4 += tmp5;

                        // tmp0 += tmp6;
                        // tmp2 += tmp7;
                        // tmp4 += tmp8;

                        // tmp0 += tmp9;
                        // tmp2 += tmp4;

                        tmp0 += tmp2;

                        // Handle any remaining iterations, can eliminate by get the best factor, but don't change much in time, waste of emotion to do that...
                        for (int k = bk + (BLOCK_SIZE & ~3); k < bk + BLOCK_SIZE && k < matrix_size; k++) {
                            tmp0 += matrix_a[pos + k] * matrix_b[k * matrix_size + j];
                        }
                        
                        matrix_result[pos + j] += tmp0;
                    }
                }
            }
        }
    }
}

void addMatrices(float *A, float *B, float *C, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            C[i * size + j] = A[i * size + j] + B[i * size + j];
        }
    }
}

void subtractMatrices(float *A, float *B, float *C, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            C[i * size + j] = A[i * size + j] - B[i * size + j];
        }
    }
}

void result_add(int* a, int* b, int* resultmp) {
    // int* c = (int*)malloc(n * sizeof(int));
    int tmp;
    for (int i = 0; i < n; i++) {
        tmp = a[i] + b[i];
        resultmp[i] = tmp;
    }
    // display_result(resultmp);
}

void result_mul(int* a, int* b, int* resultmp) {
    // int* c = (int*)malloc(n * sizeof(int));
    int tmp;
    for (int i = 0; i < n; i++) {
        tmp = a[i] * b[i];
        resultmp[i] = tmp;
    }   
    // display_result(resultmp);
}

void result_min(int* a, int* b, int* resultmp) {
    // int* c = (int*)malloc(n * sizeof(int));
    int tmp;
    for (int i = 0; i < n; i++) {
        tmp = a[i] - b[i];
        resultmp[i] = tmp;
    }
    // display_result(resultmp);
}

static void display_result_matrix(const FP* matrix, const int matrix_size){
    printf("printf out the current matrix: \n");
    for (int i = 0; i < matrix_size * matrix_size; i++) {
        printf("%f ", matrix[i]);
        if((i+1) % matrix_size == 0)
            printf("\n");
    }
    printf("\n");
}

void display_result(const int* re){
    pid_t pid = getpid();
    printf("PID %d: \n", pid);
    for (int i = 0; i < n; i++)
        printf("%d ", re[i]);
    printf("\n");
}

static void check_result_matrix(const FP* matrix, const FP* matrix_re, const int matrix_size){
    for (int i = 0; i < matrix_size * matrix_size; i++) {
        assert(abs(matrix[i] - matrix_re[i]) < 10);
    }
}

/* operators for graphs */

int dcmp (const void *a, const void *b)
{   pid_t pid = getpid();
    printf("PID %d: \n", pid);

  const double da = *(const double*)a;
  const double db = *(const double*)b;
  if (da > db) return 1;
  if (db > da) return -1;
  if (da == db) return 0;
  fprintf (stderr, "No NaNs permitted in output.\n");
  abort ();
  return 0;
}

int64_t
int64_fetch_add (int64_t* p, int64_t incr)
{
  return __sync_fetch_and_add (p, incr);
  
}
int64_t
int64_casval(int64_t* p, int64_t oldval, int64_t newval)
{
  return __sync_val_compare_and_swap (p, oldval, newval);
}
int
int64_cas(int64_t* p, int64_t oldval, int64_t newval)
{
  return __sync_bool_compare_and_swap (p, oldval, newval);
}

int* allocate_space(int size){
    int* tmp = (int*)malloc(size * sizeof(int));
    return tmp;
}

// int64_t
// bfs_bottom_up_step(int64_t *bfs_tree, bitmap_t *past, bitmap_t *next)
// {
//   // OMP("omp single") ;
//   #pragma omp single
//     bm_swap(past, next);
  
//   // OMP("omp barrier");
//    #pragma omp barrier
//   bm_reset(next);
//   static int64_t awake_count;
//   // OMP("omp single");
//   #pragma omp single
//     awake_count = 0;
//     #pragma omp barrier

//   // OMP("omp barrier");
//   // OMP("omp for reduction(+ : awake_count)");
//   #pragma omp parallel for reduction(+: awake_count)
//     for (int64_t i=0; i<nv; i++) {
//       if (bfs_tree[i] == -1) {
// 	  for (int64_t vo = XOFF(i); vo < XENDOFF(i); vo++) {
// 	    const int64_t j = xadj[vo];
// 	  if (bm_get_bit(past, j)) {
// 	    // printf("%lu\n",i);
// 	    bfs_tree[i] = j;
// 	    bm_set_bit_atomic(next, i);
// 	    awake_count++;
// 	    break;
// 	  }
// 	}
//       }
//     }
//      #pragma omp barrier
//   // OMP("omp barrier");
//   return awake_count;
// }

// #if defined(_OPENMP)
// #if defined(__GNUC__)||defined(__INTEL_COMPILER)
// int64_t
// int64_fetch_add (int64_t* p, int64_t incr)
// {
//   return __sync_fetch_and_add (p, incr);
// }
// int64_t
// int64_casval(int64_t* p, int64_t oldval, int64_t newval)
// {
//   return __sync_val_compare_and_swap (p, oldval, newval);
// }
// int
// int64_cas(int64_t* p, int64_t oldval, int64_t newval)
// {
//   return __sync_bool_compare_and_swap (p, oldval, newval);
// }
// #else
// /* XXX: These are not correct, but suffice for the above uses. */
// int64_t
// int64_fetch_add (int64_t* p, int64_t incr)
// {
//   int64_t t;
//   OMP("omp critical") {
//     t = *p;
//     *p += incr;
//   }
//   OMP("omp flush (p)");
//   return t;
// }
// int64_t
// int64_casval(int64_t* p, int64_t oldval, int64_t newval)
// {
//   int64_t v;
//   OMP("omp critical (CAS)") {
//     v = *p;
//     if (v == oldval)
//       *p = newval;
//   }
//   OMP("omp flush (p)");
//   return v;
// }
// int
// int64_cas(int64_t* p, int64_t oldval, int64_t newval)
// {
//   int out = 0;
//   OMP("omp critical (CAS)") {
//     int64_t v = *p;
//     if (v == oldval) {
//       *p = newval;
//       out = 1;
//     }
//   }
//   OMP("omp flush (p)");
//   return out;
// }
// #endif
// #else
// int64_t
// int64_fetch_add (int64_t* p, int64_t incr)
// {
//   int64_t t = *p;
//   *p += incr;
//   return t;
// }
// int64_t
// int64_casval(int64_t* p, int64_t oldval, int64_t newval)
// {
//   int64_t v = *p;
//   if (v == oldval)
//     *p = newval;
//   return v;
// }
// int
// int64_cas(int64_t* p, int64_t oldval, int64_t newval)
// {
//   int64_t v = *p;
//   int out = 0;
//   if (v == oldval) {
//     *p = newval;
//     out = 1;
//   }
//   return out;
// }
// #endif

// void display_result(const int* re){
//     pid_t pid = getpid();
//     printf("PID %d: \n", pid);
//     for (int i = 0; i < n; i++)
//         printf("%d ", re[i]);
//     printf("\n");
// }

// int64_t
// int64_fetch_add (int64_t* p, int64_t incr)
// {
//   int64_t t = *p;
//   *p += incr;
//   return t;
// }
// int64_t
// int64_casval(int64_t* p, int64_t oldval, int64_t newval)
// {
//   int64_t v = *p;
//   if (v == oldval)
//     *p = newval;
//   return v;
// }
// int
// int64_cas(int64_t* p, int64_t oldval, int64_t newval)
// {
//   int64_t v = *p;
//   int out = 0;
//   if (v == oldval) {
//     *p = newval;
//     out = 1;
//   }
//   return out;
// }

// static void
// scatter_edge (const int64_t i, const int64_t j)
// {
//   int64_t where;
//   where = int64_fetch_add (&XENDOFF(i), 1);
//   xadj[where] = j;
// }

// int* result_add(int* a, int* b) {
//     int* c = (int*)malloc(n * sizeof(int));
//     for (int i = 0; i < n; i++) {
//         c[i] = a[i] + b[i];
//     }
//     // display_result(c);
//     return c;
// }

// int* result_mul(int* a, int* b) {
//     int* c = (int*)malloc(n * sizeof(int));
//     for (int i = 0; i < n; i++) {
//         c[i] = a[i] * b[i];
//     }   
//     // display_result(c);
//     return c;
// }

// int* result_min(int* a, int* b) {
//     int* c = (int*)malloc(n * sizeof(int));
//     for (int i = 0; i < n; i++) {
//         c[i] = a[i] - b[i];
//     }
//     // display_result(c);
//     return c;
// }

// int* result_addn(int* a, int* b) {
//     int* c = (int*)malloc(n * sizeof(int));
//     for (int i = 0; i < n; i++) {
//         c[i] = a[i] + b[i];
//     }
//     // display_result(c);
//     return c;
// }

// int* result_muln(int* a, int* b) {
//     int* c = (int*)malloc(n * sizeof(int));
//     for (int i = 0; i < n; i++) {
//         c[i] = a[i] * b[i];
//     }   
//     // display_result(c);
//     return c;
// }

// int* result_minn(int* a, int* b) {
//     int* c = (int*)malloc(n * sizeof(int));
//     for (int i = 0; i < n; i++) {
//         c[i] = a[i] - b[i];
//     }
//     // display_result(c);
//     return c;
// }

// int dcmp (const void *a, const void *b)
// {   pid_t pid = getpid();
//     // printf("PID %d: \n", pid);

//   const double da = *(const double*)a;
//   const double db = *(const double*)b;
//   if (da > db) return 1;
//   if (db > da) return -1;
//   if (da == db) return 0;
//   fprintf (stderr, "No NaNs permitted in output.\n");
//   abort ();
//   return 0;
// }

/*  
    not unsed by various reasons --:)
    need extra library to compile but don't get better result, yet commented out
*/

// int* result_addn(int* a, int* b, int* resultmp) {
//     // int* c = (int*)malloc(n * sizeof(int));
//     int tmp;
//     for (int i = 0; i < n; i++) {
//         tmp = a[i] + b[i];
//         resultmp[i] = tmp;
//     }
//     // display_result(resultmp);
//     return resultmp;
// }

// int* result_muln(int* a, int* b, int* resultmp) {
//     // int* c = (int*)malloc(n * sizeof(int));
//     int tmp;
//     for (int i = 0; i < n; i++) {
//         tmp = a[i] * b[i];
//         resultmp[i] = tmp;
//     }   
//     // display_result(resultmp);
//     return resultmp;
// }

// int* result_minn(int* a, int* b, int* resultmp) {
//     // int* c = (int*)malloc(n * sizeof(int));
//     int tmp;
//     for (int i = 0; i < n; i++) {
//         tmp = a[i] - b[i];
//         resultmp[i] = tmp;
//     }
//     // display_result(resultmp);
//     return resultmp;
// }

// int* result_addn(int* a, int* b) {
//     int* c = (int*)malloc(n * sizeof(int));
//     for (int i = 0; i < n; i++) {
//         c[i] = a[i] + b[i];
//     }
//     return c;
// }

// int* result_muln(int* a, int* b) {
//     int* c = (int*)malloc(n * sizeof(int));
//     for (int i = 0; i < n; i++) {
//         c[i] = a[i] * b[i];
//     }
//     return c;
// }

// int* result_minn(int* a, int* b) {
//     int* c = (int*)malloc(n * sizeof(int));
//     for (int i = 0; i < n; i++) {
//         c[i] = a[i] * b[i];
//     }
//     return c;
// }

// void multiplyMatrices_sh_sse(float *matrix_a, float *matrix_b, float *matrix_result,
//                                 int chunk_row, int chunk_col, int chunk_size, int matrix_size, int BLOCK_SIZE) {
//     int chunk_row_end = chunk_row + chunk_size;
//     int chunk_col_end = chunk_col + chunk_size;

//     for (int bi = chunk_row; bi < chunk_row_end; bi += BLOCK_SIZE) {
//         for (int bj = chunk_col; bj < chunk_col_end; bj += BLOCK_SIZE) {
//             for (int bk = 0; bk < matrix_size; bk += BLOCK_SIZE) {
//                 for (int i = bi; i < bi + BLOCK_SIZE && i < chunk_row_end; i++) {
//                     for (int j = bj; j < bj + BLOCK_SIZE && j < chunk_col_end; j++) {
//                         __m128 tmp = _mm_setzero_ps();
//                         int pos = i * matrix_size;

//                         for (int k = bk; k < bk + BLOCK_SIZE && k < matrix_size; k += 4) {
//                             __m128 a = _mm_loadu_ps(&matrix_a[pos + k]);
//                             __m128 b = _mm_loadu_ps(&matrix_b[k * matrix_size + j]);
//                             tmp = _mm_add_ps(tmp, _mm_mul_ps(a, b));
//                         }

//                         // Sum the elements in the vector
//                         tmp = _mm_hadd_ps(tmp, tmp);
//                         tmp = _mm_hadd_ps(tmp, tmp);

//                         // Store the result in the output matrix
//                         matrix_result[pos + j] += ((float*)&tmp)[0];

//                         // Handle any remaining iterations using scalar processing
//                         for (int k = bk + (BLOCK_SIZE & ~7); k < bk + BLOCK_SIZE && k < matrix_size; k++) {
//                             matrix_result[pos + j] += matrix_a[pos + k] * matrix_b[(k * matrix_size) + j];
//                         }
//                     }
//                 }
//             }
//         }
//     }
// }

// void multiplyMatrices_sh_avx(float *matrix_a, float *matrix_b, float *matrix_result,
//                              int chunk_row, int chunk_col, int chunk_size, int matrix_size, int BLOCK_SIZE) {

//     int chunk_row_end = chunk_row + chunk_size;
//     int chunk_col_end = chunk_col + chunk_size;

//     for (int bi = chunk_row; bi < chunk_row_end; bi += BLOCK_SIZE) {
//         for (int bj = chunk_col; bj < chunk_col_end; bj += BLOCK_SIZE) {
//             for (int bk = 0; bk < matrix_size; bk += BLOCK_SIZE) {
//                 for (int i = bi; i < bi + BLOCK_SIZE && i < chunk_row_end; i++) {
//                     for (int j = bj; j < bj + BLOCK_SIZE && j < chunk_col_end; j++) {
//                         //set this 256 bit vector's all element to 0
//                         __m256 tmp0 = _mm256_setzero_ps();
//                         int pos_a = i * matrix_size;
//                         int pos_b = bk * matrix_size + j;

//                         for (int k = 0; k < BLOCK_SIZE; k++) {
//                             __m256 a = _mm256_set1_ps(matrix_a[pos_a + k]);
//                             __m256 b = _mm256_set1_ps(matrix_b[pos_b + k]);
//                             //fused multipli-add, do the computation here
//                             tmp0 = _mm256_fmadd_ps(a, b, tmp0);
//                         }

//                         // horizontal add, do the accumulation
//                         tmp0 = _mm256_hadd_ps(tmp0, tmp0);
//                         tmp0 = _mm256_hadd_ps(tmp0, tmp0);

//                         //get result
//                         float result;
//                         _mm256_storeu_ps(&result, tmp0);

//                         // Accumulate the result, however, it's slow, can't believe it. Probably because these are already done when I using -Ofast to compile, same to unrolling
//                         matrix_result[i * matrix_size + j] = result;
//                     }
//                 }
//             }
//         }
//     }

//     // Handle any remaining iterations using scalar processing
//     for (int i = chunk_row; i < chunk_row_end; i++) {
//         for (int j = chunk_col; j < chunk_col_end; j++) {
//             if (i >= matrix_size || j >= matrix_size) continue; // Check for bounds
//             float result = 0.0;
//             int pos_a = i * matrix_size;
//             int pos_b = j;

//             for (int k = 0; k < matrix_size; k++) {
//                 result += matrix_a[pos_a + k] * matrix_b[pos_b];
//                 pos_b += matrix_size;
//             }

//             matrix_result[i * matrix_size + j] = result;
//         }
//     }
// }



#endif