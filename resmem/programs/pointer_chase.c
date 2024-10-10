#include <stdlib.h>
#include <stdio.h>
#include <sys/time.h>
#include <stdint.h>
#include <sys/mman.h>   // mmap
#include <fcntl.h>      // Open
#include <unistd.h>     // Close


#define RESMEM_MAGIC 0xBB
#define RESMEM_DEVICE_FILENAME "resmem_device"
#define RESMEM_DEVICE_COMPLETE_FILENAME "/dev/"RESMEM_DEVICE_FILENAME

typedef long int l_int;
int resmem_fd = -1;

int **table;

void open_resmem_device(){
    resmem_fd = open(RESMEM_DEVICE_COMPLETE_FILENAME, O_RDWR);
    printf("resmem fd value %d\n",resmem_fd);
}

void close_resmem_device(){
    close(resmem_fd);
    printf("resmem device closed\n");

}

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
    l_int reqSize = sizeof(int*) * length;

    #ifdef USE_CMA
        table = malloc_contiguous(reqSize);
    #else
        // table = malloc(reqSize);
        table = mmap(NULL, reqSize, PROT_READ | PROT_WRITE, MAP_SHARED, resmem_fd, 0);
    #endif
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
    if (argc < 3){
        printf("\nUsage: pointer_chase <array_length> <num_iterations>\n\n");
        printf("   - array_length: number of elements in the array to be used for the test.\n");
        printf("   - num_iterations: number of iterations to be used for the test.\n");
        printf("\n\n");
        exit(-1);
    }

    l_int length = atoi(argv[1]);
    if (length < 1)
    {
        printf("Invalid array length\n");
        exit(-1);
    }
    

    l_int iterations = atoi(argv[2]);
    if (iterations < 1)
    {
        printf("Invalid iterations\n");
        exit(-1);
    }
 
    printf("Running pointer chase with %ld pointers for %ld iterations:\n\n", length, iterations);

    #ifdef USE_CMA
        // Open CMA device
        open_cma_device();
    #endif
open_resmem_device();

    // l_int reqSize = sizeof(int*) * length;
    // table = mmap(0x7fbff2c00000, reqSize, PROT_READ | PROT_WRITE, MAP_SHARED , resmem_fd, 0);
    // printf("virt addr %p\n",table);

    // Create list of randomly shuffled indices
    l_int *indices = create_shuffled_indices(length);
    printf("Created shuffled indices. Starting table creation\n");

    
    struct timeval tv1, tv2, tv3, tv4;

    // Initialize pointer table
    gettimeofday(&tv1, NULL);
    int **table = create_pointer_table(length, indices);
    gettimeofday(&tv2, NULL);

    float time_ns = get_time_diff(tv1, tv2);
    float time_ms = time_ns / 1000000;
    printf("Total time for table init: %.2f ms\n", time_ms);


    // Run pointer chasing
    gettimeofday(&tv3, NULL);
    run_pointer_chase(table, length, iterations);
    gettimeofday(&tv4, NULL);

    time_ns = get_time_diff(tv3, tv4);
    time_ms = time_ns / 1000000;
    printf("Total time pointer chasing: %.2f ms\n", time_ms);


    // cleanup
    #ifdef USE_CMA
        l_int reqSize = sizeof(int*) * length;
        if (free_contiguous(table, reqSize) != 0)
        {
            printf("Failed to free memory!\n");
            exit(EXIT_FAILURE);
        }
        close_cma_device();
    #else
        munmap(table,sizeof(int*) * length);
    #endif
    close_resmem_device();

    return 0;
}