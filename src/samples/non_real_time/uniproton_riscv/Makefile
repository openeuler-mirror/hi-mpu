# This Makefile is a sample file, do not use in product.
TOPDIR := $(shell pwd)

ROOT_DIR ?= $(TOPDIR)/../../../..

# 目标名称
TARGET_NAME := rpmsg_uniproton

# 合并所有包含路径
CFLAGS   := -I$(ROOT_DIR)/build/build_components/output/pfp/include \
            -I$(ROOT_DIR)/build/build_components/output/shutdown/include \
            -I$(ROOT_DIR)/src/samples/non_real_time/ipc/common

EXTEND_LIBSO := -lmetal -lopen_amp -lsysfs
EXTEND_LIBA := $(ROOT_DIR)/build/build_components/output/mcs_service/lib/libmcs_service.a
EXTEND_LIBA += $(ROOT_DIR)/build/build_components/output/shutdown/lib/libshutdown.a
EXTEND_LIBA += $(ROOT_DIR)/build/build_components/output/pfp/lib/libpfp.a
EXTEND_LIBA += $(ROOT_DIR)/build/build_uniproton/output/common/lib/libmcs.a
EXTEND_LIBA += $(ROOT_DIR)/build/build_hi309x/output_securec/lib/libsecurec.a

# 包含配置文件
include $(ROOT_DIR)/src/samples/non_real_time/common/mcs/Makefile.config

# 清理目标
target_clean:
	rm -rf rpmsg*