ifeq ($(USE_CMA), 1)
DEF_FLAGS+=-DUSE_CMA
endif

ifeq ($(DBG_PRINT), 1)
DEF_FLAGS+=-DDBG_PRINT
endif


all:
	make clean && make simple && make pointer_chase && make shared_mem


simple:
	gcc $(DEF_FLAGS) -o simple simple.c ../userlib/contiguousMalloc.c


pointer_chase:
	gcc $(DEF_FLAGS)  -o pointer_chase pointer_chase.c ../userlib/contiguousMalloc.c


shared_mem:
	gcc $(DEF_FLAGS) -o shared_mem shared_mem.c ../userlib/contiguousMalloc.c


clean:
	rm -rf simple pointer_chase shared_mem