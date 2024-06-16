#include <stdio.h>
#include <sys/wait.h> // for waitpid
#include <sys/mman.h> // for mmap
#include <unistd.h> // for fork
#include "../userlib/contiguousMalloc.h"


int main(void) {
    void *shared_mem = NULL;
    int data = 10;
    pid_t child_pid = -1;
    int child_state = -1;

    size_t reqSize = sizeof(int)*2048;

    #ifdef USE_CMA
    open_cma_device();
    uintptr_t phys_addr;
    shared_mem = malloc_contiguous(reqSize, &phys_addr);
    #else
    shared_mem = mmap(NULL, reqSize, PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_SHARED, -1 /* fd */, 0 /* offset */);
    #endif
    
    if (shared_mem == MAP_FAILED) {
        perror("mmap failed");
        return -1;
    }

    child_pid = fork();
   
    if (child_pid == 0) {
        // write to shared memory from the child
        printf("(child) Writing data=%d at addr=%p\n", data, shared_mem);
        int *arr = (int*)shared_mem;
        for(int i=0;i<10;i++){
            arr[i] = i*2;
        }
        return 0;
    } else {
        // wait for child to complete before reading
        waitpid(child_pid, &child_state /*stat_loc*/, 0 /* options */ );
        printf("(parent) Reading from addr=%p returned data=%d\n", shared_mem, *(int *)shared_mem);
        int *arr = (int*)shared_mem;
        
        for(int i=0;i<10;i++){
            printf("%d ",arr[i]);
        }
        printf("\n");
    }

    #ifdef USE_CMA
    close_cma_device();
    free_contiguous(shared_mem);
    #endif

    return 0;
}