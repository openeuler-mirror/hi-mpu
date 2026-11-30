include $(SDK_ROOT)/Makefile.cfg

obj-m := hisport_drv.o
hisport_drv-objs := hisport_core.o  hisport_connect.o hisport_stream.o hisport_sample.o hisport_int.o hisport_debugfs.o

MODULE_MAKE=$(PWD)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean