#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <unistd.h>

#include "contiguousMalloc.h"

#define __NR_use_my_extents 549

int main(){
    size_t reqSize = sizeof(int) * 1024 * 100 * 100; //40000 KiB
    uintptr_t phys_addr;
    void* userspace = mallocContiguous(reqSize, &phys_addr);
    if (userspace == NULL){
        printf("Failed to aquire memory!\n");
        exit(EXIT_FAILURE);
    }
    // memset(userspace, 1, reqSize);
    printf("Aquired %zu MiB memory!\n", (size_t)(reqSize/pow(2, 20)));
    printf("\tPhysical address: %p\n", (void*)phys_addr);
    printf("\tUserspace address: %p\n", userspace);
    // sleep(120);

    int num_ints = 1024 *  11;

    int *array = (int*)userspace;
    syscall(__NR_use_my_extents, 1);

    for(int i=0;i<num_ints;i++){
        array[i] = i;
    }

    for(int i=0;i<num_ints;i+=1024){
        printf("array[%d] = %d, addr %p\n",i,array[i],&array[i]);
    }

    syscall(__NR_use_my_extents, 0);
    // sleep(60);
    if (freeContiguous(phys_addr, userspace, reqSize) != 0){
        printf("Failed to free memory!\n");
        exit(EXIT_FAILURE);
    }
    return 0;
}
