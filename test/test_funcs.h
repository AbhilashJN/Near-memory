#ifndef __TEST_FUNCS__
#define __TEST_FUNCS__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/ipc.h>
#include <sys/types.h>
#include <sys/mman.h>
#include <math.h>
// #include <sys/time.h>
#include <sys/time.h>
#include <assert.h>
#include <immintrin.h> 
#include <emmintrin.h>
#include <omp.h>
extern int n;
#define FP float
// int n = 10;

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

int* allocate_space(int size){
    int* tmp = (int*)malloc(size * sizeof(int));
    return tmp;
}

static  FP* generate_matrix(int matrix_size){
    FP* matrix = (FP* ) malloc(matrix_size * matrix_size * sizeof(FP));
    return matrix;
}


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

// need extra library to compile but don't get better result, yet commented out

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

#endif