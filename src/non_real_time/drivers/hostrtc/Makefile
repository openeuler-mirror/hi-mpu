include $(SDK_ROOT)/Makefile.cfg

obj-m := hostrtc_drv.o
hostrtc_drv-objs := hostrtc.o

MODULE_MAKE := $(shell pwd)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
