ifeq ($(USE_CMA), 1)
DEF_FLAGS+=-DUSE_CMA
endif

ifeq ($(DBG_PRINT), 1)
DEF_FLAGS+=-DDBG_PRINT
endif


all: clean simple simple_cma pointer_chase pointer_chase_cma


simple:
	gcc $(DEF_FLAGS) -o simple simple.c ../userlib/contiguousMalloc.c


simple_cma:
	gcc $(DEF_FLAGS) -DUSE_CMA -o simple_cma simple.c ../userlib/contiguousMalloc.c


pointer_chase:
	gcc $(DEF_FLAGS)  -o pointer_chase pointer_chase.c ../userlib/contiguousMalloc.c

pointer_chase_cma:
	gcc $(DEF_FLAGS) -DUSE_CMA  -o pointer_chase_cma pointer_chase.c ../userlib/contiguousMalloc.c


# shared_mem:
# 	gcc $(DEF_FLAGS) -o shared_mem shared_mem.c ../userlib/contiguousMalloc.c


clean:
	rm -rf simple simple_cma pointer_chase pointer_chase_cma