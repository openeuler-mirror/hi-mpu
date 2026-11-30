include $(SDK_ROOT)/Makefile.cfg

obj-m := mctp_drv.o
ifeq ($(HI3095_CHIP), y)
	mctp_drv-objs := mctp_3095/mctp_core.o \
					  mctp_3095/mctp_reg_ctrl.o \
					  mctp_3095/mctp_int.o \
					  mctp_3095/mctp_config.o \
					  mctp_3095/mctp_priv.o
	EXTRA_CFLAGS += -I${PWD}/../dfx/dfx_3095
else
	mctp_drv-objs := mctp_3093/mctp_ker.o
endif

MODULE_MAKE := $(shell pwd)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
