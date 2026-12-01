// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Header file of the io_config tbl.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */
#ifndef __IO_CFG_TBL_H__
#define __IO_CFG_TBL_H__
#include <linux/miscdevice.h>
#include "io_cfg_drv.h"

typedef struct {
    u16 module_id;
    char name[MAX_MODULE_NAME_LEN];
    u32 cnt;  /* 需要配置实际寄存器个数 */
    u32 type[MAX_IO_MULTI_REG_CNT];
    u32 offset[MAX_IO_MULTI_REG_CNT];
    u32 mask[MAX_IO_MULTI_REG_CNT];
    u32 val[MAX_IO_MULTI_REG_CNT];
} io_module_cfg_multi_s;

io_module_cfg_multi_s *iocfg_get_cfg_table(void);
u32 iocfg_get_cfg_table_size(void);

#endif
