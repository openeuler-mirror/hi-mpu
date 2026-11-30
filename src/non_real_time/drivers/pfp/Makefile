include $(SDK_ROOT)/Makefile.cfg

obj-m := pfp_drv.o
pfp_drv-objs := pfp_core.o pfp_data_emmc.o

MODULE_MAKE := $(shell pwd)

ifdef DEBUG
ccflags-y += -DPFP_DEBUG=1
endif

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
