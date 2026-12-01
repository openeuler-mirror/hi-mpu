include $(SDK_ROOT)/Makefile.cfg

obj-m := dboot_drv.o
ifeq ($(HI3095_CHIP), y)
	dboot_drv-objs := dboot_3095/dboot_ker.o dboot_3095/dboot_dfx.o
else
	dboot_drv-objs := dboot_3093/dboot_ker.o
endif

EXTRA_CFLAGS += -I${PWD}/../dfx/dfx_3095
EXTRA_CFLAGS += -Wno-date-time

MODULE_MAKE := $(shell pwd)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
