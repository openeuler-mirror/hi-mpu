// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * none
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef __DDR_MEMMAP_LEVEL2_DRIVER_RSVD_H__
#define __DDR_MEMMAP_LEVEL2_DRIVER_RSVD_H__

#include "ddr_memmap_level1_rsvd.h"

/***********************************************************************************************/
/***************       SUB DEFINE OF DRIVER RSVD PART0 RUN TIME (12KB)      *******************/
/***********************************************************************************************/
#define DDR_BTC0_ADDR               (DDR_DRIVER_RSVD_PART0_ADDR)
#define DDR_BTC0_SIZE               (0x00000400) /* 0x84801000, 1KB, BTC0(BT over PCIe) */

#define DDR_BTC1_ADDR               (DDR_BTC0_ADDR + DDR_BTC0_SIZE)
#define DDR_BTC1_SIZE               (0x00000400) /* 0x84801400, 1KB, BTC1(BT over PCIe) */

/***********************************************************************************************/
/***************       SUB DEFINE OF DRIVER RSVD PART1 RUN TIME (48KB)      *******************/
/***********************************************************************************************/
#define DDR_ROOTFS_BOOT_ECNT_ADDR   (DDR_DRIVER_RSVD_PART1_ADDR)
#define DDR_ROOTFS_BOOT_ECNT_SIZE   (0x00000004) /* 0x84804000, 4B, count rootfs boot fail times */

#define DDR_DDR_TEST_RES_ADDR       (DDR_ROOTFS_BOOT_ECNT_ADDR + DDR_ROOTFS_BOOT_ECNT_SIZE)
#define DDR_DDR_TEST_RES_SIZE       (0x00000004) /* 0x84804004, 4B, DDR test result */

#define DDR_DDR_INIT_RES_ADDR       (DDR_DDR_TEST_RES_ADDR + DDR_DDR_TEST_RES_SIZE)
#define DDR_DDR_INIT_RES_SIZE       (0x00000004) /* 0x84804008, 4B, DDR init result */

#define DDR_VCE_FREE_FLAG_ADDR      (DDR_DDR_INIT_RES_ADDR + DDR_DDR_INIT_RES_SIZE)
#define DDR_VCE_FREE_FLAG_SIZE      (0x00000004) /* 0x8480400c, 4B, flag for suport vce mem free */

#define DDR_DATAFS_RESET_FLAG_ADDR  (DDR_VCE_FREE_FLAG_ADDR + DDR_VCE_FREE_FLAG_SIZE)
#define DDR_DATAFS_RESET_FLAG_SIZE  (0x00000004) /* 0x84804010, 4B, flag for enable datafs reset */

#define DDR_MEMMAP_LEVEL2_DRIVER_RSVD_END 1

#endif // __DDR_MEMMAP_LEVEL2_DRIVER_RSVD_H__