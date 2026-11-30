include $(SDK_ROOT)/Makefile.cfg

obj-m = i3c_master_drv.o
i3c_master_drv-objs := i3c_master_ops.o i3c_master_dev.o i3c_master_core.o i3c_master_api.o i3c_master_init.o i3c_master_i2c.o

MODULE_MAKE := $(shell pwd)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean

