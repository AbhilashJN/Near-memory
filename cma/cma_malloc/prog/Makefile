all:
	make clean && make test && make pc && make pc_contiguous && make mat

test:
	gcc -I ../ -o t test.c contiguousMalloc.h contiguousMalloc.c ../cma_malloc.h


pc:
	gcc -o pc pc.c

pc_contiguous:
	gcc -I ../ -o pc_contiguous pc_contiguous.c contiguousMalloc.h contiguousMalloc.c ../cma_malloc.h

mat:
	gcc -I ../ -o mat mat.c contiguousMalloc.h contiguousMalloc.c cma_malloc.h



clean:
	rm -rf t pc pc_contiguous mat