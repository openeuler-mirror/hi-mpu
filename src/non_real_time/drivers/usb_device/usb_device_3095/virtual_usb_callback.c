// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: usb connect callback
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include "virtual_usb.h"
#include "virtual_usb_dev.h"
#include "virtual_usb_fun.h"
#include "virtual_usb_desc.h"
#include "virtual_usb_comdev.h"
#include "virtual_usb_callback.h"

#define WAIT_UDC_OK_TIME_MS     200

int virtual_usb_connect_callback(void *param)
{
    USB_CALLBACK_INFO *call_back = (USB_CALLBACK_INFO *)param;
    USB_COMPOSITE_DEV_S *dev = NULL;
    int ret = 0;

    dev = &g_usb_dev[call_back->ci.usb_id];
    down(&dev->sem);
    /*
     * This callback just works on the case that this usb device is in 'cached'.
     * No need to enter 'connect' state and just need to free 'param' memory if
     * the device is in 'connect' or 'disconnect'.
     */
    if (dev->con_sta != USB_DEVICE_CACHED) {
        usb_dwarn(dev, "Note that the device isn't in cached state.\n");
        up(&dev->sem);
        kfree(param);
        return 0;
    }

    /*
     * Give some delay to ensure that UDC driver of this device reintializes
     * completed after scene_mgmt module recevied PCIE drst interrupt.
     */
    msleep(WAIT_UDC_OK_TIME_MS);
    ret = usb_dev_ioctl_connect__(call_back->dev_info, &call_back->ci);
    if (ret) {
        usb_dinfo(dev, "the device connects failed in callback, ret = %d.\n", ret);
    }
    kfree(param);
    up(&dev->sem);

    return ret;
}

bool virtual_usb_disconnect_callback_param_check(void *c_param, const void *d_param)
{
    USB_CALLBACK_INFO *connect = (USB_CALLBACK_INFO*)c_param;
    unsigned int disconnect_id;

    if (c_param == NULL) {
        return false;
    }

    if (d_param == NULL) {
        kfree(c_param);
        return true;
    }

    disconnect_id = *((unsigned int *)d_param);
    if (connect->dev_info->dev_id == disconnect_id) {
        kfree(c_param);
        return true;
    }

    return false;
}
