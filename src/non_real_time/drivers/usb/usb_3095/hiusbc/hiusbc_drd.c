// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: hiusbc_drd.c -- DRD Mode for Hisilicon USB Controller.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include <linux/atomic.h>
#include <linux/extcon.h>
#include <linux/device.h>
#include <linux/io.h>
#include <linux/mutex.h>
#include <linux/notifier.h>
#include <linux/of.h>

#include "hiusbc_core.h"
#include "hiusbc_gadget.h"
#include "hiusbc_usr_api.h"
#include "drd_cdev.h"

static const struct hiusbc_drd_ops *drd_ops = &hiusbc_drd_cdev_ops;

struct hiusbc_drd_cls_data g_drd_cls = {
    .cls = NULL,
    .drd_major = 0,
    .ref = ATOMIC_INIT(0),
    .lock = __MUTEX_INITIALIZER(g_drd_cls.lock),
};

#define HISUBC_DRD_DEV_NUM  2

static int hiusbc_create_drd_class(struct hiusbc *hiusbc)
{
    struct class *cls;
    int ret;

    mutex_lock(&g_drd_cls.lock);
    if (!g_drd_cls.cls) {
        cls = class_create(THIS_MODULE, "usbdrd");
        if (IS_ERR(cls)) {
            dev_err(hiusbc->dev, "create usbdrd class failed.\n");
            ret = PTR_ERR(cls);
            goto free_mutex;
        }
        ret = alloc_chrdev_region(&g_drd_cls.drd_major, 0, HISUBC_DRD_DEV_NUM, "usbdrd");
        if (ret < 0) {
            dev_err(hiusbc->dev, "alloc chrdev region failed, ret = %d.\n", ret);
            goto destroy_cls;
        }
        g_drd_cls.cls = cls;
    }
    atomic_inc(&g_drd_cls.ref);
    mutex_unlock(&g_drd_cls.lock);

    return 0;

destroy_cls:
    class_destroy(cls);

free_mutex:
    mutex_unlock(&g_drd_cls.lock);
    return ret;
}

static void hiusbc_destroy_drd_class(void)
{
    mutex_lock(&g_drd_cls.lock);
    if (atomic_dec_and_test(&g_drd_cls.ref)) {
        unregister_chrdev_region(g_drd_cls.drd_major, HISUBC_DRD_DEV_NUM);
        class_destroy(g_drd_cls.cls);
        g_drd_cls.cls = NULL;
    }
    mutex_unlock(&g_drd_cls.lock);
}

int hiusbc_drd_init(struct hiusbc *hiusbc)
{
    int ret;

    ret = hiusbc_create_drd_class(hiusbc);
    if (ret) {
        return ret;
    }

    if (drd_ops && drd_ops->init) {
        ret = drd_ops->init(hiusbc);
        if (ret) {
            goto destroy_class;
        }
    }

    return 0;

destroy_class:
    hiusbc_destroy_drd_class();

    return ret;
}

void hiusbc_drd_exit(struct hiusbc *hiusbc)
{
    if (drd_ops && drd_ops->exit) {
        drd_ops->exit(hiusbc);
    }

    hiusbc_destroy_drd_class();
}
