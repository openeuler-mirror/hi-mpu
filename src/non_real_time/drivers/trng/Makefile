include $(SDK_ROOT)/Makefile.cfg

obj-m := trng_drv.o

ifeq ($(HI3095_CHIP), y)
    trng_drv-objs := trng_3095/trng_ker.o trng_3095/trng_api.o
else
    trng_drv-objs := trng_3093/trng_ker.o trng_3093/trng_api.o
endif

MODULE_MAKE := $(shell pwd)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
