// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Hisilicon I3C master internel header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef I3C_MASTER_DEV_H
#define I3C_MASTER_DEV_H

#include <linux/miscdevice.h>
#include <linux/i3c/master.h>
#include "i3c_master_core.h"

#define DEV_I3C_NAME "hisi_i3c"

#define I3C_CORE_CLK 200000000 /* ASIC:200MHZ */

#define I3C0_DMA_CHANNEL_BASE  66
#define I3C_MAX_TRANSMIT_LEN   64

struct hs_i3c_cmd {
    u32 cmd_lo;
    u32 cmd_hi;
    u16 tx_len;
    u8 *tx_buf;
    u16 rx_len;
    void *rx_buf;
    u8 error;
    u8 read_finish;
    u8 cmd_mode;
};

struct hs_i3c_xfer {
    struct list_head node;
    struct completion comp;
    int ret;
    unsigned int ncmds;
    struct hs_i3c_cmd cmds[];
};

typedef struct {
    struct miscdevice miscdev;
    hibmc_i3c_master *master[I3C_MASTER_NUM];
    struct platform_device *pdev;
    cdev_st cdev;
} i3c_host_priv_info;

#endif /* I3C_MASTER_DEV_H */
