// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * cpld linux kernel interface header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef _IPMC_CPLD_H
#define _IPMC_CPLD_H
#include "cpld_core.h"
#include "cpld_gpio.h"

#define DEV_CPLD_KER_NAME "cpld"

#define CPLD_FILE_LOAD_FLAG 0x7 /* 是否有置开始、继续、结束加载CPLD标识 */

/* REG_BASE_ADDR depend on HW design */
#define CPLD_REG_BASE_ADDR 0x40000000
#define CPLD_REG_SIZE      0x1000

#define BYTE_LEN           8
#define UNISCOM_DEVICE_ID  DEVICE_ID_CONSTANT

#define LB_CS1 1

/* timer 精度ns */
#define TIMER_ACCURACY (10)

#define MAX_UPGRADE_MODE_NUM 4
#define MAX_BYPASS_DATA_SIZE 64

/* CPLD Upgrade Mode */
#define UPGRADE_MAINBOARD_CPLD     0x0
#define UPGRADE_HDD_BACKPLANE_CPLD 0x1
#define UPGRADE_JLC0_CPLD          0x2
#define UPGRADE_JLC1_CPLD          0x3
#define UPGRADE_SPI_CPLD           0x4

#define SPI_UPGRADE_WR_CMD_LEN 0x4
#define SPI_UPGRADE_RD_CMD_LEN 0x3

#define SCLOCK_NORMAL_IDLE_TIME 1

typedef struct {
    u32 cpld_cmd;
    s32 (*cpld_process_cmd)(const void __user *arg, u32 cmd);
} cpld_cmd_s;

void cpld_write_reg(u8 reg, u8 val);
u8 cpld_read_reg(u8 reg);
void register_cpld_core_callback(struct CPLD_CORE_CALLBACK *cpld_core_functions);

#endif /* _IPMC_CPLD_H */
