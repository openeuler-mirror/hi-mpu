// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * none
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef __DDR_MEMMAP_LEVEL1_HOST_H__
#define __DDR_MEMMAP_LEVEL1_HOST_H__

#include "ddr_memmap_level0.h"

/***********************************************************************************************/
/***************         SUB DEFINE OF HOST0 DDR RUN TIME (12MB+64KB)        *******************/
/***********************************************************************************************/
#define DDR_HOST0_MCTP_ADDR         (DDR_HOST0_ADDR)
#define DDR_HOST0_MCTP_SIZE         (0x00010000) /* 0x853f0000, 64KB, host0 mctp */

#define DDR_HOST0_EDMA_ADDR         (DDR_HOST0_MCTP_ADDR + DDR_HOST0_MCTP_SIZE)
#define DDR_HOST0_EDMA_SIZE         (0x00400000) /* 0x85400000, 4MB, host0 edma */

#define DDR_PCIE_BOX_ADDR           (DDR_HOST0_EDMA_ADDR + DDR_HOST0_EDMA_SIZE)
#define DDR_PCIE_BOX_SIZE           (0x00800000) /* 0x85800000, 8MB, host0 pcie box */

/***********************************************************************************************/
/***************         SUB DEFINE OF HOST1 DDR RUN TIME (12MB+64KB)       *******************/
/***********************************************************************************************/
#define DDR_HOST1_MCTP_ADDR         (DDR_HOST1_ADDR)
#define DDR_HOST1_MCTP_SIZE         (0x00010000) /* 0x873f0000, 64KB, host1 mctp */

#define DDR_HOST1_EDMA_ADDR         (DDR_HOST1_MCTP_ADDR + DDR_HOST1_MCTP_SIZE)
#define DDR_HOST1_EDMA_SIZE         (0x00400000) /* 0x87400000, 4MB, host1 edma */

#define DDR_PCIE_BOX1_ADDR          (DDR_HOST1_EDMA_ADDR + DDR_HOST1_EDMA_SIZE)
#define DDR_PCIE_BOX1_SIZE          (0x00800000) /* 0x87800000, 8MB, host1 pcie box */

#define DDR_MEMMAP_LEVEL1_HOST_END 1

#endif // __DDR_MEMMAP_LEVEL1_HOST_H__