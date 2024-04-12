Steps to run the CMA programs:

1. `cd linux-5.10.198-near-mem`

2. Install deps:

```
sudo apt-get update
sudo apt-get install -y build-essential cmake libssl-dev bison flex pahole libelf-dev libncurses5 libncurses-dev
```

3. Generate the config file for the kernel
```make menuconfig```. Choose the Save option in the menu

4. Edit the `.config` file and replace its contents with the contents of the file "updated-config.txt" given in this directory.


5. Build the kernel
```
sudo make -j 20
sudo make modules_install
sudo make install
```

6. Reboot the system `sudo reboot`. Make sure to enter the boot menu from the cloudlab console when rebooting.

7. Choose "Advanced options for Ubuntu".
8. Inside that, go to "Ubuntu 5.10.98" (the version we are using) and press "e" to edit.
9. Scroll down until you find the line starting with "linux ..."
10. At the end of the line add the following " cma=20G". (Replace 20G with whatever size you want to reserve).
11. Press Ctrl+x to reboot.
12. Build and install the kernel module
```
cd cma_malloc
cd module
make
make install
```
13. Build the test programs.
```
cd prog
make
```
14. Run the contiguous pointer chase program
```
./pc_contiguous
```

