// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * I3c master driver core
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/atomic.h>
#include <linux/bug.h>
#include <linux/device.h>
#include <linux/err.h>
#include <linux/export.h>
#include <linux/kernel.h>
#include <linux/list.h>
#include <linux/of.h>
#include <linux/slab.h>
#include <linux/spinlock.h>
#include <linux/workqueue.h>
#include <linux/i3c/master.h>
#include <linux/securec.h>
#include <linux/miscdevice.h>
#include "comm_knl_api.h"
#include "i3c_master_dev.h"
#include "i3c_master_ops.h"
#include "i3c_master_core.h"
#include "i3c_master_i2c.h"
#include "i3c_master_init.h"

s32 i3c_master_dev_init(hibmc_i3c_master *host, dev_i3c_ioctl_init *init)
{
    struct i3c_master_controller *controller = &host->base;
    s32 ret;

    host->i2c_scl_hz = init->i2c_scl_rate;
    host->i3c_scl_od_hz = init->i3c_scl_od_rate;
    host->i3c_scl_pp_hz = init->i3c_scl_pp_rate;
    host->i3c_scl_pp_hcnt = init->i3c_scl_pp_hcnt;
    host->i3c_scl_od_hcnt = init->i3c_scl_od_hcnt;

    if (init->i2c_flag == 0) {
        controller->bus.mode = I3C_BUS_MODE_PURE;
    } else {
        controller->bus.mode = I3C_BUS_MODE_MIXED_FAST;
    }

    i3c_bus_lock(&controller->bus);

    ret = hs_i3c_master_bus_init(controller);
    if (!ret) {
        controller->init_done = true;
    }

    i3c_bus_unlock(&controller->bus);

    return ret;
}