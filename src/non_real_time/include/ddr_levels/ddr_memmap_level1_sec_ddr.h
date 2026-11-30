// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * none
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef __DDR_MEMMAP_LEVEL1_SEC_DDR_H__
#define __DDR_MEMMAP_LEVEL1_SEC_DDR_H__

#include "ddr_memmap_level0.h"

/***********************************************************************************************/
/***************         SUB DEFINE OF SECURE DEF DDR RUN TIME (2MB)         *******************/
/***********************************************************************************************/
#define DDR_SEC_RSVD1_ADDR          (DDR_SEC_DEF_ADDR)
#define DDR_SEC_RSVD1_SIZE          (0x00100000) /* 0x86e00000, 1MB, secure ddr reserved1 */

#define DDR_SEC_BIOS_VER_ADDR       (DDR_SEC_RSVD1_ADDR + DDR_SEC_RSVD1_SIZE)
#define DDR_SEC_BIOS_VER_SIZE       (0x00020000) /* 0x86f00000, 128KB, bios verify header space */

#define DDR_SEC_RSVD2_ADDR          (DDR_SEC_BIOS_VER_ADDR + DDR_SEC_BIOS_VER_SIZE)
#define DDR_SEC_RSVD2_SIZE          (0x00060000) /* 0x86f20000, 384KB, secure ddr reserved2 */

#define DDR_SEC_HEAP_ADDR           (DDR_SEC_RSVD2_ADDR + DDR_SEC_RSVD2_SIZE)
#define DDR_SEC_HEAP_SIZE           (0x00080000) /* 0x86f80000, 512KB, secure ddr heap */

#define DDR_MEMMAP_LEVEL1_SEC_DDR_END 1

#endif