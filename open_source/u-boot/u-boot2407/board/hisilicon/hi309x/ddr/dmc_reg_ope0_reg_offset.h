// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver REGs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __DMC_REG_OPE0_REG_OFFSET_H__
#define __DMC_REG_OPE0_REG_OFFSET_H__

/* DMC_REG_OPE0 Base address of Module's Register */
#define DMC_REG_OPE0_BASE                       (0x34000)

/******************************************************************************/
/*                      DMC_REG_OPE0 Registers' Definitions                            */
/******************************************************************************/

#define DDRC_CTRL_SREF_REG                 0x0   /* DDRC_CTRL_SREF是DDRC自刷新控制寄存器 */
#define DDRC_CTRL_SFBP_REG                 0x8   /* DDRC_CTRL_INIT是DDRC软件反压控制寄存器 */
#define DDRC_CTRL_DDRRST_REG               0xC   /* DDRC_CTRL_DDRRST是复位控制寄存器 */
#define DDRC_CFG_WORKMODE_FUNC3_REG        0x1C  /* DDRC_CFG_WORKMODE_FUNC3是DDRC工作模式配置寄存器 */
#define DDRC_CFG_WORKMODE_FUNC0_REG        0x20  /* DDRC_CFG_WORKMODE_FUNC0是DDRC工作模式配置寄存器 */
#define DDRC_CFG_WORKMODE_FUNC1_REG        0x24  /* DDRC_CFG_WORKMODE_FUNC1是DDRC工作模式配置寄存器 */
#define DDRC_CFG_WORKMODE_FUNC2_REG        0x28  /* DDRC_CFG_WORKMODE_FUNC2是DDRC工作模式配置寄存器 */
#define DDRC_CFG_PBR1_REG                  0x2C  /* DDRC_CFG_PBR1是DDR的PBR相关寄存器 */
#define DDRC_CFG_LP0_REG                   0x30  /* DDRC_CFG_LP1是dfi的lp接口的相关配置寄存器 */
#define DDRC_CFG_LP1_REG                   0x34  /* 动态LP wakeup设置及使能。 */
#define DDRC_CFG_LP2_REG                   0x38  /* 进入level2 PHY低功耗模式的idle时间设置。 */
#define DDRC_CFG_LP3_REG                   0x3C  /* 进入level3 PHY低功耗模式的idle时间设置。 */
#define DDRC_CFG_SREF_REG                  0x40  /* DDRC_CFG_SREF是DDR自刷新配置寄存器。 */
#define DDRC_CFG_ASREF_REG                 0x44  /* DDRC_CFG_SREF是DDR自刷新配置寄存器。 */
#define DDRC_CFG_PD_REG                    0x48  /* DDRC_CFG_PD是DDR低功耗PowerDown状态配置寄存器。 */
#define DDRC_CFG_SLP_REG                   0x4C  /* DDRC_CFG_SLP是dfi的slp接口的相关配置寄存器 */
#define DDRC_CFG_AREF0_REG                 0x50  /* DDRC_CFG_AREF0是DDRC自动刷新模式配置寄存器。 */
#define DDRC_CFG_AREF1_REG                 0x54  /* DDRC_CFG_AREF1是DDRC自动刷新模式配置寄存器。 */
#define DDRC_CFG_PBR_REG                   0x58  /* DDRC_CFG_PBR是DDR的PBR相关寄存器 */
#define DDRC_CFG_AREF2_REG                 0x5C  /* DDRC_CFG_AREF2是DDRC自动刷新模式配置寄存器。 */
#define DDRC_CFG_ZQ_REG                    0x60  /* DDRC_CFG_ZQ是DDR的ZQ相关配置寄存器 */
#define DDRC_CFG_RH_REG                    0x64  /* DDRC_CFG_RH是DDR5的row hammar相关配置寄存器 */
#define DDRC_CFG_RH1_REG                   0x68  /* DDRC_CFG_RH1是LPDDR5/DDR5的row hammar相关配置寄存器 */
#define DDRC_CFG_RH2_REG                   0x6C  /* DDRC_CFG_RH2是LPDDR5/DDR5的row hammar相关配置寄存器 */
#define DDRC_CFG_OSC0_REG                  0x70  /* DDRC_CFG_OSC0是Oscillator的读取间隔配置寄存器 */
#define DDRC_CFG_OSC1_REG                  0x74  /* DDRC_CFG_OSC1是Oacillator的配置寄存器。 */
#define DDRC_CFG_OSC2_REG                  0x78  /* DDRC_CFG_OSC1是Oacillator的配置寄存器。 */
#define DDRC_CFG_DUM_RD0_REG               0x80  /* DDRC_CFG_DUM_RD0是DDR的dummy read相关控制寄存器。 */
#define DDRC_CFG_DUM_RD1_REG               0x84  /* DDRC_CFG_DUM_RD1是DDR的dummy read功能的配置寄存器。 */
#define DDRC_CFG_TMON_SOFT_REG             0x8C  /* DDRC_CFG_TMON_SOFT是软件配置灵活调整tmon的温度/地址档位的配置 */
#define DDRC_CFG_TMON_REG                  0x90  /* DDRC_CFG_TMON是LPDDRX器件温度检测周期配置寄存器 */
#define DDRC_CFG_PHYUPD_REG                0x94  /* DDRC_CFG_DDRPHY是DDR PHY配置寄存器。 */
#define DDRC_CFG_REC0_REG                  0xA0  /* REC config register */
#define DDRC_CFG_REC1_REG                  0xA4  /* REC constant config */
#define DDRC_CFG_REC2_REG                  0xA8  /* REC constant config */
#define DDRC_CFG_REC3_REG                  0xAC  /* REC constant config */
#define DDRC_CFG_SMALL_PRD_REG             0xB0  /* DDRC_CFG_SMALL_PRD是从外部时钟门控唤醒后使用的小计数周期 */
#define DDRC_HIS_BP_CTRL_REG               0xB4  /* DDRC_HIS_BP_CTRL是bp打拍控制寄存器 */
#define DDRC_CFG_MID_PUSH_RSEL_0_REG       0xC0  /* 读同mid命令优先级传递使能 */
#define DDRC_CFG_MID_PUSH_RSEL_1_REG       0xC4  /* 读同mid命令优先级传递使能 */
#define DDRC_CFG_MID_PUSH_RSEL_2_REG       0xC8  /* 读同mid命令优先级传递使能 */
#define DDRC_CFG_MID_PUSH_RSEL_3_REG       0xCC  /* 读同mid命令优先级传递使能 */
#define DDRC_CFG_MID_PUSH_RSEL_4_REG       0xD0  /* 读同mid命令优先级传递使能 */
#define DDRC_CFG_MID_PUSH_RSEL_5_REG       0xD4  /* 读同mid命令优先级传递使能 */
#define DDRC_CFG_MID_PUSH_RSEL_6_REG       0xD8  /* 读同mid命令优先级传递使能 */
#define DDRC_CFG_MID_PUSH_RSEL_7_REG       0xDC  /* 读同mid命令优先级传递使能 */
#define DDRC_CFG_MID_PUSH_WSEL_0_REG       0xE0  /* 写同mid命令优先级传递使能 */
#define DDRC_CFG_MID_PUSH_WSEL_1_REG       0xE4  /* 写同mid命令优先级传递使能 */
#define DDRC_CFG_MID_PUSH_WSEL_2_REG       0xE8  /* 写同mid命令优先级传递使能 */
#define DDRC_CFG_MID_PUSH_WSEL_3_REG       0xEC  /* 写同mid命令优先级传递使能 */
#define DDRC_CFG_MID_PUSH_WSEL_4_REG       0xF0  /* 写同mid命令优先级传递使能 */
#define DDRC_CFG_MID_PUSH_WSEL_5_REG       0xF4  /* 写同mid命令优先级传递使能 */
#define DDRC_CFG_MID_PUSH_WSEL_6_REG       0xF8  /* 写同mid命令优先级传递使能 */
#define DDRC_CFG_MID_PUSH_WSEL_7_REG       0xFC  /* 写同mid命令优先级传递使能 */
#define DDRC_CFG_WORKMODE_REG              0x100 /* DDRC_CFG_WORKMODE是DDRC工作模式配置寄存器 */
#define DDRC_CFG_WORKMODE1_REG             0x104 /* DDRC_CFG_WORKMODE是DDRC工作模式配置寄存器 */
#define DDRC_CFG_RNKVOL_0_REG              0x110 /* DDRC_CFG_RNKVOL是DDRC控制的每个RANK的DDR容量配置寄存器。 */
#define DDRC_CFG_RNKVOL_1_REG              0x114 /* DDRC_CFG_RNKVOL是DDRC控制的每个RANK的DDR容量配置寄存器。 */
#define DDRC_CFG_DDRMODE0_REG              0x120 /* DDRC_CFG_DDRMODE是DDR工作模式配置寄存器 */
#define DDRC_CFG_DDRMODE1_REG              0x124 /* DDR功能配置寄存器 */
#define DDRC_CFG_FSP_OP_REG                0x128 /* DDR FSP配置寄存器 */
#define DDRC_CFG_DIMM_REG                  0x12C /* 对接DIMM时工作模式配置寄存器。 */
#define DDRC_CFG_OFREQ_REG                 0x130 /* LP5的超频模式配置寄存器 */
#define DDRC_HIS_CASOFF_CFG_REG            0x134 /* cas off配置寄存器 */
#define DDRC_CFG_DMCLVL_REG                0x140 /* DDRC_CFG_DMCLVL是DDR控制器命令队列深度水线配置寄存器。 */
#define DDRC_CFG_TIMEOUT0_REG              0x144 /* timeout水线控制 */
#define DDRC_CFG_QOS_REG                   0x14C /* DDRC_CFG_QOS是命令QOS配置寄存器。 */
#define DDRC_CFG_RHIT_REG                  0x154 /* rowhit打断控制 */
#define DDRC_CFG_PAGE0_REG                 0x15C /* DDRC_CFG_PAGE0是DDRC Page策略寄存器 */
#define DDRC_CFG_PAGE1_REG                 0x160 /* DDRC_CFG_PAGE1是DDRC Page策略寄存器 */
#define DDRC_TBL_DIS_REG                   0x164 /* DDRC_TBL_DIS是table slt位置掩码寄存器 */
#define DDRC_CFG_GROUP0_REG                0x168 /* group控制 */
#define DDRC_CFG_GROUP1_REG                0x16C /* group控制 */
#define DDRC_CFG_GROUP2_REG                0x170 /* group控制 */
#define DDRC_CFG_GROUP3_REG                0x174 /* group控制 */
#define DDRC_CFG_HARDWARE_RHIT_REG         0x178 /* 硬件识别rhit率 */
#define DDRC_CFG_ADPTPD0_REG               0x18C /* 自适应PD配置 */
#define DDRC_CFG_ADPTPD1_REG               0x190 /* 自适应PD配置 */
#define DDRC_CFG_ADPTPD2_REG               0x194 /* 自适应PD配置 */
#define DDRC_CFG_ADPTPD3_REG               0x198 /* 自适应PD配置 */
#define DDRC_CFG_ADPTPD4_REG               0x19C /* 自适应PD配置 */
#define DDRC_CFG_CMD2T_REG                 0x1A0 /* CMD_2T功能配置寄存器 */
#define DDRC_CFG_DFI_CLKGT_REG             0x1A4 /* DDRC_CFG_DFI_CLKGT是dfi接口转换处时钟门控延时配置寄存器 */
#define DDRC_CFG_AREF_TEMP_REG             0x1A8 /* 各刷新档位温度范围配置寄存器 */
#define DDRC_CFG_AREF_PRD0_REG             0x1AC /* 各刷新档位刷新率值配置寄存器 */
#define DDRC_CFG_AREF_PRD1_REG             0x1B0 /* 各刷新档位刷新率值配置寄存器 */
#define DDRC_CFG_PHY_DLY_REG               0x1B4 /* DMC_PHY功能延时配置寄存器 */
#define DDRC_CFG_AREF_PRD2_REG             0x1B8 /* 各刷新档位刷新率值配置寄存器 */
#define DDRC_CFG_ASREF_PRD_LEVEL0_REG      0x1BC /* 自动自刷新周期档位水线 */
#define DDRC_CFG_ODT_EN_0_REG              0x1C0 /* DDR的ODT特性配置寄存器。 */
#define DDRC_CFG_ODT_EN_1_REG              0x1C4 /* DDR的ODT特性配置寄存器。 */
#define DDRC_CFG_ODT_EN_2_REG              0x1C8 /* DDR的ODT特性配置寄存器。 */
#define DDRC_CFG_ODT_EN_3_REG              0x1CC /* DDR的ODT特性配置寄存器。 */
#define DDRC_CFG_ODT_REG                   0x1E0 /* DDRC_CFG_CA_ODT是LPDDR4的CA_ODT的配置寄存器。 */
#define DDRC_CFG_WAIT_TIM_REG              0x1E4 /* DDRC_CFG_WAIT_TIM是DDRC软件配置DDR命令的时序寄存器。 */
#define DDRC_CFG_PAR_ERRINJ_REG            0x1E8 /* PAR错误注入配置寄存器0。 */
#define DDRC_CFG_CS_REG                    0x1EC /* CS控制 */
#define DDRC_CFG_ASREF_PRD1_REG            0x1F0 /* 自动自刷新周期档位1 */
#define DDRC_CFG_ASREF_PRD2_REG            0x1F4 /* 自动自刷新周期档位2 */
#define DDRC_CFG_ASREF_PRD3_REG            0x1F8 /* 自动自刷新周期档位3 */
#define DDRC_CFG_STAT_CMD0_REG             0x1FC /* 自动自刷新所需读写命令统计周期 */
#define DDRC_CFG_CA_REG                    0x200 /* 加解密控制 */
#define DDRC_CA_KEY0_REG                   0x204 /* 加解密秘钥 */
#define DDRC_CA_KEY1_REG                   0x208 /* 加解密秘钥 */
#define DDRC_RST_RINT_REG                  0x210 /* 复位中断 */
#define DDRC_RST_INTSTS_REG                0x214 /* 复位中断状态和EPS加密开关 */
#define DDRC_CHG_CA_REG                    0x22C /* 硬件自动改写解密使能的控制和状态 */
#define DDRC_CFG_CLKON_REG                 0x240 /* DDRC_CFG_CLKON是DDRC工作模式配置寄存器 */
#define DDRC_CFG_WORKMODE_P_REG            0x244 /* DDRC_CFG_WORKMODE_LOWPOWER配置寄存器 */
#define DDRC_LPGATE_CNT_REG                0x248 /* lpgate模块计数器 */
#define DDRC_CFG_REPAIR_ADDR_CFG_EN_REG    0x24C /* RM-D的SA控制寄存器 */
#define DDRC_CFG_SA_CTRL_REG               0x250 /* RM-D的SA控制寄存器 */
#define DDRC_CFG_REPAIR_ADDR_REG           0x254 /* 需要修复的row地址 */
#define DDRC_CFG_REPAIR_REMAP_ADDR_REG     0x258 /* 修复row地址 */
#define DDRC_CFG_DST_FG_CFG_REG            0x25C /* dst/fg刷新的水线配置 */
#define DDRC_CFG_ECC_REG                   0x260 /* DDRC ECC配置寄存器。 */
#define DDRC_CFG_REPAIR_ADDR_DFX_REG       0x264 /* 需要修复的row地址DFX */
#define DDRC_CFG_REPAIR_REMAP_ADDR_DFX_REG 0x268 /* 修复row地址DFX */
#define DDRC_CFG_DST_FG_CFG2_REG           0x26C /* dst、fg的控制信号 */
#define DDRC_CFG_SCRAMB_REG                0x270 /* DDR数据加扰配置寄存器。 */
#define DDRC_CFG_DBI_REG                   0x274 /* DDR数据DBI功能配置寄存器。 */
#define DDRC_CFG_MRR_MAP_REG               0x278 /* DDRC_CFG_MRR_MAP是单板连接重映射配置寄存器 */
#define DDRC_CFG_MRR_MAP1_REG              0x27C /* DDRC_CFG_MRR_MAP是单板连接重映射配置寄存器 */
#define DDRC_CFG_CRC_REG                   0x280 /* CRC config */
#define DDRC_CFG_CRC_ERRINJ0_REG           0x284 /* CRC错误注入配置寄存器0。 */
#define DDRC_CFG_CRC_ERRINJ1_REG           0x288 /* CRC错误注入配置寄存器1。 */
#define DDRC_CRC_EDXN_DQMAP_0_REG          0x290 /* 偶数rank的DQ MAP寄存器。 */
#define DDRC_CRC_EDXN_DQMAP_1_REG          0x298 /* 偶数rank的DQ MAP寄存器。 */
#define DDRC_CRC_EDXN_DQMAP_2_REG          0x2A0 /* 偶数rank的DQ MAP寄存器。 */
#define DDRC_CRC_EDXN_DQMAP_3_REG          0x2A8 /* 偶数rank的DQ MAP寄存器。 */
#define DDRC_CRC_EDXN_DQMAP_4_REG          0x2B0 /* 偶数rank的DQ MAP寄存器。 */
#define DDRC_CRC_EDXN_DQMAP_5_REG          0x2B8 /* 偶数rank的DQ MAP寄存器。 */
#define DDRC_CRC_EDXN_DQMAP_6_REG          0x2C0 /* 偶数rank的DQ MAP寄存器。 */
#define DDRC_CRC_EDXN_DQMAP_7_REG          0x2C8 /* 偶数rank的DQ MAP寄存器。 */
#define DDRC_CRC_EDXN_DQMAP_8_REG          0x2D0 /* 偶数rank的DQ MAP寄存器。 */
#define DDRC_CRC_EDXN_DQMAP_9_REG          0x2D8 /* 偶数rank的DQ MAP寄存器。 */
#define DDRC_CRC_ODXN_DQMAP_0_REG          0x294 /* 奇数rank的DQ MAP寄存器。 */
#define DDRC_CRC_ODXN_DQMAP_1_REG          0x29C /* 奇数rank的DQ MAP寄存器。 */
#define DDRC_CRC_ODXN_DQMAP_2_REG          0x2A4 /* 奇数rank的DQ MAP寄存器。 */
#define DDRC_CRC_ODXN_DQMAP_3_REG          0x2AC /* 奇数rank的DQ MAP寄存器。 */
#define DDRC_CRC_ODXN_DQMAP_4_REG          0x2B4 /* 奇数rank的DQ MAP寄存器。 */
#define DDRC_CRC_ODXN_DQMAP_5_REG          0x2BC /* 奇数rank的DQ MAP寄存器。 */
#define DDRC_CRC_ODXN_DQMAP_6_REG          0x2C4 /* 奇数rank的DQ MAP寄存器。 */
#define DDRC_CRC_ODXN_DQMAP_7_REG          0x2CC /* 奇数rank的DQ MAP寄存器。 */
#define DDRC_CRC_ODXN_DQMAP_8_REG          0x2D4 /* 奇数rank的DQ MAP寄存器。 */
#define DDRC_CRC_ODXN_DQMAP_9_REG          0x2DC /* 奇数rank的DQ MAP寄存器。 */
#define DDRC_CFG_DDR5_TMP_REG              0x2F0 /* DDR5协议不确定功能配置寄存器 */
#define DDRC_CFG_LECC_CTRL0_REG            0x2F4 /* link ecc配置寄存器0 */
#define DDRC_CFG_LECC_CTRL1_REG            0x2F8 /* link ecc配置寄存器1 */
#define DDRC_CFG_LECC_DFX_CLR_REG          0x2FC /* link ecc DFX clear配置寄存器 */

#endif // __DMC_REG_OPE0_REG_OFFSET_H__
