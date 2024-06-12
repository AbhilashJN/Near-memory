#ifndef NEWHDR
#define NEWHDR

#include <fcntl.h>
#include<stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>

#define CMA_MALLOC_MAGIC 0xBB
#define CMA_MALLOC_DEVICE_FILENAME "cma_malloc_device"
#define CMA_MALLOC_DEVICE_COMPLETE_FILENAME "/dev/"CMA_MALLOC_DEVICE_FILENAME


#ifdef DBG_PRINT
#define DEBUG_PRINT(...) printf(__VA_ARGS__)
#else
#define DEBUG_PRINT(...)
#endif

extern int cma_fd;

void open_cma_device(void);
void close_cma_device(void);
#endif