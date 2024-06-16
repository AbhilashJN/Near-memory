DBGFLAGS = -g
CFLAGS = -O3 -march=native -ffast-math

build-debug: matrix_helpers.h ipc_shmem_helpers.h timing_helpers.h semaphore.h
	gcc $(DBGFLAGS) -o shmem main.c matrix_helpers.c ipc_shmem_helpers.c timing_helpers.c semaphore.c ../../userlib/contiguousMalloc.c


build: matrix_helpers.h ipc_shmem_helpers.h timing_helpers.h semaphore.h
	gcc -o shmem main.c matrix_helpers.c ipc_shmem_helpers.c timing_helpers.c semaphore.c ../../userlib/contiguousMalloc.c

clean: 
	rm -f shmem