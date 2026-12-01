include $(SDK_ROOT)/Makefile.cfg

obj-m := adc_drv.o
ifeq ($(HI3095_CHIP), y)
	adc_drv-objs := adc_3095/adc_ker.o
else
	adc_drv-objs := adc_3093/adc_ker.o
endif

MODULE_MAKE := $(shell pwd)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean

