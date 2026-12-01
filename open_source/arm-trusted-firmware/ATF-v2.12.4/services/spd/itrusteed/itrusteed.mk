#
## Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
## Description: itrusteed.mk
## Author: MPU Team
#
ITRUSTEED_DIR  := services/spd/itrusteed

SPD_INCLUDES        := -Iservices/spd/itrusteed/include \
                       -Iinclude/bl31                   \
                       -Iinclude/lib                    \
                       -Iinclude/lib/el3_runtime        \
					   -Iinclude/lib/psci               \
					   -Iinclude/common                 \
					   -Iinclude/plat/common            \
					   -Iinclude/lib/el3_runtime/aarch64 

SPD_SOURCES := services/spd/itrusteed/src/itrusteed_common.c \
               services/spd/itrusteed/src/itrusteed_helpers.S \
               services/spd/itrusteed/src/itrusteed_main.c \
               services/spd/itrusteed/src/itrusteed_pm.c \
               services/spd/itrusteed/src/itrusteed_global.c \
               services/spd/itrusteed/src/img_load.c \
               services/spd/itrusteed/src/set_teeos_cfg.c \
               services/spd/itrusteed/src/set_teeos_key.c \
               services/spd/itrusteed/src/tlv_sharedmem.c 

CTX_INCLUDE_FPREGS := 1
NEED_BL32       :=  yes

#CFLAGS += -DBOOT_BL32_FROM_OTHER_EXCEPTION

ifeq ($(EL3_EXCEPTION_HANDLING),1)
ifeq ($(ITRUSTEE_NS_INTR_ASYNC_PREEMPT),0)
$(error When EL3_EXCEPTION_HANDLING=1, ITRUSTEE_NS_INTR_ASYNC_PREEMPT must also be 1)
endif
endif
