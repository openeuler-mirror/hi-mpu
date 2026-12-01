// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Header file of the io_config hw.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef __IO_CFG_HW_H__
#define __IO_CFG_HW_H__
#include <linux/miscdevice.h>
#include "io_cfg_drv.h"

#define MAX_IOCFG_REG_OFFSET            0x1000
#define GRADE_BIT 4                  /* 驱动力配置值位移 */
#define GRADE8_MASK (0x7 << GRADE_BIT) /* 8个等级的驱动力配置mask */
#define GRADE8_MAX_VAL (0x7) /* 8个等级的驱动力配置最大等级为7 */
#define BYTE_NUM 4 /* 两个寄存器之间的byte数 */

s32 iocfg_drv_read_all(char *buff, u32 len);

#endif
