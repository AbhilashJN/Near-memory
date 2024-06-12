#include <stdlib.h>
#include <stdio.h>
#include <sys/time.h>

typedef long int l_int;

l_int gen_random_int(l_int max)
{
    l_int rand_int = rand() % max;
    return rand_int + 1;
}

float get_time_diff(struct timeval start, struct timeval end)
{
    unsigned long sec, usec;

    if (end.tv_usec < start.tv_usec)
    {
        usec = 1000000 + end.tv_usec - start.tv_usec;
        sec = end.tv_sec - start.tv_sec - 1;
    }
    else
    {
        usec = end.tv_usec - start.tv_usec;
        sec = end.tv_sec - start.tv_sec;
    }

    float total_time = (sec * 1000000 + usec) * 1000.0;

    return total_time;
}

void shuffle_indices(l_int *indices, l_int length)
{
    for (l_int i = 0; i < length - 1; i++)
    {
        l_int swap_index = i + gen_random_int(length - i - 1);
        if (swap_index != i)
        {
            l_int tmp = indices[i];
            indices[i] = indices[swap_index];
            indices[swap_index] = tmp;
        }
    }
}

void setup_pointer_path(int **table, l_int *indices, l_int length)
{
    for (l_int i = 0; i < length - 1; i++)
    {
        table[indices[i]] = (int *)&table[indices[i + 1]];
    }
    table[indices[length - 1]] = (int *)&table[indices[0]];
}

int **create_pointer_table(l_int length, l_int* indices)
{
    int **table = malloc(length * (sizeof(int *)));
    setup_pointer_path(table, indices, length);
    
    free(indices);
    return table;
}

l_int* create_shuffled_indices(l_int length){
    l_int *indices = malloc(length * (sizeof(l_int)));
    for (l_int i = 0; i < length; i++)
    {
        indices[i] = i;
    }
    shuffle_indices(indices, length);
    return indices;
}


void run_pointer_chase(int **table, l_int length, l_int iterations)
{
    struct timeval tv1, tv2;

    gettimeofday(&tv1, NULL);

    register int **p = (int **)table;

    for (l_int i = 0; i < iterations; i++)
    {
        p = (int **)*p;
        p = (int **)*p;
    }

    gettimeofday(&tv2, NULL);

    int **dummy = p;

    float total_time = get_time_diff(tv1, tv2);
    float avg_latency = total_time / iterations;

    printf("Array Length: %ld, Array size: %ld B, latency %.2f ns\n",
           length, length * (sizeof(int *)), avg_latency);
}

int main(int argc, char *argv[])
{

    l_int length = 1*1024*1024*1024;

    if (argc == 2)
    {
        // printf("\nUsage: cache-level <array_length>\n\n");
        // printf("   - array_length: anumber of elements in the array to be used for the test.\n");
        // exit(-1);
        int l = atoi(argv[1]);
        if (l < 1)
        {
            printf("Invalid array length\n");
            exit(-1);
        }
    
    length = l;
    }

    l_int iterations = 1000000000;
    // l_int iterations = 1;

    printf("Running pointer chase with %ld pointers for %ld iterations:\n\n", length, iterations);

    l_int *indices = create_shuffled_indices(length);
    struct timeval tv1, tv2, tv3, tv4;
    printf("Created shuffled indices. Starting table creation\n");

    gettimeofday(&tv1, NULL);

    int **table = create_pointer_table(length, indices);
    gettimeofday(&tv2, NULL);

    float time_ns = get_time_diff(tv1, tv2);
    float time_ms = time_ns / 1000000;
    printf("Total time for table init: %.2f ms\n", time_ms);

    gettimeofday(&tv3, NULL);
    run_pointer_chase(table, length, iterations);
    gettimeofday(&tv4, NULL);

    time_ns = get_time_diff(tv3, tv4);
    time_ms = time_ns / 1000.0;
    printf("Total time for pointer chasing: %.2f us\n", time_ms);

    return 0;
}