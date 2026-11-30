include $(SDK_ROOT)/Makefile.cfg

obj-m := pwm_drv.o

ifeq ($(UBMC_FLAGS),y)
	ccflags-y += -I$(SDK_ROOT)/dfx/dfx_3095
	CFLAGS+=-DUBMC_FLAGS=y
endif

ifeq ($(HI3095_CHIP), y)
    pwm_drv-objs := pwm_3095/pwm_ker.o pwm_3095/pwm_api.o
else
    pwm_drv-objs := pwm_3093/pwm_ker.o
endif

MODULE_MAKE := $(shell pwd)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
