obj-m += sdio_drv.o
sdio_drv-objs := himci.o himci_ops.o

EXTRA_CFLAGS += -I$(SDK_ROOT)/include/ -I$(SDK_ROOT)/include/register -I$(SDK_ROOT)/include/usr_api -I$(SDK_ROOT)/comm -I$(SRC_DIR)/include -isystem $(shell $(CC) -print-file-name=include)
MODULE_MAKE := $(shell pwd)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
