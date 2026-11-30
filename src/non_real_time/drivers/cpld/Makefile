include $(SDK_ROOT)/Makefile.cfg

ccflags-y += -Wno-implicit-fallthrough

obj-y += ipmc_debug_ctrl.o
obj-m += cpld_drv.o

ifeq ($(HI3095_CHIP), y)
	cpld_drv-objs := cpld_3095/cpld_ker.o cpld_3095/cpld_gpio.o
endif

MODULE_MAKE := $(shell pwd)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
