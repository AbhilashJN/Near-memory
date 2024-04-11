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

As common modifications to the GRUB file won't work in CloudLab, we need to use the console:
- Add `cma=20G` after the 'linux xxxx' line.

To check if CMA is reserved successfully:
- Use `dmesg | grep cma`.

## Execution Instructions

### CMA

Navigate to the CMA directory and compile the modules and programs:
```bash
cd cma/cma_malloc
cd module                                                                    # for libraries
make
make install
cd ../prog
make
```

### graph500
    cd expr/pim_lib_test/graph500
    cp make-incs/make.inc-inuse make.inc
    make omp-csr/omp-csr                                                     # compile
#### single run: 
    ./omp-csr/omp-csr (-s 4 -e 10 -t 2)                                      # (-s 4 -e 10 -t 2), s for 2^s nodes, e for edge factor, t for thread number
    ./omp-csr/omp-csr-pim (-s 4 -e 10 -t 2)                                  # (-s 4 -e 10 -t 2), s for 2^s nodes, e for edge factor, t for thread number
