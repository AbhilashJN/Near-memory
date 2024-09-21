# Overview
## Structures:
    .
    +-- README.md
    +-- cma/
    |   +-- cma_malloc/
    |       +-- module/
    |           +-- cma_malloc.c
    |           +-- Makefile
    |       +-- prog/
    |           +-- contiguousMalloc.c
    |           +-- contiguousMalloc.h
    |           +-- pc.c
    |           +-- pc_contiguous.c
    |           +-- Makefile
    |       +-- cma_malloc.h
    |   +-- linux-5.10.198-near-mem/
    +-- graph500/
    
## Environment Setup:
    # mkfs to /dev/sda4 of c240g5 machine (wisc)
    # mkdir expr, mount & chown
    # cd expr, git clone
    cd setup_script/
    bash pack.sh
    bash setenv.sh 
    bash vtune.sh
    bash kernel.sh                                                      # only if using vtune & you want to recompile the kernel to 5.10.198 version

## CMA Setup
Follow steps 1 - 13 in ./cma/README.md to make CMA ready for use.

## Ensure, CMA driver is loaded
```
cd cma/cma_malloc
cd module
make
make install
```

## Execution Instructions

### Running Snappy

```
cd snappy-c
make all

# create 384 files of 4096KB size each for 16 threads
./gendata-run-med.sh 384 4096 16   

# regular snappy
./simple_snappy ./DATA #NUMFILES #NUMTHREADS

#snappy with CMA
./snappy_cma ./DATA #NUMFILES #NUMTHREADS   
```

### Test benchmarks

Build the test programs:

    cd cma/cma_malloc/programs
    make                    # builds all programs without CMA malloc

                    #OR

    USE_CMA=1 make          # builds all programs with CMA malloc 

Run the programs:

    # simple benchmark
    ./simple <array_length>


    # pointer chasing benchmark
    ./pointer_chase <array_length> <num_iterations>



### graph500
    cd graph500
    cp make-incs/make.inc-inuse make.inc
    make omp-csr/omp-csr                          # compile without CMA malloc

                        #OR

    USE_CMA=1 make omp-csr/omp-csr                # compile with CMA malloc           


#### single run: 
    ./omp-csr/omp-csr (-s 4 -e 10 -t 2)                                      # (-s 4 -e 10 -t 2), s for 2^s nodes, e for edge factor, t for thread number
    ./omp-csr/omp-csr-pim (-s 4 -e 10 -t 2)                                  # (-s 4 -e 10 -t 2), s for 2^s nodes, e for edge factor, t for thread number
