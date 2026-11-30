// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: virtual usb driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include <asm/byteorder.h>
#include <asm/io.h>
#include <asm/unaligned.h>
#include <linux/errno.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/delay.h>
#include <linux/ioport.h>
#include <linux/sched.h>
#include <linux/init.h>
#include <linux/timer.h>
#include <linux/list.h>
#include <linux/interrupt.h>
#include <linux/device.h>
#include <linux/wait.h>
#include <linux/hid.h>
#include <linux/dma-mapping.h>
#include <linux/usb/ch9.h>
#include <linux/usb/gadget.h>
#include <linux/cdev.h>
#include <linux/proc_fs.h>
#include <linux/uaccess.h>
#include <linux/version.h>

#include "comm_knl_api.h"
#include "usb_drv.h"
#include "virtual_usb_dev.h"
#include "virtual_usb_ioctl.h"
#include "virtual_usb_comdev.h"
#include "dfx_module_api.h"
#include "scene_mgmt_ubmc_usr_api.h"

USB_DEV_COUNTER_S g_usb_dev_counter = {
    .releasing = 0,
    .counter = 0,
    .lock = __SPIN_LOCK_INITIALIZER(g_usb_dev_counter.lock),
};

USB_COMPOSITE_DEV_S g_usb_dev[USB_DEV_NUM_MAX] = {
    { .dev_id = 0, .con_sta = USB_DEVICE_DISCONNECT },  /* usb id 0 */
    { .dev_id = 1, .con_sta = USB_DEVICE_DISCONNECT },  /* usb id 1 */
    { .dev_id = 2, .con_sta = USB_DEVICE_DISCONNECT },  /* usb id 2 */
    { .dev_id = 3, .con_sta = USB_DEVICE_DISCONNECT },  /* usb id 3 */
    { .dev_id = 4, .con_sta = USB_DEVICE_DISCONNECT },  /* usb id 4 */
    { .dev_id = 5, .con_sta = USB_DEVICE_DISCONNECT },  /* usb id 5 */
};

void virtual_usb_dev_release(USB_COMPOSITE_DEV_S *dev, unsigned int usb_id)
{
    down(&dev->sem);
    if (dev->con_sta == USB_DEVICE_CACHED) {
        /*
         * Need to free dev->sem to prevent deadlock in the case that scene_mgmt
         * hold callback_mutex first in callback().
         * Here is safety to free dev->sem, because the safe invocation of the
         * callback is the responsibility of the callback_mutex in scene_mgmt.
         */
        up(&dev->sem);
        scene_mgmt_hrst_callback_unregister(virtual_usb_connect_callback,
                                            virtual_usb_disconnect_callback_param_check,
                                            &usb_id);
        down(&dev->sem);
    }

    /*
     * Note: the connect state of this deivce may change from 'cached' to
     * 'connect' in virtual_usb_connect_callback().
     */
    if (dev->con_sta == USB_DEVICE_CONNECT) {
        usb_dev_detach_driver(dev);
    }
    dev->con_sta = USB_DEVICE_DISCONNECT;
    up(&dev->sem);
}

static long usb_dev_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)
{
    switch (cmd) {
        case USB_CMD_READ:
            return usb_dev_ioctl_read(filp, arg);
        case USB_CMD_WRITE:
            return usb_dev_ioctl_write(filp, arg);
        case USB_CMD_CONNECT:
            return usb_dev_ioctl_connect(filp, arg);
        case USB_CMD_DISCONNECT:
            return usb_dev_ioctl_disconnect(filp, arg);
        case USB_CMD_CONN_STA_GET:
            return usb_dev_ioctl_get_connect_state(filp, arg);
        default:
            return -EINVAL;
    }
}

static int usb_dev_open(struct inode * const inodes, struct file *files)
{
    USB_DEV_COUNTER_S *counter = &g_usb_dev_counter;
    int ret = -EBUSY;

    spin_lock(&counter->lock);
    if (!counter->releasing) {
        counter->counter++;
        ret = 0;
    }
    spin_unlock(&counter->lock);

    return ret;
}

static int usb_dev_release(struct inode * const inodes, struct file *files)
{
    USB_DEV_COUNTER_S *counter = &g_usb_dev_counter;
    unsigned int i;
    int val;

    spin_lock(&counter->lock);
    val = counter->counter ? 1 : 0;
    counter->counter -= val;
    counter->releasing = (!counter->counter && val) ? 1 : 0;
    spin_unlock(&counter->lock);

    if (!counter->releasing) {
        return 0;
    }

    for (i = 0; i < USB_ARRAY_SIZE(g_usb_dev); i++) {
        virtual_usb_dev_release(&g_usb_dev[i], g_usb_dev[i].dev_id);
    }

    spin_lock(&counter->lock);
    counter->releasing = 0;
    spin_unlock(&counter->lock);
    return 0;
}

static cdev_st g_usb_dev_st;
static struct file_operations g_usb_dev_fops = {
    .open = usb_dev_open,
    .release = usb_dev_release,
    .unlocked_ioctl = usb_dev_ioctl,
    .owner = THIS_MODULE,
};

static int __init usb_dev_probe(void)
{
    unsigned char i;
    int ret;

    for (i = 0; i < USB_ARRAY_SIZE(g_usb_dev); i++) {
        ret = usb_dev_init(&g_usb_dev[i]);
        if (ret) {
            goto error_exit;
        }
    }

    ret = comm_init_dev(&g_usb_dev_st, &g_usb_dev_fops, "usb_composite");
    if (ret) {
        goto error_exit;
    }

    ret = dfx_lastword_register("usb_subsys", LASTWORD_MODULE_USB, usb_dev_dfx_refresh, NULL);
    if (ret) {
        usb_composite_err("usb_subsys lastword register failed with ret = %d\n", ret);
        goto cleanup_dev;
    }
    return 0;

cleanup_dev:
    comm_cleanup_dev(&g_usb_dev_st);

error_exit:
    for (i = 0; i < USB_ARRAY_SIZE(g_usb_dev); i++) {
        usb_dev_cleanup(&g_usb_dev[i]);
    }
    return ret;
}

static void __exit usb_dev_remove(void)
{
    unsigned int i;

    dfx_lastword_unregister(LASTWORD_MODULE_USB);
    comm_cleanup_dev(&g_usb_dev_st);

    for (i = 0; i < USB_ARRAY_SIZE(g_usb_dev); i++) {
        virtual_usb_dev_release(&g_usb_dev[i], g_usb_dev[i].dev_id);
    }

    for (i = 0; i < USB_ARRAY_SIZE(g_usb_dev); i++) {
        usb_dev_free_descs(&g_usb_dev[i]);
        usb_dev_cleanup(&g_usb_dev[i]);
    }
}

module_init(usb_dev_probe);
module_exit(usb_dev_remove);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("USB device driver for the Hisilicon USB Device Controller");
