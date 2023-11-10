#!/bin/bash

wget https://apt.repos.intel.com/intel-gpg-keys/GPG-PUB-KEY-INTEL-SW-PRODUCTS.PUB
sudo apt-key add GPG-PUB-KEY-INTEL-SW-PRODUCTS.PUB
rm GPG-PUB-KEY-INTEL-SW-PRODUCTS.PUB
echo "deb https://apt.repos.intel.com/oneapi all main" | sudo tee /etc/apt/sources.list.d/oneAPI.list
sudo add-apt-repository "deb https://apt.repos.intel.com/oneapi all main"
sudo apt update
sudo apt install libnss3-dev libgdk-pixbuf2.0-dev libgtk-3-dev libxss-dev
sudo apt install intel-oneapi-vtune

# export VTUNE_BIN=/opt/intel/oneapi/vtune/2023.2.0/bin64
# export VTUNE_AMPLXE=amplxe-cl
# export PATH=$VTUNE_BIN:$PATH
# export PERF_BIN=/users/LH/expr/linux-5.10.198/tools/perf
# export PERF=perf
# export PATH=$PERF_BIN:$PATH

# /opt/intel/oneapi/vtune/latest/bin64/vtune-gui
