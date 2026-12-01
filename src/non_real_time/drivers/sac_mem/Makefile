include $(SDK_ROOT)/Makefile.cfg

obj-m := sac_mem_drv.o
sac_mem_drv-objs := sac_mem.o

MODULE_MAKE := $(shell pwd)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean