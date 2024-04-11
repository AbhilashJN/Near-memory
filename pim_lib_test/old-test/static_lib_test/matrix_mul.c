#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/ipc.h>
#include <sys/types.h>
#include <sys/time.h>
#include <cblas.h>

#include "../paras.h"
#include "../test_funcs.h"

#include "../libr.h"
#include "../shlib.h"

//Add all your global variables and definitions here.
int n = 10;
#define MATRIX_SIZE 10000

int main(int argc, char const *argv[])
{
  // struct timeval startTimel, stopTimel;
  // struct timeval startall, stopall;
  
  params p = get_input(argc, argv);
  p.matrix_size = p.matrix_size <= MATRIX_SIZE? p.matrix_size:MATRIX_SIZE;

  // #ifdef DEBUG
  //   printf("the matrix size is: %d\n", p.matrix_size);
  //   printf("the child process number is: %d\n", p.child_process_number);
  // #endif

  //generate matrix for validation result calculation
  // float* matrix_a = generate_matrix(p.matrix_size);
  // float* matrix_b = generate_matrix(p.matrix_size);
  // float* matrix_result = generate_matrix(p.matrix_size);

  int shared_size = p.matrix_size * p.matrix_size;
  float* matrix_a_sh = generate_matrix_shared(shared_size);
  float* matrix_b_sh = generate_matrix_shared(shared_size);
  float* matrix_result_sh = generate_matrix_shared(shared_size);

  // assign_value_mm(matrix_a, matrix_b, p.matrix_size);
  // assign_value_mm_result(matrix_result, p.matrix_size);
  assign_value_mm(matrix_a_sh, matrix_b_sh, p.matrix_size);
  assign_value_mm_result(matrix_result_sh, p.matrix_size);


  // #ifdef DEBUG
  //   check_result_matrix(matrix_a, matrix_a_sh, p.matrix_size);
  //   check_result_matrix(matrix_b, matrix_b_sh, p.matrix_size);
  //   check_result_matrix(matrix_result, matrix_result_sh, p.matrix_size);
  // #endif

  // #if DEBUG_LEVEL > 1
  //   //verification using blas
  //   int size = p.matrix_size;
  //   gettimeofday(&startTimel, NULL);
  //   cblas_sgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans,
  //               size, size, size, 1.0, matrix_a, size, matrix_b, size, 0.0, matrix_result, size);
  //   gettimeofday(&stopTimel, NULL);
  //   double runtimel = getdetlatimeofday(&startTimel, &stopTimel);
  //   printf("Duration is: %.3f s\n", runtimel);
  // #endif

    //boundry handling
    // int BLOCK_SIZE = p.batch_size;
    // int matrix_size = p.matrix_size;
    // int best_number = sqrt(p.child_process_number);
    // if(best_number != 4)
    //   best_number++;
    // p.child_process_number = best_number * best_number;
    // int chunk_size = matrix_size / best_number;  
    // if(chunk_size % BLOCK_SIZE != 0){
    //   BLOCK_SIZE -= chunk_size % BLOCK_SIZE;
    //   printf("it's not a good block size, shrinking to %d.\n", BLOCK_SIZE);
    // }

    // #ifdef DEBUG 
    //   printf("the chunk size is: %d\n", chunk_size);
    //   printf("the best number is %d\n", best_number);
    //   printf("the process number is: %d\n", p.child_process_number);
    //   printf("the block size %d.\n", BLOCK_SIZE);
    // #endif

    //warm up for the computation
    // int WARMUP_ITERATIONS = p.warm;
    // for (int iteration = 0; iteration < WARMUP_ITERATIONS; iteration++) {
    //     for (int chunk_row = 0; chunk_row < matrix_size; chunk_row += chunk_size) {
    //         for (int chunk_col = 0; chunk_col < matrix_size; chunk_col += chunk_size) {
    //             multiplyMatrices(matrix_a_sh, matrix_a_sh, matrix_result_sh, chunk_row, chunk_col, chunk_size, matrix_size, BLOCK_SIZE);
    //         }
    //     }
    // }
    // gettimeofday(&startall, NULL);
    multiplyMatrices_pim(matrix_a_sh, matrix_b_sh, matrix_result_sh, p.matrix_size, p.batch_size, p.child_process_number);


  //   for (int chnum = 0; chnum < p.child_process_number; chnum++) {

  //     pid_t child_pid;
  //     child_pid = fork();

  //     if (child_pid == -1) {
  //       perror("fork failed\n");
  //       exit(EXIT_FAILURE);
  //     }
      
  //     if (child_pid == 0) {

  //       //devide tasks for each process
  //       int row = (chnum / best_number) * chunk_size; 
  //       int col = (chnum % best_number) * chunk_size;

  //       //further devide the task of each process into cache-friendly blocks
  //       multiplyMatrices(matrix_a_sh, matrix_b_sh, matrix_result_sh, row, col, chunk_size, p.matrix_size, BLOCK_SIZE);

  //       exit(EXIT_SUCCESS);
  //     } else if (child_pid < 0) {
  //         perror("FORK FAILURE!\n");
  //         exit(EXIT_FAILURE);
  //     }
  //   }

  // int status;
  // pid_t all_child_pid;
  // while((all_child_pid = wait(&status)) > 0);
  // gettimeofday(&stopall, NULL);
  // double runtimeallt = getdetlatimeofday(&startall, &stopall);
  // printf("Duration of shared memory all is: %.3f s\n", runtimeallt);
  // display_result_matrix(matrix_result_sh, p.matrix_size);

  // #ifdef DEBUG
  //   printf("Normal matrix: \n");
  //   display_result_matrix(matrix_a, p.matrix_size);
  //   display_result_matrix(matrix_b, p.matrix_size);
  //   display_result_matrix(matrix_result, p.matrix_size);

  //   printf("Matrix using shared memory: \n");
  //   display_result_matrix(matrix_a_sh, p.matrix_size);
  //   display_result_matrix(matrix_b_sh, p.matrix_size);
  //   display_result_matrix(matrix_result_sh, p.matrix_size);
  // #endif

  // #if DEBUG_LEVEL > 1
  //   check_result_matrix(matrix_result_sh, matrix_result, p.matrix_size);
  // #endif

  // free(matrix_a);
  // free(matrix_b);
  // free(matrix_result);

  return 0;
}