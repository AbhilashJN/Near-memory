#!/bin/bash

wget https://cdn.kernel.org/pub/linux/kernel/v5.x/linux-5.10.198.tar.xz
tar xvf linux-5.10.198.tar.xz
sleep 10
cd linux-5.10.198
cp -v /boot/config-$(uname -r) .config
sudo apt update
sudo apt install libncurses5
sudo apt install libncurses-dev
sudo apt install -y libelf-dev
make menuconfig
scripts/config --disable SYSTEM_TRUSTED_KEYS
scripts/config --disable SYSTEM_REVOCATION_KEYS
sleep 2
make -j 5
sudo make modules_install
sudo make install
sudo update-initramfs -c -k 5.10.198
sudo update-grub
sudo reboot