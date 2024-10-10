#include <stdint.h>     // uintptr_t
#include <stdlib.h>     // uintptr_t
#include <stdio.h>
#include <fcntl.h>      // Open
#include <unistd.h>     // Close
#include <sys/ioctl.h>  // ioctl
#include <sys/mman.h>   // mmap


#define RESMEM_MAGIC 0xBB
#define RESMEM_DEVICE_FILENAME "resmem_device"
#define RESMEM_DEVICE_COMPLETE_FILENAME "/dev/"RESMEM_DEVICE_FILENAME

int resmem_fd = -1;

void open_resmem_device(){
    resmem_fd = open(RESMEM_DEVICE_COMPLETE_FILENAME, O_RDWR);
    printf("resmem fd value %d\n",resmem_fd);
}

void close_resmem_device(){
    close(resmem_fd);
    printf("resmem device closed\n");

}


int main(){
    unsigned long long size = 2ULL << 20;
open_resmem_device();

    // void *mptr;
    //  int ret;
    // size_t align = 2UL << 20;
    
    // ret = posix_memalign(&mptr, align, size);
    // if(ret){
    //     return -1;
    // }

    // free(mptr);

    // printf("memalinggn %p", mptr);

    int *addr = mmap(0x7fbff2c00000, size, PROT_READ | PROT_WRITE, MAP_SHARED , resmem_fd, 0);

    // int *addr = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

    printf("virt addr %p\n",addr);
    
    if(!addr){
        return -1;
    }

    long long int num = size / sizeof(int);

    for(int i=0;i<num;i+=1024){
        addr[i] = 1;
        addr[i+1] = 2;
        // printf("next %d\n",i);
    }

    for(int i=0;i<num;i+=1024*1024){
        // printf("%d: %d\n",i, addr[i]);
        // printf("%d: %d\n",i+1, addr[i+1]);
    }

    sleep(3);

    if(addr>0){
        munmap(addr,size);
    }
    close_resmem_device();
    return 0;
}