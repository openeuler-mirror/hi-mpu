// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver REGs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __DMC_TREG_REG_OFFSET_H__
#define __DMC_TREG_REG_OFFSET_H__

/* DMC_TREG Base address of Module's Register */
#define DMC_TREG_BASE                       (0x38000)

/******************************************************************************/
/*                      DMC_TREG Registers' Definitions                            */
/******************************************************************************/

#define DDRC_CFG_TOPMODE_REG               0x0   /* DDRC_CFG_TOPMODE是DDR顶层模式配置寄存器 */
#define DDRC_CFG_RNKVOL_REG                0x10  /* DDRC_CFG_RNKVOL是DDRC控制的每个RANK的DDR容量配置寄存器。 */
#define DDRC_CFG_MDDRC_VOL_REG             0x14  /* DDRC_CFG_MDDRC_VOL配置为当前MDDRC下单通道的容量信息。 */
#define DDRC_CTRL_MTEST_REG                0x1C  /* DDRC软件配置EXMBIST启动寄存器。 */
#define DDRC_CFG_EXMBIST_CMD_REG           0x20  /* EXMBIST模块的命令配置寄存器。 */
#define DDRC_CFG_EXMBIST_DAT_REG           0x24  /* DDRC_CFG_EXMBIST_DAT模块的数据DIN数据配置寄存器。 */
#define DDRC_CFG_MBIST_REG                 0x28  /* MBIST的rank配置寄存器。 */
#define DDRC_CFG_EXMBIST_CLK_MODE_REG      0x2C  /* EXMBIST时钟模式设置 */
#define DDRC_HIS_EXMBIST_DOUT_REG          0x30  /* EXMBIST模块的输出寄存器。 */
#define DDRC_HIS_EXMBIST_STATUS_REG        0x34  /* EXMBIST模块的状态寄存器。 */
#define DDRC_EXMBIST_DFX_REG               0x38  /* EXMBIST模块的DFX寄存器 */
#define DDRC_CFG_EXMBIST_PAYLOAD_REG       0x3C  /* EXMBIST模块的PAYLOAD配置寄存器。 */
#define DDRC_TEST_RAM_TMOD_REG             0x40  /* DDRC_TEST_TMOD是DDR 中RAM的测试模式配置寄存器 */
#define DDRC_TEST_RAM_TMOD_ST_REG          0x44  /* DDRC_TEST_TMOD是DDR 中RAM的测试模式状态寄存器 */
#define DDRC_TEST_RAM_TMOD1_REG            0x48  /* DDRC_TEST_TMOD是DDR 中RAM的测试模式配置寄存器 */
#define DDRC_TEST_RAM_TMOD_ST1_REG         0x4C  /* DDRC_TEST_TMOD是DDR 中RAM的测试模式状态寄存器 */
#define DDRC_EXMBIST_RINT_REG              0x50  /* EXMBIST原始中断寄存器 */
#define DDRC_EXMBIST_MASK_REG              0x54  /* EXMBIST原始中断寄存器 */
#define DDRC_EXMBIST_INTSTS_REG            0x58  /* EXMBIST中断状态寄存器 */
#define DDRC_EXMBIST_ADDR_REG              0x5C  /* EXMBIST地址配置寄存器 */
#define DDRC_CFG_MATRIX_REG                0x80  /* 是地址译码矩阵配置 */
#define DDRC_CFG_MATRIX_MID_WINDOW_0_REG   0x84  /* 地址译码矩阵Matrix0的第一段MID窗口 */
#define DDRC_CFG_MATRIX_BIT_REG            0x88  /* 译码矩阵的通道、Rank、Bank配置 */
#define DDRC_CFG_MATRIX_MID_WINDOW_1_REG   0x8C  /* 地址译码矩阵Matrix0的第二段MID窗口 */
#define DDRC_CFG_MATRIX_BIT_O_REG          0x90  /* 译码矩阵的通道、Rank、Bank配置 */
#define DDRC_CFG_FIFO_STATUS_REG           0x94  /* FIFO状态查询寄存器 */
#define DDRC_CFG_TREG_CLK_ON_REG           0x98  /* DMC_TREG_CTRL模块的时钟门控配置 */
#define DDRC_DMC_BW_CFG_REG                0xA0
#define DDRC_DMC_BW_LVL0_MOD0_REG          0xA4
#define DDRC_DMC_BW_LVL1_MOD0_REG          0xA8
#define DDRC_DMC_BW_LVL2_MOD0_REG          0xAC
#define DDRC_DMC_BW_LVL0_MOD1_REG          0xB0
#define DDRC_DMC_BW_LVL1_MOD1_REG          0xB4
#define DDRC_DMC_BW_LVL2_MOD1_REG          0xB8
#define DDRC_DMC_BW_MOD_TH_REG             0xBC
#define DDRC_CFG_OLMBIST_REG               0xC0  /* DDRC_CFG_OLMBIST是OLMBIST的配置寄存器 */
#define DDRC_CFG_OLMBIST_DOUT_REG          0xC4  /* DDRC_CFG_OLMBIST_DOUT是OLMBIST模块的数据DOUT寄存器 */
#define DDRC_CFG_OLMBIST_CMD_REG           0xC8  /* OLMBIST模块的命令配置寄存器。 */
#define DDRC_CFG_OLMBIST_DAT_REG           0xCC  /* DDRC_CFG_OLMBIST_DAT模块的数据DIN数据配置寄存器。 */
#define DDRC_HIS_OLMBIST_STATUS_REG        0xD0  /* OLMBIST模块的状态寄存器。 */
#define DDRC_OLMBIST_INTMSK_REG            0xD4  /* OLMBIST中断屏蔽寄存器 */
#define DDRC_OLMBIST_RINT_REG              0xD8  /* OLMBIST原始中断寄存器 */
#define DDRC_OLMBIST_INT_STATUS_REG        0xDC  /* OLMBIST中断状态寄存器 */
#define DDRC_CFG_INI_INF_REG               0xE0  /* DDR初始化过程中有系统访问寄存器 */
#define DDRC_IDMC_BW_LVL2_MOD0_REG         0xE4
#define DDRC_IDMC_BW_LVL2_MOD1_REG         0xE8
#define DDRC_DMC_BW_INFO0_REG              0x100 /* BW模块dfx寄存器 */
#define DDRC_DMC_BW_INFO1_REG              0x104 /* BW模块dfx寄存器 */
#define DDRC_DMC_BW_INFO2_REG              0x108 /* BW模块dfx寄存器 */
#define DDRC_DMC_BW_INFO3_REG              0x10C /* BW模块dfx寄存器 */
#define DDRC_DMC_BW_INFO4_REG              0x110 /* BW模块dfx寄存器 */
#define DDRC_INTSTS_STA_REG                0x114 /* DDRC中断汇聚状态寄存器 */
#define DDRC_DMC_W1_PULSE_REG              0x120 /* DDRC写1脉冲寄存器 */
#define DDRC_CFG_ADDR_EMPTY_REG            0x124 /* DDRC_CFG_ADDR_EMPTY_HOLE为地址空洞地址范围配置寄存器 */
#define DDRC_HIS_EMPTY_HADDR_REG           0x128 /* DDRC_CFG_ADDR_EMPTY_STA0为出现地址空洞时记录的系统地址的32bit以上的地址 */
#define DDRC_HIS_EMPTY_LADDR_REG           0x12C /* DDRC_CFG_ADDR_EMPTY_STA0为出现地址空洞时记录的系统地址的低32bit */
#define DDRC_HIS_EMPTY_INF0_REG            0x130 /* DDRC_HIS_EMPTY_INF0为出现地址空洞时记录的id和命令类型信息 */
#define DDRC_HIS_EMPTY_INF1_REG            0x134 /* DDRC_HIS_EMPTY_INF1为出现地址空洞时记录的MID信息 */
#define DDRC_DMC_DIS_RANK_INF_REG          0x13C /* DDRC_DMC_DIS_RANK_INF是DMC的disable RANK相关寄存器 */
#define DDRC_DMC_WRDATA_INFO_DXF_REG       0x144 /* 写数据相关信息DFX */
#define DDRC_HIS_FIND_ADD_H_REG            0x148 /* 配置地址，待寻找MDDRC有没有收到过此地址的命令，高位 */
#define DDRC_HIS_FIND_ADD_L_REG            0x14C /* 配置地址，待寻找MDDRC有没有收到过此地址的命令，低位 */
#define DDRC_HIS_IFCMD_INF0_REG            0x150 /* 接口第一次命令信息寄存器0是接口命令地址的低32bit */
#define DDRC_HIS_IFCMD_INF1_REG            0x154 /* 接口第一次命令信息寄存器1是接口命令地址的低32bit以外的地址位段 */
#define DDRC_HIS_IFCMD_INF2_REG            0x158 /* 接口第一次命令信息寄存器2是端口命令信息中的MID信息 */
#define DDRC_HIS_IFCMD_INF3_REG            0x15C /* 接口第一次命令信息寄存器3是端口命令信息中的ID信息 */
#define DDRC_HIS_IFCMD_INF4_REG            0x160 /* 接口命令信息寄存器4是除了地址和id/mid之外的其它接口命令信息 */
#define DDRC_ARER_TOP_INT_CLR_REG          0x164 /* arer中断清除寄存器 */
#define DDRC_RMW_BUF_CTRL_REG              0x168 /* rmw控制存器 */
#define DDRC_RMW_BUF_QUE_STAT_REG          0x16C /* rmw队列状态寄存器 */
#define DDRC_RMW2DMC_RD_STAT_REG           0x170 /* rmw读命令计数器 */
#define DDRC_RMW2DMC_WR_STAT_REG           0x174 /* rmw写命令计数器 */
#define DDRC_RMW2DMC_MRW_STAT_REG          0x178 /* rmw读改写命令计数器 */
#define DDRC_RMW_SRAM_ERR_ADDR_REG         0x17C /* rmw的sram的ecc错误地址 */
#define DDRC_RMW_BUF_ERR_CLR_REG           0x180 /* rmw控制存器 */
#define IECC_CFG_ADDR_EXP_REG              0x184 /* IECC地址膨胀相关配置寄存器 */
#define DDRC_ZQ_INTLV_PRD_REG              0x188 /* zq_intlv的计时周期 */
#define DDRC_FUNC_ITF_STAT_REG             0x18C /* 功能接口状态 */
#define DDRC_FUNC_ITF_CTRL_REG             0x190 /* 功能接口配置寄存器 */
#define IECC_SPACE_END_BOUNDARY_REG        0x194 /* IECC空间上边界寄存器 */
#define IECC_SPACE_START_BOUNDARY_REG      0x198 /* IECC空间下边界寄存器 */
#define DMC_INT_LVL_CFG0_REG               0x1C0 /* DMC模块中断上报等级设置寄存器0 */
#define DMC_INT_LVL_CFG1_REG               0x1C4 /* DMC模块中断上报等级设置寄存器1 */
#define RASC_INT_LVL_CFG_REG               0x1C8 /* RASC模块中断上报等级设置寄存器 */
#define IECC_INT_LVL_CFG_REG               0x1CC /* IECC模块中断上报等级设置寄存器 */
#define TOP_INT_LVL_CFG_REG                0x1D0 /* TOP模块中断上报等级设置寄存器 */
#define DMC_INT_LVL_CFG0_H_REG               0x1D4 /* DMC模块中断上报设置寄存器0 */
#define DMC_INT_LVL_CFG1_H_REG               0x1D8 /* DMC模块中断上报设置寄存器1 */
#define RASC_INT_LVL_CFG_H_REG               0x1DC /* RASC模块中断上报设置寄存器 */
#define IECC_INT_LVL_CFG_H_REG               0x1E0 /* IECC模块中断上报设置寄存器 */
#define TOP_INT_LVL_CFG_H_REG                0x1E4 /* TOP模块中断上报等级设置寄存器 */
#define DDRC_HIS_TOP_MID_STA_MSK_REG         0x1FC /* 对12组MID统计内容配置进行选择 */
#define DDRC_HIS_TOP_MID_RAN_MAX_REG       0x200 /* MID范围最大值配置寄存器 */
#define DDRC_HIS_TOP_MID_RAN_MIN_REG       0x204 /* MID范围最小值配置寄存器 */
#define DDRC_HIS_TOP_MID_RAN_SEL_REG       0x208 /* 对12组MID范围配置进行选择 */
#define DDRC_HIS_TOP_MID_EN_CLR_REG        0x20C /* MID流量/latency统计使能和清零寄存器 */
#define DDRC_HIS_TOP_MID_FLUX_MODE_PRD_REG 0x210 /* MID流量统计模式和周期寄存器 */
#define DDRC_HIS_TOP_MID_FLUX_CNT_MIN_REG  0x214 /* MID流量/latency计数最小阈值寄存器 */
#define DDRC_HIS_TOP_MID_FLUX_CNT_MAX_REG  0x218 /* MID流量/latency计数最大阈值寄存器 */
#define DDRC_HIS_TOP_MID_FLUX_TH_REG       0x21C /* MID流量计数调频次数寄存器 */
#define DDRC_HIS_TOP_MID_FLUX_SCMAX_REG    0x220 /* MID流量统计SCMAX寄存器 */
#define DDRC_HIS_TOP_MPAM_MAPPING_CFG_REG  0x224 /* 映射方式配置寄存器 */
#define DDRC_HIS_TOP_MPAM_MAP_CFG1_REG     0x228 /* MPAM ID映射QOS\ADPT\TO配置寄存器1 */
#define DDRC_HIS_TOP_MPAM_MAP_CFG2_REG     0x22C /* MPAM ID映射QOS\ADPT\TO配置寄存器2 */
#define DDRC_HIS_TOP_MID_STAT_INF_CLR_REG  0x230 /* latency/流量统计结果信息清除寄存器 */
#define DDRC_HIS_TOP_MID_STAT_RES_REG        0x234 /* MID流量/latency统计结果寄存器 */
#define DDRC_HIS_TOP_MID_STAT_LATCMD_REG     0x238 /* MIDlatency命令个数统计结果寄存器 */
#define DDRC_HIS_TOP_MID_STAT_LATALL_REG     0x23C /* MID总latency统计结果寄存器 */
#define DDRC_HIS_TOP_MID_STA_MSK_O_REG       0x240 /* 对12组MID统计内容配置进行选择 */
#define DDRC_HIS_TOP_MID_RAN_MAX_O_REG       0x244 /* MID范围最大值配置寄存器 */
#define DDRC_HIS_TOP_MID_RAN_MIN_O_REG       0x248 /* MID范围最小值配置寄存器 */
#define DDRC_HIS_TOP_MID_RAN_SEL_O_REG       0x24C /* 对12组MID范围配置进行选择 */
#define DDRC_HIS_TOP_MID_FLUX_MODE_PRD_O_REG 0x250 /* MID流量统计模式和周期寄存器 */
#define DDRC_HIS_TOP_MID_FLUX_CNT_MIN_O_REG  0x254 /* MID流量/latency计数最小阈值寄存器 */
#define DDRC_HIS_TOP_MID_FLUX_CNT_MAX_O_REG  0x258 /* MID流量/latency计数最大阈值寄存器 */
#define DDRC_HIS_TOP_MID_FLUX_TH_O_REG       0x25C /* MID流量计数调频次数寄存器 */
#define DDRC_HIS_TOP_MID_FLUX_SCMAX_O_REG    0x260 /* MID流量统计SCMAX寄存器 */
#define DDRC_HIS_TOP_MPAM_MAPPING_CFG_O_REG  0x264 /* 映射方式配置寄存器 */
#define DDRC_HIS_TOP_MPAM_MAP_CFG1_O_REG     0x268 /* MPAM ID映射QOS\ADPT\TO配置寄存器1 */
#define DDRC_HIS_TOP_MPAM_MAP_CFG2_O_REG     0x26C /* MPAM ID映射QOS\ADPT\TO配置寄存器2 */
#define DDRC_HIS_TOP_STAT_DFX_SEL_REG        0x270 /* MPAM/MID统计配置选择寄存器 */
#define DDRC_HIS_TOP_MPAM_MAP_CFG3_REG       0x2CC /* MPAM ID映射QOS\ADPT\TO配置寄存器3 */
#define PTRC_START_REG                       0x2D0 /* PTRC功能启动 */
#define PTRC_STOP_REG                        0x2D4 /* PTRC功能停止 */
#define PTRC_CTRL0_REG                       0x2D8 /* PTRC功能控制0 */
#define PTRC_CTRL1_REG                       0x2DC /* PTRC功能控制1 */
#define PTRC_REC0_REG                        0x2E0 /* PTRC功能记录配置0 */
#define PTRC_REC1_REG                        0x2E4 /* PTRC功能记录配置1 */
#define PTRC_REC2_REG                        0x2E8 /* PTRC功能记录配置2 */
#define PTRC_REC3_REG                        0x2EC /* PTRC功能记录配置3 */
#define PTRC_FILTER0_REG                     0x2F0 /* PTRC功能监控过滤0 */
#define PTRC_FILTER1_REG                     0x2F4 /* PTRC功能监控过滤1 */
#define PTRC_FILTER2_REG                     0x2F8 /* PTRC功能监控过滤2 */
#define PTRC_FILTER3_0_REG                   0x2FC /* PTRC功能监控过滤3 */
#define PTRC_FILTER3_1_REG                   0x300 /* PTRC功能监控过滤3 */
#define PTRC_FILTER3_2_REG                   0x304 /* PTRC功能监控过滤3 */
#define PTRC_FILTER3_3_REG                   0x308 /* PTRC功能监控过滤3 */
#define PTRC_FILTER3_4_REG                   0x30C /* PTRC功能监控过滤3 */
#define PTRC_FILTER3_5_REG                   0x310 /* PTRC功能监控过滤3 */
#define PTRC_FILTER3_6_REG                   0x314 /* PTRC功能监控过滤3 */
#define PTRC_FILTER3_7_REG                   0x318 /* PTRC功能监控过滤3 */
#define PTRC_FREQ_REG                        0x31C /* PTRC功能时钟频率记录 */
#define PTRC_INTR_CTRL_REG                   0x320 /* PTRC功能中断控制 */
#define PTRC_INTR_CLR_REG                    0x324 /* PTRC功能中断清除制 */
#define PTRC_INTR_STATUS_REG                 0x328 /* PTRC功能中断状态 */
#define PTRC_STAT0_REG                       0x32C /* PTRC功能统计信息0 */
#define PTRC_STAT1_REG                       0x330 /* PTRC功能统计信息1 */
#define PTRC_STAT2_REG                       0x334 /* PTRC功能统计信息2 */
#define DDRC_HIS_TOP_CPS_LEN_RNG0_REG        0x400 /* 压缩长度范围寄存器0 */
#define DDRC_HIS_TOP_CPS_LEN_RNG1_REG        0x404 /* 压缩长度范围寄存器1 */
#define DDRC_HIS_TOP_CPS_MEM_LEN_RNG0_REG    0x410 /* 压缩长度范围寄存器0 */
#define DDRC_HIS_TOP_CPS_MEM_LEN_RNG1_REG    0x414 /* 压缩长度范围寄存器1 */
#define DDRC_HIS_TOP_CPS_MEM_LEN_RNG2_REG    0x418 /* 压缩长度范围寄存器2 */
#define DDRC_HIS_TOP_CPS_MEM_LEN_RNG3_REG    0x41C /* 压缩长度范围寄存器3 */
#define DDRC_HIS_TOP_CPS_MEM_LEN_RNG4_REG    0x420 /* 压缩长度范围寄存器4 */
#define DDRC_HIS_TOP_CPS_MEM_LEN_RNG5_REG    0x424 /* 压缩长度范围寄存器5 */
#define DDRC_HIS_TOP_CPS_CTRL_REG            0x430 /* 压缩控制寄存器 */
#define DDRC_HIS_TOP_CPS_MID_RNG_REG         0x434 /* 压缩mid匹配寄存器 */

#endif // __DMC_TREG_REG_OFFSET_H__
