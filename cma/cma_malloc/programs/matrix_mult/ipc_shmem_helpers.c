#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/time.h>
#include "matrix_helpers.h"
#include "timing_helpers.h"
#include "semaphore.h"

int init_workers(int num_procs)
{
    int worker_id = -1;
    for (int i = 0; i < num_procs; i++)
    {
        pid_t pid = fork();
        if (pid == 0)
        {
            worker_id = i;
            break;
        }
    }

    return worker_id;
}

void worker_work(float *shared_mat, int c_sem_id, int p_sem_id, int num_procs, int size, int worker_id)
{
    // signal initial ready on c_sem
    semaphore_release(c_sem_id, worker_id);

    // wait on p_sem for parent to copy data to shared memory
    semaphore_reserve(p_sem_id, worker_id);

    // perform tiled matrix multiplication with
    // the specified block size.
    int next_row = worker_id;
    float *mat_A = shared_mat;
    float *mat_B = &shared_mat[size * size];
    float *result_mat = &shared_mat[2 * size * size];
    int block_size = 256;
    int i, j, k;
    float l;
    for (i = worker_id * block_size; i < size; i += num_procs * block_size)
    {
        for (j = 0; j < size; j += block_size)
        {
            for (k = 0; k < size; k += block_size)
            {
                for (int i1 = i; i1 < i + block_size && i1 < size; i1++)
                {
                    for (int j1 = j; j1 < j + block_size && j1 < size; j1++)
                    {
                        l = 0;
                        for (int k1 = k; k1 < k + block_size && k1 < size; k1++)
                        {
                            l += mat_A[i1 * size + k1] * mat_B[j1 * size + k1];
                        }
                        result_mat[i1 * size + j1] += l;
                    }
                }
            }
        }
    }

    // signal worker done on c_sem
    semaphore_release(c_sem_id, worker_id);
}

void parent_work(float *shared_mat, int c_sem_id, int p_sem_id, int num_procs, int size, int enable_verify)
{
    //  wait on c_sem for all workers to be ready initially
    semaphore_reserve_all(c_sem_id, num_procs);

    // generate two random matrices, stored as 1D arrays.
    float *mat1 = gen_random_matrix_1D(size);
    float *mat2 = gen_random_matrix_1D(size);

    struct timeval begin, end;

    // begin timer
    gettimeofday(&begin, NULL);

    // transpose matrix B so that it becomes stored
    // in column major order. This will improve cache performance
    // when traversing column-wise in matrix B.
    transpose_matrix_1D(mat2, size);

    // copy both matrices to shared mem
    memcpy(shared_mat, mat1, size * size * sizeof(float));
    memcpy(&shared_mat[size * size], mat2, size * size * sizeof(float));

    // signal data ready on p_sem
    semaphore_release_all(p_sem_id, num_procs);

    // wait on c_sem for all workers to finish processing
    semaphore_reserve_all(c_sem_id, num_procs);

    // stop timer and calculate time delta
    gettimeofday(&end, NULL);
    double delta = getdeltatimeofday(&begin, &end);
    print_stats(delta);

    if (enable_verify)
    {
        // calculate matrix product using naive algorithm
        // and compare this to the result we got earlier
        // to verify the correctness of the parallel multiplication algorithm.
        printf("calculating naive\n");
        float *naive_result = naive_matrix_multiply_1D(mat1, mat2, size);

        printf("Are matrices equal: %d\n", compare_matrices_1D(naive_result, (&shared_mat[2 * size * size]), size));
        free(naive_result);
    }

    // free allocated memory
    free(mat1);
    free(mat2);
}