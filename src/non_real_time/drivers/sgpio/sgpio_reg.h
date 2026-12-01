// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: sgpio reg param
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef _SGPIO_REG_H_
#define _SGPIO_REG_H_

/* SGPIO寄存器地址 ,SGPIO 32bit 寄存器，每个bit代表一个管脚 */
#define REG_SGPIO_CFG0                      0x0   /* sgpio配置寄存器 */
#define REG_SGPIO_CFG1                      0x4   /* sgpio配置寄存器 */
#define REG_SGPIO_DATA_OUT_0      	   		0x10  /* sgpio port输出数据配置 */
#define REG_SGPIO_DATA_OUT_1         		0x14  /* sgpio port输出数据配置 */
#define REG_SGPIO_DATA_OUT_2         		0x18  /* sgpio port输出数据配置 */
#define REG_SGPIO_DATA_OUT_3                0x1C
#define REG_SGPIO_DATA_OUT_4                0x20
#define REG_SGPIO_DATA_OUT_5                0x24
#define REG_SGPIO_DATA_OUT_6                0x28
#define REG_SGPIO_DATA_OUT_7                0x2C
#define REG_SGPIO_INT_ENB_0    	   		    0x40  /* sgpio中断使能配置 */
#define REG_SGPIO_INT_ENB_1       	   		0x44  /* sgpio中断使能配置 */
#define REG_SGPIO_INT_ENB_2     	   		0x48  /* sgpio中断使能配置 */
#define REG_SGPIO_INT_ENB_3     	   		0x4C
#define REG_SGPIO_INT_ENB_4     	   		0x50
#define REG_SGPIO_INT_ENB_5     	   		0x54
#define REG_SGPIO_INT_ENB_6     	   		0x58
#define REG_SGPIO_INT_ENB_7     	   		0x5C
#define REG_SGPIO_INT_SENS_TYPE1_0          0x70  /* sgpio中断检测类型配置 */
#define REG_SGPIO_INT_SENS_TYPE1_1 		    0x74  /* sgpio中断检测类型配置 */
#define REG_SGPIO_INT_SENS_TYPE1_2   		0x78  /* sgpio中断检测类型配置 */
#define REG_SGPIO_INT_SENS_TYPE1_3   		0x7C
#define REG_SGPIO_INT_SENS_TYPE1_4   		0x80
#define REG_SGPIO_INT_SENS_TYPE1_5   		0x84
#define REG_SGPIO_INT_SENS_TYPE1_6   		0x88
#define REG_SGPIO_INT_SENS_TYPE1_7   		0x8C
#define REG_SGPIO_INT_SENS_TYPE2_0 		    0x100  /* sgpio porth中断检测类型配置 */
#define REG_SGPIO_INT_SENS_TYPE2_1 	        0x104  /* sgpio porth中断检测类型配置 */
#define REG_SGPIO_INT_SENS_TYPE2_2          0x108  /* sgpio porth中断检测类型配置 */
#define REG_SGPIO_INT_SENS_TYPE2_3          0x10C
#define REG_SGPIO_INT_SENS_TYPE2_4          0x110
#define REG_SGPIO_INT_SENS_TYPE2_5          0x114
#define REG_SGPIO_INT_SENS_TYPE2_6          0x118
#define REG_SGPIO_INT_SENS_TYPE2_7          0x11C
#define REG_SGPIO_INT_STAT_0       		    0x130  /* sgpio中断状态 */
#define REG_SGPIO_INT_STAT_1        		0x134  /* sgpio中断状态 */
#define REG_SGPIO_INT_STAT_2				0x138  /* sgpio中断状态 */
#define REG_SGPIO_INT_STAT_3				0x13C
#define REG_SGPIO_INT_STAT_4				0x140
#define REG_SGPIO_INT_STAT_5				0x144
#define REG_SGPIO_INT_STAT_6				0x148
#define REG_SGPIO_INT_STAT_7				0x14C
#define REG_SGPIO_DATA_IN_0				    0x160  /* sgpio输入数据 */
#define REG_SGPIO_DATA_IN_1				    0x164  /* sgpio输入数据 */
#define REG_SGPIO_DATA_IN_2				    0x168  /* sgpio输入数据 */
#define REG_SGPIO_DATA_IN_3				    0x16C
#define REG_SGPIO_DATA_IN_4				    0x170
#define REG_SGPIO_DATA_IN_5				    0x174
#define REG_SGPIO_DATA_IN_6				    0x178
#define REG_SGPIO_DATA_IN_7				    0x17C


#endif