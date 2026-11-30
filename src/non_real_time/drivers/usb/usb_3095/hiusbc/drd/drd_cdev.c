// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: usb drd driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include <linux/cdev.h>
#include <linux/version.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/semaphore.h>
#include <linux/spinlock.h>
#include <linux/platform_device.h>
#include <linux/pm.h>
#include <linux/list.h>
#include <linux/uaccess.h>
#include "usb_drv.h"
#include "hiusbc_usr_api.h"
#include "hiusbc_core.h"
#include "drd_cdev.h"

struct drd_cdev {
    unsigned int usb_id;
    struct hiusbc *hiusbc;
    struct list_head entry;
    struct device dev;
    struct cdev cdev;
};

#define DRD_CDEV_BUFSIZE 32

struct semaphore g_drd_cdev_sem = __SEMAPHORE_INITIALIZER(g_drd_cdev_sem, 1);
static struct list_head g_drd_cdev_head = LIST_HEAD_INIT(g_drd_cdev_head);

static int drd_cdev_role_set(struct drd_cdev *drd, void *arg)
{
    unsigned int mode = *((unsigned int *)arg);
    struct hiusbc *hiusbc = drd->hiusbc;
    int ret;

    if (!hiusbc || (hiusbc->support_dr_mode != HIUSBC_DR_MODE_BOTH)) {
        return -EINVAL;
    }

    switch (mode) {
        case USB_DRD_HOST:
            ret = hiusbc_set_mode(hiusbc, HIUSBC_DR_MODE_HOST);
            break;
        case USB_DRD_DEVICE:
            ret = hiusbc_set_mode(hiusbc, HIUSBC_DR_MODE_DEVICE);
            break;
        default:
            return -EINVAL;
    }

    return ret;
}

static int drd_cdev_role_get(struct drd_cdev *drd, void *arg)
{
    unsigned int *mode = (unsigned int *)arg;
    struct hiusbc *hiusbc = drd->hiusbc;
    int ret = 0;

    if (!hiusbc) {
        return -EINVAL;
    }

    mutex_lock(&hiusbc->mutex);
    switch (drd->hiusbc->current_dr_mode) {
        case HIUSBC_DR_MODE_HOST:
            *mode = USB_DRD_HOST;
            break;
        case HIUSBC_DR_MODE_DEVICE:
            *mode = USB_DRD_DEVICE;
            break;
        case HIUSBC_DR_MODE_BOTH:
            *mode = USB_DRD_OTG;
            break;
        default:
            ret = -EFAULT;
    }
    mutex_unlock(&hiusbc->mutex);

    return ret;
}

static int drd_cdev_open(struct inode *inodes, struct file *files)
{
    struct cdev *cdev = inodes->i_cdev;
    struct drd_cdev *drd = container_of(cdev, struct drd_cdev, cdev);

    files->private_data = drd;
    return 0;
}

static int drd_cdev_release(struct inode *inodes, struct file *files)
{
    files->private_data = NULL;
    return 0;
}

static long drd_cdev_ioctl_process(struct drd_cdev *drd, unsigned int cmd, void *arg)
{
    switch (cmd) {
        case USB_CMD_DRD_SET:
            return drd_cdev_role_set(drd, arg);
        case USB_CMD_DRD_GET:
            return drd_cdev_role_get(drd, arg);
        default:
            return -ENOSYS;
    }
}

static long drd_cdev_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)
{
    struct drd_cdev *drd = filp->private_data;
    char cmd_buffer[DRD_CDEV_BUFSIZE] = {0};
    int ret;

    if (!drd) {
        return -EFAULT;
    }

    if ((_IOC_SIZE(cmd) > sizeof(cmd_buffer)) || !arg ||
        copy_from_user(cmd_buffer, (void __user*)(uintptr_t)arg, _IOC_SIZE(cmd))) {
        return -EFAULT;
    }

    ret = drd_cdev_ioctl_process(drd, cmd, (void *)cmd_buffer);
    if (!ret && (_IOC_DIR(cmd) & _IOC_READ)) {
        if (copy_to_user((void __user*)(uintptr_t)arg, cmd_buffer, _IOC_SIZE(cmd))) {
            return -EFAULT;
        }
    }

    return ret;
}

static const struct file_operations g_drd_cdev_ops = {
    .open = drd_cdev_open,
    .release = drd_cdev_release,
    .unlocked_ioctl = drd_cdev_ioctl,
};

static void drd_cdev_mem_release(struct device *dev)
{
    struct drd_cdev *drd = container_of(dev, struct drd_cdev, dev);

    kfree(drd);
}

static int drd_cdev_init(struct hiusbc *hiusbc)
{
    struct drd_cdev *drd = NULL;
    int ret;

    if (hiusbc->support_dr_mode != HIUSBC_DR_MODE_BOTH) {
        return -EINVAL;
    }

    down(&g_drd_cdev_sem);
    list_for_each_entry(drd, &g_drd_cdev_head, entry) {
        if (drd->hiusbc == hiusbc) {
            ret = -EINVAL;
            goto up_sem;
        }
    }

    drd = kzalloc(sizeof(*drd), GFP_KERNEL);
    if (!drd) {
        ret = -ENOMEM;
        goto up_sem;
    }

    ret = usb_name2id(kobject_name(&hiusbc->dev->kobj), &drd->usb_id);
    if (ret) {
        goto free_drd;
    }

    device_initialize(&drd->dev);
    drd->dev.devt = MKDEV(MAJOR(g_drd_cls.drd_major), drd->usb_id - DRD_USB_ID_START);
    drd->dev.class = g_drd_cls.cls;
    drd->dev.parent = hiusbc->dev;
    drd->dev.release = drd_cdev_mem_release;
    ret = dev_set_name(&drd->dev, "usbdrd%u", drd->usb_id);
    if (ret) {
        goto free_drd;
    }

    cdev_init(&drd->cdev, &g_drd_cdev_ops);
    drd->cdev.owner = THIS_MODULE;
    ret = cdev_device_add(&drd->cdev, &drd->dev);
    if (ret) {
        dev_err(&drd->dev, "add cdev device failed, ret = %d.\n", ret);
        goto free_drd;
    }

    drd->hiusbc = hiusbc;
    list_add_tail(&drd->entry, &g_drd_cdev_head);
    up(&g_drd_cdev_sem);

    return 0;

free_drd:
    kfree(drd);
up_sem:
    up(&g_drd_cdev_sem);

    return ret;
}

static void drd_cdev_exit(struct hiusbc *hiusbc)
{
    struct drd_cdev *drd = NULL;
    struct drd_cdev *tmp_drd = NULL;

    down(&g_drd_cdev_sem);
    list_for_each_entry_safe(drd, tmp_drd, &g_drd_cdev_head, entry) {
        if (drd->hiusbc == hiusbc) {
            list_del(&drd->entry);
            cdev_device_del(&drd->cdev, &drd->dev);
            put_device(&drd->dev);
        }
    }
    up(&g_drd_cdev_sem);

    return;
}

const struct hiusbc_drd_ops hiusbc_drd_cdev_ops = {
    .init = drd_cdev_init,
    .exit = drd_cdev_exit,
};
EXPORT_SYMBOL_GPL(hiusbc_drd_cdev_ops);
