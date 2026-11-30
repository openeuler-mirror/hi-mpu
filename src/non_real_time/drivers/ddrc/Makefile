include $(SDK_ROOT)/Makefile.cfg

obj-m := ddrc_drv.o
ifeq ($(HI3095_CHIP), y)
	ddrc_drv-objs := ddrc_3095/ddrc2_ker.o ddrc_3095/ddrc2_cmd.o
else
	ddrc_drv-objs := ddrc_3093/ddrc_ker.o
endif

MODULE_MAKE := $(shell pwd)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
