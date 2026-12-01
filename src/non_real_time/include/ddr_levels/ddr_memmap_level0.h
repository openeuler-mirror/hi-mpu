// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * none
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef __DDR_MEMMAP_LEVEL0_H__
#define __DDR_MEMMAP_LEVEL0_H__

/***********************************************************************************************/
/***************                DDR ADDR DEFINE RUN TIME                    ********************/
/***********************************************************************************************/
/* 注意：kernel的加载地址如果有改动，也需要同步修改ATF，ATF开MMU后，需要对RTOS的运行空间，配置为DEVICE属性
 * 当前RTOS的运行空间为 0x98400000-0xffffffff
 */
#define DDR_SPACE_ADDR              (0x80000000)
#define DDR_SPACE_DEFAULT_SIZE      (0x40000000) /* 0x80000000, 1GB, whole ddr space */

#define DDR_GPU_ADDR                (DDR_SPACE_ADDR)
#define DDR_GPU_SIZE                (0x02000000) /* 0x80000000, 32MB, GPU space */

#define DDR_VCE_ADDR                (DDR_GPU_ADDR + DDR_GPU_SIZE)
#define DDR_VCE_SIZE                (0x02800000) /* 0x82000000, 40MB, VCE space */

#define DDR_RSVD_ADDR               (DDR_VCE_ADDR + DDR_VCE_SIZE)
#define DDR_RSVD_SIZE               (0x00bf0000) /* 0x84800000, 12MB-64KB, rsvd space */
#define DDR_RSVMEM_SIZE             (0x1000000)

#define DDR_HOST0_ADDR              (DDR_RSVD_ADDR + DDR_RSVD_SIZE)
#define DDR_HOST0_SIZE              (0x00c10000) /* 0x853f0000, 12MB+64KB, host0 space */

#define DDR_SOL_REGION0_ADDR        (DDR_HOST0_ADDR + DDR_HOST0_SIZE)
#define DDR_SOL_REGION0_SIZE        (0x00e00000) /* 0x86000000, 14MB, SOL region space */

#define DDR_SEC_DEF_ADDR            (DDR_SOL_REGION0_ADDR + DDR_SOL_REGION0_SIZE)
#define DDR_SEC_DEF_SIZE            (0x00200000) /* 0x86e00000, 2MB, secure ddr space */

#define DDR_MMC_DESC_ADDR           (DDR_SEC_DEF_ADDR + DDR_SEC_DEF_SIZE)
#define DDR_MMC_DESC_SIZE           (0x00020000) /* 0x87000000, 128KB, mmc desc ddr space */

#define DDR_UNSEC_DEF_ADDR          (DDR_MMC_DESC_ADDR + DDR_MMC_DESC_SIZE)
#define DDR_UNSEC_DEF_SIZE          (0x000e0000) /* 0x87020000, 1MB - 128KB, unsecure ddr space */

#define DDR_HIBOOT_ADDR             (DDR_UNSEC_DEF_ADDR + DDR_UNSEC_DEF_SIZE)
#define DDR_HIBOOT_SIZE             (0x00080000) /* 0x87100000, 512KB, HiBoot space */

#define DDR_HIBOOT_L2FW_ADDR        (DDR_HIBOOT_ADDR + DDR_HIBOOT_SIZE)
#define DDR_HIBOOT_L2FW_SIZE        (0x00080000) /* 0x87180000, 512KB, HiBoot L2FW space */

#define DDR_RSVD1_ADDR              (DDR_HIBOOT_L2FW_ADDR + DDR_HIBOOT_L2FW_SIZE)
#define DDR_RSVD1_SIZE              (0x001f0000) /* 0x87200000, 2MB-64KB, rsvd space */

#define DDR_HOST1_ADDR              (DDR_RSVD1_ADDR + DDR_RSVD1_SIZE)
#define DDR_HOST1_SIZE              (0x00c10000) /* 0x873f0000, 12MB+64KB, host1 space */

#define DDR_GPU1_ADDR               (DDR_HOST1_ADDR + DDR_HOST1_SIZE)
#define DDR_GPU1_SIZE               (0x02000000) /* 0x88000000, 32MB, GPU1 space */

#define DDR_SOL_REGION1_ADDR        (DDR_GPU1_ADDR + DDR_GPU1_SIZE)
#define DDR_SOL_REGION1_SIZE        (0x01c00000) /* 0x8a000000, 28MB, SOL5 space */

#define DDR_COP_ADDR                (DDR_SOL_REGION1_ADDR + DDR_SOL_REGION1_SIZE)
#define DDR_COP_SIZE                (0x0c800000) /* 0x8bc00000, 200MB, COP space */

#define DDR_RTOS_ADDR               (DDR_COP_ADDR + DDR_COP_SIZE)
#define DDR_RTOS_SIZE               (0x67c00000) /* 0x98400000, 1660MB, RTOS space */

#define DDR_MEMMAP_LEVEL0_END 1

#endif  // __HW_MEMMAP_TOP_H__