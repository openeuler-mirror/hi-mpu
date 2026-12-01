include $(SDK_ROOT)/Makefile.cfg

obj-m := hisi_jlc_drv.o
ifeq ($(HI3095_CHIP), y)
	hisi_jlc_drv-objs := jlc_3095/jlc.o
endif

MODULE_MAKE=$(PWD)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
