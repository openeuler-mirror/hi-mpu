include $(SDK_ROOT)/Makefile.cfg

obj-m := hi_can.o

ifeq ($(UBMC_FLAGS),y)
	ccflags-y += -I$(SDK_ROOT)/dfx/dfx_3095
	CFLAGS+=-DUBMC_FLAGS=y
endif

ifeq ($(HI3095_CHIP), y)
	hi_can-objs := can_3095/can_drv_ioctl.o can_3095/can_drv_dfx.o can_3095/can_drv_core.o  \
	               can_3095/can_drv_mttcan.o can_3095/can_drv_interrupt.o can_3095/can_drv_default_cfg.o
else
	hi_can-objs := can_3093/hi_can.o
endif

MODULE_MAKE := $(shell pwd)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
