// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * none
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef __DDR_MEMMAP_LEVEL1_RSVD_H__
#define __DDR_MEMMAP_LEVEL1_RSVD_H__

#include "ddr_memmap_level0.h"

/***********************************************************************************************/
/***************         SUB DEFINE OF RSVD DDR RUN TIME (12MB-64KB)         *******************/
/***********************************************************************************************/
#define DDR_RSVD_RSVD0_ADDR         (DDR_RSVD_ADDR)
#define DDR_RSVD_RSVD0_SIZE         (0x00001000) /* 0x84800000, 4KB, rsvd0 */

#define DDR_DRIVER_RSVD_PART0_ADDR  (DDR_RSVD_RSVD0_ADDR + DDR_RSVD_RSVD0_SIZE)
#define DDR_DRIVER_RSVD_PART0_SIZE  (0x00003000) /* 0x84801000, 12KB, driver resverd part0 */

#define DDR_DRIVER_RSVD_PART1_ADDR  (DDR_DRIVER_RSVD_PART0_ADDR + DDR_DRIVER_RSVD_PART0_SIZE)
#define DDR_DRIVER_RSVD_PART1_SIZE  (0x0000c000) /* 0x84804000, 48KB, driver resverd part1 */

#define DDR_BMC_VETH0_ADDR          (DDR_DRIVER_RSVD_PART1_ADDR + DDR_DRIVER_RSVD_PART1_SIZE)
#define DDR_BMC_VETH0_SIZE          (0x000f0000) /* 0x84810000, 960KB, bmc veth 0 */

#define DDR_KBOX_ADDR               (DDR_BMC_VETH0_ADDR + DDR_BMC_VETH0_SIZE)
#define DDR_KBOX_SIZE               (0x002e0000) /* 0x84900000, 2944KB(3MB - 128KB), kbox */

#define DDR_EKBOX_ADDR              (DDR_KBOX_ADDR + DDR_KBOX_SIZE)
#define DDR_EKBOX_SIZE              (0x00020000) /* 0x84be0000, 128KB, ekbox */

#define DDR_PME_ADDR                (DDR_EKBOX_ADDR + DDR_EKBOX_SIZE)
#define DDR_PME_SIZE                (0x007f0000) /* 0x84c00000, 8MB-64KB, pme */

/***********************************************************************************************/
/***************         SUB DEFINE OF RSVD1 DDR RUN TIME (6MB)       *******************/
/***********************************************************************************************/
#define DDR_BMC_VETH1_ADDR          (DDR_RSVD1_ADDR)
#define DDR_BMC_VETH1_SIZE          (0x00100000) /* 0x87200000, 1MB, bmc veth1 */

#define DDR_BTC_RSVD_ADDR           (DDR_BMC_VETH1_ADDR + DDR_BMC_VETH1_SIZE)
#define DDR_BTC_RSVD_SIZE           (0x000f0000) /* 0x87300000, 1MB-64KB, btc rsvd */

/***********************************************************************************************/
/***************         SUB DEFINE OF FW TEMP RUN TIME (910MB)       *******************/
/***********************************************************************************************/
#define DDR_FW_TEMP_ADDR            (0x87200000)
#define DDR_FW_TEMP_SIZE            (0x38e00000)

#define DDR_MEMMAP_LEVEL1_RSVD_END 1

#endif