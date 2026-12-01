include $(SDK_ROOT)/Makefile.cfg

obj-m := io_config_drv.o
io_config_drv-objs := io_cfg_drv.o io_cfg_tbl.o io_cfg_hw.o

EXTRA_CFLAGS += -I$(shell pwd)

MODULE_MAKE := $(shell pwd)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
