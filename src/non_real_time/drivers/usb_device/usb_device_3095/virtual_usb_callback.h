// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: virtual usb callback.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef __VIRTUAL_USB_CALLBACK_H__
#define __VIRTUAL_USB_CALLBACK_H__

#include "virtual_usb.h"
#include "virtual_usb_dev.h"

typedef struct {
    USB_COMPOSITE_DEV_S *dev_info;
    USB_COMP_CONNECT_S ci;
} USB_CALLBACK_INFO;

int virtual_usb_connect_callback(void *param);
bool virtual_usb_disconnect_callback_param_check(void *c_param, const void *d_param);

#endif /* __VIRTUAL_USB_CALLBACK_H__ */