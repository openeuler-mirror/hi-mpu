// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: usb export driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/ioport.h>
#include <linux/io.h>
#include <linux/of.h>
#include <linux/of_platform.h>
#include "comm_knl_api.h"
#include "usb_drv.h"
#include "usb_common.h"
#include "usb_debugfs.h"

int usb_id2name(unsigned int id, char *name, unsigned int max_len)
{
    struct usb_dev_manager *udm = to_udev_manager();
    struct platform_device *child_pdev;
    struct usb_dev_info *udev = NULL;
    int ret;

    if (!max_len || !name || (id >= udm->udc_nums)) {
        return -EINVAL;
    }

    mutex_lock(&udm->lock);
    if (!test_bit(id, &udm->id_bitmap)) {
        ret = -ENODEV;
        LOG(LOG_ERROR, "usbid(%u) is invalid, must be in bitmap(0x%lx).",
            id, udm->id_bitmap);
        goto out;
    }
    if (!udm->udc[id]) {
        ret = -ENODEV;
        LOG(LOG_ERROR, "The peripheral device of udc with usbid-%u hasn't started to initialize.", id);
        goto out;
    }

    udev = udm->udc[id];
    child_pdev = of_find_device_by_node(udev->child_np);
    if (!child_pdev) {
        ret = -ENODEV;
        LOG(LOG_ERROR, "The platform device of udc with usbid-%u hasn't been created.", id);
        goto out;
    }

    LOG(LOG_PRINT, "usbid<%u> hit", id);
    (void)memset_s(name, max_len, 0, max_len);
    ret = snprintf_s(name, max_len, max_len - 1, "%s", dev_name(&child_pdev->dev));
    if (ret < 0) {
        LOG(LOG_ERROR, "failed to call snprintf_s %d.", ret);
        ret = -EFAULT;
        goto out;
    }
    LOG(LOG_PRINT, "usbid<%u> name<%s>", id, name);

    ret = 0;
out:
    mutex_unlock(&udm->lock);

    return ret;
}
EXPORT_SYMBOL(usb_id2name);

int usb_name2id(const char *name, unsigned int *id)
{
    struct usb_dev_manager *udm = to_udev_manager();
    struct usb_dev_info *udev, *tmp;
    const char *usb_name;
    struct platform_device *child_pdev;
    int ret = -ENODEV;

    if (!name || !id) {
        return -EINVAL;
    }

    mutex_lock(&udm->lock);
    list_for_each_entry_safe(udev, tmp, &udm->udev_list, entry) {
        if (!udev->child_np) {
            continue;
        }

        child_pdev = of_find_device_by_node(udev->child_np);
        if (!child_pdev) {
            continue;
        }

        usb_name = dev_name(&child_pdev->dev);
        if (usb_name && !strcmp(name, usb_name) && udev->usb_id != USBC_INVALID_ID) {
            *id = udev->usb_id;
            platform_device_put(child_pdev);
            ret = 0;
            goto out;
        }
        platform_device_put(child_pdev);
    }

out:
    mutex_unlock(&udm->lock);

    return ret;
}
EXPORT_SYMBOL(usb_name2id);
