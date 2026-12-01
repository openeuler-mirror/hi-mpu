include $(SDK_ROOT)/Makefile.cfg

obj-m := secfwlog_drv.o
secfwlog_drv-objs := secfwlog_core.o secfwlog_scan.o secfwlog_alarm.o

MODULE_MAKE=$(PWD)

EXTRA_CFLAGS += -I${PWD}/../dboot/dboot_3095

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean