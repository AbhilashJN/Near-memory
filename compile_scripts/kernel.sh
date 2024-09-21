#!/bin/bash
cd $KERN_SRC
cd tools/perf
make 
sudo make install
cd $BASE
