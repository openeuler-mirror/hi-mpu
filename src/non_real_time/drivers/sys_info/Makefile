include $(SDK_ROOT)/Makefile.cfg

obj-m := sys_info_drv.o
ifeq ($(HI3095_CHIP), y)
	sys_info_drv-objs := sys_info_3095/sysinfo_ker.o \
					sys_info_3095/sysinfo_tsensor.o \
					sys_info_3095/sysinfo_serdes1.o \
					sys_info_3095/sysinfo_procfs.o \
					sys_info_3095/sysinfo_system.o \
					sys_info_3095/sysinfo_cpll.o
else
	sys_info_drv-objs := sys_info_3093/sys_info_ker.o
endif

EXTRA_CFLAGS += -Wno-error=date-time
EXTRA_CFLAGS += -I${PWD}/../dboot/dboot_3095

MODULE_MAKE := $(shell pwd)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
