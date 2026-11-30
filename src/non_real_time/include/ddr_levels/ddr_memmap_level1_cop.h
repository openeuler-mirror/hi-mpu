// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * none
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef __DDR_MEMMAP_LEVEL1_COP_H__
#define __DDR_MEMMAP_LEVEL1_COP_H__

/***********************************************************************************************/
/***************         SUB DEFINE OF COP DDR RUN TIME (200MB)       *******************/
/***********************************************************************************************/
#define DDR_COP_RSVD_ADDR           (DDR_COP_ADDR)
#define DDR_COP_RSVD_SIZE           (0x02000000) /* 0x8bc00000, 32MB, cop rsvd */

#define DDR_COP_FIXED_ADDR          (DDR_COP_RSVD_ADDR + DDR_COP_RSVD_SIZE)
#define DDR_COP_FIXED_SIZE          (0x01000000) /* 0x8dc00000, 16MB, cop fixed runtime */

#define DDR_COP_DYNAMIC_ADDR        (DDR_COP_FIXED_ADDR + DDR_COP_FIXED_SIZE)
#define DDR_COP_DYNAMIC_SIZE        (0x09800000) /* 0x8ec00000, 152MB, cop dynamic runtime */

#define DDR_MEMMAP_LEVEL1_COP_END 1

#endif // __DDR_MEMMAP_LEVEL1_COP_H__