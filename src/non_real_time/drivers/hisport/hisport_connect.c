// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * hisport driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/cdev.h>
#include <linux/delay.h>
#include <linux/errno.h>
#include <linux/init.h>
#include <linux/interrupt.h>
#include <linux/jiffies.h>
#include <linux/mm.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/spinlock.h>
#include <linux/types.h>
#include <linux/uaccess.h>
#include <linux/wait.h>
#include <linux/errno.h>
#include "comm_knl_api.h"
#include "log_api.h"
#include "lp_subsys.h"
#include "lp_subsys_csr_addr_define.h"
#include "hisport_hw.h"
#include "hisport_core.h"
#include "hisport_connect.h"

s32 hisport_conn_init(void *dev)
{
    hisport_dev_s *hisport_dev = dev;
    hisport_conn_s *conn = NULL;

    if (!hisport_dev) {
        LOG(LOG_ERROR, "can not find hisport_dev");
        return -EINVAL;
    }

    conn = devm_kzalloc(hisport_dev->dev, sizeof(hisport_conn_s), GFP_KERNEL);
    if (!conn) {
        LOG(LOG_ERROR, "can not alloc hisport_conn_s");
        return -ENOMEM;
    }

    mutex_init(&conn->status_lock);
    conn->status = HIS_IDLE;
    hisport_dev->connect = conn;

    return 0;
}

static bool is_init_param_valid(hisport_init_s param)
{
    if (!param.en_mode.bits.hisport_en) {
        LOG(LOG_ERROR, "hisport_en is not enable.");
        return false;
    }

    if (param.nego_max_speed >= NEGO_MAX) {
        LOG(LOG_ERROR, "nego_max_speed(%u) is invalid.", param.nego_max_speed);
        return false;
    }

    return true;
}

static bool is_nego_success(hisport_dev_s *hisport_dev)
{
    unsigned long timeout = jiffies + msecs_to_jiffies(6000); /* 6s */

    while (time_before(jiffies, timeout)) {
        if (readl(hisport_dev->base + NEG_SPEED_CHECK) & NEGO_SUCCESS_MASK) {
            return true;
        }
        msleep(10); /* 睡眠10ms */
    }

    LOG(LOG_ERROR, "nego_speed timeout.");
    return false;
}

static void hisport_int_enable(hisport_dev_s *hisport_dev, hisport_en_mode_u en_mode)
{
    u32 comm_int = HIS_COMMON_INT_MSK_ALL;

    if (en_mode.bits.i2c_en) {
        comm_int &= ~INT_STREAM_RX_MASK;
    }

    if (en_mode.bits.cpld_init_en) {
        comm_int &= ~INT_CPLD_INT;
    }

    /* speed en中断不开启, 该中断在业务传输时会有场景出现, 且无法清除 */
    writel(comm_int, hisport_dev->base + HIS_COMMON_INT_MSK);
}

static s32 config_hisport(hisport_dev_s *hisport_dev, hisport_conn_s *conn, hisport_init_s param)
{
    s32 ret = 0;
    hisport_speed_ctrl_u ctrl = {0};
    hisport_en_mode_u mode = {0};

    if (conn->status == HIS_ATTACHED) {
        LOG(LOG_WARN, "HISPort[%u] set mode:0x%x, speed:%u fail, device already attached mode:0x%x, speed:%u.",
            hisport_dev->id, hisport_dev->mode, hisport_dev->speed, param.en_mode.reg32, param.nego_max_speed);
        return 0;
    }

    /* config speed enable */
    mode.bits.speed_en = param.en_mode.bits.speed_en;
    writel(mode.reg32, hisport_dev->base + HIS_ENABLE);

    /* config hisport enable */
    mode.bits.hisport_en = param.en_mode.bits.hisport_en;
    writel(mode.reg32, hisport_dev->base + HIS_ENABLE);

    /* config hisport support dev and fifo thresold:i2c、spi、BT......eg */
    mode.reg32 |= param.en_mode.reg32;
    if (mode.bits.sample_en) {
        writel(SAMPLE_RX_TH(SAMPLE_FRAME_LEN - 1), hisport_dev->base + SAMPLE_STATE);
    }
    writel(mode.reg32, hisport_dev->base + HIS_ENABLE);

    /* config nego/fix max speed */
    ctrl.bits.nego_max_speed = param.nego_max_speed;
    writel(ctrl.reg32, hisport_dev->base + NEG_SPEED_CTRL);

    /* config nego/fix speed start */
    if (mode.bits.speed_en) {
        ctrl.bits.nego_start = 1;
        writel(ctrl.reg32, hisport_dev->base + NEG_SPEED_CTRL);
        if (!is_nego_success(hisport_dev)) {
            LOG(LOG_ERROR, "hisport nego speed failed.");
            mutex_unlock(&conn->status_lock);
            return -EFAULT;
        }
    } else {
        ctrl.bits.fix_speed_start = 1;
        writel(ctrl.reg32, hisport_dev->base + NEG_SPEED_CTRL);
    }

    hisport_int_enable(hisport_dev, mode);
    hisport_dev->mode = param.en_mode.reg32;
    hisport_dev->speed = param.nego_max_speed;
    LOG(LOG_PRINT, "HISPort[%u] set mode:0x%x, speed:%u.", hisport_dev->id, param.en_mode.reg32, param.nego_max_speed);
    conn->status = HIS_ATTACHED;

    return ret;
}

s32 hisport_hw_init(void *dev, unsigned long arg)
{
    s32 ret;

    hisport_init_s param = {0};
    hisport_dev_s *hisport_dev = dev;
    hisport_conn_s *conn = NULL;

    if (!hisport_dev->connect) {
        LOG(LOG_ERROR, "can not find hisport_dev connect");
        return -EINVAL;
    }
    conn = (hisport_conn_s *)hisport_dev->connect;

    if (copy_from_user(&param, (void __user *)(uintptr_t)arg, sizeof(hisport_init_s))) {
        LOG(LOG_ERROR, "hisport_hw_init copy_from_user failed!");
        return -EFAULT;
    }

    if (!is_init_param_valid(param)) {
        LOG(LOG_ERROR, "HISPort init param check failed! speed:0x%x, en_mode:0x%x.",
            param.nego_max_speed, param.en_mode.reg32);
        return -EINVAL;
    }

    mutex_lock(&conn->status_lock);
    ret = config_hisport(hisport_dev, conn, param);
    mutex_unlock(&conn->status_lock);

    return ret;
}

bool hisport_hw_connected(void *dev)
{
    hisport_dev_s *hisport_dev = dev;
    hisport_conn_s *conn = NULL;

    if (!hisport_dev->connect) {
        LOG(LOG_ERROR, "can not find hisport_dev connect");
        return false;
    }
    conn = (hisport_conn_s *)hisport_dev->connect;

    if (conn->status == HIS_ATTACHED) {
        return true;
    }

    LOG(LOG_ERROR, "hisport not attached, please hw init first.");
    return false;
}