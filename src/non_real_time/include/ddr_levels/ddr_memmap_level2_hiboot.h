// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * none
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef __DDR_MEMMAP_LEVEL2_HIBOOT_H__
#define __DDR_MEMMAP_LEVEL2_HIBOOT_H__

#include "ddr_memmap_level0.h"

/***********************************************************************************************/
/***************           SUB DEFINE OF HIBOOT DDR RUN TIME (508KB)       *******************/
/***********************************************************************************************/
#define CONFIG_SYS_SDRAM_BASE       (DDR_RTOS_ADDR)
#define CONFIG_SYS_SDRAM_SIZE       (0x20000000) /* 0x98400000, 512MB, config system sdram */

#define CPU_RELEASE_ADDR            (CONFIG_SYS_SDRAM_BASE + 0x80000 - 8)
#define CPU_RELEASE_ADDR_LEN        (0x00000008) /* 0x9847fff8, 8B, cpu release */

#define HIBOOT_RSV_SIZE             (0x00067F00) /* 424KB for hiboot other runtime */
#define HIBOOT_HEAP_ST_ADDR         (DDR_HIBOOT_ADDR + HIBOOT_RSV_SIZE)
#define HIBOOT_HEAP_SIZE            (0x18000)  /* 0x87167F00, 96KB, hiboot heap */

#define DDR_MEMMAP_LEVEL2_HIBOOT_END 1

#endif // __DDR_MEMMAP_LEVEL2_HIBOOT_H__