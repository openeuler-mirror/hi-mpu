// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver REGs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __DDRPHY_TOP_CSR_REG_REG_OFFSET_H__
#define __DDRPHY_TOP_CSR_REG_REG_OFFSET_H__

/* DDRPHY_TOP_CSR_REG Base address of Module's Register */
#define DDRPHY_TOP_CSR_REG_OFF_BASE                       (0x0)

/******************************************************************************/
/*                      DDRPHY_TOP_CSR_REG Registers' Definitions                            */
/******************************************************************************/

#define RV_CORE_BYPASS_AHB_BUS_REG  (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x0)
#define IP_VERSION_REG              (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x4) /* IP版本信息 */
#define DDRPHY_CLKEN_REG            (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x10) /* 门控时钟使能 */
#define DFI_BLOCK_CLKEN_0_REG       (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x14) /* DXAC BLOCK dfi门控时钟静态使能 */
#define DFI_BLOCK_CLKEN_1_REG       (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x18) /* DXAC BLOCK dfi门控时钟静态使能 */
#define DFI_BLOCK_CLKEN_2_REG       (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x1C) /* DXAC BLOCK dfi门控时钟静态使能 */
#define DFI_BLOCK_CLKEN_3_REG       (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x20) /* DXAC BLOCK dfi门控时钟静态使能 */
#define DFI_BLOCK_CLKEN_4_REG       (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x24) /* DXAC BLOCK dfi门控时钟静态使能 */
#define DFI_BLOCK_CLKEN_5_REG       (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x28) /* DXAC BLOCK dfi门控时钟静态使能 */
#define DFI_BLOCK_CLKEN_6_REG       (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x2C) /* DXAC BLOCK dfi门控时钟静态使能 */
#define DFI_BLOCK_CLKEN_7_REG       (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x30) /* DXAC BLOCK dfi门控时钟静态使能 */
#define DFI_BLOCK_CLKEN_8_REG       (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x34) /* DXAC BLOCK dfi门控时钟静态使能 */
#define DFI_BLOCK_CLKEN_9_REG       (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x38) /* DXAC BLOCK dfi门控时钟静态使能 */
#define DFI_BLOCK_CLKEN_10_REG      (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x3C) /* DXAC BLOCK dfi门控时钟静态使能 */
#define DFI_BLOCK_CLKEN_11_REG      (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x40) /* DXAC BLOCK dfi门控时钟静态使能 */
#define DFI_BLOCK_CLKEN_12_REG      (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x44) /* DXAC BLOCK dfi门控时钟静态使能 */
#define DFI_BLOCK_CLKEN_13_REG      (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x48) /* DXAC BLOCK dfi门控时钟静态使能 */
#define DFI_BLOCK_CLKEN_14_REG      (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x4C) /* DXAC BLOCK dfi门控时钟静态使能 */
#define DFI_BLOCK_CLKEN_15_REG      (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x50) /* DXAC BLOCK dfi门控时钟静态使能 */
#define DFI_BLOCK_CLKEN_16_REG      (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x54) /* DXAC BLOCK dfi门控时钟静态使能 */
#define DFI_BLOCK_CLKEN_17_REG      (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x58) /* DXAC BLOCK dfi门控时钟静态使能 */
#define DDRPHY_CFG_RST_REG          (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x80) /* 配置复位使能 */
#define CLK_DIV_CFG_REG             (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x90) /* clk_dm_ldo_char分频系数 */
#define FUNC_REF_SEL_REG            (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x94) /* PLL输出时钟和ref_clk选择配置 */
#define DDRPHY_RST_REG              (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x100) /* 复位使能 */
#define LP_CTRL_CLKEN_REG           (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x104) /* 低功耗时钟使能 */
#define DPHY_DFI_EN_REG             (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x108) /* dphy dfi时钟使能 */
#define DPHY_REF_SEL_REG            (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x10C) /* DPHY时钟和REF/BYP时钟选择 */
#define PACK_LP_CLK_SEL_REG         (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x110) /* PACK低功耗时钟选择 */
#define RG_DMY_CTR_REG              (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x140) /* PLL配置寄存器 */
#define RG_FREQ_SWEEP_EN_A_REG      (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x144) /* PLL配置寄存器 */
#define RG_KBAND_STARTFROMMSB_A_REG (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x148) /* PLL配置寄存器 */
#define RG_PLL_BIAS_EN_A_REG        (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x14C) /* PLL配置寄存器 */
#define RG_PLL_EN_A_REG             (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x150) /* PLL配置寄存器 */
#define RG_PLL_LOAD_BAND_EN_A_REG   (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x154) /* PLL配置寄存器 */
#define RG_PLL_DIV_CFG_A_REG        (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x158) /* PLL配置寄存器 */
#define RG_PLL_RESERVE_A_REG        (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x15C) /* PLL配置寄存器 */
#define RG_SSC_R_CFG1_A_REG         (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x160) /* PLL配置寄存器 */
#define RG_SSC_R_FRAC_EN_A_REG      (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x164) /* PLL配置寄存器 */
#define RG_SSC_R_PRBS_EN_A_REG      (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x168) /* PLL配置寄存器 */
#define RG_SSC_R_SDMTYPE_A_REG      (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x16C) /* PLL配置寄存器 */
#define RG_SSC_R_SPREAD_EN_A_REG    (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x170) /* PLL配置寄存器 */
#define RG_SSC_R_CFG2_A_REG         (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x174) /* PLL配置寄存器 */
#define RG_SSC_R_SSCDIV_EN_A_REG    (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x178) /* PLL配置寄存器 */
#define RG_SSC_RESETN_A_REG         (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x17C) /* PLL配置寄存器 */
#define RG_SSC_RESETJ_A_REG         (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x180) /* PLL配置寄存器 */
#define RG_SSC_RESETSJ_A_REG        (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x184) /* PLL配置寄存器 */
#define RG_FREQ_SWEEP_EN_B_REG      (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x188) /* PLL配置寄存器 */
#define RG_KBAND_STARTFROMMSB_B_REG (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x18C) /* PLL配置寄存器 */
#define RG_PLL_BIAS_EN_B_REG        (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x190) /* PLL配置寄存器 */
#define RG_PLL_EN_B_REG             (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x194) /* PLL配置寄存器 */
#define RG_PLL_LOAD_BAND_EN_B_REG   (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x198) /* PLL配置寄存器 */
#define RG_PLL_DIV_CFG_B_REG        (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x19C) /* PLL配置寄存器 */
#define RG_PLL_RESERVE_B_REG        (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x1A0) /* PLL配置寄存器 */
#define RG_SSC_R_CFG1_B_REG         (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x1A4) /* PLL配置寄存器 */
#define RG_SSC_R_FRAC_EN_B_REG      (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x1A8) /* PLL配置寄存器 */
#define RG_SSC_R_PRBS1_EN_B_REG     (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x1AC) /* PLL配置寄存器 */
#define RG_SSC_R_SDMTYPE_B_REG      (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x1B0) /* PLL配置寄存器 */
#define RG_SSC_R_SPREAD_EN_B_REG    (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x1B4) /* PLL配置寄存器 */
#define RG_SSC_R_CFG2_B_REG         (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x1B8) /* PLL配置寄存器 */
#define RG_SSC_R_SSCDIV_EN_B_REG    (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x1BC) /* PLL配置寄存器 */
#define RG_SSC_RESETN_B_REG         (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x1C0) /* PLL配置寄存器 */
#define RG_SSC_RESETJ_B_REG         (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x1C4) /* PLL配置寄存器 */
#define RG_SSC_RESETSJ_B_REG        (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x1C8) /* PLL配置寄存器 */
#define RG_CLK_RELEASE_PLL_EN_REG   (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x1CC) /* PLL配置寄存器 */
#define RG_CLK_TEST_EN_REG          (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x1D0) /* PLL配置寄存器 */
#define RG_CLK_TEST_SEL_REG         (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x1D4) /* PLL配置寄存器 */
#define RG_PLL_CLK_CTRL_REG         (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x1D8) /* PLL配置寄存器 */
#define RG_PLL_BYPASS_REG           (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x1DC) /* PLL配置寄存器 */
#define RG_CLK_GATE_CKDQ_SEL_REG    (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x1E0) /* PLL配置寄存器 */
#define RG_CLK_GATE_PHCFG_REG       (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x1E4) /* PLL配置寄存器 */
#define RG_CLK_GATE_PLL_GATE_REG    (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x1E8) /* PLL配置寄存器 */
#define RG_CLK_GATE_RST_H_REG       (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x1EC) /* PLL配置寄存器 */
#define RG_CLK_GATE_RST_S_REG       (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x1F0) /* PLL配置寄存器 */
#define RG_DPHY_DIV_EN_REG          (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x1F4) /* PLL配置寄存器 */
#define RG_PLL_DCC_CTRL_REG         (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x1F8) /* PLL配置寄存器 */
#define RG_PLL_DCC_BYPASS_REG       (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x1FC) /* PLL配置寄存器 */
#define RG_PLL_DCC_EN_REG           (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x200) /* PLL配置寄存器 */
#define AD_PLL_LOCK_REG             (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x204) /* PLL LOCK状态 */
#define AD_PLL_BAND_REG             (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x208) /* PLL DEBUG */
#define AD_SSC_DIV_MODE_DBGO_A_REG  (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x20C) /* PLL DEBUG */
#define AD_SSC_DIV_MODE_DBGO_B_REG  (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x210) /* PLL DEBUG */
#define AD_KBAND_BUG_REG            (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x214) /* PLL DEBUG */
#define PLL_UNLOCK_A_INT_SET_REG    (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x218) /* PLL失锁中断置位 */
#define PLL_UNLOCK_A_INT_EN_REG     (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x21C) /* PLL失锁中断使能 */
#define PLL_UNLOCK_A_REG            (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x220) /* PLL失锁中断告警 */
#define DDRPHY_INT_REG              (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x280) /* DDRPHY中断 */
#define DDRPHY_INT_EN_REG           (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x290) /* DDRPHY中断使能 */
#define TOPCSR_RSV_REG              (DDRPHY_TOP_CSR_REG_OFF_BASE + 0x3FC) /* 保留寄存器 */

#endif // __DDRPHY_TOP_CSR_REG_REG_OFFSET_H__
