#
# Copyright (c) 2025, ARM Limited and Contributors. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#

CRASH_CONSOLE_BASE            := PL011_UART6_BASE
COLD_BOOT_SINGLE_CPU          := 1
PROGRAMMABLE_RESET_ADDRESS    := 1
MULTI_CONSOLE_API             := 1
CRASH_REPORTING               := 1
GICV3_IMPL                    := GIC600
CTX_INCLUDE_AARCH32_REGS := 0
ENABLE_CONSOLE_GETC           := 1

BUILD_MESSAGE_TIMESTAMP       :=  __TIME__", "__TIME__

$(eval $(call add_define,CRASH_REPORTING))
# Process flags
$(eval $(call add_define,CRASH_CONSOLE_BASE))
$(eval $(call add_define,HIBMC))
#$(eval $(call add_define,PLAT_HELPERS_MK))
#$(eval $(call add_define,BUILD_MESSAGE_TIMESTAMP))
$(eval $(call add_define,VERSION_STRING))
$(eval $(call add_define,PLATFORM_MODE_ASIC))

ENABLE_PLAT_COMPAT	:=	0

USE_COHERENT_MEM	:=	1

PLAT_INCLUDES := -Iinclude/common/tbbr  \
                 -Iinclude \
                 -I./

# Include GICv3 driver files
include drivers/arm/gic/v3/gicv3.mk

PLAT_BL_COMMON_SOURCES := drivers/delay_timer/delay_timer.c         \
                          drivers/delay_timer/generic_delay_timer.c \
                          lib/xlat_tables/xlat_tables_common.c      \
                          lib/xlat_tables/aarch64/xlat_tables.c     \

# drivers/arm/8250/

GIC_SOURCES := ${GICV3_SOURCES}                     \
               plat/common/plat_gicv3.c

BL31_SOURCES  += drivers/arm/cci/cci.c                          \
                 lib/cpus/aarch64/cortex_a53.S                  \
                 lib/cpus/aarch64/cortex_a72.S                  \
                 lib/cpus/aarch64/cortex_a55.S                  \
                 lib/cpus/aarch64/cortex_a73.S                  \
                 lib/cpus/aarch64/aem_generic.S                 \
                 plat/common/plat_psci_common.c                 \
                 aarch64/hibmc_common.c                         \
                 aarch64/hibmc_helpers.S                        \
                 hibmc_nmi_private.c                            \
                 hibmc_bl31_setup.c                             \
                 hibmc_pm.c	                                    \
                 hibmc_topology.c                               \
                 hibmc_pwrc.c                                   \
                 hibmc_ipc.c                                    \
                 hibmc_gicv3.c                                  \
                 8250_console.S                                 \
                 ${GIC_SOURCES}
