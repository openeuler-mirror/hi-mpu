// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver REGs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __DMC_REG_OPE1_REG_OFFSET_H__
#define __DMC_REG_OPE1_REG_OFFSET_H__

/* DMC_REG_OPE1 Base address of Module's Register */
#define DMC_REG_OPE1_BASE                       (0x34000)

/******************************************************************************/
/*                      DMC_REG_OPE1 Registers' Definitions                            */
/******************************************************************************/

#define DDRC_CFG_REMAP_MODE_REG         0x300 /* DDRC_CFG_REMAP_MODE是0x34C~0x468寄存器和影子寄存器的映射关系 */
#define DDRC_CFG_DDRVMODE_REG           0x34C /* DDRC_CFG_DDRVMODE0是DDR的可变模式寄存器的影子寄存器。 */
#define DDRC_CFG_TIMING0_REG            0x350 /* DDRC_CFG_TIMING0是行ACT命令看的相关时序参数 */
#define DDRC_CFG_TIMING1_REG            0x354 /* DDRC_CFG_TIMING1是行ACT命令看的相关时序参数 */
#define DDRC_CFG_TIMING2_REG            0x358 /* DDRC_CFG_TIMING2是行precharge命令看的相关时序参数 */
#define DDRC_CFG_TIMING3_REG            0x35C /* DDRC_CFG_TIMING3是行刷新命令看的相关时序参数 */
#define DDRC_CFG_TIMING4_REG            0x360 /* DDRC_CFG_TIMING4是行刷新命令看的相关时序参数 */
#define DDRC_CFG_TIMING5_REG            0x364 /* DDRC_CFG_TIMING5是行刷新命令看的相关时序参数 */
#define DDRC_CFG_TIMING6_REG            0x368 /* DDRC_CFG_TIMING6是RM_D行刷新命令看的相关时序参数 */
#define DDRC_CFG_TIMING7_REG            0x36C /* DDRC_CFG_TIMING7是RM_D行刷新命令看的相关时序参数 */
#define DDRC_CFG_TIMING8_REG            0x370 /* DDRC_CFG_TIMING8是连续读操作看的相关时序参数 */
#define DDRC_CFG_TIMING9_REG            0x374 /* DDRC_CFG_TIMING9是连续写操作看的相关时序参数 */
#define DDRC_CFG_TIMING10_REG           0x378 /* DDRC_CFG_TIMING10是单个写命令看的相关时序参数 */
#define DDRC_CFG_TIMING11_REG           0x37C /* DDRC_CFG_TIMING11是单个读命令看的相关时序参数 */
#define DDRC_CFG_TIMING12_REG           0x380 /* DDRC_CFG_TIMING12是读写命令延时计算的相关时序参数 */
#define DDRC_CFG_TIMING13_REG           0x384 /* DDRC_CFG_TIMING13是读写命令切换的相关时序参数 */
#define DDRC_CFG_TIMING14_REG           0x388 /* DDRC_CFG_TIMING14是自刷新的相关时序参数 */
#define DDRC_CFG_TIMING15_REG           0x38C /* DDRC_CFG_TIMING15是自刷新的相关时序参数 */
#define DDRC_CFG_TIMING16_REG           0x390 /* DDRC_CFG_TIMING16是自刷新的相关时序参数 */
#define DDRC_CFG_TIMING17_REG           0x394 /* DDRC_CFG_TIMING17是PD的相关时序参数 */
#define DDRC_CFG_TIMING18_REG           0x398 /* DDRC_CFG_TIMING18是ECS的相关时序参数 */
#define DDRC_CFG_TIMING19_REG           0x39C /* DDRC_CFG_TIMING19是MR寄存器访问的相关时序参数 */
#define DDRC_CFG_TIMING20_REG           0x3A0 /* DDRC_CFG_TIMING20是ZQ校准的相关时序参数 */
#define DDRC_CFG_TIMING21_REG           0x3A4 /* DDRC_CFG_TIMING21是ODT相关的时序参数 */
#define DDRC_CFG_TIMING22_REG           0x3A8 /* DDRC_CFG_TIMING22是3DS行操作相关的时序参数 */
#define DDRC_CFG_TIMING23_REG           0x3AC /* DDRC_CFG_TIMING23是3DS列操作相关的时序参数 */
#define DDRC_CFG_TIMING24_REG           0x3B0 /* DDRC_CFG_TIMING24是rank读写切换相关的时序参数 */
#define DDRC_CFG_TIMING25_REG           0x3B4 /* DDRC_CFG_TIMING25是LP5 WCK同步相关的时序参数 */
#define DDRC_CFG_TIMING26_REG           0x3B8 /* DDRC_CFG_TIMING26是RM-D2的一个row最大的open时间 */
#define DDRC_CFG_TIMING27_REG           0x3BC /* DDRC_CFG_TIMING27是RM-D2的由于tras_max的约束提起precharge留有的裕量 */
#define DDRC_CFG_TIM_BHS_REG            0x3C0 /* DDRC_CFG_TIM_BHS是BHS的时序配置寄存器。 */
#define DDRC_CFG_TIMING28_REG           0x3C4 /* DDRC_CFG_TIMING28是RM-D2的LP5快速退PD优化方案使用的时序参数 */
#define DDRC_CFG_TIM_OSC0_REG           0x400 /* DDRC_CFG_TIM_OSC0是Oacillator的run time配置寄存器。 */
#define DDRC_CFG_TIM_OSC1_REG           0x404 /* DDRC_CFG_TIM_OSC1是Oacillator的tosco配置寄存器。 */
#define DDRC_CFG_TIM_BAK0_REG           0x408 /* DDRC_CFG_TIM_BAK0是用于备份的寄存器。备份时序参数不能配成全1。 */
#define DDRC_CFG_TIM_BAK1_REG           0x40C /* DDRC_CFG_TIM_BAK1是用于备份的寄存器。备份时序参数不能配成全1。 */
#define DDRC_CFG_TIM_BAK2_REG           0x410 /* DDRC_CFG_TIM_BAK2是用于备份的寄存器。备份时序参数不能配成全1。 */
#define DDRC_CFG_TIM_BAK3_REG           0x414 /* DDRC_CFG_TIM_BAK3是用于备份的寄存器。备份时序参数不能配成全1。 */
#define DDRC_CFG_TIM_BAK4_REG           0x418 /* DDRC_CFG_TIM_BAK4是用于备份的寄存器。备份时序参数不能配成全1。 */
#define DDRC_CFG_TIM_BAK5_REG           0x41C /* DDRC_CFG_TIM_BAK5是用于备份的寄存器。备份时序参数不能配成全1。 */
#define DDRC_CFG_TIM_BAK6_REG           0x420 /* DDRC_CFG_TIM_BAK5是用于备份的寄存器。备份时序参数不能配成全1。 */
#define DDRC_CFG_TIM_BAK7_REG           0x424 /* DDRC_CFG_TIM_BAK5是用于备份的寄存器。备份时序参数不能配成全1。 */
#define DDRC_CFG_TIM_BAK8_REG           0x428 /* DDRC_CFG_TIM_BAK8是用于LP5 CAS广播模式下的rank间时序参数寄存器。备份时序参数不能配成全1。 */
#define DDRC_CFG_TIM_BAK9_REG           0x42C /* DDRC_CFG_TIM_BAK9是用于LP5 CAS广播模式下的rank间OTF时序参数寄存器。备份时序参数不能配成全1。 */
#define DDRC_CFG_TIM_BAK10_REG          0x430 /* DDRC_CFG_TIM_BAK10是用于LP5的mask write的备份时序参数。 */
#define DDRC_CFG_TIM_BAK11_REG          0x434 /* DDRC_CFG_TIM_BAK11是用于LP5的读或写命令到cas 广播的备份时序参数。 */
#define DDRC_CFG_WCK_BAK0_REG           0x450 /* 超频模式开关和时序控制。 */
#define DDRC_CFG_WCK_BAK1_REG           0x454 /* LP5 wck同步cnt不能仲裁命令拍数的备份。 */
#define DDRC_CFG_RAM_PD_REG             0x460 /* DDRC_CFG_RAM_PD是MC内部RAM控制寄存器。 */
#define DDRC_CFG_DFI_LAT5_REG           0x464 /* DDRC_CFG_DFI_LAT5是dfi接口时序配置寄存器 */
#define DDRC_CFG_DFI_LAT6_REG           0x468 /* DDRC_CFG_DFI_LAT6是dfi接口时序配置寄存器 */
#define DDRC_CFG_BHS_TIMING_REG         0x490 /* DDRC_CFG_BHS_TIMING是BHS功能所需中断寄存器 */
#define DDRC_INTMSK0_REG                0x500 /* DDRC_INTMSK是DDRC中断屏蔽寄存器0。 */
#define DDRC_INTMSK1_REG                0x504 /* DDRC_INTMSK是DDRC中断屏蔽寄存器1。 */
#define DDRC_RINT0_REG                  0x508 /* DDRC_RINT是DDRC原始中断寄存器0。 */
#define DDRC_RINT1_REG                  0x50C /* DDRC_RINT是DDRC原始中断寄存器1。 */
#define DDRC_INTSTS0_REG                0x510 /* DDRC_INTSTS是DDRC中断状态寄存器0。 */
#define DDRC_INTSTS1_REG                0x514 /* DDRC_INTSTS是DDRC中断状态寄存器1。 */
#define DDRC_INTMSK2_REG                0x518 /* DDRC_INTMSK是DDRC中断屏蔽寄存器2。 */
#define DDRC_RINT2_REG                  0x51C /* DDRC_RINT是DDRC原始中断寄存器2。 */
#define DDRC_INTSTS2_REG                0x520 /* DDRC_INTSTS2是DDRC中断状态寄存器2。 */
#define DDRC_INTMSK3_REG                0x524 /* DDRC_INTMSK是DDRC中断屏蔽寄存器3。 */
#define DDRC_RINT3_REG                  0x528 /* DDRC_RINT是DDRC原始中断寄存器3。 */
#define DDRC_INTSTS3_REG                0x52C /* DDRC_INTSTS3是DDRC中断状态寄存器3。 */
#define DDRC_PERF_INTR_REG              0x530 /* 性能统计事件溢出原始中断状态寄存器 */
#define DDRC_PERF_INTM_REG              0x534 /* 性能统计事件溢出中断屏蔽寄存器 */
#define DDRC_PERF_INTS_REG              0x538 /* 性能统计事件溢出中断状态寄存器 */
#define DDRC_PERF_INTC_REG              0x53C /* 性能统计实际溢出中断清除寄存器 */
#define DDRC_RH_INT_ADDRESS0_REG        0x540 /* RH中断的地址信息 */
#define DDRC_CFG_DQ_PAR_REG             0x544 /* DQ PARITY功能配置寄存器 */
#define DDRC_CFG_WDQ_PAR_ERRINJ_REG     0x548 /* 写数据线PAR错误注入配置寄存器。 */
#define DDRC_CFG_RDQ_PAR_ERRINJ_REG     0x54C /* 读数据线PAR错误注入配置寄存器。 */
#define DDRC_HIS_DERR_REG               0x550 /* DQ parity校验结果信息 */
#define DDRC_CTRL_SFC_REG               0x554 /* DDRC_CTRL_SFC是DDRC软件配置DDR命令启动寄存器。 */
#define DDRC_CFG_SFC_REG                0x558 /* DDRC_CTRL_SFC是DDRC软件配置DDR命令属性命令。 */
#define DDRC_CFG_SFC_ADDR0_REG          0x55C /* DDRC_CFG_SFC_ADDR0是SFC命令Que的配置寄存器0 */
#define DDRC_CFG_SFC_ADDR1_REG          0x560 /* DDRC_CFG_SFC_ADDR2是SFC命令Que的配置寄存器1 */
#define DDRC_CFG_SFC_ADDR2_REG          0x564 /* SFC地址配置寄存器2 */
#define DDRC_CFG_SFC_ADDR3_REG          0x568 /* SFC地址配置寄存器3 */
#define DDRC_CFG_SFC_WDATA_REG          0x56C /* DDRC_CFG_SFC_WDATA是SFC写数据配置寄存器 */
#define DDRC_CFG_SFC_WCTRL_REG          0x570 /* DDRC_CFG_SFC_WCTRL是SFC写数据配置寄存器 */
#define DDRC_CFG_SFC_MASK0_REG          0x574 /* DDRC_CFG_SFCMASK0是DDRC软件配置DDR命令MPC MASK寄存器。 */
#define DDRC_CFG_SFC_MASK1_REG          0x578 /* DDRC_CFG_SFCMASK1是DDRC软件配置DDR命令MPC MASK寄存器。 */
#define DDRC_CFG_SFC_WDATA_ECC_REG      0x57C /* DDRC_CFG_SFC_WDATA_ECC是SFC写数据ecc配置寄存器 */
#define DDRC_CFG_SFC_WECC_CTRL_REG      0x580 /* DDRC_CFG_SFC_WECC_CTRL是SFC写数据ecc配置寄存器 */
#define DDRC_HIS_SFC_RDATA_ECC_REG      0x584 /* DDRC_HIS_SFC_RDATA_ECC是SFC读数据ECC寄存器 */
#define DDRC_CFG_SFC_RECC_CTRL_REG      0x588 /* DDRC_SFC_RECC_CTRL是SFC读数据ECC指针寄存器 */
#define DDRC_HIS_SFC_RDATA_REG          0x58C /* DDRC_HIS_SFC_RDATA是SFC读数据寄存器 */
#define DDRC_CFG_SFC_RCTRL_REG          0x590 /* DDRC_SFC_RCTRL是SFC读数据指针寄存器 */
#define DDRC_HIS_SFC_RDATA_DBI_REG      0x594 /* DDRC_HIS_SFC_RDATA_DBI是读数据对应的DBI寄存器 */
#define DDRC_HIS_SFC_RDATA_ECC_DBI_REG  0x598 /* 读ECC数据对应的DBI寄存器。 */
#define DDRC_HIS_SFC_CMD0_REG           0x59C /* DDRC_HIS_SFC_CMD0是对cmd queue的读取寄存器 */
#define DDRC_HIS_SFC_CMD1_REG           0x5A0 /* DDRC_HIS_SFC_CMD1是对cmd queue的读取寄存器 */
#define DDRC_CFG_SFC_LOOP_CTRL_REG      0x5A4 /* SFC命令序列执行循环次数设置。 */
#define DDRC_CFG_SFC_TIM_REG            0x5AC /* DDRC_CFG_SFC_TIM是SFC的备选Timing相关寄存器。 */
#define DDRC_HIS_SFC_QUE_CUR_PTR_REG    0x60C /* SFC命令队列当前指针。 */
#define DDRC_CTRL_ERRINJ_REG            0x650 /* DDRC_CTRL_ERRINJ是DRAM数据错误注入功能寄存器 */
#define DDRC_CFG_ERRINJMODE_REG         0x654 /* DDRC_CFG_ERRINJMODE是错误注入模式配置寄存器 */
#define DDRC_CFG_ERRINJ_ADDR_L_REG      0x658 /* DDRC_CFG_ERRINJ_ADDR_L是DDRC的错误注入低位地址配置寄存器 */
#define DDRC_CFG_ERRINJ_ADDR_H_REG      0x65C /* DDRC_CFG_ERRINJ_ADDR_H是DDRC的错误注入高位地址配置寄存器 */
#define DDRC_CFG_ERRINJ_ADDRMSK_L_REG   0x660 /* DDRC_CFG_ERRINJ_ADDRMSK_L是DDRC的错误注入低位地址屏蔽配置寄存器 */
#define DDRC_CFG_ERRINJ_ADDRMSK_H_REG   0x664 /* DDRC_CFG_ERRINJ_ADDRMSK_H是RASC的错误注入高位地址屏蔽配置寄存器 */
#define DDRC_CFG_ERRINJ_SECURE_CTRL_REG 0x668
#define DDRC_CFG_ERRINJ_DMSK_0_REG      0x670 /* DDRC_CFG_ERRINJ_DMSK是DDRC错误注入数据配置寄存器 */
#define DDRC_CFG_ERRINJ_DMSK_1_REG      0x674 /* DDRC_CFG_ERRINJ_DMSK是DDRC错误注入数据配置寄存器 */
#define DDRC_CFG_ERRINJ_DMSK_2_REG      0x678 /* DDRC_CFG_ERRINJ_DMSK是DDRC错误注入数据配置寄存器 */
#define DDRC_CFG_ERRINJ_DMSK_3_REG      0x67C /* DDRC_CFG_ERRINJ_DMSK是DDRC错误注入数据配置寄存器 */
#define DDRC_CFG_ERRINJ_DMSK_4_REG      0x680 /* DDRC_CFG_ERRINJ_DMSK是DDRC错误注入数据配置寄存器 */
#define DDRC_CFG_ERRINJ_DMSK_5_REG      0x684 /* DDRC_CFG_ERRINJ_DMSK是DDRC错误注入数据配置寄存器 */
#define DDRC_CFG_ERRINJ_DMSK_6_REG      0x688 /* DDRC_CFG_ERRINJ_DMSK是DDRC错误注入数据配置寄存器 */
#define DDRC_CFG_ERRINJ_DMSK_7_REG      0x68C /* DDRC_CFG_ERRINJ_DMSK是DDRC错误注入数据配置寄存器 */
#define DDRC_CFG_ERRINJ_DMSK_8_REG      0x690 /* DDRC_CFG_ERRINJ_DMSK是DDRC错误注入数据配置寄存器 */
#define DDRC_CFG_ERRINJ_DMSK_9_REG      0x694 /* DDRC_CFG_ERRINJ_DMSK是DDRC错误注入数据配置寄存器 */
#define DDRC_HIS_ERRINJ_CNT_REG         0x69C /* DDRC_HIS_ERRINJ_CNT是DDRC错误注入数据统计寄存器 */
#define DDRC_CFG_ERRINJ_SRAM_REG        0x6A0 /* DDRC_CFG_ERRINJ_SRAM是DMC内部sram错误注入模式配置寄存器 */
#define DDRC_BWC_CFG_REG                0x6B0 /* 带宽软件限流配置寄存器 */
#define DDRC_BWC_BW1_REG                0x6B4 /* 温度默认档位带宽限制配置寄存器 */
#define DDRC_BWC_BW2_REG                0x6B8 /* 温度第二档位带宽限制配置寄存器 */
#define DDRC_BWC_BW3_REG                0x6BC /* 温度第三档位带宽限制配置寄存器 */
#define DDRC_BWC_STATE1_REG             0x6C0 /* 温控模块状态寄存器1 */
#define DDRC_BWC_STATE2_REG             0x6C4 /* 温控模块状态寄存器2 */
#define DDRC_CFG_SRAM_CE_ERR_THRES_REG  0x6C8 /* DDRC_CFG_SRAM_CE_ERR_THRES是DMC内部sram one bit error统计阈值寄存器 */
#define DDRC_CFG_SRAM_CE_ERR_CLR_REG    0x6CC /* DDRC_CFG_SRAM_CE_ERR_CLR是DMC内部sram one bit error统计结果的清除寄存器 */
#define DDRC_CFG_TMON_RINT_MUX_REG      0x6D0 /* DDRC_CFG_TMON_RINT_MUX是TMON相关中断是否通过ARER上报的配置寄存器 */
#define DDRC_ARER_DMC_INT_CLR_REG       0x6D4 /* arer中断清除寄存器 */
#define DDRC_CIM_FUNC_REG               0x6D8 /* CIM功能相关寄存器 */
#define DDRC_CIM_CMD_SEQ1_REG           0x6DC /* CIM命令序列1 */
#define DDRC_CIM_CMD_SEQ2_REG           0x6E0 /* CIM命令序列2 */
#define DDRC_CIM_CMD_SEQ3_REG           0x6E4 /* CIM命令序列3 */
#define DDRC_CIM_CMD_GAP1_REG           0x6E8 /* CIM命令序列间隙1 */
#define DDRC_CIM_CMD_GAP2_REG           0x6EC /* CIM命令序列间隙2 */
#define DDRC_CIM_CMD_GAP3_REG           0x6F0 /* CIM命令序列间隙3 */

#endif // __DMC_REG_OPE1_REG_OFFSET_H__
