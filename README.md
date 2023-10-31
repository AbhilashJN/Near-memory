# Overview
## Structures:
    .
    +-- README.md
    +-- setup_script/
    |   +-- kernel.sh           # reinstall kernel 5.10.198
    |   +-- pack.sh             # some necessary packages
    |   +-- setenv.sh           # some other necessary packages
    |   +-- vtune_setup.sh      # setup vtune
    |   +-- pipe_size.c         # a good way to measure pipeline size for this machine
    +-- test/
    |   +-- old/                # nothing useful
    |   +-- static_lib_test/    # the place to test arithmatic & matrix_mul applications
    |       +-- libr.a          # compiled static library
    |       +-- libsh.so        # compiled dynamic library
    |       +-- Makefile        # only for cpu versions
    |       +-- make_mm.sh      # only for matrix_mul pim version
    |       +-- make_arith.sh   # only for arithmatic pim version
    |       +-- vtune_mm.sh     # collect data use vtune (it's a mess)
    |	+-- .c/.h               # actual code files for libraries
    |	+-- ...
    +-- pim_lib_test/
    |   +-- dymstatic_lib/      
    |       +-- lib_files/      # actual code files for libraries
    |       +-- libr.a          # compiled static library
    |       +-- libsh.so        # compiled dynamic library
    |   +-- graph500/  
    |       +-- omp-csr/        # omp_funcs
    |       +-- static.sh       # compile static library 
    |       +-- dynamic.sh      # compile dynamic library
    |       +-- Makefile        # make omp-csr/omp-csr
    |       +-- graph500.c
    
## Environment Setup:
    # mkfs to /dev/sda4 of c240g5 machine (wisc)
    # mkdir expr, mount & chown
    # cd expr, git clone
    cd setup_script/
    bash kernel.sh
    bash pack.sh
    bash setenv.sh 
    bash vtune.sh

## Execution instructions:
### arith & matric_mul
    cd expr/test/static_lib_test
    bash make_arith.sh          # arith_pim
    bash make_mm.sh             # matrix_pim
    make mm_cpu / arith_cpu     -- single compile for cpu
    make mm_cpu_veri            -- add verification, only for matrix_mul
#### single run: 
    ./arith_cpu                 # CPU, n = INT_MAX
    ./arith_pim                 # PIM, n = INT_MAX, can use (usr/bin/time --verbose)

    ./matrix_cpu                # CPU, (-m 10000 -c 10 -b 100), m is matrix size, c is process number, b is block size
    ./matrix_cpu_veri           # CPU, (-m 10000 -c 10 -b 100), m is matrix size, c is process number, b is block size
    ./matrix_mul                # PIM, (-m 10000 -c 10 -b 100), m is matrix size, c is process number, b is block size
    bash vtune_mm.sh            # PIM, need to change the configuration in this script, at least take the comments off
    
### graph500
    cd expr/pim_lib_test/graph500
    mv make.inc-inuse make.inc
    sh static.sh                # compile static library
    sh dynamic.sh               # compile dynamic library
    make omp-csr/omp-csr        # compile
#### single run: 
    ./omp-csr/omp-csr           # (-s 4 -e 10), s for size, e for edge factor


