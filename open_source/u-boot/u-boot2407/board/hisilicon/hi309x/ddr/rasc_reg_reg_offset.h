// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver REGs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __RASC_REG_REG_OFFSET_H__
#define __RASC_REG_REG_OFFSET_H__

/* RASC_REG Base address of Module's Register */
#define RASC_REG_BASE                       (0x35000)

/******************************************************************************/
/*                      RASC_REG Registers' Definitions                            */
/******************************************************************************/

#define RASC_CTRL_MODE_REG                 0x0   /* RASC_CTRL_MODE是RASC工作模式启动寄存器 */
#define RASC_CTRL_ADDDC_REG                0x4   /* RASC_CTRL_VLS是RASC virtual lockstep功能配置寄存器 */
#define RASC_CTRL_PASCRUB_REG              0x8   /* RASC_CTRL_PASCRUB是RASC Patrol Scrub功能配置寄存器 */
#define RASC_CTRL_SPARING_REG              0xC   /* RASC_CTRL_SPARING是RASC Sparing功能配置寄存器 */
#define RASC_CTRL_FLUSH_REG                0x10  /* RASC_CTRL_FLUSH时RASC排空请求寄存器 */
#define RASC_CTRL_FUNNEL_REG               0x18  /* RASC_CTRL_FUNNEL是RASC错误统计漏斗功能寄存器 */
#define RASC_CFG_MODE_REG                  0x20  /* RASC_CFG_MODE是RASC模式配置寄存器 */
#define RASC_CFG_RANKMAP_0_REG             0x30  /* RASC_CFG_RANKMAP是RASC Rank映射寄存器 */
#define RASC_CFG_RANKMAP_1_REG             0x34  /* RASC_CFG_RANKMAP是RASC Rank映射寄存器 */
#define RASC_CFG_CLR_REG                   0x54  /* RASC_CFG_CLR是RASC的错误统计计数器清零配置寄存器 */
#define RASC_CFG_INFO_RNK_REG              0x58  /* RASC_CFG_INFOIDX是RASC的读取基于Rank统计信息配置寄存器 */
#define RASC_CFG_INFO_DEVIDX_REG           0x5C  /* RASC_CFG_INFOIDX是RASC的读取基于device的Rank统计信息配置寄存器 */
#define RASC_CFG_INFO_BNKIDX_REG           0x60  /* RASC_CFG_INFOIDX是RASC的读取Rank统计基于bank的信息配置寄存器 */
#define RASC_CFG_PS_MIN_ADDR_RC_0_REG      0x70  /* RASC_CFG_PS_MIN_ADDR_RC配置最小row/col访问空间寄存器 */
#define RASC_CFG_PS_MIN_ADDR_RC_1_REG      0x74  /* RASC_CFG_PS_MIN_ADDR_RC配置最小row/col访问空间寄存器 */
#define RASC_CFG_PS_MIN_ADDR_RB_0_REG      0x78  /* RASC_CFG_PS_MAX_ADDR_RC配置最小rank/bank访问空间寄存器 */
#define RASC_CFG_PS_MIN_ADDR_RB_1_REG      0x7C  /* RASC_CFG_PS_MAX_ADDR_RC配置最小rank/bank访问空间寄存器 */
#define RASC_CFG_PS_MAX_ADDR_RC_0_REG      0x80  /* RASC_CFG_PS_MAX_ADDR_RC配置最大row/col访问空间寄存器 */
#define RASC_CFG_PS_MAX_ADDR_RC_1_REG      0x84  /* RASC_CFG_PS_MAX_ADDR_RC配置最大row/col访问空间寄存器 */
#define RASC_CFG_PS_MAX_ADDR_RB_0_REG      0x88  /* RASC_CFG_PS_MAX_ADDR_RC配置最大rank/bank访问空间寄存器 */
#define RASC_CFG_PS_MAX_ADDR_RB_1_REG      0x8C  /* RASC_CFG_PS_MAX_ADDR_RC配置最大rank/bank访问空间寄存器 */
#define RASC_CFG_PS_0_REG                  0x90  /* RASC_CFG_PS是RASC的Patrol Scrub命令下发控制寄存器0 */
#define RASC_CFG_PS_1_REG                  0x94  /* RASC_CFG_PS是RASC的Patrol Scrub命令下发控制寄存器1 */
#define RASC_CFG_ADDDC_REGION0_REG         0xA0  /* RASC_CFG_ADDDC_REGIN0是ADDDC第一个错误区域处理配置寄存器 */
#define RASC_CFG_ADDDC_REGION1_0_REG       0xA4  /* RASC_CFG_ADDDC_REGIN1是ADDDC第二个错误区域处理配置寄存器 */
#define RASC_CFG_ADDDC_REGION1_1_REG       0xA8  /* RASC_CFG_ADDDC_REGIN1是ADDDC第二个错误区域处理配置寄存器1 */
#define RASC_CFG_ADDDC_RVLS_REG            0xAC  /* RASC_CFG_ADDDC_RVLS是ADDDC进行重组数据还原操作配置寄存器 */
#define RASC_CFG_VLS_PLUSH_REG             0xB0  /* RASC_CFG_VLS_PLUSH用于配置TDDC/TBDC 需要的地址和device信息。 */
#define RASC_CFG_VLS_INTERVAL_REG          0xB4  /* RASC_CFG_VLS_INTERVAL是RASC的虚拟LOCKSTEP命令下发控制寄存器 */
#define RASC_CFG_SP_REG                    0xC0  /* RASC_CFG_SP是RASC的备份配置寄存器 */
#define RASC_CFG_SPR_INTERVAL_REG          0xC4  /* RASC_CFG_SPR_INTERVAL是sparing操作命令间插寄存器。 */
#define RASC_CFG_SPR_OUTSTANDING_REG       0xC8  /* RASC_CFG_SPR_OUTSTANDING配置一次sparing操作的outstandign深度 */
#define RASC_CFG_SP_ADDR_STEP_REG          0xCC  /* RASC_CFG_SP_ADDR_SETP是配置spraing模块发出读命令的ddr地址偏移。 */
#define RASC_CFG_CE_LVL_REG                0xD4  /* RASC_CFG_CE_LVL是RASC的可纠正错误水线配置寄存器 */
#define RASC_CFG_FUNNEL_BASE_REG           0xE0  /* RASC_CFG_FUNNEL_TH_BASE是可纠正错误漏斗时间刻度配置寄存器 */
#define RASC_CFG_FUNNEL_TH_REG             0xE4  /* RASC_CFG_FUNNEL_TH_CNT是可纠正错误漏斗时间阈值配置寄存器 */
#define RASC_CFG_ERR_BUF_SEL_REG           0x104 /* RASC_CFG_ERR_BUF_SEL是RASC中错误选择读取寄存器 */
#define RASC_CFG_DS_REG                    0x110 /* RASC_CFG_DS是RASC中Demand Scrumb配置寄存器 */
#define RASC_CFG_RAM_ERRINJ_REG            0x150 /* RASC_CFG_RAM_ERRINJ是RASC片内RAM的ECC错误注入模式配置寄存器。 */
#define RASC_CFG_RAM_TMOD_REG              0x154 /* RASC_CFG_RAM_TMOD是RASC中RAM的测试模式配置寄存器 */
#define RASC_CFG_CORR_TH_REG               0x160 /* RASC_CFG_CORR_TH是RASC中HA读数据可纠错告警中断阈值寄存器 */
#define RASC_SW_OP_CODE_REG                0x1B0 /* RASC操作类型软件定义寄存器 */
#define RASC_CFG_PS_INSERT_MIN_ADDR_RC_REG 0x1C0 /* 插入巡检操作时，配置最小row/col访问空间寄存器 */
#define RASC_CFG_PS_INSERT_MIN_ADDR_RB_REG 0x1C4 /* 插入巡检操作时，C配置最小rank/bank访问空间寄存器 */
#define RASC_CFG_PS_INSERT_MAX_ADDR_RC_REG 0x1C8 /* 插入巡检操作时，配置最大row/col访问空间寄存器 */
#define RASC_CFG_PS_INSERT_MAX_ADDR_RB_REG 0x1CC /* 插入巡检操作时，配置最大rank/bank访问空间寄存器 */
#define RASC_PS_PAUSE_REG                  0x1D8 /* 启动巡检暂停寄存器。 */
#define RASC_CFG_RES0_REG                  0x1F0 /* RASC保留寄存器0 */
#define RASC_CFG_RES1_REG                  0x1F4 /* RASC保留寄存器1 */
#define RASC_CFG_RES2_REG                  0x1F8 /* RASC保留寄存器2 */
#define RASC_CFG_RES3_REG                  0x1FC /* RASC保留寄存器3 */
#define RASC_INTMSK_REG                    0x200 /* RASC_INTMSK是RASC中断屏蔽寄存器 */
#define RASC_RINT_REG                      0x204 /* RASC_RINT是RASC原始中断寄存器 */
#define RASC_INTSTS_REG                    0x208 /* RASC_INTSTS是RASC中断状态寄存器 */
#define RASC_SRAM_ERR_ADDR_REG             0x20C /* RASC_SRAM_ERR_ADDR是RASC的SRAM出现ECC错误的地址寄存器 */
#define RASC_CURR_STATUS_REG               0x220 /* RASC_CURR_STATUS是RASC当前状态寄存器 */
#define RASC_CURR_ERRSTATUS_REG            0x224 /* RASC_CURR_ERRSTATUS是RASC当前错误数据寄存器 */
#define RASC_CURR_SPRNK_STA_REG            0x228 /* RASC_CURR_SPRNK_STA是RASC当前Rank Sparing状态寄存器。 */
#define RASC_CURR_SPDEV_STA_REG            0x22C /* RASC_CURR_SPDEV_STA是RASC当前Device Sparing状态寄存器。 */
#define RASC_CURR_SPDEV_DEV1_REG           0x230 /* RASC_CURR_SPDEV_DEV1是RASC中device sparing操作过的device编号寄存器。 */
#define RASC_CURR_CMD_CNT_REG              0x234 /* RASC_CURR_CMD_CNT是RASC输出命令执行状态寄存器。 */
#define RASC_CURR_ADDDC_STA_REG            0x238 /* RASC_CURR_ADDDC_STA是RASC当前虚拟lockstep操作状态寄存器 */
#define RASC_HIS_UNCORR_CNT_REG            0x240 /* RASC_HIS_UNCORR_CNT是RASC不可纠正错误统计寄存器 */
#define RASC_HIS_CORR_DIMM0_CNT_REG        0x244 /* RASC_HIS_CORR_CNT是RASC可纠正错误DIMM0统计寄存器 */
#define RASC_HIS_CORR_DIMM1_CNT_REG        0x248 /* RASC_HIS_CORR_CNT是RASC可纠正错误DIMM1统计寄存器 */
#define RASC_HIS_HAERR_CNT_REG             0x250 /* RASC_HIS_HA_CNT是RASC HA命令统计寄存器 */
#define RASC_HIS_PAERR_CNT_REG             0x258 /* RASC_HIS_PAERR_CNT是RASC PatrolScrub命令统计寄存器 */
#define RASC_HIS_SPERR_CNT_REG             0x25C /* RASC_HIS_SPERR_CNT是RASC Sparing读错误统计寄存器 */
#define RASC_HIS_VLSERR_CNT_REG            0x264 /* RASC_HIS_SPERR_CNT是RASC Virtual Lockstep数据重组读错误统计寄存器 */
#define RASC_HIS_RVLSERR_CNT_REG           0x268 /* RASC_HIS_SPERR_CNT是RASC Virtual Lockstep数据还原读错误统计寄存器 */
#define RASC_HIS_RMWERR_CNT_REG            0x26C /* RASC_HIS_RMWERR_CNT是RMW命令统计寄存器 */
#define RASC_HIS_RANKCNT_INF_REG           0x280 /* RASC_HIS_RANKCNT_INF是RASC 指定Rank的错误统计寄存器 */
#define RASC_HIS_HA_RANKCNT_INF_REG        0x284 /* RASC_HIS_HA_RANKCNT_INF是HA接口指定Rank可纠正错误统计寄存器 */
#define RASC_HIS_RANK_ERR_REG              0x28C /* RASC_HIS_RANK_ERR是RASC发现基于rank统计的错误数达到阈值状态寄存器 */
#define RASC_HIS_OFFSET_ERR_REG            0x290 /* RASC_HIS_OFFSET_ERRF是RASC指定具体位置错误统计寄存器 */
#define RASC_HIS_SEG_ERR_0_REG             0x294 /* RASC_HIS_SEG_INF是RASC指定 某个区域错误统计寄存器 */
#define RASC_HIS_SEG_ERR_1_REG             0x298 /* RASC_HIS_SEG_INF是RASC指定 某个区域错误统计寄存器 */
#define RASC_HIS_SEG_ERR_2_REG             0x29C /* RASC_HIS_SEG_INF是RASC指定 某个区域错误统计寄存器 */
#define RASC_HIS_SEG_ERR_3_REG             0x2A0 /* RASC_HIS_SEG_INF是RASC指定 某个区域错误统计寄存器 */
#define RASC_HIS_SEG_ERR_4_REG             0x2A4 /* RASC_HIS_SEG_INF是RASC指定 某个区域错误统计寄存器 */
#define RASC_HIS_SEG_ERR_5_REG             0x2A8 /* RASC_HIS_SEG_INF是RASC指定 某个区域错误统计寄存器 */
#define RASC_HIS_SEG_ERR_6_REG             0x2AC /* RASC_HIS_SEG_INF是RASC指定 某个区域错误统计寄存器 */
#define RASC_HIS_SEG_ERR_7_REG             0x2B0 /* RASC_HIS_SEG_INF是RASC指定 某个区域错误统计寄存器 */
#define RASC_HIS_SEG_ERR_8_REG             0x2B4 /* RASC_HIS_SEG_INF是RASC指定 某个区域错误统计寄存器 */
#define RASC_HIS_SEG_ERR_9_REG             0x2B8 /* RASC_HIS_SEG_INF是RASC指定 某个区域错误统计寄存器 */
#define RASC_HIS_SEG_ERR_10_REG            0x2BC /* RASC_HIS_SEG_INF是RASC指定 某个区域错误统计寄存器 */
#define RASC_HIS_SEG_ERR_11_REG            0x2C0 /* RASC_HIS_SEG_INF是RASC指定 某个区域错误统计寄存器 */
#define RASC_HIS_SEG_ERR_12_REG            0x2C4 /* RASC_HIS_SEG_INF是RASC指定 某个区域错误统计寄存器 */
#define RASC_HIS_SEG_ERR_13_REG            0x2C8 /* RASC_HIS_SEG_INF是RASC指定 某个区域错误统计寄存器 */
#define RASC_HIS_SEG_ERR_14_REG            0x2CC /* RASC_HIS_SEG_INF是RASC指定 某个区域错误统计寄存器 */
#define RASC_HIS_SEG_ERR_15_REG            0x2D0 /* RASC_HIS_SEG_INF是RASC指定 某个区域错误统计寄存器 */
#define RASC_HIS_WORST_DEV_REG             0x2D4 /* RASC_HIS_WORST_DEV是RASC错误最多的Device统计 */
#define RASC_HIS_WORST_BNK_REG             0x2D8 /* RASC_HIS_WORST_RNK是RASC错误最多的bank统计 */
#define RASC_HIS_RCDTYP_REG                0x300 /* RASC_HIS_RCDTYP是RASC错误数据类型寄存器 */
#define RASC_HIS_UNCORR_ADDR_L_REG         0x310 /* RASC_HIS_UNCORR_ADDR_L是RASC不可纠正错误数据低位地址寄存器 */
#define RASC_HIS_UNCORR_ADDR_H_REG         0x314 /* RASC_HIS_UNCORR_ADDR_H是RASC不可纠正错误数据高位地址寄存器 */
#define RASC_HIS_UNCORR_RDATA_0_REG        0x320 /* RASC_HIS_UNCORR_RDATA是RASC不可纠正错误原始读数据寄存器 */
#define RASC_HIS_UNCORR_RDATA_1_REG        0x324 /* RASC_HIS_UNCORR_RDATA是RASC不可纠正错误原始读数据寄存器 */
#define RASC_HIS_UNCORR_RDATA_2_REG        0x328 /* RASC_HIS_UNCORR_RDATA是RASC不可纠正错误原始读数据寄存器 */
#define RASC_HIS_UNCORR_RDATA_3_REG        0x32C /* RASC_HIS_UNCORR_RDATA是RASC不可纠正错误原始读数据寄存器 */
#define RASC_HIS_UNCORR_RDATA_4_REG        0x330 /* RASC_HIS_UNCORR_RDATA是RASC不可纠正错误原始读数据寄存器 */
#define RASC_HIS_UNCORR_RDATA_5_REG        0x334 /* RASC_HIS_UNCORR_RDATA是RASC不可纠正错误原始读数据寄存器 */
#define RASC_HIS_UNCORR_RDATA_6_REG        0x338 /* RASC_HIS_UNCORR_RDATA是RASC不可纠正错误原始读数据寄存器 */
#define RASC_HIS_UNCORR_RDATA_7_REG        0x33C /* RASC_HIS_UNCORR_RDATA是RASC不可纠正错误原始读数据寄存器 */
#define RASC_HIS_UNCORR_RDATA_8_REG        0x340 /* RASC_HIS_UNCORR_RDATA是RASC不可纠正错误原始读数据寄存器 */
#define RASC_HIS_UNCORR_RDATA_9_REG        0x344 /* RASC_HIS_UNCORR_RDATA是RASC不可纠正错误原始读数据寄存器 */
#define RASC_HIS_UNCORR_RDATA_CWH_0_REG    0x350 /* RASC_HIS_UNCORR_RDATA是RASC不可纠正错误原始高一半cacheline数据寄存器 */
#define RASC_HIS_UNCORR_RDATA_CWH_1_REG    0x354 /* RASC_HIS_UNCORR_RDATA是RASC不可纠正错误原始高一半cacheline数据寄存器 */
#define RASC_HIS_UNCORR_RDATA_CWH_2_REG    0x358 /* RASC_HIS_UNCORR_RDATA是RASC不可纠正错误原始高一半cacheline数据寄存器 */
#define RASC_HIS_UNCORR_RDATA_CWH_3_REG    0x35C /* RASC_HIS_UNCORR_RDATA是RASC不可纠正错误原始高一半cacheline数据寄存器 */
#define RASC_HIS_UNCORR_RDATA_CWH_4_REG    0x360 /* RASC_HIS_UNCORR_RDATA是RASC不可纠正错误原始高一半cacheline数据寄存器 */
#define RASC_HIS_UNCORR_RDATA_CWH_5_REG    0x364 /* RASC_HIS_UNCORR_RDATA是RASC不可纠正错误原始高一半cacheline数据寄存器 */
#define RASC_HIS_UNCORR_RDATA_CWH_6_REG    0x368 /* RASC_HIS_UNCORR_RDATA是RASC不可纠正错误原始高一半cacheline数据寄存器 */
#define RASC_HIS_UNCORR_RDATA_CWH_7_REG    0x36C /* RASC_HIS_UNCORR_RDATA是RASC不可纠正错误原始高一半cacheline数据寄存器 */
#define RASC_HIS_UNCORR_RDATA_CWH_8_REG    0x370 /* RASC_HIS_UNCORR_RDATA是RASC不可纠正错误原始高一半cacheline数据寄存器 */
#define RASC_HIS_UNCORR_RDATA_CWH_9_REG    0x374 /* RASC_HIS_UNCORR_RDATA是RASC不可纠正错误原始高一半cacheline数据寄存器 */
#define RASC_HIS_CORR_ADDR_L_REG           0x380 /* RASC_HIS_CORR_ADDR_L是RASC可纠正错误数据低位地址寄存器 */
#define RASC_HIS_CORR_ADDR_H_REG           0x384 /* RASC_HIS_CORR_ADDR_H是RASC可纠正错误数据高位地址寄存器 */
#define RASC_HIS_CORR_ADDR2_L_REG          0x388 /* RASC_HIS_CORR_ADDR2_L是RASC可纠正错误数据第二个错误低位地址寄存器 */
#define RASC_HIS_CORR_ADDR2_H_REG          0x38C /* RASC_HIS_CORR_ADDR2_H是RASC可纠正错误数据第二个错误高位地址寄存器 */
#define RASC_HIS_CORR_RDATA_0_REG          0x390 /* RASC_HIS_CORR_RDATA0是RASC可纠正错误原始数据寄存器 */
#define RASC_HIS_CORR_RDATA_1_REG          0x394 /* RASC_HIS_CORR_RDATA0是RASC可纠正错误原始数据寄存器 */
#define RASC_HIS_CORR_RDATA_2_REG          0x398 /* RASC_HIS_CORR_RDATA0是RASC可纠正错误原始数据寄存器 */
#define RASC_HIS_CORR_RDATA_3_REG          0x39C /* RASC_HIS_CORR_RDATA0是RASC可纠正错误原始数据寄存器 */
#define RASC_HIS_CORR_RDATA_4_REG          0x3A0 /* RASC_HIS_CORR_RDATA0是RASC可纠正错误原始数据寄存器 */
#define RASC_HIS_CORR_RDATA_5_REG          0x3A4 /* RASC_HIS_CORR_RDATA0是RASC可纠正错误原始数据寄存器 */
#define RASC_HIS_CORR_RDATA_6_REG          0x3A8 /* RASC_HIS_CORR_RDATA0是RASC可纠正错误原始数据寄存器 */
#define RASC_HIS_CORR_RDATA_7_REG          0x3AC /* RASC_HIS_CORR_RDATA0是RASC可纠正错误原始数据寄存器 */
#define RASC_HIS_CORR_RDATA_8_REG          0x3B0 /* RASC_HIS_CORR_RDATA0是RASC可纠正错误原始数据寄存器 */
#define RASC_HIS_CORR_RDATA_9_REG          0x3B4 /* RASC_HIS_CORR_RDATA0是RASC可纠正错误原始数据寄存器 */
#define RASC_HIS_CORR_RDATA_CWH_0_REG      0x3C0 /* RASC_HIS_CORR_RDATA0是RASC可纠正错误原始数据高cacheline寄存器 */
#define RASC_HIS_CORR_RDATA_CWH_1_REG      0x3C4 /* RASC_HIS_CORR_RDATA0是RASC可纠正错误原始数据高cacheline寄存器 */
#define RASC_HIS_CORR_RDATA_CWH_2_REG      0x3C8 /* RASC_HIS_CORR_RDATA0是RASC可纠正错误原始数据高cacheline寄存器 */
#define RASC_HIS_CORR_RDATA_CWH_3_REG      0x3CC /* RASC_HIS_CORR_RDATA0是RASC可纠正错误原始数据高cacheline寄存器 */
#define RASC_HIS_CORR_RDATA_CWH_4_REG      0x3D0 /* RASC_HIS_CORR_RDATA0是RASC可纠正错误原始数据高cacheline寄存器 */
#define RASC_HIS_CORR_RDATA_CWH_5_REG      0x3D4 /* RASC_HIS_CORR_RDATA0是RASC可纠正错误原始数据高cacheline寄存器 */
#define RASC_HIS_CORR_RDATA_CWH_6_REG      0x3D8 /* RASC_HIS_CORR_RDATA0是RASC可纠正错误原始数据高cacheline寄存器 */
#define RASC_HIS_CORR_RDATA_CWH_7_REG      0x3DC /* RASC_HIS_CORR_RDATA0是RASC可纠正错误原始数据高cacheline寄存器 */
#define RASC_HIS_CORR_RDATA_CWH_8_REG      0x3E0 /* RASC_HIS_CORR_RDATA0是RASC可纠正错误原始数据高cacheline寄存器 */
#define RASC_HIS_CORR_RDATA_CWH_9_REG      0x3E4 /* RASC_HIS_CORR_RDATA0是RASC可纠正错误原始数据高cacheline寄存器 */
#define RASC_HIS_CORR_EXPDATA_0_REG        0x400 /* RASC_HIS_CORR_EXPDATA是RASC可纠正错误期望数据寄存器 */
#define RASC_HIS_CORR_EXPDATA_1_REG        0x404 /* RASC_HIS_CORR_EXPDATA是RASC可纠正错误期望数据寄存器 */
#define RASC_HIS_CORR_EXPDATA_2_REG        0x408 /* RASC_HIS_CORR_EXPDATA是RASC可纠正错误期望数据寄存器 */
#define RASC_HIS_CORR_EXPDATA_3_REG        0x40C /* RASC_HIS_CORR_EXPDATA是RASC可纠正错误期望数据寄存器 */
#define RASC_HIS_CORR_EXPDATA_4_REG        0x410 /* RASC_HIS_CORR_EXPDATA是RASC可纠正错误期望数据寄存器 */
#define RASC_HIS_CORR_EXPDATA_5_REG        0x414 /* RASC_HIS_CORR_EXPDATA是RASC可纠正错误期望数据寄存器 */
#define RASC_HIS_CORR_EXPDATA_6_REG        0x418 /* RASC_HIS_CORR_EXPDATA是RASC可纠正错误期望数据寄存器 */
#define RASC_HIS_CORR_EXPDATA_7_REG        0x41C /* RASC_HIS_CORR_EXPDATA是RASC可纠正错误期望数据寄存器 */
#define RASC_HIS_CORR_EXPDATA_8_REG        0x420 /* RASC_HIS_CORR_EXPDATA是RASC可纠正错误期望数据寄存器 */
#define RASC_HIS_CORR_EXPDATA_9_REG        0x424 /* RASC_HIS_CORR_EXPDATA是RASC可纠正错误期望数据寄存器 */
#define RASC_HIS_CORR_EXPDATA_CWH_0_REG    0x430 /* RASC_HIS_CORR_EXPDATA是RASC可纠正错误期望高cacheline数据寄存器 */
#define RASC_HIS_CORR_EXPDATA_CWH_1_REG    0x434 /* RASC_HIS_CORR_EXPDATA是RASC可纠正错误期望高cacheline数据寄存器 */
#define RASC_HIS_CORR_EXPDATA_CWH_2_REG    0x438 /* RASC_HIS_CORR_EXPDATA是RASC可纠正错误期望高cacheline数据寄存器 */
#define RASC_HIS_CORR_EXPDATA_CWH_3_REG    0x43C /* RASC_HIS_CORR_EXPDATA是RASC可纠正错误期望高cacheline数据寄存器 */
#define RASC_HIS_CORR_EXPDATA_CWH_4_REG    0x440 /* RASC_HIS_CORR_EXPDATA是RASC可纠正错误期望高cacheline数据寄存器 */
#define RASC_HIS_CORR_EXPDATA_CWH_5_REG    0x444 /* RASC_HIS_CORR_EXPDATA是RASC可纠正错误期望高cacheline数据寄存器 */
#define RASC_HIS_CORR_EXPDATA_CWH_6_REG    0x448 /* RASC_HIS_CORR_EXPDATA是RASC可纠正错误期望高cacheline数据寄存器 */
#define RASC_HIS_CORR_EXPDATA_CWH_7_REG    0x44C /* RASC_HIS_CORR_EXPDATA是RASC可纠正错误期望高cacheline数据寄存器 */
#define RASC_HIS_CORR_EXPDATA_CWH_8_REG    0x450 /* RASC_HIS_CORR_EXPDATA是RASC可纠正错误期望高cacheline数据寄存器 */
#define RASC_HIS_CORR_EXPDATA_CWH_9_REG    0x454 /* RASC_HIS_CORR_EXPDATA是RASC可纠正错误期望高cacheline数据寄存器 */
#define RASC_CFG_SRAM_CE_ERR_THRES_REG     0x460 /* RASC_CFG_SRAM_CE_ERR_THRES是rasc内部sram one bit error统计阈值寄存器 */
#define RASC_DS_ERRINF_OF_REG              0x470 /* RASC_DS_ERRINF_OF是DS的errinfo fifo出现溢出 */
#define RASC_DS_STS_REG                    0x474 /* RASC_DS_STS是DS的工作状态信息 */
#define RASC_DS_ERR_DATA_0_REG             0x480 /* RASC_DS_ERR_DATA为判断可纠正硬失效时的数据信息寄存器 */
#define RASC_DS_ERR_DATA_1_REG             0x484 /* RASC_DS_ERR_DATA为判断可纠正硬失效时的数据信息寄存器 */
#define RASC_DS_ERR_DATA_2_REG             0x488 /* RASC_DS_ERR_DATA为判断可纠正硬失效时的数据信息寄存器 */
#define RASC_DS_ERR_DATA_3_REG             0x48C /* RASC_DS_ERR_DATA为判断可纠正硬失效时的数据信息寄存器 */
#define RASC_DS_ERR_DATA_4_REG             0x490 /* RASC_DS_ERR_DATA为判断可纠正硬失效时的数据信息寄存器 */
#define RASC_DS_ERR_DATA_5_REG             0x494 /* RASC_DS_ERR_DATA为判断可纠正硬失效时的数据信息寄存器 */
#define RASC_DS_ERR_DATA_6_REG             0x498 /* RASC_DS_ERR_DATA为判断可纠正硬失效时的数据信息寄存器 */
#define RASC_DS_ERR_DATA_7_REG             0x49C /* RASC_DS_ERR_DATA为判断可纠正硬失效时的数据信息寄存器 */
#define RASC_DS_ERR_DATA_8_REG             0x4A0 /* RASC_DS_ERR_DATA为判断可纠正硬失效时的数据信息寄存器 */
#define RASC_DS_ERR_DATA_9_REG             0x4A4 /* RASC_DS_ERR_DATA为判断可纠正硬失效时的数据信息寄存器 */
#define RASC_HIS_CORR_SB_INFO_0_REG        0x4B0 /* 可纠正数据对应的读数据sideban信息n */
#define RASC_HIS_CORR_SB_INFO_1_REG        0x4B4 /* 可纠正数据对应的读数据sideban信息n */
#define RASC_HIS_CORR_SB_INFO_2_REG        0x4B8 /* 可纠正数据对应的读数据sideban信息n */
#define RASC_HIS_CORR_SB_INFO_3_REG        0x4BC /* 可纠正数据对应的读数据sideban信息n */
#define RASC_HIS_UNCORR_SB_INFO_0_REG      0x4C0 /* 不可纠正数据对应的读数据sideban信息n */
#define RASC_HIS_UNCORR_SB_INFO_1_REG      0x4C4 /* 不可纠正数据对应的读数据sideban信息n */
#define RASC_HIS_UNCORR_SB_INFO_2_REG      0x4C8 /* 不可纠正数据对应的读数据sideban信息n */
#define RASC_HIS_UNCORR_SB_INFO_3_REG      0x4CC /* 不可纠正数据对应的读数据sideban信息n */
#define RASC_RS8_UCE_PATTERN_0_REG         0x500 /* RS8算法不可纠正错误上报pattern */
#define RASC_RS8_UCE_PATTERN_1_REG         0x504 /* RS8算法不可纠正错误上报pattern */
#define RASC_RS8_UCE_PATTERN_2_REG         0x508 /* RS8算法不可纠正错误上报pattern */
#define RASC_RS8_UCE_PATTERN_3_REG         0x50C /* RS8算法不可纠正错误上报pattern */
#define RASC_RS8_UCE_PATTERN_4_REG         0x510 /* RS8算法不可纠正错误上报pattern */
#define RASC_RS8_UCE_PATTERN_5_REG         0x514 /* RS8算法不可纠正错误上报pattern */
#define RASC_RS8_UCE_PATTERN_6_REG         0x518 /* RS8算法不可纠正错误上报pattern */
#define RASC_RS8_UCE_PATTERN_7_REG         0x51C /* RS8算法不可纠正错误上报pattern */
#define RASC_RS8_UCE_PATTERN_8_REG         0x520 /* RS8算法不可纠正错误上报pattern */
#define RASC_RS8_UCE_PATTERN_9_REG         0x524 /* RS8算法不可纠正错误上报pattern */
#define RASC_CTRL_CE_TRAN_UCE_REG          0x550 /* 算法上报CE错误转换UCE控制寄存器 */
#define RASC_CFG_PRE_DEV_REG               0x554 /* 预测错误device配置寄存器 */
#define RASC_CE_TRAN_UCE_ST_REG            0x560 /* RASC CE判断成UCE后的状态信息 */
#define RASC_HIS_UNCORR_EXPDATA_0_REG      0x570 /* RASC_HIS_CORR_EXPDATA是RASC不可纠正错误期望数据寄存器 */
#define RASC_HIS_UNCORR_EXPDATA_1_REG      0x574 /* RASC_HIS_CORR_EXPDATA是RASC不可纠正错误期望数据寄存器 */
#define RASC_HIS_UNCORR_EXPDATA_2_REG      0x578 /* RASC_HIS_CORR_EXPDATA是RASC不可纠正错误期望数据寄存器 */
#define RASC_HIS_UNCORR_EXPDATA_3_REG      0x57C /* RASC_HIS_CORR_EXPDATA是RASC不可纠正错误期望数据寄存器 */
#define RASC_HIS_UNCORR_EXPDATA_4_REG      0x580 /* RASC_HIS_CORR_EXPDATA是RASC不可纠正错误期望数据寄存器 */
#define RASC_HIS_UNCORR_EXPDATA_5_REG      0x584 /* RASC_HIS_CORR_EXPDATA是RASC不可纠正错误期望数据寄存器 */
#define RASC_HIS_UNCORR_EXPDATA_6_REG      0x588 /* RASC_HIS_CORR_EXPDATA是RASC不可纠正错误期望数据寄存器 */
#define RASC_HIS_UNCORR_EXPDATA_7_REG      0x58C /* RASC_HIS_CORR_EXPDATA是RASC不可纠正错误期望数据寄存器 */
#define RASC_HIS_UNCORR_EXPDATA_8_REG      0x590 /* RASC_HIS_CORR_EXPDATA是RASC不可纠正错误期望数据寄存器 */
#define RASC_HIS_UNCORR_EXPDATA_9_REG      0x594 /* RASC_HIS_CORR_EXPDATA是RASC不可纠正错误期望数据寄存器 */
#define RASC_HIS_UNCORR_EXPDATA_CWH_0_REG  0x5A0 /* RASC_HIS_CORR_EXPDATA是RASC不可纠正错误期望数据寄存器 */
#define RASC_HIS_UNCORR_EXPDATA_CWH_1_REG  0x5A4 /* RASC_HIS_CORR_EXPDATA是RASC不可纠正错误期望数据寄存器 */
#define RASC_HIS_UNCORR_EXPDATA_CWH_2_REG  0x5A8 /* RASC_HIS_CORR_EXPDATA是RASC不可纠正错误期望数据寄存器 */
#define RASC_HIS_UNCORR_EXPDATA_CWH_3_REG  0x5AC /* RASC_HIS_CORR_EXPDATA是RASC不可纠正错误期望数据寄存器 */
#define RASC_HIS_UNCORR_EXPDATA_CWH_4_REG  0x5B0 /* RASC_HIS_CORR_EXPDATA是RASC不可纠正错误期望数据寄存器 */
#define RASC_HIS_UNCORR_EXPDATA_CWH_5_REG  0x5B4 /* RASC_HIS_CORR_EXPDATA是RASC不可纠正错误期望数据寄存器 */
#define RASC_HIS_UNCORR_EXPDATA_CWH_6_REG  0x5B8 /* RASC_HIS_CORR_EXPDATA是RASC不可纠正错误期望数据寄存器 */
#define RASC_HIS_UNCORR_EXPDATA_CWH_7_REG  0x5BC /* RASC_HIS_CORR_EXPDATA是RASC不可纠正错误期望数据寄存器 */
#define RASC_HIS_UNCORR_EXPDATA_CWH_8_REG  0x5C0 /* RASC_HIS_CORR_EXPDATA是RASC不可纠正错误期望数据寄存器 */
#define RASC_HIS_UNCORR_EXPDATA_CWH_9_REG  0x5C4 /* RASC_HIS_CORR_EXPDATA是RASC不可纠正错误期望数据寄存器 */
#define PCLS_CTRL_REG                      0x700 /* PCLS使能控制寄存器 */
#define PCLS_ADDRL_REG                     0x704 /* PCLS地址信息低位寄存器 */
#define PCLS_ADDRH_REG                     0x708 /* PCLS地址信息高位寄存器 */
#define PCLS_IMAGE_ADDR_STATE_L_REG        0x70C /* PCLS地址信息低位寄存器 */
#define PCLS_IMAGE_ADDRH_STATE_H_REG       0x710 /* PCLS地址信息高位寄存器 */
#define PCLS_ADDR_STATE_L_REG              0x714 /* PCLS地址信息低位寄存器 */
#define PCLS_ADDRH_STATE_H_REG             0x718 /* PCLS地址信息高位寄存器 */
#define PCLS_EN_STATE_REG                  0x71C /* PCLS资源使用情况 */
#define PCLS_IMAGE_EN_STATE_REG            0x720 /* PCLS资源镜像地址情况 */
#define RASC_CURR_STA_REC_CTRL_REG         0x724 /* RASC状态恢复控制寄存器。 */
#define PCLS_IMAGE_EN_STATE_REC_REG        0x728 /* 恢复PCLS_IMAGE_EN_STATE内容寄存器 */
#define RASC_CURR_SPRNK_STA_REC_REG        0x72C /* 恢复RASC_CURR_SPRNK_STA内容寄存器。 */
#define RASC_CURR_SPDEV_STA_REC_REG        0x730 /* 恢复RASC_CURR_SPDEV_STA内容寄存器。 */
#define RASC_CURR_SPDEV_DEV1_REC_REG       0x734 /* 恢复RASC_CURR_SPDEV_DEV1内容寄存器。 */
#define RASC_CURR_ADDDC_STA_REC_REG        0x738 /* 恢复RASC_CURR_ADDDC_STA内容寄存器 */
#define RASC_HIS_W1_PULSE_REG              0x740 /* RASC_HIS_W1_PULSE是写1脉冲寄存器 */
#define RASC_HIS_RWSC_DMC_REG_REG          0x744 /* RASC_HIS_RWSC_REG是RWSC类型寄存器 */
#define DDRC_ARER_RASC_INT_CLR_REG         0x750 /* arer中断清除寄存器 */
#define RASC_HIS_DFX_FIFO_CTRL_REG         0x800
#define RASC_HIS_DFX_FIFO_ST_REG           0x804

#endif // __RASC_REG_REG_OFFSET_H__
