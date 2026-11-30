// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver REGs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __IECC_REG_REG_OFFSET_H__
#define __IECC_REG_REG_OFFSET_H__

/* IECC_REG Base address of Module's Register */
#define IECC_REG_BASE                       (0x36800)

/******************************************************************************/
/*                      IECC_REG Registers' Definitions                            */
/******************************************************************************/

#define IECC_CFG_ADDR_EXP0_REG         0x0   /* IECC地址膨胀相关配置寄存器0 */
#define IECC_CFG_MODE_REG              0x4   /* IECC模式寄存器 */
#define IECC_INTSTS_REG                0x8   /* IECC中断状态寄存器 */
#define IECC_INTMSK_REG                0xC   /* IECC中断屏蔽寄存器 */
#define IECC_RINT_REG                  0x10
#define IECC_CFG_SRAM_CE_ERR_THDES_REG 0x14
#define IECC_SRAM_CE_CNT_CLR_REG       0x18
#define IECC_DFX_ST0_REG               0x1C
#define IECC_DFX_ST1_REG               0x20
#define IECC_DFX_ST2_REG               0x24
#define IECC_DFX_ST3_REG               0x28
#define IECC_DFX_ST4_REG               0x2C
#define IECC_DFX_ST5_REG               0x30
#define IECC_DFX_ST6_REG               0x34
#define IECC_DFX_ST7_REG               0x38
#define IECC_DFX_ST8_REG               0x3C
#define IECC_DFX_ST9_REG               0x40
#define IECC_DFX_ST10_REG              0x44
#define IECC_DFX_ST11_REG              0x48
#define IECC_DFX_WC_REG                0x4C
#define IECC_DFX_ST12_REG              0x50
#define IECC_DFX_ST13_REG              0x54
#define IECC_DFX_ST14_REG              0x58
#define IECC_DFX_ST15_REG              0x5C
#define IECC_DFX_ST16_REG              0x60
#define IECC_DFX_ST17_REG              0x64
#define IECC_DFX_ST18_REG              0x68
#define IECC_DFX_ST19_REG              0x6C
#define IECC_DFX_ST20_REG              0x70
#define IECC_DFX_ST21_REG              0x74
#define IECC_DFX_ST22_REG              0x78
#define IECC_DFX_ST23_REG              0x7C
#define IECC_DFX_ST24_REG              0x80
#define IECC_DFX_ST25_REG              0x84
#define IECC_DFX_ST26_REG              0x88
#define IECC_DFX_ST27_REG              0x8C
#define IECC_DFX_ST28_REG              0x90
#define IECC_DFX_ST29_REG              0x94
#define IECC_DFX_ST30_REG              0x98
#define IECC_DFX_ST31_REG              0x9C
#define IECC_DFX_ST32_REG              0xA0
#define IECC_DFX_ST33_REG              0xA4
#define IECC_DFX_ST34_REG              0xA8
#define IECC_DFX_ST35_REG              0xAC
#define IECC_DFX_ST36_REG              0xB0
#define IECC_DFX_ST37_REG              0xB4
#define IECC_DFX_ST38_REG              0xB8
#define IECC_DFX_ST39_REG              0xBC
#define IECC_DFX_ST40_REG              0xC0
#define IECC_DFX_ST41_REG              0xC4
#define IECC_DFX_ST42_REG              0xC8
#define IECC_DFX_ST43_REG              0xCC
#define IECC_DFX_ST44_REG              0xD0
#define IECC_DFX_ST45_REG              0xD4
#define IECC_DFX_ST46_REG              0xD8
#define IECC_DFX_ST47_REG              0xDC
#define IECC_DFX_ST57_REG              0xE0
#define IECC_DFX_ST58_REG              0xE4
#define IECC_DFX_ST59_REG              0xE8
#define IECC_DFX_ST60_REG              0xEC
#define IECC_DFX_ST61_REG              0xF0
#define IECC_DFX_ST62_REG              0xF4
#define IECC_DFX_ST63_REG              0xF8
#define IECC_DFX_ST64_REG              0xFC
#define IECC_DFX_ST65_REG              0x100
#define IECC_DFX_ST75_REG              0x104
#define IECC_DFX_ST76_REG              0x108
#define IECC_DFX_ST77_REG              0x10C
#define IECC_DFX_ST78_REG              0x110
#define IECC_DFX_ST79_REG              0x114
#define IECC_DFX_ST80_REG              0x118
#define IECC_DFX_ST81_REG              0x11C
#define IECC_DFX_ST82_REG              0x120
#define IECC_DFX_ST83_REG              0x124
#define IECC_INT_CLR_REG               0x128
#define IECC_OLM_RESERVED_LOW_ROW_REG  0x12C
#define IECC_OLM_RESERVED_HIGH_ROW_REG 0x130
#define IECC_DFX_FIFO_CTRL_REG         0x134
#define IECC_DFX_FIFO_ST_REG           0x138
#define IECC_PDU_BUF_THRD_REG          0x140
#define IECC_DFX_HA_ERR_CNT0_REG       0x180
#define IECC_DFX_PTR_ERR_CNT1_REG      0x184
#define IECC_DFX_RMW_ERR_CNT2_REG      0x188
#define IECC_DFX_OLM_ERR_CNT0_REG      0x18C
#define IECC_DFX_DS_ERR_CNT2_REG       0x190

#endif // __IECC_REG_REG_OFFSET_H__
