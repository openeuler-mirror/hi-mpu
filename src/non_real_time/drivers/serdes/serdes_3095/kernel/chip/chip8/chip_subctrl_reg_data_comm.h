// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is define the chip subctrl reg data.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#ifndef CHIP_SUBCTRL_REG_DATA_COMM_H
#define CHIP_SUBCTRL_REG_DATA_COMM_H

/* HOST_SUBCTRL_Regs */
#define HOST_SUBCTRL_BASE  0x1E0E0000
#define HOST_REG_SIZE      0x1000

#define HOST_SRST_DREQ0  0x0004
#define HOST_H10_M0_CTRL 0x0FD8
#define HOST_H10_M1_CTRL 0x0FDC
#define HOST_H10_M2_CTRL 0x0FE0
#define HILINK_H25_CTRL  0x0FF4
#define PCIE0_MODE       0x0FF8

/* HP_SUBCTRL_Regs */
#define HP_SUBCTRL_BASE    0x1C030000
#define HP_REG_SIZE        0x1000

#define HP_SRST_DIS2     0x0014
#define HP_H10_M3_CTRL   0x0240
#define HP_H10_M4_CTRL   0x0244
#define HP_H10_M5_CTRL   0x0248

/* SYSCTRL_Regs */
#define SYSCTRL_BASE       0x18950000
#define SYS_REG_SIZE       0x1000

#define SC_SRST_REQ0     0x02F0
#define SC_RESET_DREQ0   0x02F4
#define SC_SERDES_CLKEN_CTRL0 0x0428
#define SC_SERDES_CLKDIS_CTRL0 0x042C
#define SC_SERDES_CLKEN_CTRL1 0x0434
#define SC_SERDES_CLKDIS_CTRL1 0x0438
#define SC_SERDES_CTRL   0x0440
#define SERDES_REUSE     0x0444
#define ECC_INT_MASK     0x0674

/* HP_USB3_PCS_Regs */
#define HP_USB3_PCS_BASE   0x1C060000
#define HOST_USB3_PCS_BASE 0x1E310000
#define USB3_PCS_REG_SIZE  0x1000

#define USB_CSR1         0x0004
#define USB_CSR3         0x000C
#define USB_CSR12        0x0030
#define USB3_CTRL        0x0238

/* HOST_USB3_PCS_Regs */

#endif