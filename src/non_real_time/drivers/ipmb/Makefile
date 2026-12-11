include $(SDK_ROOT)/Makefile.cfg

ifeq ($(GENERAL_FLAGS), y)
	obj-m := ipmb_general_drv.o
	ipmb_general_drv-objs := ipmb_general/ipmb_core.o \
				 ipmb_general/ipmb_dt.o \
				 ipmb_general/ipmb_hw.o \
				 ipmb_general/ipmb_irq.o \
				 ipmb_general/ipmb_ring.o \
				 ipmb_general/ipmb_chrdev.o \
				 ipmb_general/ipmb_mux.o \
				 ipmb_general/ipmb_mux_core.o \
				 ipmb_general/ipmb_smi.o \
				 ipmb_general/ipmb_debugfs.o
else

obj-m := ipmb_drv.o
ifeq ($(HI3095_CHIP), y)
	ipmb_drv-objs := ipmb_3095/hisi_ipmb.o \
					ipmb_3095/hisi_ipmb_ioctl.o \
					ipmb_3095/hisi_ipmb_interrupt.o
else
	ipmb_drv-objs := ipmb_3093/ipmb_ker.o
endif

endif

MODULE_MAKE := $(shell pwd)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
