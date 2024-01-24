# #!/bin/bash

# # values_b=(1 2 4 8 10 16 32 64 100 128 256 500 512 1024 2048 2500)
# # values_b=(10 50 100 500)
# # values_c=(1 8 16)
# # values_m=(1000 5000 10000)

numa_command="numactl --membind=0"
vtune_command="vtune"
vtune_options=" -collect memory-access -data-limit=10240 -knob sampling-interval=0.5 -knob analyze-mem-objects=true"

mkdir -p data

stop_vtune() {
    pkill vtune
}

trap stop_vtune EXIT

# for n in "${values_b[@]}"; do
#     echo "Running VTune analysis for n=$n"
    
#     sleep 20
#     $numa_command $vtune_command $vtune_options -r data/result_b${n}_mn_10_1 -- ./matrix_mul -m 10000 -c 1 -b "$n"
#     # vtune_pid=$!  
#     # wait $vtune_pid
#     sleep 20
#     vtune -report summary -r data/result_b${n}_mn_10_1 -format=csv >& data/result_b${n}_mn_10_1.txt

#     # $vtune_command -report -r data/result_${n}.csv -format csv -csv-delimiter tab
#     sleep 20
#     sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
#     sync
#     sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
#     sync
#     sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
#     sync
    
#     echo "VTune analysis results for n=$n have been saved in data/ directory"

#     echo "Running VTune analysis for n=$n"
    
#     sleep 20
#     $vtune_command $vtune_options -r data/result_b${n}_m_10_1 -- ./matrix_mul -m 10000 -c 1 -b "$n"
#     # vtune_pid=$!  
#     # wait $vtune_pid
#     sleep 20
#     vtune -report summary -r data/result_b${n}_m_10_1 -format=csv >& data/result_b${n}_m_10_1.txt

#     # $vtune_command -report -r data/result_${n}.csv -format csv -csv-delimiter tab
#     sleep 20
#     sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
#     sync
#     sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
#     sync
#     sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
#     sync
    
#     echo "VTune analysis results for n=$n have been saved in data/ directory"


#     echo "Running VTune analysis for n=$n"
    
#     sleep 20
#     $vtune_command $vtune_options -r data/result_b${n}_m_10_10 -- ./matrix_mul -m 10000 -c 10 -b "$n"
#     # vtune_pid=$!  
#     # wait $vtune_pid
#     sleep 20
#     vtune -report summary -r data/result_b${n}_m_10_10 -format=csv >& data/result_b${n}_m_10_10.txt

#     # $vtune_command -report -r data/result_${n}.csv -format csv -csv-delimiter tab
#     sleep 20
#     sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
#     sync
#     sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
#     sync
#     sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
#     sync
    
#     echo "VTune analysis results for n=$n have been saved in data/ directory"


#     echo "Running VTune analysis for n=$n"
    
#     sleep 20
#     $numa_command $vtune_command $vtune_options -r data/result_b${n}_mn_10_10 -- ./matrix_mul -m 10000 -c 10 -b "$n"
#     # vtune_pid=$!  
#     # wait $vtune_pid
#     sleep 20
#     vtune -report summary -r data/result_b${n}_mn_10_10 -format=csv >& data/result_b${n}_mn_10_10.txt

#     # $vtune_command -report -r data/result_${n}.csv -format csv -csv-delimiter tab
#     sleep 20
#     sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
#     sync
#     sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
#     sync
#     sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
#     sync
    
#     echo "VTune analysis results for n=$n have been saved in data/ directory"


#     echo "Running VTune analysis for n=$n"
    
#     sleep 20
#     $vtune_command $vtune_options -r data/result_b${n}_c_10_1 -- ./matrix_cpu -m 10000 -c 1 -b "$n"
#     # vtune_pid=$!  
#     # wait $vtune_pid
#     sleep 20
#     vtune -report summary -r data/result_b${n}_c_10_1 -format=csv >& data/result_b${n}_c_10_1.txt

#     # $vtune_command -report -r data/result_${n}.csv -format csv -csv-delimiter tab
#     sleep 20
#     sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
#     sync
#     sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
#     sync
#     sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
#     sync
    
#     echo "VTune analysis results for n=$n have been saved in data/ directory"


#     echo "Running VTune analysis for n=$n"
    
#     sleep 20
#     $vtune_command $vtune_options -r data/result_b${n}_c_10_10 -- ./matrix_cpu -m 10000 -c 10 -b "$n"
#     # vtune_pid=$!  
#     # wait $vtune_pid
#     sleep 20
#     vtune -report summary -r data/result_b${n}_c_10_10 -format=csv >& data/result_b${n}_c_10_10.txt

#     # $vtune_command -report -r data/result_${n}.csv -format csv -csv-delimiter tab
#     sleep 20
#     sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
#     sync
#     sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
#     sync
#     sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
#     sync
    
#     echo "VTune analysis results for n=$n have been saved in data/ directory"

#     echo "Running VTune analysis for n=$n"
    
#     sleep 20
#     $numa_command $vtune_command $vtune_options -r data/result_b${n}_cn_10_1 -- ./matrix_cpu -m 10000 -c 1 -b "$n"
#     # vtune_pid=$!  
#     # wait $vtune_pid
#     sleep 20
#     vtune -report summary -r data/result_b${n}_cn_10_1 -format=csv >& data/result_b${n}_cn_10_1.txt

#     # $vtune_command -report -r data/result_${n}.csv -format csv -csv-delimiter tab
#     sleep 20
#     sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
#     sync
#     sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
#     sync
#     sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
#     sync
    
#     echo "VTune analysis results for n=$n have been saved in data/ directory"


#     echo "Running VTune analysis for n=$n"
    
#     sleep 20
#     $numa_command $vtune_command $vtune_options -r data/result_b${n}_cn_10_10 -- ./matrix_cpu -m 10000 -c 10 -b "$n"
#     # vtune_pid=$!  
#     # wait $vtune_pid
#     sleep 20
#     vtune -report summary -r data/result_b${n}_cn_10_10 -format=csv >& data/result_b${n}_cn_10_10.txt

#     # $vtune_command -report -r data/result_${n}.csv -format csv -csv-delimiter tab
#     sleep 20
#     sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
#     sync
#     sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
#     sync
#     sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
#     sync
    
#     echo "VTune analysis results for n=$n have been saved in data/ directory"

# done

# # for n in "${values_c[@]}"; do
# #     echo "Running VTune analysis for n=$n"
    
# #     sleep 20
# #     $vtune_command $vtune_options -r data/result_c5000_${n} -- ./shmeml -m 5000 -c $n -b 100
# #     # $vtune_command -R summary -report-output data/result_${n}.csv -format csv -csv-delimiter tab
# #     $vtune_command -report summary -r data/result_${n}macc -format=csv

# #     sleep 20
    
# #     echo "VTune analysis results for n=$n have been saved in data/ directory"
# # done

# # for n in "${values_m[@]}"; do
# #     echo "Running VTune analysis for n=$n"
    
# #     sleep 20
# #     $vtune_command $vtune_options -r data/result_m2_${n} -- ./shmeml -m $n -c 16 -b 100
# #     # $vtune_command -R summary -report-output data/result_${n}.csv -format csv -csv-delimiter tab

# #     sleep 20
    
# #     echo "VTune analysis results for n=$n have been saved in data/ directory"
# # done

# echo "VTune analysis completed."

    sleep 20
    $vtune_command $vtune_options -r data/result_arith_cpu_half -- ./arith_cpu
    # vtune_pid=$!  
    # wait $vtune_pid
    sleep 20
    vtune -report summary -r data/result_arith_cpu_half -format=csv >& data/result_arith_cpu_half.txt

    # $vtune_command -report -r data/result_${n}.csv -format csv -csv-delimiter tab
    sleep 20
    sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
    sync
    sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
    sync
    sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
    sync

    sleep 20
    $vtune_command $vtune_options -r data/result_arith_pim_half -- ./arith_pim
    # vtune_pid=$!  
    # wait $vtune_pid
    sleep 20
    vtune -report summary -r data/result_arith_pim_half -format=csv >& data/result_arith_pim_half.txt

    # $vtune_command -report -r data/result_${n}.csv -format csv -csv-delimiter tab
    sleep 20
    sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
    sync
    sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
    sync
    sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
    sync
