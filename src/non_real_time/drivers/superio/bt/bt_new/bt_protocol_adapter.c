// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: Block Transfer protocol adapter Driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/types.h>
#include <linux/errno.h>
#include "comm_knl_api.h"
#include "bt_adapter.h"

static void *adapter_get_priv(bt_dev_s *dev, u32 id)
{
    if (dev->priv_count <= id) {
        LOG(LOG_ERROR, "invalid id param:%u", id);
        return NULL;
    }

    return dev->priv[id];
}

s32 bt_adapter_init(bt_dev_s *dev, unsigned long arg)
{
    u32 id;
    void *priv = NULL;

    if (copy_from_user(&id, (void __user *)(uintptr_t)arg, sizeof(u32))) {
        LOG(LOG_ERROR, "copy_from_user failed");
        return -EFAULT;
    }

    priv = adapter_get_priv(dev, id);
    if (!priv) {
        return -EINVAL;
    }

    return dev->ops.init(priv);
}

s32 bt_adapter_exit(bt_dev_s *dev, unsigned long arg)
{
    void *priv = NULL;
    u32 id;

    if (copy_from_user(&id, (void __user *)(uintptr_t)arg, sizeof(u32))) {
        LOG(LOG_ERROR, "copy_from_user failed");
        return -EFAULT;
    }

    priv = adapter_get_priv(dev, id);
    if (!priv) {
        return -EINVAL;
    }

    return dev->ops.exit(priv);
}

s32 bt_adapter_write(bt_dev_s *dev, unsigned long arg)
{
    bt_xfer_buf_s info = { 0 };
    void *priv = NULL;
    s32 len;

    if (copy_from_user(&info, (void __user *)(uintptr_t)arg, sizeof(bt_xfer_buf_s))) {
        LOG(LOG_ERROR, "Copy from user failed");
        return -EFAULT;
    }

    priv = adapter_get_priv(dev, info.id);
    if (!priv) {
        return -EINVAL;
    }

    if (!info.buffer) {
        LOG(LOG_ERROR, "error:user input info.buffer is null.");
        return -EINVAL;
    }

    len = dev->ops.write(priv, info.buffer, info.len, info.timeout);
    if (len < 0) {
        /* len小于0时，说明回调函数异常，写数据失败 */
        return len;
    }

    info.len = (u32)len;
    if (copy_to_user((void __user *)(uintptr_t)arg, &info, sizeof(bt_xfer_buf_s))) {
        LOG(LOG_ERROR, "Copy to user failed");
        return -EFAULT;
    }

    return 0;
}

s32 bt_adapter_read(bt_dev_s *dev, unsigned long arg)
{
    bt_xfer_buf_s info = { 0 };
    void *priv = NULL;
    s32 len;

    if (copy_from_user(&info, (void __user *)(uintptr_t)arg, sizeof(bt_xfer_buf_s))) {
        LOG(LOG_ERROR, "Copy user file failed");
        return -EFAULT;
    }

    priv = adapter_get_priv(dev, info.id);
    if (!priv) {
        return -EINVAL;
    }

    if (!info.buffer) {
        LOG(LOG_ERROR, "bt read arg error.");
        return -EINVAL;
    }

    len = dev->ops.read(priv, info.buffer, info.len, info.timeout);
    if (len < 0) {
        /* len小于0时，说明回调函数异常，读数据失败 */
        return len;
    }

    info.len = (u32)len;
    if (copy_to_user((void __user *)(uintptr_t)arg, &info, sizeof(bt_xfer_buf_s))) {
        LOG(LOG_ERROR, "copy to user failed");
        return -EFAULT;
    }

    return 0;
}

s32 bt_adapter_async_notify(bt_dev_s *dev, unsigned long arg)
{
    void *priv = NULL;
    u32 value, id;
    u8 atn;

    if (copy_from_user(&value, (void __user *)(uintptr_t)arg, sizeof(value))) {
        LOG(LOG_ERROR, "copy from user failed");
        return -EFAULT;
    }

    atn = (u8)(value & 0x1); /* 第0位用于通知 */
    id = ((value & 0x1e) >> 1) & 0xf; /* 第1-4位用于表示bt_id */

    priv = adapter_get_priv(dev, id);
    if (!priv) {
        return -EINVAL;
    }

    dev->ops.set_atn(priv, atn);

    return 0;
}