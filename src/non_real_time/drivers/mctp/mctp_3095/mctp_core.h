// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * MCTP Controller Driver interface header.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef MCTP_CORE_H
#define MCTP_CORE_H

#include "mctp_config.h"
#include "mctp_priv.h"
#include "mctp_int.h"

typedef struct {
    s32 (*reinit) (void *, bool);
    s32 (*read_statistics) (void *, unsigned long);
} mctp_ops_s;

typedef struct {
    void __iomem *base_addr;
    void __iomem *pcie_ap_global_addr;
    void __iomem *pcie_tl_addr;
    void __iomem *pcie_core_addr;
    mctp_int_s intr;
    mctp_queue_info_s queue; /* MCTP队列的信息 */
    mctp_ops_s ops;
} mctp_priv_s;

typedef struct {
    struct device *dev;
    cdev_st mctp_cdev;
    mctp_config_s config_info; /* 注册信息，纯软件实现 */
    mctp_priv_s priv; /* mctp的私有变量，与硬件相关，便于扩展 */
    struct semaphore msg_send_sem;
    struct semaphore reg_init_sem;
    spinlock_t reglock; /* 寄存器锁 */
    u32 id;
} mctp_device_s;

u32 get_mctp0_mode(void);
u32 get_mctp1_mode(void);

#endif
