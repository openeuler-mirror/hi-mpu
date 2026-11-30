// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: none
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include "comm_knl_api.h"
#include "secfwlog_core.h"
#include "secfwlog_alarm.h"

static s32 secfwlog_register_eventfd(secfwlog_dev_s *dev, s32 efd)
{
    struct eventfd_ctx *ctx;

    if (dev->e_ctx) {
        LOG(LOG_ERROR, "secfwlog event has been registered.");
        return -EINVAL;
    }

    ctx = eventfd_ctx_fdget(efd);
    if (IS_ERR(ctx)) {
        LOG(LOG_ERROR, "can not get eventfd");
        return -EFAULT;
    }
    dev->e_ctx = ctx;

    return 0;
}

static void secfwlog_unregister_eventfd(secfwlog_dev_s *dev)
{
    if (dev->e_ctx) {
        eventfd_ctx_put(dev->e_ctx);
        dev->e_ctx = NULL;
    }

    return;
}

static s32 secfwlog_alarm_handler(unsigned long para)
{
    secfwlog_dev_s *dev = (secfwlog_dev_s *)(uintptr_t)para;

    if (!dev->e_ctx) {
        LOG(LOG_ERROR, "secfwlog event is empty.");
        return -EINVAL;
    }

    LOG(LOG_PRINT, "secfwlog index is up to threshold, alarm to user.");
    /* 返回值为增加的值(1)，不判断 */
    (void)eventfd_signal(dev->e_ctx, 1);

    return 0;
}

static s32 secfwlog_register_alarm_intr(secfwlog_dev_s *dev)
{
    subsys_rst_callbacks_s secfwlog_handle = { NULL };

    secfwlog_handle.raise_handle = secfwlog_alarm_handler;
    if (subsys_rst_callback_register(SUBSYS_SECFW_LOG, 0, &secfwlog_handle, (uintptr_t)dev)) {
        LOG(LOG_ERROR, "secfwlog alarm callback register failed.");
        return -EINVAL;
    }

    return 0;
}

static void secfwlog_unregister_alarm_intr(secfwlog_dev_s *dev)
{
    subsys_rst_callbacks_s secfwlog_handle = { NULL };

    if (subsys_rst_callback_register(SUBSYS_SECFW_LOG, 0, &secfwlog_handle, 0)) {
        LOG(LOG_ERROR, "secfwlog alarm callback unregister failed.");
    }

    return;
}

s32 secfwlog_alarm_enable(void *secfwlog_dev, s32 efd)
{
    secfwlog_dev_s *dev = (secfwlog_dev_s *)secfwlog_dev;
    s32 ret;

    ret = secfwlog_register_eventfd(dev, efd);
    if (ret) {
        LOG(LOG_ERROR, "secfwlog register event failed.");
        return ret;
    }

    ret = secfwlog_register_alarm_intr(dev);
    if (ret) {
        LOG(LOG_ERROR, "secfwlog register alarm interrupt failed.");
        secfwlog_unregister_eventfd(dev);
        return ret;
    }

    LOG(LOG_PRINT, "secfwlog alarm enable.");

    return 0;
}

s32 secfwlog_alarm_disable(void *secfwlog_dev)
{
    secfwlog_dev_s *dev = (secfwlog_dev_s *)secfwlog_dev;

    secfwlog_unregister_alarm_intr(dev);
    secfwlog_unregister_eventfd(dev);

    LOG(LOG_PRINT, "secfwlog alarm disable.");

    return 0;
}