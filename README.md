# Overview
## Structures:
    .
    +-- README.md
    +-- old-test/
    |   +-- old/                    # nothing useful
    +-- setup_script/
    |   +-- kernel.sh               # reinstall kernel 5.10.198
    |   +-- pack.sh                 # some necessary packages
    |   +-- setenv.sh               # some other necessary packages
    |   +-- vtune_setup.sh          # setup vtune
    |   +-- pipe_size.c             # a good way to measure pipeline size for this machine
    +-- pim_lib_test/
    |   +-- dymstatic_lib/      
    |       +-- lib_files/          # actual code files for libraries
    |       +-- libr.a              # compiled static library
    |       +-- libsh.so            # compiled dynamic library
    |   +-- graph500/  
    |       +-- omp-csr/            # omp_funcs
    |       +-- static.sh           # compile static library 
    |       +-- dynamic.sh          # compile dynamic library
    |       +-- combine.sh          # compile both libraries if you don't need to debug
    |       +-- Makefile            # make omp-csr/omp-csr
    |       +-- graph500.c
    |   +-- distributed_KNN/  
    |       +-- source/             # functional functions
    |           +-- .c              # functions for knn
    |           +-- testing.c       # test cpu
    |           +-- testing_pim.c   # test pim
    |       +-- combine.sh          # compile both libraries if you don't need to debug
    |       +-- Makefile            # make test & test_pim
    |   +-- static_lib_test/ 
    |       +-- .c/.h               # test code for cpu & pim version
    |       +-- static.sh           # compile static library 
    |       +-- dynamic.sh          # compile dynamic library
    |       +-- combine.sh          # compile both libraries if you don't need to debug
    |       +-- Makefile            # make all
    |       +-- vtune_mm.sh         # collect data use vtune (it's a mess)
    
## Environment Setup:
    # mkfs to /dev/sda4 of c240g5 machine (wisc)
    # mkdir expr, mount & chown
    # cd expr, git clone
    cd setup_script/
    bash pack.sh
    bash setenv.sh 
    bash vtune.sh
    bash kernel.sh                                                      # only if using vtune & you want to recompile the kernel to 5.10.198 version

## Execution instructions:
### arith & matric_mul (@Lin, make sure these commands output the runtime and/or other metrics like throughput in terms of the number of operations)
    cd expr/pim_lib_test/static_lib_test/
    sh combine.sh                                                       # compile static & dynamic libraries
    make all                                                            # compile
#### single run: 
    /usr/bin/time -v ./arith_cpu (n) (proc)                             # CPU, n = INT_MAX, proc = 1 (DEFAULT)
    /usr/bin/time -v ./arith_pim (n) (proc)                             # PIM, n = INT_MAX, proc = 1 (DEFAULT)

    /usr/bin/time -v ./matrix_cpu (-m 10000 -c 10 -b 100)               # CPU, (-m 10000 -c 10 -b 100), m is matrix size, c is process number, b is block size
    /usr/bin/time -v ./matrix_cpu_veri (-m 10000 -c 10 -b 100)          # CPU, (-m 10000 -c 10 -b 100), m is matrix size, c is process number, b is block size
    /usr/bin/time -v ./matrix_mul (-m 10000 -c 10 -b 100)               # PIM, (-m 10000 -c 10 -b 100), m is matrix size, c is process number, b is block size
    bash vtune_mm.sh                                                    # PIM, need to change the configuration in this script, at least take the comments off
    
### graph500
    cd expr/pim_lib_test/graph500
    cp make-incs/make.inc-inuse make.inc
    sh combine.sh                                                       # compile static & dynamic libraries
    make all                                                            # make everything
        or
    make omp-csr/omp-csr                                                # compile
    make omp-csr/omp-csr-pim                                            # compile pim
#### single run: 
    ./omp-csr/omp-csr (-s 4 -e 10)                                      # (-s 4 -e 10), s for size, e for edge factor
    ./omp-csr/omp-csr-pim (-s 4 -e 10)                                  # (-s 4 -e 10), s for size, e for edge factor

### distributed_KNN
    cd expr/pim_lib_test/distributed_KNN
    sh combine.sh                                                       # compile static & dynamic libraries
    make all                                                            # make everything
#### single run: 
    export OMP_NUM_THREADS=<threads_per_process>
    make run p=<num_of_processes>                                       # run cpu testing
    make run_pim p=<num_of_processes>                                   # run pim testing
