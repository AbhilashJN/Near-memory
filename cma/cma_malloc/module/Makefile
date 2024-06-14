PWD   := $(shell pwd)
obj-m := cma_malloc.o 
KDIR  := $(PWD)/../../linux-5.10.198-near-mem

default:
	make -C /lib/modules/$(shell uname -r)/build/ M=$(PWD) modules

clean: 
	$(MAKE) -C $(KDIR) M=$(PWD) clean

install:
	sudo insmod cma_malloc.ko

uninstall:
	sudo rmmod cma_malloc.ko