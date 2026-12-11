ccflags-y += -I$(SDK_ROOT)/include/ -I$(SDK_ROOT)/include/register -I$(SDK_ROOT)/include/usr_api -I$(SDK_ROOT)/comm -I$(SRC_DIR)/include
ccflags-y += -DMMC_BLOCK_MINORS=16
ccflags-y += -fstack-protector-strong -Wl,-z,relro -z,now -Wl,-z,noexecstack -Wformat=2 -Wfloat-equal

KERNEL_VERSION_5_10=5.10
MMC_OPEN_SOURCE_DIR=$(SRC_DIR)/../open_source/$(LINUX_PATH)/drivers/mmc
MMC_CORE_PATH=$(MMC_OPEN_SOURCE_DIR)/core

core_DIR=core

obj-m := mmc_core.o
obj-m += mmc_block.o

ifeq ($(HI3095_CHIP), y)
	obj-m += emmc_3095/
	obj-m += sdio_3095/
else
	obj-m += sdio_3093/
endif

mmc_core-y := $(core_DIR)/core.o $(core_DIR)/bus.o $(core_DIR)/host.o $(core_DIR)/mmc.o
mmc_core-y += $(core_DIR)/mmc_ops.o $(core_DIR)/sd.o $(core_DIR)/sd_ops.o $(core_DIR)/sdio.o
mmc_core-y += $(core_DIR)/sdio_ops.o $(core_DIR)/sdio_bus.o $(core_DIR)/sdio_cis.o $(core_DIR)/sdio_io.o

mmc_core-y += $(core_DIR)/sdio_irq.o $(core_DIR)/regulator.o $(core_DIR)/slot-gpio.o $(core_DIR)/pwrseq.o
mmc_core-$(CONFIG_DEBUG_FS) += $(core_DIR)/debugfs.o
mmc_block-y := $(core_DIR)/block.o $(core_DIR)/queue.o

MODULE_MAKE=$(shell pwd)

all:
	echo "正在编译 core.o..."
	echo "$(MMC_CORE_PATH)"
	cp -r $(MMC_CORE_PATH) .

	sed -i 's/CONFIG_MMC_BLOCK_MINORS/MMC_BLOCK_MINORS/g' ${core_DIR}/block.c

	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	rm -rf $(card_DIR) $(core_DIR)
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
