include $(SDK_ROOT)/Makefile.cfg

obj-m := ipmb_drv.o
ifeq ($(HI3095_CHIP), y)
	ipmb_drv-objs := ipmb_3095/hisi_ipmb.o \
					ipmb_3095/hisi_ipmb_ioctl.o \
					ipmb_3095/hisi_ipmb_interrupt.o
else
	ipmb_drv-objs := ipmb_3093/ipmb_ker.o
endif

MODULE_MAKE := $(shell pwd)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
