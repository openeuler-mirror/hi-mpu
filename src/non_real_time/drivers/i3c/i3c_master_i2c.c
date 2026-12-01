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
#include "i3c_master_init.h"
#include "i3c_master_i2c.h"

s32 i3c_master_i2c_adapter_xfer(hibmc_i3c_master *master, struct i2c_msg *xfers, u32 nxfers)
{
    struct i3c_master_controller *controller = &master->base;
    enum i3c_addr_slot_status status;
    u32 index;
    u16 addr;
    s32 ret;

    if (!xfers) {
        LOG(LOG_ERROR, "xfer is NULL");
        return -EINVAL;
    }

    addr = xfers[0].addr;
    for (index = 1; index < nxfers; index++) {
        if (addr != xfers[index].addr) {
            LOG(LOG_ERROR, "addr(0x%x)(0x%x) is not same", addr, xfers->addr);
            return -ENOTSUPP;
        }
    }

    status = i3c_bus_get_addr_slot_status(&controller->bus, addr);
    if (status == I3C_ADDR_SLOT_RSVD) {
        LOG(LOG_ERROR, "the addr(0x%x) is rsvd", addr);
        return -EBUSY;
    }

    i3c_bus_lock(&controller->bus);

    ret = hs_i3c_master_i2c_xfers(master, xfers, nxfers, addr);
    i3c_bus_unlock(&controller->bus);

    return ret;
}
