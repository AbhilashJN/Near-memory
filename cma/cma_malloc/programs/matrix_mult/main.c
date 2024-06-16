#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/shm.h>
#include <sys/time.h>
#include "semaphore.h"
#include "ipc_shmem_helpers.h"
#include "../../userlib/contiguousMalloc.h"


int main(int argc, char const *argv[])
{

  // Parse args
  if (argc < 3)
  {
    printf("\nUsage: shmem <matrix_size> <num_of_processes> <enable_verify>\n\n");
    printf("matrix_size: size n of the nxn matrix\n\n");
    printf("num_of_processes: number of processes to spawn\n\n");
    printf("enable_verify: 0-no verification , 1-verify against naive algorithm. (default 0)\n\n");
    return -1;
  }

  int num_procs = 4, size = 100, enable_verify = 0;

  if (sscanf(argv[1], "%i", &size) != 1)
  {
    fprintf(stderr, "error - first argument not an integer");
    return -1;
  }

  if (sscanf(argv[2], "%i", &num_procs) != 1)
  {
    fprintf(stderr, "error - second argument not an integer");
    return -1;
  }
  if (argc > 3)
  {
    if (sscanf(argv[3], "%i", &enable_verify) != 1)
    {
      fprintf(stderr, "error - third argument not an integer");
      return -1;
    }
  }

  printf("Input size: %d columns, %d rows\n", size, size);
  printf("Total cores: %d\n", num_procs);

  // create shared memory and semaphores
//   int shm_id = shmget(IPC_PRIVATE, 3 * size * size * sizeof(float), IPC_CREAT | 0666);
  open_cma_device();
  uintptr_t phys_addr;
  void *shm_addr = malloc_contiguous(3 * size * size * sizeof(float),&phys_addr);
  printf("malloc contig addr %p\n",shm_addr);
  int p_sem_id = semaphore_create(123, num_procs);
  int c_sem_id = semaphore_create(124, num_procs);

  // init workers
  int worker_id = init_workers(num_procs);

  if (worker_id == -1) // parent process
  {
    // attach shared memory
    float *mat = (float *)shm_addr;
    parent_work(mat, c_sem_id, p_sem_id, num_procs, size, enable_verify);

    // cleanup shared mem and semaphores
    semaphore_delete(p_sem_id);
    semaphore_delete(c_sem_id);
    free_contiguous(shm_addr);
    // shmdt(mat);
    // shmctl(shm_id, IPC_RMID, NULL);
  }
  else
  {
    float *mat = (float *)shm_addr;
    worker_work(mat, c_sem_id, p_sem_id, num_procs, size, worker_id);
    // shmdt(mat);
  }
  close_cma_device();

  return 0;
}