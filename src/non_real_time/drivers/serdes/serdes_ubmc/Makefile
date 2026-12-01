include $(SDK_ROOT)/Makefile.cfg

SERDES_PATH := $(SDK_ROOT)/serdes/serdes_ubmc

PRODUCT_PATH := $(SERDES_PATH)/product/product8/
CHIP_PATH := $(SERDES_PATH)/kernel/chip/chip8/

H10_PATH := $(SERDES_PATH)/kernel/hilink/h10
H25_PATH := $(SERDES_PATH)/kernel/hilink/h25

ccflags-y += -iquote $(SERDES_PATH)/include

ccflags-y += -I${CHIP_PATH} \
    -I${PRODUCT_PATH} \
    -I${H10_PATH} \
    -I${H10_PATH}/common_cfg \
    -I${H10_PATH}/data \
    -I${H10_PATH}/eye \
    -I${H25_PATH} \
    -I${H25_PATH}/common_cfg \
    -I${H25_PATH}/data \
    -I${H25_PATH}/eye \

INCS = -I$(SERDES_PATH) \
    -I$(SERDES_PATH)/common \
    -I$(SERDES_PATH)/common/log \
    -I$(SERDES_PATH)/common/osal \
    -I$(SERDES_PATH)/kernel/api \
    -I$(SERDES_PATH)/kernel/api/common_cfg \
    -I$(SERDES_PATH)/kernel/api/software_init \
    -I$(SERDES_PATH)/kernel/common \
    -I$(SERDES_PATH)/kernel/common/reg_common_handle \
    -I$(SERDES_PATH)/kernel/common/serdesreg_handle \
    -I$(SERDES_PATH)/kernel/hilink \
    -I$(SERDES_PATH)/cmd

include $(SERDES_PATH)/config.mk
ccflags-y += ${INCS} ${SERDES_COMPILE_MACRO}
ccflags-y += -DHILINK_FUNC_DEBUG_EN
ccflags-y += -DHILINK_PRINT_LEVEL=1
ccflags-y += -DHILINK_REG_DEBUG

CHIP_DIFF_SRC = product/product8/serdes_cfg_data.o \
   	kernel/chip/chip8/chip_data.o \
    kernel/chip/chip8/chip.o \
    kernel/hilink/h10/common_cfg/hilink_com_cfg_h10.o \
    kernel/hilink/h10/common_cfg/hilink_fw_com_cfg_h10.o \
    kernel/hilink/h10/data/hilink_fw_data_h10.o \
    kernel/hilink/h10/data/hilink_reg_data_h10.o \
    kernel/hilink/h25/common_cfg/hilink_com_cfg_h25.o \
    kernel/hilink/h25/common_cfg/hilink_fw_com_cfg_h25.o \
    kernel/hilink/h25/data/hilink_fw_data_h25.o \
    kernel/hilink/h25/data/hilink_reg_data_h25.o \

SERDES_SOURCE = common/osal/osal.o \
    common/log/hilink_log.o \
    cmd/hilink_cmd_common.o \
    cmd/hilink_cmd_parse.o \
    kernel/common/reg_common_handle/reg_common_handle.o \
    kernel/common/serdesreg_handle/serdesreg_handle.o \
    kernel/api/common_cfg/hilink_api_comm.o \
    kernel/api/software_init/hilink_software_init.o \
    kernel/hilink/hilink_serdes.o \

include $(SERDES_PATH)/common.mk
include $(SERDES_PATH)/hilink10.mk
include $(SERDES_PATH)/hilink25.mk

SERDES_SDK_OBJS = ${SERDES_SOURCE} ${CHIP_DIFF_SRC}
SERDES_SDK_OBJS += ${SDS_SDK_OBJLIST}

obj-m := serdes_drv.o
serdes_drv-objs := ${SERDES_SDK_OBJS}
serdes_drv-objs += serdes_ker.o

MODULE_MAKE := $(shell pwd)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
