# Overview
## Structures:
.
├── cma
│   ├── cma_malloc
│   │   ├── module
│   │   ├── programs
│   │   ├── shared
│   │   └── userlib
│   └── linux-5.10.198-near-mem
├── setup_script
└── snappy-c
    
## Environment Setup:
    # mkfs to /dev/sda4 of c240g5 machine (wisc)
    # mkdir expr, mount & chown
    # cd expr, git clone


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
    make all                   # builds all programs

    executables with "_cma" in the name use CMA malloc.


Run the programs:

    # simple benchmark
    ./simple <array_length>
    ./simple_cma <array_length>


    # pointer chasing benchmark
    ./pointer_chase <array_length> <num_iterations>
    ./pointer_chase_cma <array_length> <num_iterations>
     

### Simple snappy benchmark
    cd snappy-c
    
    # create 384 files of 4096KB size each for 16 threads
    ./gendata-run-med.sh 384 4096 16   


    # regular snappy
    ./simple_snappy ./DATA #NUMFILES #NUMTHREADS

    #snappy with CMA
    ./simple_snappy_cma ./DATA #NUMFILES #NUMTHREADS