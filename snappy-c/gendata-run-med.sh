#!/bin/bash

set -x
DBHOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
APPPREFIX="/usr/bin/time -v"

APP="snappy"
APPOUTPUTNAME="snappy"

RESULTS="RESULTS"/$WORKLOAD
RESULTFILE=""

DBDIR=$DBHOME/DATA
RESULTDIR=$DBHOME/OUTPUT

# Check if a configuration file is provided
if [ -z "$1" ]; then
    echo "Usage: $0 <config_file>"
    exit 1
fi

CONFIG_FILE=$1

# Load configuration from the provided .cfg file
if [ -f "$CONFIG_FILE" ]; then
    source "$CONFIG_FILE"
else
    echo "Configuration file '$CONFIG_FILE' not found!"
    exit 1
fi

mkdir -p $DBDIR
mkdir -p $RESULTDIR
mkdir -p $RESULTS

# Use the parameters from the configuration file
let gen_data=$FILECOUNT

declare -a thread_arr=("$THREADS")
declare -a workload_arr=("$FILECOUNT")
declare -a filesize_arr=("$FILESIZE")

FlushDisk()
{
        sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
        sudo sh -c "sync"
        sudo sh -c "echo 3 > /proc/sys/vm/drop_caches"
        sudo sh -c "sync"
        sleep 2
}

CLEAR_DATA()
{
        sudo killall $APP
        sudo killall $APP
        sleep 3
        sudo killall $APP
        rm -rf $DBDIR/OUT*
}

GENDATA() {
        filesize=$1
        numfiles=$2
        threads=$3

        let file_perthread=$numfiles/$threads
        echo $file_perthread

        for (( t=1; t<=$threads; t++ ))
        do
                DIR=$DBDIR/$t

                mkdir -p $DIR
                cd $DIR
                echo $numfiles
                cd $DBHOME
                $DBHOME/gen_file_posix $numfiles $filesize $DIR
        done
}

COMPILE_SHAREDLIB() {
        cd $PREDICT_LIB_DIR
        $PREDICT_LIB_DIR/compile.sh &> compile.out
        cd $DBHOME 
}

COMPILE_AND_WRITE()
{
        echo "..........BEGIN DATA GENERATION..............."
        export LD_PRELOAD=""
        mkdir -p $RESULTS

        filesize=$1
        numfiles=$2
        threads=$3

        #Generate data
        GENDATA $filesize $numfiles $threads
        sudo dmesg -c &> del.txt
        rm del.txt

        echo "..........END DATA GENERATION..............."
}

RUN() {
        cd $DBHOME

        for WORKLOAD in "${workload_arr[@]}"
        do
                for FILESIZE in "${filesize_arr[@]}"
                do
                        for THREAD in "${thread_arr[@]}"
                        do
                                PARAMS="$DBDIR $THREAD"

                                if [ $gen_data -gt 0 ]
                                then
                                    echo "GENERATING NEW DATA"
                                    COMPILE_AND_WRITE $FILESIZE $WORKLOAD $THREAD
                                    exit
                                fi
                                FlushDisk
                        done
                done
        done
}

RUN
exit