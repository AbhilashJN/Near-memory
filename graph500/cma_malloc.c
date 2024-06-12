#include <fcntl.h>
#include<stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "cma_malloc.h"

int cma_fd=-1;

void open_cma_device(){
    cma_fd = open(CMA_MALLOC_DEVICE_COMPLETE_FILENAME, O_RDWR);
    printf("cma fd value %d\n",cma_fd);
}

void close_cma_device(){
    close(cma_fd);
}
