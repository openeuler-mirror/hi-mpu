// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: virtual usb ioctl.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef __VIRTUAL_USB_IOCTL_H__
#define __VIRTUAL_USB_IOCTL_H__

#include "virtual_usb_callback.h"

int usb_dev_ioctl_read(const struct file *filp, unsigned long arg);
int usb_dev_ioctl_write(const struct file *filp, unsigned long arg);
int usb_dev_ioctl_connect__(USB_COMPOSITE_DEV_S *dev, USB_COMP_CONNECT_S * const ci);
int usb_dev_ioctl_connect(const struct file *filp, unsigned long arg);
int usb_dev_ioctl_disconnect(const struct file *filp, unsigned long arg);
int usb_dev_ioctl_get_connect_state(const struct file *filp, unsigned long arg);

#endif /* __VIRTUAL_USB_IOCTL_H__ */