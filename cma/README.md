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

10. At the end of the line append the following " cma=20G". (Replace 20G with whatever size you want to reserve).

11. Press Ctrl+x to reboot.

12. Verify that CMA has been enabled. If done correctly, the fields "CmaTotal" and "CmaFree" will be visible in `cat /proc/meminfo`


13. Build and install the kernel module
```
cd cma_malloc
cd module
make
make install
```


14. Build the test programs.
```
cd cma_malloc/programs

# builds all programs without CMA malloc
make   

                #OR

# builds all programs with CMA malloc 
USE_CMA=1 make  
```


15. Run the programs
```
# simple benchmark
./simple <array_length>


# pointer chasing benchmark
./pointer_chase <array_length> <num_iterations>
```

