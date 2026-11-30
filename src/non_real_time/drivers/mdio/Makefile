include $(SDK_ROOT)/Makefile.cfg

obj-m := mdio_drv.o
mdio_drv-objs := mdio_pdata.o mdio_hi309x.o

ifeq ($(HI3095_CHIP),y)
	CFLAGS+=-DHI3095_CHIP
endif

MODULE_MAKE := $(shell pwd)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
