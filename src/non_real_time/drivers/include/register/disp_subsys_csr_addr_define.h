// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * display subsystem regs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef __DISP_SUBSYS_CSR_ADDR_DEFINE__
#define __DISP_SUBSYS_CSR_ADDR_DEFINE__

#define DISP_SUBSYS_REG_BASE_ADDR 0x22030000
#define DISP_SUBSYS_REG_SIZE      0x3000

#define DISP_SUBSYS_CSR_SRST_REQ             0x0
#define DISP_SUBSYS_CSR_SRST_DREQ            0x4
#define DISP_SUBSYS_CSR_VDAC_CTRL0           0x38
#define DISP_SUBSYS_CSR_VDAC_CTRL1           0x3c
#define DISP_SUBSYS_CSR_VDAC_CTRL2           0x40
#define DISP_SUBSYS_CSR_GPU_SEL              0x64
#define DISP_SUBSYS_CSR_GPU1_CFG             0x68
#define DISP_SUBSYS_CSR_HDP_TRIG_POSITIVE    0x12c
#define DISP_SUBSYS_CSR_GPU1_PLL_INFO_0      0x1308
#define DISP_SUBSYS_CSR_GPU1_PLL_INFO_1      0x130c
#define DISP_SUBSYS_CSR_BMC_PLL_CFG_0        0x1310
#define DISP_SUBSYS_CSR_BMC_PLL_CFG_1        0x1314
#define DISP_SUBSYS_CSR_GPU_SWITCH_DIRECTION 0x1318
#define DISP_SUBSYS_CSR_PLL2_SWITCH_BEGIN    0x131c
#define DISP_SUBSYS_CSR_PLL2_SWITCH_STATUS   0x1320
#define DISP_SUBSYS_CSR_PLL2_CFG_FMS_EN      0x1324
#define DISP_SUBSYS_CSR_PLL2_SWITCH_END      0x1330
#define DISP_SUBSYS_PLL2_SWITCH_ALLOW        0x1338

#endif