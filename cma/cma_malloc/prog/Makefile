all:
	make clean && make test && make pc && make pc_contiguous && make mat && make testnc && make matnc

test:
	gcc -I ../ -o t test.c contiguousMalloc.h contiguousMalloc.c ../cma_malloc.h


testnc:
	gcc -o tnc testnc.c


pc:
	gcc -o pc pc.c

pc_contiguous:
	gcc -I ../ -o pc_contiguous pc_contiguous.c contiguousMalloc.h contiguousMalloc.c ../cma_malloc.h

mat:
	gcc -I ../ -o mat mat.c contiguousMalloc.h contiguousMalloc.c cma_malloc.h

matnc:
	gcc -o matnc matnc.c


clean:
	rm -rf t tnc pc pc_contiguous mat matnc