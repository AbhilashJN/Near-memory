#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <unistd.h>

#include "../userlib/contiguousMalloc.h"


int main(int argc, char* argv[] ){
    if (argc < 2){
        printf("\nUsage: simple <array_length>\n\n");
        printf("   - array_length: number of elements in the array to be used for the test.\n");
        printf("\n\n");
        exit(-1);
    }

    long int length = atoi(argv[1]);
    if (length < 1)
    {
        printf("Invalid array length\n");
        exit(-1);
    }
    size_t reqSize = sizeof(int) * length;
    
    void *userspace;


#ifdef USE_CMA
    uintptr_t phys_addr;
    userspace = malloc_contiguous(reqSize, &phys_addr);
    printf("CMA Physical address: %p\n", (void*)phys_addr);
#else
    userspace = malloc(reqSize);
#endif

    if (userspace == NULL){
        printf("Failed to aquire memory!\n");
        exit(EXIT_FAILURE);
    }

    // memset(userspace, 1, reqSize);
    printf("Aquired %zu B memory!\n", reqSize);
    printf("Userspace address: %p\n", userspace);


    int *array = (int*)userspace;

    for(int i=0;i<length;i++){
        array[i] = i;
    }

    for(int i=0;i<length;i+=1024){
        printf("array[%d] = %d, addr %p\n",i,array[i],&array[i]);
    }


#ifdef USE_CMA
    if (free_contiguous(userspace) != 0)
    {
        printf("Failed to free memory!\n");
        exit(EXIT_FAILURE);
    }
#else
    free(userspace);
#endif

    return 0;
}
