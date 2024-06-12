#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <unistd.h>

#include "contiguousMalloc.h"

#define __NR_use_my_extents 549

void calcSum(int* arr,int off,int num_ints){
    int sum=0;
    for(int i=0;i<num_ints;i++){
        arr[i] = i;
        sum += arr[i];
        sum=sum%1000000;
        sum+=off;
        sum=sum%1000000;
    }
    printf("sum: %d\n",sum);
}


int main(){
    size_t reqSize = sizeof(int) * 1024 * 1024 * 1024 ; //4 GiB
    uintptr_t phys_addr;

    open_cma_device();

    void* userspace = mallocContiguous(reqSize, &phys_addr);
    if (userspace == NULL){
        printf("Failed to aquire memory!\n");
        exit(EXIT_FAILURE);
    }
    // memset(userspace, 1, reqSize);
    printf("Aquired %zu B memory!\n", (size_t)(reqSize));
    printf("\tPhysical address: %p\n", (void*)phys_addr);
    printf("\tUserspace address: %p\n", userspace);
    // sleep(120);

    int num_ints = 1024*1024*1024;

    int *array = (int*)userspace;

    for(int i=0;i<25;i++){
        calcSum(array, i,num_ints);
    }

    if (freeContiguous(userspace) != 0)
    {
        printf("Failed to free memory!\n");
        exit(EXIT_FAILURE);
    }

    close_cma_device();
    return 0;
}
