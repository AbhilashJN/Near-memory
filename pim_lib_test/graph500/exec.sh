#!/bin/bash

sudo sh -c "echo 3 > /proc/sys/vm/drop_caches" &&
sudo sh -c "sync" && 
sudo sh -c "echo 3 > /proc/sys/vm/drop_caches" && 
sudo sh -c "sync" &&
export SKIP_VALIDATION=1 &&

PERF_COMMAND="sudo perf stat -e page-faults -e L1-dcache-loads -e L1-dcache-load-misses -e L1-dcache-store-misses -e l2_rqsts.references -e l2_rqsts.miss -e cache-references -e cache-misses -e LLC-loads -e LLC-load-misses -e LLC-stores -e LLC-prefetches omp-csr/omp-csr -s 21 -e 60"

# (sudo numactl --cpunodebind=0 --membind=0 $PERF_COMMAND) 2>&1 | tee -a results/nu0_07_result.txt
# sleep 20

(sudo numactl --cpunodebind=0 $PERF_COMMAND) 2>&1
sleep 20

# $PERF_COMMAND 2>&1 | tee -a results/nu_result.txt
# sleep 20

