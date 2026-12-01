// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver REGs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __DMC_REG_OPE2_REG_OFFSET_H__
#define __DMC_REG_OPE2_REG_OFFSET_H__

/* DMC_REG_OPE2 Base address of Module's Register */
#define DMC_REG_OPE2_BASE                       (0x34000)

/******************************************************************************/
/*                      DMC_REG_OPE2 Registers' Definitions                            */
/******************************************************************************/

#define DDRC_HIS_DFX_INF_CLR_REG        0x700 /* DDRC_HIS_DFX_INF_CLR是DFX信息清除寄存器 */
#define DDRC_CFG_SFC_PTR_REG            0x704 /* DDRC_CFG_SFC_PTR是SFC读指针寄存器 */
#define DDRC_PMU_VERSION_REG                0x710 /* DDRC模块PMU版本号 */
#define DDRC_REF_ORG_RATE_REG           0x718 /* DDRC_REF_RATE是原始刷新率读取寄存器。 */
#define DDRC_REF_ORG_RATE1_REG          0x71C /* DDRC_REF_RATE是原始刷新率读取寄存器1。 */
#define DDRC_REF_RATE_REG               0x720 /* DDRC_REF_RATE是当前刷新率读取寄存器。 */
#define DDRC_HIS_TMON_ERR_REG           0x724 /* DDRC_HIS_TMON_ERR是DMC循环读取LPDDR4/LPDDR5温度的错误状态寄存器 */
#define DDRC_HIS_TMON_ERR_BF_REG        0x728 /* DDRC_HIS_TMON_ERR_BF是DMC循环读取LPDDR4/LPDDR5温度的出错的前一次的状态值 */
#define DDRC_HIS_TMON_ERR_XH8_REG       0x72C /* DDRC_HIS_TMON_ERR_X8H是DMC循环读取LPDDR4/LPDDR5的X8颗粒 \
                                               * 高byte器件温度的错误状态寄存器 */
#define DDRC_HIS_TMON_ERR_X8H_BF_REG    0x730 /* DDRC_HIS_TMON_ERR_X8H_BF是DMC循环读取LPDDR4/LPDDR5的X8颗粒高byte器件 \
                                               * 温度的出错的前一次的状态值 */
#define DDRC_SRAM_ERR_ADDR0_REG         0x734 /* DDRC_SRAM_ERR_ADDR0为SRAM出错时的地址信息 */
#define DDRC_SRAM_ERR_ADDR1_REG         0x738 /* DDRC_SRAM_ERR_ADDR1为SRAM出错时的地址信息 */
#define DDRC_SRAM_ERR_ADDR2_REG         0x73C /* DDRC_SRAM_ERR_ADDR2为SRAM出错时的地址信息 */
#define DDRC_CFG_RAM_CLR_REG            0x740 /* DDRC_CFG_RAM_CLR为sram清零操作寄存器 */
#define DDRC_HIS_DAT_SUM_0_REG          0x800 /* DDRC_HIS_DAT_SUM是DMC命令计数的累积寄存器 */
#define DDRC_HIS_DAT_SUM_1_REG          0x804 /* DDRC_HIS_DAT_SUM是DMC命令计数的累积寄存器 */
#define DDRC_HIS_DAT_SUM_2_REG          0x808 /* DDRC_HIS_DAT_SUM是DMC命令计数的累积寄存器 */
#define DDRC_HIS_DAT_SUM_3_REG          0x80C /* DDRC_HIS_DAT_SUM是DMC命令计数的累积寄存器 */
#define DDRC_HIS_DAT_SUM_4_REG          0x810 /* DDRC_HIS_DAT_SUM是DMC命令计数的累积寄存器 */
#define DDRC_HIS_DAT_SUM_5_REG          0x814 /* DDRC_HIS_DAT_SUM是DMC命令计数的累积寄存器 */
#define DDRC_HIS_DAT_SUM_6_REG          0x818 /* DDRC_HIS_DAT_SUM是DMC命令计数的累积寄存器 */
#define DDRC_HIS_DAT_SUM_7_REG          0x81C /* DDRC_HIS_DAT_SUM是DMC命令计数的累积寄存器 */
#define DDRC_CTRL_STADAT_REG            0x900 /* DDRC_CTRL_STADAT是DDRC数据统计使能寄存器。 */
#define DDRC_CFG_STADAT_REG             0x904 /* DDRC_CFG_STADAT是DDRC数据统计使能寄存器。 */
#define DDRC_CFG_DATMIN_REG             0x908 /* DDRC_CFG_DATMIN是DMC数据计数的最小阀值寄存器 */
#define DDRC_CFG_DATMAX_REG             0x90C /* DDRC_CFG_DATMAX是DMC数据计数的最大阀值寄存器 */
#define DDRC_CFG_DATTH_REG              0x910 /* DDRC_CFG_DATTH是DMC数据计数的配置寄存器 */
#define DDRC_CFG_DAT_SCMAX_REG          0x914 /* DDRC_CFG_DAT_SCMAX是DMC数据计数的阀值寄存器 */
#define DDRC_CTRL_STACMD_REG            0x918 /* DDRC_CTRL_STACMD是DDRC负载统计使能寄存器。 */
#define DDRC_CFG_STACMD_REG             0x91C /* DDRC_CFG_STACMD是DDRC负载统计使能寄存器。 */
#define DDRC_CFG_CMDMIN_REG             0x920 /* DDRC_CFG_CMDMIN是DMC命令计数的最小阀值寄存器 */
#define DDRC_CFG_CMDMAX_REG             0x924 /* DDRC_CFG_CMDMAX是DMC命令计数的最大阀值寄存器 */
#define DDRC_CFG_CMDTH_REG              0x928 /* DDRC_CFG_CMDTH是DMC命令计数的配置寄存器 */
#define DDRC_CFG_CMD_SCMAX_REG          0x92C /* DDRC_CFG_CMD_SCMAX是DMC命令计数的阀值寄存器 */
#define DDRC_CTRL_PERF_REG              0x930 /* DDRC_CTRL_PERF是DDRC性能统计使能寄存器。 */
#define DDRC_CFG_PERF_REG               0x934 /* DDRC_CFG_PERF是DDR性能统计的模式配置寄存器。 */
#define DDRC_CFG_STAID0_REG             0x938 /* DDRC_CFG_STAID0是DDR性能统计的命令ID配置寄存器。 */
#define DDRC_CFG_STAID1_REG             0x93C /* DDRC_CFG_STAID1是DDR性能统计的命令MID配置寄存器。 */
#define DDRC_CFG_STAIDMSK0_REG          0x940 /* DDRC_CFG_STAID0是DDR性能统计的命令ID MASK配置寄存器。 */
#define DDRC_CFG_STAIDMSK1_REG          0x944 /* DDRC_CFG_STAID1是DDR性能统计的命令MID MASK配置寄存器。 */
#define DDRC_HIS_FLUX_WR_REG            0x948 /* DDRC_HIS_FLUX_WR是DDRC所有写命令流量统计寄存器 */
#define DDRC_HIS_FLUX_RD_REG            0x94C /* DDRC_HIS_FLUX_RD是DDRC所有读命令流量统计寄存器 */
#define DDRC_HIS_FLUX_WCMD_REG          0x950 /* DDRC_HIS_FLUX_WCMD是DDRC所有写命令数目 */
#define DDRC_HIS_FLUX_RCMD_REG          0x954 /* DDRC_HIS_FLUX_RCMD是DDRC所有读命令数目 */
#define DDRC_HIS_FLUXID_WR_REG          0x958 /* DDRC_HIS_FLUXID_WR是DDRC指定ID写流量统计寄存器 */
#define DDRC_HIS_FLUXID_RD_REG          0x95C /* DDRC_HIS_FLUXID_RD是DDRC指定ID读流量统计寄存器 */
#define DDRC_HIS_FLUXID_WCMD_REG        0x960 /* DDRC_HIS_FLUXID_WCMD是DDRC所有写命令数目 */
#define DDRC_HIS_FLUXID_RCMD_REG        0x964 /* DDRC_HIS_FLUX_RCMD是DDRC所有读命令数目 */
#define DDRC_HIS_WLATCNT0_REG           0x968 /* DDRC_HIS_WLATCNT0是DDRC指定ID的写命令Latency统计寄存器0。 */
#define DDRC_HIS_WLATCNT1_REG           0x96C /* DDRC_HIS_WLATCNT1是DDRC指定ID的写命令Latency统计寄存器1 */
#define DDRC_HIS_RLATCNT0_REG           0x970 /* DDRC_HIS_RLATCNT0是DDRC指定ID的读命令Latency统计寄存器0。 */
#define DDRC_HIS_RLATCNT1_REG           0x974 /* DDRC_HIS_RLATCNT1是DDRC指定ID的读命令Latency统计寄存器1。 */
#define DDRC_HIS_INHERE_RLAT_CNT_REG    0x978 /* DDRC_HIS_INHERE_RLAT_CNT是读通道固有延时寄存器 */
#define DDRC_HIS_CMD_SUM_REG            0x97C /* DDRC_HIS_CMD_SUM是DMC命令计数的累积寄存器 */
#define DDRC_HIS_PRE_CMD_REG            0x984 /* DDRC_HIS_PRE_CMD是DDRC所有统计的PRECHARGE命令个数 */
#define DDRC_HIS_ACT_CMD_REG            0x988 /* DDRC_HIS_ACT_CMD是DDRC所有统计的ACTIVE命令个数 */
#define DDRC_HIS_BNK_CHG_REG            0x98C /* DDRC_HIS_BNK_CHG是DDRC所有统计的BANK切换次数 */
#define DDRC_HIS_RNK_CHG_REG            0x990 /* DDRC_HIS_RNK_CHG是DDRC所有统计的读写命令片选切换次数 */
#define DDRC_HIS_RW_CHG_REG             0x994 /* DDRC_HIS_RW_CHG是DDRC所有统计的读写命令切换次数 */
#define DDRC_HIS_DDR_RCMD_BL32_REG      0x998 /* DDR BL32读命令个数寄存器 */
#define DDRC_HIS_DDR_WCMD_BL32_REG      0x99C /* DDR BL32写命令个数寄存器 */
#define DDRC_HIS_DDR_RCMD_REG           0x9A0 /* DDR读命令个数寄存器 */
#define DDRC_HIS_DDR_WCMD_REG           0x9A4 /* DDR写命令个数寄存器 */
#define DDRC_HIS_REF_CMD_REG            0x9A8 /* REFab命令个数寄存器 */
#define DDRC_HIS_WMSK_CMD_CNT_REG       0x9AC /* wmsk命令个数寄存器 */
#define DDRC_HIS_ACT_FG_CMD_CNT_REG         0x9B0 /* active下fg命令个数寄存器 */
#define DDRC_HIS_IDLE_FG_CMD_CNT_REG        0x9B4 /* idle下fg命令个数寄存器 */
#define DDRC_HIS_AS_CNT_REG             0x9C0 /* autosync命令个数寄存器 */
#define DDRC_HIS_B3_CNT_REG             0x9C4 /* CAS_B3命令个数寄存器 */
#define DDRC_HIS_BCAST_CNT_REG          0x9C8 /* 广播模式计数寄存器 */
#define DDRC_HIS_WX_CNT_REG             0x9CC /* writeX命令个数寄存器 */
#define DDRC_HIS_DIF_BG_RDCMD0_REG      0x9D0 /* 不同bg读命令分布寄存器0 */
#define DDRC_HIS_DIF_BG_RDCMD1_REG      0x9D4 /* 不同bg读命令分布寄存器1 */
#define DDRC_HIS_DIF_BG_RDCMD2_REG      0x9D8 /* 不同bg读命令分布寄存器2 */
#define DDRC_HIS_DIF_BG_RDCMD3_REG      0x9DC /* 不同bg读命令分布寄存器3 */
#define DDRC_HIS_DIF_BG_RDCMD4_REG      0x9E0 /* 不同bg读命令分布寄存器4 */
#define DDRC_HIS_DIF_BG_RDCMD5_REG      0x9E4 /* 不同bg读命令分布寄存器5 */
#define DDRC_HIS_DIF_BG_RDCMD6_REG      0x9E8 /* 不同bg读命令分布寄存器6 */
#define DDRC_HIS_DIF_BG_RDCMD7_REG      0x9EC /* 不同bg读命令分布寄存器7 */
#define DDRC_HIS_DIF_BG_WRCMD0_REG      0x9F0 /* 不同bg写命令分布寄存器0 */
#define DDRC_HIS_DIF_BG_WRCMD1_REG      0x9F4 /* 不同bg写命令分布寄存器1 */
#define DDRC_HIS_DIF_BG_WRCMD2_REG      0x9F8 /* 不同bg写命令分布寄存器2 */
#define DDRC_HIS_DIF_BG_WRCMD3_REG      0x9FC /* 不同bg写命令分布寄存器3 */
#define DDRC_HIS_DIF_BG_WRCMD4_REG      0xA00 /* 不同bg写命令分布寄存器4 */
#define DDRC_HIS_DIF_BG_WRCMD5_REG      0xA04 /* 不同bg写命令分布寄存器5 */
#define DDRC_HIS_DIF_BG_WRCMD6_REG      0xA08 /* 不同bg写命令分布寄存器6 */
#define DDRC_HIS_DIF_BG_WRCMD7_REG      0xA0C /* 不同bg写命令分布寄存器7 */
#define DDRC_HIS_FLUX_SUM_0_REG             0xA10 /* DDRC_HIS_FLUX_SUM是DMC流量监测统计的累积寄存器 */
#define DDRC_HIS_FLUX_SUM_1_REG             0xA14 /* DDRC_HIS_FLUX_SUM是DMC流量监测统计的累积寄存器 */
#define DDRC_HIS_FLUX_SUM_2_REG             0xA18 /* DDRC_HIS_FLUX_SUM是DMC流量监测统计的累积寄存器 */
#define DDRC_HIS_FLUX_SUM_3_REG             0xA1C /* DDRC_HIS_FLUX_SUM是DMC流量监测统计的累积寄存器 */
#define DDRC_HIS_FLUX_SUM_4_REG             0xA20 /* DDRC_HIS_FLUX_SUM是DMC流量监测统计的累积寄存器 */
#define DDRC_HIS_FLUX_SUM_5_REG             0xA24 /* DDRC_HIS_FLUX_SUM是DMC流量监测统计的累积寄存器 */
#define DDRC_HIS_FLUX_SUM_6_REG             0xA28 /* DDRC_HIS_FLUX_SUM是DMC流量监测统计的累积寄存器 */
#define DDRC_HIS_FLUX_SUM_7_REG             0xA2C /* DDRC_HIS_FLUX_SUM是DMC流量监测统计的累积寄存器 */
#define DDRC_CTRL_STAFLUX_REG               0xA40 /* DDRC_CTRL_STAFLUX是DDRC数据统计使能寄存器。 */
#define DDRC_CFG_STAFLUX_REG                0xA44 /* DDRC_CFG_STAFLUX是DDRC流量统计使能寄存器。 */
#define DDRC_CFG_FLUXMIN_REG                0xA48 /* DDRC_CFG_FLUXMIN是DMC数据计数的最小阈值寄存器 */
#define DDRC_CFG_FLUXMAX_REG                0xA4C /* DDRC_CFG_FLUXMAX是DMC数据计数的最大阈值寄存器 */
#define DDRC_CFG_FLUXTH_REG                 0xA50 /* DDRC_CFG_FLUXTH是DMC数据计数的配置寄存器 */
#define DDRC_CFG_FLUX_SCMAX_REG             0xA54 /* DDRC_CFG_FLUX_SCMAX是DMC数据计数的阈值寄存器 */
#define DDRC_HIS_WRAP_WR_NUM_REG            0xB3C /* wrap写命令个数寄存器 */
#define DDRC_HIS_WRAP_RD_NUM_REG            0xB40 /* wrap读命令个数寄存器 */
#define DDRC_HIS_WRAP_MID_REG               0xB44 /* wrap命令MID寄存器 */
#define DDRC_HIS_WRAP_MIDMSK_REG            0xB48 /* wrap命令MID MASK寄存器 */
#define DDRC_HIS_RANK_ASREF_CNT_REG     0xB4C /* 进入asref时间寄存器 */
#define DDRC_HIS_ALLRNK_ASREF_CNT_REG   0xB50 /* 所有RANK同时进入asref时间寄存器 */
#define DDRC_HIS_RANK_ASREF_NUM_REG     0xB54 /* asref进入次数寄存器 */
#define DDRC_HIS_ALLRNK_PD_NUM_REG      0xB58 /* 所有RANK同时进入power down次数寄存器 */
#define DDRC_HIS_RANK_PD_NUM_REG        0xB5C /* power down进入次数寄存器 */
#define DDRC_CTRL_POWER_REG             0xB60 /* DDRC_CTRL_POWER是DDRC低功耗统计使能寄存器。 */
#define DDRC_HIS_LP_NUM_REG             0xB64 /* lp进入次数寄存器 */
#define DDRC_HIS_BHS_TIM_REG                0xB68 /* bhs进入时长寄存器 */
#define DDRC_HIS_BHS_NUM_REG                0xB6C /* bhs进入次数寄存器 */
#define DDRC_HIS_TO_NUM_REG                 0xB70 /* timeout命令个数寄存器 */
#define DDRC_HIS_TO_MIDMSK_REG          0xB74 /* timeout命令MID MASK寄存器 */
#define DDRC_HIS_TO_MID_REG             0xB78 /* timeout命令MID寄存器 */
#define DDRC_HIS_RHIT_BREAK_NUM_REG     0xB7C /* rowhit打断次数寄存器 */
#define DDRC_HIS_ROWHIT_NUM_REG         0xB80 /* rowhit命令个数寄存器 */
#define DDRC_HIS_PBR_RANK_NUM_REG       0xB84 /* pbr成功次数寄存器 */
#define DDRC_HIS_PBR_CMD_RANK_NUM_REG       0xB88 /* pbr命令个数寄存器 */
#define DDRC_HIS_AP_NUM_REG             0xB8C /* ap命令个数寄存器 */
#define DDRC_HIS_DFS_NUM_REG            0xB90 /* DFS切频次数寄存器 */
#define DDRC_HIS_CLK1X_NUM_REG          0xBA0 /* 时钟计数寄存器 */
#define DDRC_HIS_RANK_PREALL_NUM_REG    0xBA8 /* preall个数寄存器 */
#define DDRC_HIS_SREF_ERR_NUM_REG       0xBB0 /* sref_err命令个数寄存器 */
#define DDRC_HIS_ID_NM_NUM_REG          0xBB4 /* ID非匹配次数寄存器 */
#define DDRC_HIS_BYACT_NUM_REG          0xBB8 /* bypass activate命令个数寄存器 */
#define DDRC_HIS_ADCONF_NUM_REG         0xBC0 /* 地址冲突命令个数寄存器 */
#define DDRC_HIS_IDCONF_NUM_REG         0xBC4 /* ID冲突命令个数寄存器 */
#define DDRC_HIS_SR_PD_RANK_CNT_REG         0xBC8 /* sr power down时间寄存器(RANKn) */
#define DDRC_HIS_IDLE_PD_RANK_CNT_REG       0xBCC /* idle power down时间寄存器(RANKn) */
#define DDRC_HIS_PD_RANK_CNT_REG            0xBD4 /* power down时间寄存器(RANKn) */
#define DDRC_HIS_PD_ALLRNK_CNT_REG      0xBD8 /* 所有RANK进入power down时间寄存器 */
#define DDRC_HIS_ADPT_PD_STATUS_REG     0xBE8 /* 自适应PD功能状态 */
#define DDRC_HIS_ACT_PD_RANK_CNT_REG    0xBDC /* active power down时间寄存器(RANKn) */
#define DDRC_HIS_ACT_PD_RANK_TIME_CNT_REG   0xBE0 /* active power down分rank统计时间寄存器(RANKn) */
#define DDRC_HIS_ACT_NPD_RANK_CNT_REG   0xBE4 /* active none power down时间寄存器(RANKn) */
#define DDRC_HIS_BG_CHG_NUM_REG         0xBEC /* BG切换次数统计寄存器 */
#define DDRC_HIS_PRE_ACT_CMD_CNT_REG    0xBF0 /* pre active命令个数统计寄存器 */
#define DDRC_HIS_ACT_NPD_RANK_TIME_CNT_REG  0xBF4 /* active none power down分rank统计时间寄存器(RANKn) */
#define DDRC_HIS_PRE_IDLE_RANK_TIME_CNT_REG 0xBF8 /* pre idle分rank统计时间寄存器(RANKn) */
#define DDRC_CURR_STATUS_REG            0xC00 /* DDRC_CURR_STATUS是DDRC状态寄存器。 */
#define DDRC_CURR_FUNC0_REG             0xC04 /* DDRC_CURR_FUNC0是DDRC FUNC模块状态寄存器。 */
#define DDRC_CURR_FUNC1_REG             0xC08 /* DDRC_CURR_FUNC1是DDRC FUNC模块状态寄存器。 */
#define DDRC_CURR_FUNC2_REG             0xC0C /* DDRC_CURR_FUNC2是DDRC FUNC模块状态寄存器。 */
#define DDRC_CURR_EXECST0_REG           0xC10 /* DDRC_CURR_EXECST0是DDRC命令状态机状态。 */
#define DDRC_CURR_EXECST1_REG           0xC14 /* DDRC_CURR_EXECST1是DDRC命令状态机状态。 */
#define DDRC_CURR_EXECST2_REG           0xC18 /* DDRC_CURR_EXECST2是DDRC命令状态机状态。 */
#define DDRC_CURR_EXECST3_REG           0xC1C /* DDRC_CURR_EXECST3是DDRC命令状态机状态。 */
#define DDRC_CURR_WGFIFOST_REG          0xC20 /* DDRC_CURR_WGFIFOST是DDRC写FIFO空满状态寄存器。 */
#define DDRC_FUNC_STAT0_REG             0xC24 /* DDRC_FUNC_STAT0是fun的握手状态寄存器 */
#define DDRC_FUNC_STAT1_REG             0xC28 /* DDRC_FUNC_STAT1是fun的状态寄存器1 */
#define DDRC_FUNC_STAT2_REG             0xC2C /* DDRC_FUNC_STAT2是状态寄存器2 */
#define DDRC_FUNC_STAT3_REG             0xC30 /* DDRC_FUNC_STAT3是fun状态寄存器3 */
#define DDRC_FUNC_STAT4_REG             0xC34 /* DDRC_FUNC_STAT4是fun的握手状态寄存器 */
#define DDRC_FUNC_STAT5_REG             0xC38 /* DDRC_FUNC_STAT5是fun的子模块状态机寄存器 */
#define DDRC_FUNC_STAT_RNK_SEL_REG      0xC3C /* DDRC_FUNC_STAT_RNK_SEL是RANK状态选择配置寄存器 */
#define DDRC_DMC_STAT7_REG              0xC40 /* DDRC_DMC_STAT7是主通路模块状态机寄存器 */
#define DDRC_REC_STAT0_REG              0xC44 /* alert_n active count */
#define DDRC_TEST_RTL_CFG0_REG          0xC48 /* DDRC_TEST_RTL_CFG0是DDRC RTL参数信息寄存器0 */
#define DDRC_ASREF_PRD0_REG                 0xC4C /* DDRC_ASREF_PRD0是记录自适应自动自刷新功能所需当前自动自刷新周期寄存器0 */
#define DDRC_ASREF_PRD1_REG                 0xC50 /* DDRC_ASREF_PRD0是记录自适应自动自刷新功能所需当前自动自刷新周期寄存器1 */
#define DDRC_RH_RAACNT_STAT0_REG            0xC54 /* DDRC_RH_RAACNT_STAT0是记录DDR5 RH模块RAA计数器状态寄存器0 */
#define DDRC_RH_RAACNT_STAT1_REG        0xC58 /* DDRC_RH_RAACNT_STAT1是记录DDR5 RH模块RAA计数器状态寄存器0 */
#define DDRC_RH_RAACNT_STAT2_REG        0xC5C /* DDRC_RH_RAACNT_STAT2是记录DDR5 RH模块RAA计数器状态寄存器0 */
#define DDRC_RH_RAACNT_STAT3_REG        0xC60 /* DDRC_RH_RAACNT_STAT3是记录DDR5 RH模块RAA计数器状态寄存器0 */
#define DDRC_OSC_COUNT0_0_REG           0xC64 /* DDRC_OSC_COUNT0是rank0 Oscillator回读的值及基准寄存器的值。 */
#define DDRC_OSC_COUNT0_1_REG           0xC68 /* DDRC_OSC_COUNT0是rank1 Oscillator回读的值及基准寄存器的值。 */
#define DDRC_OSC_COUNT0_2_REG           0xC6C /* DDRC_OSC_COUNT0是rank2 Oscillator回读的值及基准寄存器的值。 */
#define DDRC_OSC_COUNT0_3_REG           0xC70 /* DDRC_OSC_COUNT0是rank3 Oscillator回读的值及基准寄存器的值。 */
#define DDRC_OSC_COUNT1_0_REG           0xC74 /* DDRC_OSC_COUNT1是rank0 Oscillator回读的值及基准寄存器的值。 */
#define DDRC_OSC_COUNT1_1_REG           0xC78 /* DDRC_OSC_COUNT1是rank1 Oscillator回读的值及基准寄存器的值。 */
#define DDRC_OSC_COUNT1_2_REG           0xC7C /* DDRC_OSC_COUNT1是rank2 Oscillator回读的值及基准寄存器的值。 */
#define DDRC_OSC_COUNT1_3_REG           0xC80 /* DDRC_OSC_COUNT1是rank3 Oscillator回读的值及基准寄存器的值。 */
#define DDRC_OSC_COUNT2_0_REG           0xC84 /* DDRC_OSC_COUNT2是rank0 X8器件场景高byte器件Oscillator回读的值及基准寄存器的值。 */
#define DDRC_OSC_COUNT2_1_REG           0xC88 /* DDRC_OSC_COUNT2是rank1 X8器件场景高byte器件Oscillator回读的值及基准寄存器的值。 */
#define DDRC_OSC_COUNT2_2_REG           0xC8C /* DDRC_OSC_COUNT2是rank2 X8器件场景高byte器件Oscillator回读的值及基准寄存器的值。 */
#define DDRC_OSC_COUNT2_3_REG           0xC90 /* DDRC_OSC_COUNT2是rank3 X8器件场景高byte器件Oscillator回读的值及基准寄存器的值。 */
#define DDRC_OSC_COUNT3_0_REG           0xC94 /* DDRC_OSC_COUNT3是rank0 X8器件场景高byte器件Oscillator回读的值及基准寄存器的值。 */
#define DDRC_OSC_COUNT3_1_REG           0xC98 /* DDRC_OSC_COUNT3是rank1 X8器件场景高byte器件Oscillator回读的值及基准寄存器的值。 */
#define DDRC_OSC_COUNT3_2_REG           0xC9C /* DDRC_OSC_COUNT3是rank2 X8器件场景高byte器件Oscillator回读的值及基准寄存器的值。 */
#define DDRC_OSC_COUNT3_3_REG           0xCA0 /* DDRC_OSC_COUNT3是rank3 X8器件场景高byte器件Oscillator回读的值及基准寄存器的值。 */
#define DDRC_OSC_BASE_RD_0_REG          0xCA4 /* DDRC_OSC_BASE_Rd是rank0 oscillator的base读取寄存器 */
#define DDRC_OSC_BASE_RD_1_REG          0xCA8 /* DDRC_OSC_BASE_Rd是rank1 oscillator的base读取寄存器 */
#define DDRC_OSC_BASE_RD_2_REG          0xCAC /* DDRC_OSC_BASE_Rd是rank2 oscillator的base读取寄存器 */
#define DDRC_OSC_BASE_RD_3_REG          0xCB0 /* DDRC_OSC_BASE_Rd是rank3 oscillator的base读取寄存器 */
#define DDRC_OSC_BASE_RD1_0_REG         0xCB4 /* DDRC_OSC_BASE_RD1 rank0 X8器件场景高byte器件oscillator的base读取寄存器 */
#define DDRC_OSC_BASE_RD1_1_REG         0xCB8 /* DDRC_OSC_BASE_RD1 rank1 X8器件场景高byte器件oscillator的base读取寄存器 */
#define DDRC_OSC_BASE_RD1_2_REG         0xCBC /* DDRC_OSC_BASE_RD1 rank2 X8器件场景高byte器件oscillator的base读取寄存器 */
#define DDRC_OSC_BASE_RD1_3_REG         0xCC0 /* DDRC_OSC_BASE_RD1 rank3 X8器件场景高byte器件oscillator的base读取寄存器 */
#define DDRC_OPENPAGE_TIME_REG          0xCC4 /* DDRC_OPEN_TIME是经ADPT后的openpage_time时间。 */
#define DDRC_GRP_STAT_REG               0xCC8 /* group状态信息 */
#define DDRC_HIS_CLK_OFF_REG            0xCCC /* 时钟停止寄存器 */
#define DDRC_HIS_GATE_CLK0_REG          0xCD0 /* 门控生效寄存器0 */
#define DDRC_HIS_GATE_CLK1_REG          0xCD4 /* 门控生效寄存器1 */
#define DDRC_HIS_GATE_CLK2_REG          0xCD8 /* 门控生效寄存器2 */
#define DDRC_HIS_GATE_CLK3_REG          0xCDC /* 门控生效寄存器3 */
#define DDRC_HIS_QUECMD_NUM0_REG        0xCE0 /* queue命令个数寄存器0 */
#define DDRC_HIS_QUECMD_NUM1_REG        0xCE4 /* queue命令个数寄存器1 */
#define DDRC_HIS_QUECMD_NUM2_REG        0xCE8 /* queue命令个数寄存器2 */
#define DDRC_HIS_QUECMD_NUM3_REG        0xCEC /* queue命令个数寄存器3 */
#define DDRC_HIS_EC1_REG                0xCF0 /* EC寄存器1 */
#define DDRC_HIS_EC0_REG                0xCF4 /* EC寄存器0 */
#define DDRC_HIS_FSP_STATE_REG          0xCF8 /* FSP状态寄存器 */
#define DDRC_HIS_BP_STATE_REG           0xCFC /* 反压状态寄存器 */
#define DDRC_HIS_WRDATA_OVER_REG        0xD00 /* 写数据/响应收全状态寄存器 */
#define DDRC_HIS_ADDR_FIND_H_REG        0xD04 /* 需要寻找的系统地址高位 */
#define DDRC_HIS_ADDR_FIND_L_REG        0xD08 /* 需要寻找的系统地址低位 */
#define DDRC_HIS_CMD_CONF3_REG          0xD14 /* 命令冲突寄存器3 */
#define DDRC_HIS_CMD_CONF2_REG          0xD18 /* 命令冲突寄存器2 */
#define DDRC_HIS_ADDR_CONF1_REG         0xD1C /* 地址冲突寄存器1 */
#define DDRC_HIS_ADDR_CONF0_REG         0xD20 /* 地址冲突寄存器0 */
#define DDRC_HIS_SREF_ERR_CMD2_REG      0xD24 /* sref出错命令信息寄存器2 */
#define DDRC_HIS_SREF_ERR_CMD1_REG      0xD28 /* sref出错命令信息寄存器1 */
#define DDRC_HIS_SREF_ERR_CMD0_REG      0xD2C /* sref出错命令信息寄存器0 */
#define DDRC_HIS_CAS_SYNC_REG           0xD30 /* cas同步状态寄存器 */
#define DDRC_PERF_STAT_MODE_REG         0xD34 /* DDRC_PERF_STAT_MODE是perf_event统计相关的中断长度寄存器 */
#define DDRC_PERF_EVENT_INI_VALUE_0_REG 0xD38 /* DDRC_*_INI_VALUE为perf_event中断统计开始时的初始值寄存器 */
#define DDRC_PERF_EVENT_INI_VALUE_1_REG 0xD3C /* DDRC_*_INI_VALUE为perf_event中断统计开始时的初始值寄存器 */
#define DDRC_PERF_EVENT_INI_VALUE_2_REG 0xD40 /* DDRC_*_INI_VALUE为perf_event中断统计开始时的初始值寄存器 */
#define DDRC_PERF_EVENT_INI_VALUE_3_REG 0xD44 /* DDRC_*_INI_VALUE为perf_event中断统计开始时的初始值寄存器 */
#define DDRC_PERF_EVENT_INI_VALUE_4_REG 0xD48 /* DDRC_*_INI_VALUE为perf_event中断统计开始时的初始值寄存器 */
#define DDRC_PERF_EVENT_INI_VALUE_5_REG 0xD4C /* DDRC_*_INI_VALUE为perf_event中断统计开始时的初始值寄存器 */
#define DDRC_PERF_EVENT_INI_VALUE_6_REG 0xD50 /* DDRC_*_INI_VALUE为perf_event中断统计开始时的初始值寄存器 */
#define DDRC_PERF_EVENT_INI_VALUE_7_REG 0xD54 /* DDRC_*_INI_VALUE为perf_event中断统计开始时的初始值寄存器 */
#define DDRC_CFG_PRI_REG                0xD68 /* DDRC_TIMEOUT_ADPT_VALUE_CFG为读写命令的timeout和adpt配置寄存器 */
#define DDRC_CFG_TO_ADPT_REG            0xD6C /* DDRC_TIMEOUT_ADPT_PRI_CFG为TIMEOUT和ADPT读写命令配置寄存器 */
#define DDRC_TO_ADPT_MUX_REG            0xD70 /* DDRC_TO_ADPT_MUX为TIMEOUT/ADPT选择QOS还是MPAM ID的寄存器 */
#define DDRC_CFG_TO_ADPT_O_REG              0xD74 /* DDRC_TIMEOUT_ADPT_PRI_CFG为TIMEOUT和ADPT读写命令寄存器 */
#define DDRC_CFG_VERSION_REG            0xD84 /* DMC版本寄存器 */
#define DDRC_CFG_VERSION1_REG           0xD88 /* DMC版本寄存器1 */
#define DDRC_MAGIC_WORD_REG             0xD8C /* magic word寄存器 */
#define DDRC_CFG_RES0_REG               0xD90 /* DMC保留寄存器0。 */
#define DDRC_CFG_RES1_REG               0xD94 /* DMC保留寄存器1。 */
#define DDRC_CFG_RES2_REG               0xD98 /* DMC保留寄存器2。 */
#define DDRC_CFG_RES3_REG               0xD9C /* DMC保留寄存器3。 */
#define DDRC_CFG_RES4_REG               0xDA0 /* DMC保留寄存器4。 */
#define DDRC_CFG_RES5_REG               0xDA4 /* DMC保留寄存器5。 */
#define DDRC_CFG_RES6_REG               0xDA8 /* DMC保留寄存器6。 */
#define DDRC_CFG_RES7_REG               0xDAC /* DMC保留寄存器7。 */
#define DDRC_HIS_TBL_OPEN_REG           0xDB0 /* bank table是否为open状态寄存器 */
#define DDRC_HIS_TBL_RBB_0_REG          0xDB4 /* bank open对应的rbb信息寄存器 */
#define DDRC_HIS_TBL_RBB_1_REG          0xDB8 /* bank open对应的rbb信息寄存器 */
#define DDRC_HIS_TBL_RBB_2_REG          0xDBC /* bank open对应的rbb信息寄存器 */
#define DDRC_HIS_TBL_RBB_3_REG          0xDC0 /* bank open对应的rbb信息寄存器 */
#define DDRC_HIS_TBL_RBB_4_REG          0xDC4 /* bank open对应的rbb信息寄存器 */
#define DDRC_HIS_TBL_RBB_5_REG          0xDC8 /* bank open对应的rbb信息寄存器 */
#define DDRC_HIS_TBL_RBB_6_REG          0xDCC /* bank open对应的rbb信息寄存器 */
#define DDRC_HIS_TBL_RBB_7_REG          0xDD0 /* bank open对应的rbb信息寄存器 */
#define DDRC_HIS_LECC_STATE_REG         0xDE0 /* link eccDFX状态寄存器 */
#define DDRC_HIS_LECC_ERR_HADDR_REG     0xDE4 /* link ecc出错地址的高7bit */
#define DDRC_HIS_LECC_ERR_ADDR_REG      0xDE8 /* link ecc出错地址的低32bit */
#define DDRC_HIS_SLT_HDVALID_REG        0xDEC /* SLOT中写数据是否收全寄存器 */
#define DDRC_HIS_SLT_LDVALID_REG        0xDF0 /* SLOT中写数据是否收全寄存器 */
#define DDRC_HIS_CMD_HEVALID_REG        0xDF4 /* 加解扰命令是否有效寄存器 */
#define DDRC_HIS_CMD_LEVALID_REG        0xDF8 /* 加解扰命令是否有效寄存器 */
#define DDRC_PERF_EVENT_CNT_L_0_REG     0xE00 /* 性能事件计数器低位部分 */
#define DDRC_PERF_EVENT_CNT_L_1_REG     0xE08 /* 性能事件计数器低位部分 */
#define DDRC_PERF_EVENT_CNT_L_2_REG     0xE10 /* 性能事件计数器低位部分 */
#define DDRC_PERF_EVENT_CNT_L_3_REG     0xE18 /* 性能事件计数器低位部分 */
#define DDRC_PERF_EVENT_CNT_L_4_REG     0xE20 /* 性能事件计数器低位部分 */
#define DDRC_PERF_EVENT_CNT_L_5_REG     0xE28 /* 性能事件计数器低位部分 */
#define DDRC_PERF_EVENT_CNT_L_6_REG     0xE30 /* 性能事件计数器低位部分 */
#define DDRC_PERF_EVENT_CNT_L_7_REG     0xE38 /* 性能事件计数器低位部分 */
#define DDRC_PERF_EVENT_CNT_H_0_REG     0xE04 /* 性能事件计数器高位部分 */
#define DDRC_PERF_EVENT_CNT_H_1_REG     0xE0C /* 性能事件计数器高位部分 */
#define DDRC_PERF_EVENT_CNT_H_2_REG     0xE14 /* 性能事件计数器高位部分 */
#define DDRC_PERF_EVENT_CNT_H_3_REG     0xE1C /* 性能事件计数器高位部分 */
#define DDRC_PERF_EVENT_CNT_H_4_REG     0xE24 /* 性能事件计数器高位部分 */
#define DDRC_PERF_EVENT_CNT_H_5_REG     0xE2C /* 性能事件计数器高位部分 */
#define DDRC_PERF_EVENT_CNT_H_6_REG     0xE34 /* 性能事件计数器高位部分 */
#define DDRC_PERF_EVENT_CNT_H_7_REG     0xE3C /* 性能事件计数器高位部分 */
#define DDRC_PERF_EVENT_ENABLE_REG      0xE70 /* 性能计数器开关 */
#define DDRC_PERF_EVENT_TYPE_0_REG      0xE74 /* 性能计数器类型 */
#define DDRC_PERF_EVENT_TYPE_1_REG      0xE78 /* 性能计数器类型 */
#define DDRC_PERF_EVENT_TYPE_2_REG      0xE7C /* 性能计数器类型 */
#define DDRC_PERF_EVENT_TYPE_3_REG      0xE80 /* 性能计数器类型 */
#define DDRC_PERF_EVENT_TYPE_4_REG      0xE84 /* 性能计数器类型 */
#define DDRC_PERF_EVENT_TYPE_5_REG      0xE88 /* 性能计数器类型 */
#define DDRC_PERF_EVENT_TYPE_6_REG      0xE8C /* 性能计数器类型 */
#define DDRC_PERF_EVENT_TYPE_7_REG      0xE90 /* 性能计数器类型 */
#define DDRC_PERF_ALL_EVENT_ENABLE_REG  0xEA0 /* 性能计数器总开关 */
#define DDRC_HIS_RVLD_NHIT_REG          0xEA4 /* DDRC_HIS_RVLD_NHIT是读返回数据未hit信息寄存器 */
#define DDRC_HIS_PAR_ERR_RDATA_0_REG    0xEAC /* DDRC_HIS_PAR_ERR_RDATA是read parity的错误数据 */
#define DDRC_HIS_PAR_ERR_RDATA_1_REG    0xEB0 /* DDRC_HIS_PAR_ERR_RDATA是read parity的错误数据 */
#define DDRC_HIS_PAR_ERR_RDATA_2_REG    0xEB4 /* DDRC_HIS_PAR_ERR_RDATA是read parity的错误数据 */
#define DDRC_HIS_PAR_ERR_RDATA_3_REG    0xEB8 /* DDRC_HIS_PAR_ERR_RDATA是read parity的错误数据 */
#define DDRC_HIS_PAR_ERR_RDATA_4_REG    0xEBC /* DDRC_HIS_PAR_ERR_RDATA是read parity的错误数据 */
#define DDRC_HIS_PAR_ERR_RDATA_5_REG    0xEC0 /* DDRC_HIS_PAR_ERR_RDATA是read parity的错误数据 */
#define DDRC_HIS_PAR_ERR_RDATA_6_REG    0xEC4 /* DDRC_HIS_PAR_ERR_RDATA是read parity的错误数据 */
#define DDRC_HIS_PAR_ERR_RDATA_7_REG    0xEC8 /* DDRC_HIS_PAR_ERR_RDATA是read parity的错误数据 */
#define DDRC_HIS_PAR_ERR_RDATA_8_REG    0xECC /* DDRC_HIS_PAR_ERR_RDATA是read parity的错误数据 */
#define DDRC_HIS_PAR_ERR_RDATA_9_REG    0xED0 /* DDRC_HIS_PAR_ERR_RDATA是read parity的错误数据 */
#define DDRC_HIS_PAR_ERR_PAR_REG        0xED4 /* DDRC_HIS_PAR_ERR_RDATA1是read parity的错误数据 */
#define DDRC_CTRL_PAR_ERRINJ_REG        0xED8 /* DDRC_CTRL_PAR_ERRINJ是DRAM数据错误注入功能寄存器 */
#define DDRC_HIS_DERR_CNT_REG           0xEDC /* DQ parity校验错误次数统计 */
#define DDRC_LC_DEBUG_INFO_REG          0xEE0 /* LC debug信息 */
#define DDRC_SRAM_ERR_ADDR3_REG             0xEE4 /* DDRC_SRAM_ERR_ADDR3为SRAM出错时的地址信息 */
#define DDRC_SRAM_ERR_ADDR4_REG             0xEE8 /* DDRC_SRAM_ERR_ADDR4为SRAM出错时的地址信息 */
#define DDRC_CFG_SNAPSHOT_REG               0xEEC /* DDR性能统计快照功能。 */

#endif // __DMC_REG_OPE2_REG_OFFSET_H__
