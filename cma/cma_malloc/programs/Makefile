ifeq ($(USE_CMA), 1)
DEF_FLAGS+=-DUSE_CMA
endif

ifeq ($(DBG_PRINT), 1)
DEF_FLAGS+=-DDBG_PRINT
endif


all:
	make clean && make simple && make pointer_chase


simple:
	gcc $(DEF_FLAGS) -o simple simple.c ../userlib/contiguousMalloc.c


pointer_chase:
	gcc $(DEF_FLAGS) -I ../ -o pointer_chase pointer_chase.c ../userlib/contiguousMalloc.c


clean:
	rm -rf simple pointer_chase 