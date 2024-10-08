PWD   := $(shell pwd)
obj-m := resmem.o 
KDIR  := $(PWD)/../../cma/linux-5.10.198-near-mem

default:
	make -C /lib/modules/$(shell uname -r)/build/ M=$(PWD) modules

clean: 
	$(MAKE) -C $(KDIR) M=$(PWD) clean

install:
	sudo insmod resmem.ko

uninstall:
	sudo rmmod resmem.ko