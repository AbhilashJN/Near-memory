#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <fcntl.h>

#define CMA_MALLOC_DEVICE_FILENAME "cma_malloc_device"
#define CMA_MALLOC_DEVICE_COMPLETE_FILENAME "/dev/"CMA_MALLOC_DEVICE_FILENAME

int cma_fd=-1;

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


void open_cma_device(){
    cma_fd = open(CMA_MALLOC_DEVICE_COMPLETE_FILENAME, O_RDWR);
    printf("cma fd value %d\n",cma_fd);
}

void close_cma_device(){
    close(cma_fd);
}

int main(){
    size_t reqSize = sizeof(int) * 1024 * 1024 * 1024 ; //4 GiB

    open_cma_device();
    if(cma_fd<0){
        printf("failed to open device\n");
        exit(-1);
    }

    printf("device opened\n");

    void* userspace = mmap(NULL, reqSize, PROT_READ | PROT_WRITE, MAP_SHARED, cma_fd, 0);
    if (userspace == NULL){
        printf("Failed to aquire memory!\n");
        exit(EXIT_FAILURE);
    }



    // memset(userspace, 1, reqSize);
    printf("Aquired %zu B memory!\n", (size_t)(reqSize));
    printf("\tUserspace address: %p\n", userspace);
    // sleep(120);

    int num_ints = 1024*1024*1024;

    int *array = (int*)userspace;

    for(int i=0;i<10;i++){
        calcSum(array, i,num_ints);
    }

    munmap(userspace,reqSize);

    close_cma_device();
    return 0;
}
