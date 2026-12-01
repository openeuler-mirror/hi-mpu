include $(SDK_ROOT)/Makefile.cfg

obj-m := timer_test_drv.o
timer_test_drv-objs := timer_test.o

MODULE_MAKE=$(shell pwd)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
