#include <stdlib.h>
#include <stdio.h>
#include "matrix_helpers.h"

#define MAX_RAND_FLOAT 10.0

float gen_random_num()
{
    return (((float)rand() / (float)(RAND_MAX)) * MAX_RAND_FLOAT) - (MAX_RAND_FLOAT / 2);
}

float **allocate_matrix(int size)
{
    float **mat = malloc(size * sizeof *mat);
    for (int i = 0; i < size; i++)
    {
        mat[i] = malloc(size * sizeof *mat[i]);
    }

    return mat;
}

void print_vector(float *v, int size)
{
    printf("[ ");
    for (int i = 0; i < size; i++)
    {
        printf("%f ", v[i]);
    }
    printf("]\n");
}

void print_matrix(float **mat, int size)
{
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            printf("%f ", mat[i][j]);
        }
        printf("\n");
    }
}

void print_matrix_1D(float *mat, int size)
{
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            printf("%f ", mat[i * size + j]);
        }
        printf("\n");
    }
}

float **gen_random_matrix(int size)
{
    float **mat = allocate_matrix(size);
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            mat[i][j] = gen_random_num();
        }
    }

    return mat;
}

float *gen_random_matrix_1D(int size)
{
    float *mat = malloc(size * size * sizeof(float));
    for (int i = 0; i < size * size; i++)
    {
        mat[i] = gen_random_num();
    }

    return mat;
}

void transpose_matrix(float **mat, int size)
{
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < i; j++)
        {
            float tmp = mat[i][j];
            mat[i][j] = mat[j][i];
            mat[j][i] = tmp;
        }
    }
}

void transpose_matrix_1D(float *mat, int size)
{
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < i; j++)
        {
            float tmp = mat[i * size + j];
            mat[i * size + j] = mat[j * size + i];
            mat[j * size + i] = tmp;
        }
    }
}

float dot_product_m(float **mat1, float **mat2, int size, int row, int col)
{
    float sum = 0;
    for (int i = 0; i < size; i++)
    {
        sum += mat1[row][i] * mat2[col][i];
    }
    return sum;
}

float dot_product_v(float *v1, float *v2, int size)
{
    float sum = 0;
    for (int i = 0; i < size; i++)
    {
        sum += v1[i] * v2[i];
    }
    return sum;
}

float **naive_matrix_multiply(float **mat1, float **mat2, int size)
{
    float **mat = allocate_matrix(size);
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            mat[i][j] = dot_product_m(mat1, mat2, size, i, j);
        }
    }

    return mat;
}

float *naive_matrix_multiply_1D(float *mat1, float *mat2, int size)
{
    float *mat = malloc(size * size * sizeof(float));
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            // printf("%d,%d\n", i * size, j);
            mat[i * size + j] = dot_product_v(&mat1[i * size], &mat2[j * size], size);
        }
    }

    return mat;
}

int compare_matrices(float **mat1, float **mat2, int size)
{
    float epsilon = 1;
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            if (abs(mat1[i][j] - mat2[i][j]) > epsilon)
            {
                printf("value differs at %d,%d : %f %f\n", i, j, mat1[i][j], mat2[i][j]);
                return 0;
            }
        }
    }
    return 1;
}

int compare_matrices_1D(float *mat1, float *mat2, int size)
{
    float epsilon = 1;
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            if (abs(mat1[i * size + j] - mat2[i * size + j]) > epsilon)
            {
                printf("value differs at %d,%d : %f %f\n", i, j, mat1[i * size + j], mat2[i * size + j]);
                return 0;
            }
        }
    }
    return 1;
}