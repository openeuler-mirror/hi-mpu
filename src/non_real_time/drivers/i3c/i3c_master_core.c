// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * I3c master driver core.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/atomic.h>
#include <linux/device.h>
#include <linux/kernel.h>
#include <linux/list.h>
#include <linux/of.h>
#include <linux/spinlock.h>
#include <linux/workqueue.h>
#include <linux/i3c/master.h>
#include <linux/securec.h>
#include <linux/miscdevice.h>
#include "comm_knl_api.h"
#include "i3c_master_dev.h"
#include "i3c_master_ops.h"
#include "i3c_master_init.h"
#include "i3c_master_i2c.h"
#include "i3c_master_core.h"

static s32 i3c_master_send_ccc_cmd_locked(struct i3c_master_controller *controller, struct i3c_ccc_cmd *cmd);

void i3c_bus_lock(struct i3c_bus *bus)
{
    down_write(&bus->lock);
}

void i3c_bus_unlock(struct i3c_bus *bus)
{
    up_write(&bus->lock);
}

static void *i3c_ccc_cmd_dest_init(struct i3c_ccc_cmd_dest *cmd_dest, u8 addr, u16 payloadlen)
{
    cmd_dest->addr = addr;
    cmd_dest->payload.len = payloadlen;
    if (payloadlen) {
        cmd_dest->payload.data = kzalloc(payloadlen, GFP_KERNEL);
    } else {
        cmd_dest->payload.data = NULL;
    }

    return cmd_dest->payload.data;
}


static void i3c_ccc_cmd_init(struct i3c_ccc_cmd *cmd, bool rnw, u8 id, struct i3c_ccc_cmd_dest *dests, u32 ndests)
{
    cmd->rnw = rnw ? 1 : 0;
    cmd->id = id;
    cmd->dests = dests;
    cmd->ndests = ndests;
    cmd->err = I3C_ERROR_UNKNOWN;
}

static void i3c_ccc_cmd_dest_cleanup(struct i3c_ccc_cmd_dest *dest)
{
    if (dest->payload.data) {
        kfree(dest->payload.data);
    }
}

s32 i3c_master_ccc_cmd(struct i3c_master_controller *controller, u8 addr, u8 *data, u32 len, bool rw, u8 id)
{
    struct i3c_ccc_cmd_dest dest;
    struct i3c_ccc_cmd cmd;
    u8 *payload_data;
    s32 ret;

    payload_data = i3c_ccc_cmd_dest_init(&dest, addr, len);
    if (len && (!payload_data)) {
        LOG(LOG_ERROR, "payload_data is NULL, len(%u)", len);
        return -ENOMEM;
    }

    if (rw == I3C_CCC_WRITE && len) {
        (void)memcpy_s(payload_data, len, data, len);
    }

    i3c_ccc_cmd_init(&cmd, rw, id, &dest, 1);
    ret = i3c_master_send_ccc_cmd_locked(controller, &cmd);
    if (ret) {
        LOG(LOG_ERROR, "send ccc cmd failed, ret = %d", ret);
        goto out;
    }

    if (rw == I3C_CCC_READ && len) {
        (void)memcpy_s(data, len, payload_data, len);
    }

out:
    i3c_ccc_cmd_dest_cleanup(&dest);

    return ret;
}

static s32 i3c_dev_ccc_read_cmd(struct i3c_master_controller *controller, u8 addr, u32 cmd, u8 *data, u32 len)
{
    enum i3c_addr_slot_status slot_status;
    s32 ret;

    if (addr > I3C_MAX_ADDR) {
        LOG(LOG_ERROR, "addr(0x%x) is invalid, cmd is 0x%x", addr, cmd);
        return -EINVAL;
    }

    slot_status = i3c_bus_get_addr_slot_status(&controller->bus, addr);
    if (slot_status == I3C_ADDR_SLOT_RSVD) {
        LOG(LOG_ERROR, "the addr(0x%x) is rsvd", addr);
        return -EBUSY;
    }

    ret = i3c_master_ccc_cmd(controller, addr, data, len, I3C_CCC_READ, cmd);
    if (ret) {
        LOG(LOG_ERROR, "i3c ccc cmd[0x%x] failed", cmd);
    }

    return ret;
}

static s32 i3c_master_getpid_locked(struct i3c_master_controller *controller, u8 addr, u32 cmd,
                                    u64 *pid)
{
    struct i3c_ccc_getpid getpid = {0};
    s32 ret, sft, i;

    ret = i3c_dev_ccc_read_cmd(controller, addr, cmd, (u8 *)&getpid, sizeof(getpid));
    if (ret) {
        LOG(LOG_ERROR, "i3c get getpid failed");
        return ret;
    }

    for (i = 0; i < sizeof(getpid.pid); i++) {
        sft = (sizeof(getpid.pid) - i - 1) * 8; /* 偏移*8 */

        (*pid) |= (u64)getpid.pid[i] << sft;
    }

    return 0;
}

s32 i3c_master_unregister(struct i3c_master_controller *controller)
{
    if (!controller) {
        return 0;
    }

    hs_i3c_master_bus_cleanup(controller);

    return 0;
}

s32 i3c_dev_do_priv_xfers_locked(hibmc_i3c_master *master, struct i3c_priv_xfer *xfers, u32 nxfers, u16 addr)
{
    struct i3c_master_controller *controller = &master->base;
    enum i3c_addr_slot_status status;
    s32 ret;

    status = i3c_bus_get_addr_slot_status(&controller->bus, addr);
    if (status == I3C_ADDR_SLOT_RSVD) {
        LOG(LOG_ERROR, "the addr(0x%x) is rsvd", addr);
        return -EBUSY;
    }

    i3c_bus_lock(&controller->bus);
    ret = hs_i3c_master_priv_xfers(master, xfers, nxfers, addr);
    i3c_bus_unlock(&controller->bus);

    return ret;
}

enum i3c_addr_slot_status i3c_bus_get_addr_slot_status(struct i3c_bus *bus, u16 addr)
{
    u32 bitpos = I3C_ADDR_BIT_POS(addr);
    u64 status;

    if (addr > I2C_MAX_ADDR) {
        return I3C_ADDR_SLOT_RSVD;
    }

    status = bus->addrslots[bitpos / BITS_PER_LONG];
    status >>= bitpos % BITS_PER_LONG;

    return status & I3C_ADDR_SLOT_STATUS_MASK;
}

static s32 i3c_bus_get_free_addr(struct i3c_bus *bus, u8 start_addr, u8 end_addr)
{
    enum i3c_addr_slot_status slot_status;
    u8 addr;

    for (addr = start_addr; addr <= end_addr; addr++) {
        slot_status = i3c_bus_get_addr_slot_status(bus, addr);
        if (slot_status == I3C_ADDR_SLOT_FREE) {
            return addr;
        }
    }

    LOG(LOG_ERROR, "i3c not have free addr");
    return -ENOMEM;
}

void i3c_bus_set_addr_slot_status(struct i3c_bus *bus, u16 addr, enum i3c_addr_slot_status status)
{
    s32 bitpos = I3C_ADDR_BIT_POS(addr);
    unsigned long *ptr = NULL;

    if (addr > I2C_MAX_ADDR) {
        LOG(LOG_ERROR, "addr(0x%x) is over the max addr", addr);
        return;
    }

    ptr = bus->addrslots + (bitpos / BITS_PER_LONG);
    *ptr &= ~((unsigned long)I3C_ADDR_SLOT_STATUS_MASK << (bitpos % BITS_PER_LONG));
    *ptr |= (unsigned long)status << (bitpos % BITS_PER_LONG);

    return;
}

static void i3c_bus_init_addrslots(struct i3c_bus *bus)
{
    u32 index;

    /* 根据协议前8个地址保留0-7 */
    for (index = 0; index < 8; index++) {
        i3c_bus_set_addr_slot_status(bus, index, I3C_ADDR_SLOT_RSVD);
    }

    /* 保留I3C广播地址 */
    i3c_bus_set_addr_slot_status(bus, I3C_BROADCAST_ADDR, I3C_ADDR_SLOT_RSVD);

    /* 根据协议保留 7个地址 */
    for (index = 0; index < 7; index++) {
        i3c_bus_set_addr_slot_status(bus, I3C_BROADCAST_ADDR ^ BIT(index), I3C_ADDR_SLOT_RSVD);
    }

    return;
}

static void i3c_bus_init(struct i3c_bus *bus)
{
    init_rwsem(&bus->lock);
    i3c_bus_init_addrslots(bus);

    return;
}

s32 i3c_master_controller_init(struct i3c_master_controller *controller)
{
    i3c_bus_init(&controller->bus);

    /* 当前IP不支持多个master */
    controller->secondary = false;

    return 0;
}

static s32 i3c_master_send_ccc_cmd_locked(struct i3c_master_controller *controller, struct i3c_ccc_cmd *cmd)
{
    s32 ret;

    if ((cmd->id & I3C_CCC_DIRECT) && (!cmd->dests || !cmd->ndests)) {
        LOG(LOG_ERROR, "param (0x%x) (%d) (%u) is invalid", cmd->id, !!cmd->dests, cmd->ndests);
        return -EINVAL;
    }

    if (!hs_i3c_master_supports_ccc_cmd(controller, cmd)) {
        LOG(LOG_ERROR, "supports_ccc_cmd is null or cmd(%u) not support", cmd->id);
        return -ENOTSUPP;
    }

    ret = hs_i3c_master_send_ccc_cmd(controller, cmd);
    if (ret) {
        LOG(LOG_ERROR, "send ccc cmd(%u) failed(%d)", cmd->id, ret);
        if (cmd->err != I3C_ERROR_UNKNOWN) {
            return -EINVAL;
        }

        return ret;
    }

    return 0;
}

s32 i3c_master_endaa_locked(struct i3c_master_controller *controller, struct i3c_entdaa_info *entdaa_info)
{
    hibmc_i3c_master *master = container_of(controller, hibmc_i3c_master, base);
    u8 start_addr, end_addr;
    s32 dyn_addr;
    u64 pid = 0;
    s32 ret;

    LOG(LOG_PRINT, "send endaa start.");

    if (entdaa_info->assign_addr > I3C_MAX_ADDR) {
        LOG(LOG_ERROR, "assign addr(0x%x) is error", entdaa_info->assign_addr);
        return -EINVAL;
    }

    start_addr = (entdaa_info->assign_addr ? entdaa_info->assign_addr : 1);
    end_addr = (entdaa_info->assign_addr ? entdaa_info->assign_addr : (u8)I3C_MAX_ADDR);

    dyn_addr = i3c_bus_get_free_addr(&controller->bus, start_addr, end_addr);
    if (dyn_addr < 0) {
        LOG(LOG_ERROR, "get free addr failed");
        return -ENOSPC;
    }

    entdaa_info->assign_addr = dyn_addr;

    ret = hs_i3c_ccc_setdaa_lock(controller, dyn_addr);
    if (ret) {
        LOG(LOG_ERROR, "i3c setdaa addr(%u) failed.", dyn_addr);
        return ret;
    }

    ret = i3c_master_getpid_locked(controller, (u8)dyn_addr, I3C_CMD_CCCDIRECT_GETPID, &pid);
    if (ret) {
        LOG(LOG_ERROR, "i3c_master_getpid_locked failed.");
        if (i3c_master_ccc_cmd(controller, dyn_addr, NULL, 0, I3C_CCC_WRITE, I3C_CCC_RSTDAA(FALSE))) { /* 需要释放分配的地址 */
            LOG(LOG_ERROR, "i3c rstdaa addr(0x%x) failed.", dyn_addr);
        }
        return ret;
    }

    entdaa_info->pid = pid;
    master->pid[dyn_addr] = pid; /* 保存pid用于查询命令 */
    i3c_bus_set_addr_slot_status(&controller->bus, dyn_addr, I3C_ADDR_SLOT_I3C_DEV);

    return 0;
}

s32 i3c_dev_ccc_read_locked(struct i3c_master_controller *controller, dev_ccc_ioctl_xfer *ccc_xfer, u32 len)
{
    u8 *data;
    s32 ret;

    if (!ccc_xfer->data || !len) {
        LOG(LOG_ERROR, "xfer data is null or len is 0, cmd: 0x%x len: 0x%x", ccc_xfer->cmd, len);
        return -EINVAL;
    }

    data = (u8 *)kzalloc(len, GFP_KERNEL);
    if (!data) {
        LOG(LOG_ERROR, "ccc read alloc data is null, cmd: 0x%x len: 0x%x", ccc_xfer->cmd, len);
        return -ENOMEM;
    }

    ret = i3c_dev_ccc_read_cmd(controller, ccc_xfer->addr, ccc_xfer->cmd, data, len);
    if (ret) {
        LOG(LOG_ERROR, "i3c ccc read cmd failed, cmd: 0x%x len: 0x%x addr: 0x%x", ccc_xfer->cmd, len, ccc_xfer->addr);
        goto exit;
    }

    if (copy_to_user(ccc_xfer->data, data, len)) {
        LOG(LOG_ERROR, "copy ccc read data to user failed, cmd: 0x%x len: 0x%x addr: 0x%x",
            ccc_xfer->cmd, len, ccc_xfer->addr);
        ret = -EFAULT;
    }

exit:
    kfree(data);
    return ret;
}

s32 i3c_dev_ccc_write_locked(struct i3c_master_controller *controller, dev_ccc_ioctl_xfer *ccc_xfer, u32 len)
{
    enum i3c_addr_slot_status slot_status;
    u8 *data = NULL;
    u8 addr;
    s32 ret;

    /* data为NULL，len为0时为不带数据的命令 */
    if ((!ccc_xfer->data && len) || (ccc_xfer->data && !len)) {
        LOG(LOG_ERROR, "ccc write data is null or len[%u] is err", len);
        return -EINVAL;
    }

    addr = ((ccc_xfer->cmd & I3C_CCC_DIRECT) ? ccc_xfer->addr : I3C_BROADCAST_ADDR);
    if (addr > I3C_MAX_ADDR) {
        LOG(LOG_ERROR, "addr(0x%x) is invalid, cmd: 0x%x", addr, ccc_xfer->cmd);
        return -EINVAL;
    }

    slot_status = i3c_bus_get_addr_slot_status(&controller->bus, addr);
    if ((addr != I3C_BROADCAST_ADDR) && (slot_status == I3C_ADDR_SLOT_RSVD)) {
        LOG(LOG_ERROR, "the addr(0x%x) is rsvd", addr);
        return -EBUSY;
    }

    if (len) {
        data = (u8 *)kzalloc(len, GFP_KERNEL);
        if (!data) {
            LOG(LOG_ERROR, "ccc write alloc data is null, cmd: 0x%x len: 0x%x", ccc_xfer->cmd, len);
            return -ENOMEM;
        }

        if (copy_from_user(data, ccc_xfer->data, len)) {
            LOG(LOG_ERROR, "copy i3c ccc data from user failed");
            kfree(data);
            return -EFAULT;
        }
    }

    ret = i3c_master_ccc_cmd(controller, addr, data, len, I3C_CCC_WRITE, ccc_xfer->cmd);
    if (ret) {
        LOG(LOG_ERROR, "ccc write cmd failed, cmd: 0x%x len: 0x%x addr: 0x%x", ccc_xfer->cmd, len, ccc_xfer->addr);
    }

    if (data) {
        kfree(data);
    }

    return ret;
}
