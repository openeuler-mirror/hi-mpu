include $(SDK_ROOT)/Makefile.cfg

obj-m += emmc_drv.o
emmc_drv-objs := hisi_emmc_api.o hisi_emmc_init.o hisi_emmc_ops.o hisi_emmc_phy.o

EXTRA_CFLAGS += -I$(SDK_ROOT)/include/ -I$(SDK_ROOT)/include/register -I$(SDK_ROOT)/include/usr_api -I$(SDK_ROOT)/comm -I$(SRC_DIR)/include
EXTRA_CFLAGS += -DEMMC_COMPILE

MODULE_MAKE := $(shell pwd)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean