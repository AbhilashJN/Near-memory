#include <stdlib.h>
#include <stdio.h>
#include <sys/time.h>
#include <stdint.h>
#include <pthread.h>
#include "contiguousMalloc.h"

#define MAT_SIZE 32768
#define NUM_THREADS 16
#define MAX_RAND_INT 100

int *matA;
int *matB;
int *matC;

void *gen_row_result(void *tn)
{
    int threadnum = (int)tn;
    for (int row = threadnum; row < MAT_SIZE; row += NUM_THREADS)
    {
        for (int col = 0; col < MAT_SIZE; col++)
        {
            int pos = row * MAT_SIZE + col;
            int transpos = col * MAT_SIZE + row;
            matC[pos] = matA[pos] + matB[transpos];
        }
        // printf("thread %d done with row %d\n", threadnum, row);
    }
    printf("thread %d exiting\n", threadnum);
    pthread_exit(tn);
}

int gen_random_num()
{
    return ((rand() / (RAND_MAX)) * MAX_RAND_INT) - (MAX_RAND_INT / 2);
}

void *gen_random_matrix_1D(int size, int *mat)
{
    for (int i = 0; i < size * size; i++)
    {
        mat[i] = gen_random_num();
    }
}

void print_matrix_1D(int *mat, int size)
{
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            printf("%d ", mat[i * size + j]);
        }
        printf("\n");
    }
}

int main()
{
    uintptr_t phys1;
    uintptr_t phys2;
    uintptr_t phys3;
    matA = mallocContiguous(sizeof(int) * MAT_SIZE * MAT_SIZE, &phys1);
    matB = mallocContiguous(sizeof(int) * MAT_SIZE * MAT_SIZE, &phys2);
    matC = mallocContiguous(sizeof(int) * MAT_SIZE * MAT_SIZE, &phys3);

    printf("malloc done\n");

    gen_random_matrix_1D(MAT_SIZE, matA);
    gen_random_matrix_1D(MAT_SIZE, matB);

    printf("init matrix done\n");

    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_create(&threads[i], NULL, gen_row_result, (void *)i);
    }

    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_join(threads[i], NULL);
        printf("thread %d joined\n", i);
    }

    // print_matrix_1D(matC, MAT_SIZE);

    freeContiguous(matA);
    freeContiguous(matB);
    freeContiguous(matC);
    printf("exiting\n");
}