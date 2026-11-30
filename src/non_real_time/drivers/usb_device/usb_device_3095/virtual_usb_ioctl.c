// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: virtual usb ioctl.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include "virtual_usb.h"
#include "virtual_usb_dev.h"
#include "scene_mgmt_ubmc_usr_api.h"
#include "virtual_usb_comdev.h"
#include "virtual_usb_ioctl.h"

int usb_dev_ioctl_read(const struct file *filp, unsigned long arg)
{
    USB_COMPOSITE_DEV_S *dev = NULL;
    USB_COMP_BUFFER_S ri;
    int b, l;
    int ret;

    usb_ts_increase(total_read);

    if (copy_from_user(&ri, (void __user *)(uintptr_t)arg,
        sizeof(USB_COMP_BUFFER_S))) {
        usb_ts_increase(read_copyfrom_error);
        return -EFAULT;
    }

    b = !(ri.buf);
    l = !(ri.len);
    if ((b != l) || !ri.buf || ri.usb_id >= USB_DEV_NUM_MAX) {
        ret = -EINVAL;
        ri.result = HWUSB_EINVAL;
        usb_ts_increase(read_invalid_information);
        goto EXIT;
    }

    ri.timeout = ri.timeout ? ri.timeout : USB_DEV_MAX_TIMEOUT;
    ri.timeout = min_t(unsigned int, ri.timeout, USB_DEV_MAX_TIMEOUT);
    ri.timeout = max_t(unsigned int, ri.timeout, USB_DEV_MIN_TIMEOUT);

    dev = &g_usb_dev[ri.usb_id];
    usb_ds_increase(dev, dev_read);

    ret = usb_dev_hold(dev);
    if (ret) {
        usb_ds_increase(dev, read_hold_timeout);
        ri.result = HWUSB_DEVRESET;
    } else {
        ret = usb_dev_read(dev, &ri);
        usb_dev_put(dev);
    }
EXIT:
    if (copy_to_user((void __user *)(uintptr_t)arg, &ri, sizeof(USB_COMP_BUFFER_S))) {
        ret = -EFAULT;
        usb_ts_increase(read_copyto_error);
    }
    return ret;
}

int usb_dev_ioctl_write(const struct file *filp, unsigned long arg)
{
    USB_COMPOSITE_DEV_S *dev = NULL;
    USB_COMP_BUFFER_S wi;
    int b, l;
    int ret;

    usb_ts_increase(total_write);

    if (copy_from_user(&wi, (void __user *)(uintptr_t)arg, sizeof(USB_COMP_BUFFER_S))) {
        usb_ts_increase(write_copyfrom_error);
        return -EFAULT;
    }

    b = !(wi.buf);
    l = !(wi.len);
    /*
     * Application may send a empty packet (buf == NULL) which is normal process,
     * like function is CDROM. So here need to allow 'buf' is NULL, or it may
     * fail to mount.
     */
    if ((b != l) || (wi.usb_id >= USB_DEV_NUM_MAX)) {
        ret = -EINVAL;
        wi.result = HWUSB_EINVAL;
        usb_ts_increase(write_invalid_information);
        goto EXIT;
    }

    wi.timeout = wi.timeout ? wi.timeout : USB_DEV_MAX_TIMEOUT;
    wi.timeout = min_t(unsigned int, wi.timeout, USB_DEV_MAX_TIMEOUT);
    wi.timeout = max_t(unsigned int, wi.timeout, USB_DEV_MIN_TIMEOUT);

    dev = &g_usb_dev[wi.usb_id];
    usb_ds_increase(dev, dev_write);

    ret = usb_dev_hold(dev);
    if (ret) {
        usb_ds_increase(dev, write_hold_timeout);
        wi.result = HWUSB_DEVRESET;
    } else {
        ret = usb_dev_write(dev, &wi);
        usb_dev_put(dev);
    }
EXIT:
    if (copy_to_user((void __user *)(uintptr_t)arg, &wi, sizeof(USB_COMP_BUFFER_S))) {
        ret = -EFAULT;
        usb_ts_increase(write_copyto_error);
    }
    return ret;
}

static const char *usb_device_conn_sta_to_str(unsigned int con_sta)
{
    const char *conn_sta_to_str[] = {
        "disconnected", "cached", "connected"
    };

    if (con_sta > USB_DEVICE_CONNECT) {
        return "unknown";
    }

    return conn_sta_to_str[con_sta];
}

int usb_dev_ioctl_connect__(USB_COMPOSITE_DEV_S *dev, USB_COMP_CONNECT_S * const ci)
{
    int ret;

    usb_dev_function_update(dev, ci->fn_list, ci->fn_cnt);
    ret = usb_dev_attach_driver(dev);
    msleep(800);  /* 延时800ms */
    return ret;
}

static unsigned int usb_dev_usbid_to_host_type(unsigned int usb_id)
{
    if (scene_mgmt_is_ic_scenario() || scene_mgmt_is_single_host()) {
        return SCENE_MGMT_HOST0;
    }

    if (usb_id == UHUB_DEVICE_ID0 || usb_id == UHUB_DEVICE_ID3) {
        return SCENE_MGMT_HOST0;
    }

    return SCENE_MGMT_HOST1;
}

static bool usb_dev_is_hp_usb(unsigned int usb_id)
{
    return usb_id == UHUB_DEVICE_ID4 || usb_id == UHUB_DEVICE_ID5;
}

static int usb_dev_connect_prepare(unsigned long arg, USB_CALLBACK_INFO **out_info)
{
    USB_CALLBACK_INFO *info;

    info = kzalloc(sizeof(USB_CALLBACK_INFO), GFP_KERNEL);
    if (!info) {
        return -ENOMEM;
    }

    if (copy_from_user(&info->ci, (void __user *)(uintptr_t)arg,
                       sizeof(USB_COMP_CONNECT_S))) {
        usb_ts_increase(connect_copyfrom_error);
        kfree(info);
        return -EFAULT;
    }

    if (info->ci.usb_id >= USB_DEV_NUM_MAX ||
        info->ci.fn_cnt > USB_FUNC_NUM_MAX) {
        usb_ts_increase(connect_invalid_information);
        kfree(info);
        return -EINVAL;
    }

    *out_info = info;
    return 0;
}

static int usb_dev_connect_check_dev(USB_CALLBACK_INFO *info,
                                     USB_COMPOSITE_DEV_S **out_dev)
{
    USB_COMPOSITE_DEV_S *dev;
    int ret;

    dev = &g_usb_dev[info->ci.usb_id];

    ret = usb_dev_check_for_flist(dev, info->ci.fn_list, info->ci.fn_cnt);
    if (ret) {
        usb_ds_increase(dev, connect_flist_error);
        usb_demerg(dev, "function list error. (%d)\n", ret);
        return ret;
    }

    info->dev_info = dev;
    *out_dev = dev;

    usb_dinfo(dev, "command connect. function count %u \n", info->ci.fn_cnt);

    return 0;
}

static int usb_dev_connect_do(USB_COMPOSITE_DEV_S *dev,
                              USB_CALLBACK_INFO **info_ptr)
{
    int ret;
    USB_CALLBACK_INFO *info = *info_ptr;

    down(&dev->sem);
    if (dev->con_sta != USB_DEVICE_DISCONNECT) {
        ret = -EBUSY;
        usb_derr(dev, "the device is in %s state, ret = %d.\n",
                 usb_device_conn_sta_to_str(dev->con_sta), ret);
        goto out;
    }

    /* 对于uhub device, connect失败注册钩子到scene_mgmt，延迟到host解复位后connect. */
    ret = usb_dev_ioctl_connect__(dev, &info->ci);
    if (ret && !usb_dev_is_hp_usb(info->ci.usb_id)) {
        /*
         * 向框架挂接钩子前需先给设备设置状态，确保钩子挂上后，钩子中的回调看到
         * 的设备状态就是cached状态. 注册失败则返回失败，不修改设备状态.
         */
        dev->con_sta = USB_DEVICE_CACHED;
        ret = scene_mgmt_hrst_callback_register(
            virtual_usb_connect_callback,
            info,
            SCENE_MGMT_HRST_CALLBACK_ONCE,
            usb_dev_usbid_to_host_type(info->ci.usb_id));
        if (ret) {
            dev->con_sta = USB_DEVICE_DISCONNECT;
            goto out;
        }

        up(&dev->sem);
        *info_ptr = NULL;
        return ret;
    }

out:
    up(&dev->sem);
    return ret;
}

int usb_dev_ioctl_connect(const struct file *filp, unsigned long arg)
{
    USB_CALLBACK_INFO *info = NULL;
    USB_COMPOSITE_DEV_S *dev = NULL;
    int ret;

    usb_ts_increase(total_connect);

    ret = usb_dev_connect_prepare(arg, &info);
    if (ret) {
        return ret;
    }

    ret = usb_dev_connect_check_dev(info, &dev);
    if (ret) {
        goto out_free;
    }

    ret = usb_dev_connect_do(dev, &info);

out_free:
    kfree(info);
    return ret;
}

int usb_dev_ioctl_disconnect(const struct file *filp, unsigned long arg)
{
    USB_COMPOSITE_DEV_S *dev = NULL;
    USB_COMP_CONNECT_S ci;

    usb_ts_increase(total_disconnect);

    if (copy_from_user(&ci, (void __user *)(uintptr_t)arg, sizeof(USB_COMP_CONNECT_S))) {
        usb_ts_increase(disconnect_copyfrom_error);
        return -EFAULT;
    }

    if (ci.usb_id >= USB_DEV_NUM_MAX) {
        usb_ts_increase(disconnect_invalid_information);
        return -EINVAL;
    }

    dev = &g_usb_dev[ci.usb_id];
    usb_dinfo(dev, "command disconnect \n");
    virtual_usb_dev_release(dev, ci.usb_id);
    msleep(200);  /* 延时200ms */

    return 0;
}

static void usb_get_connect_state(USB_COMPOSITE_DEV_S *dev, USB_DEV_STATE_S *stat)
{
    unsigned char i;

    stat->usb_id = dev->dev_id;
    stat->conn_state = dev->con_sta;
    stat->fn_cnt = dev->fcnt;
    for (i = 0; i < dev->fcnt; i++) {
        stat->fn_list[i] = dev->intf[i].function;
    }
}

int usb_dev_ioctl_get_connect_state(const struct file *filp, unsigned long arg)
{
    USB_COMPOSITE_DEV_S *dev = NULL;
    USB_DEV_STATE_S stat = {0};

    if (copy_from_user(&stat, (void __user *)(uintptr_t)arg, sizeof(USB_DEV_STATE_S))) {
        return -EFAULT;
    }

    if (stat.usb_id >= USB_DEV_NUM_MAX) {
        return -EINVAL;
    }

    dev = &g_usb_dev[stat.usb_id];
    down(&dev->sem);
    usb_get_connect_state(dev, &stat);
    up(&dev->sem);

    if (copy_to_user((void __user *)(uintptr_t)arg, &stat, sizeof(USB_DEV_STATE_S))) {
        return -EFAULT;
    }

    return 0;
}
