// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: virtual usb driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef __VIRTUAL_USB_COMPOSITER_H__
#define __VIRTUAL_USB_COMPOSITER_H__

#include "virtual_usb.h"

void usb_dev_detach_driver(USB_COMPOSITE_DEV_S *dev);
int usb_dev_write(USB_COMPOSITE_DEV_S * const dev, USB_COMP_BUFFER_S *wi);
int usb_dev_ioctl_read(const struct file *filp, unsigned long arg);
int usb_dev_ioctl_write(const struct file *filp, unsigned long arg);
int usb_dev_ioctl_connect__(USB_COMPOSITE_DEV_S *dev, USB_COMP_CONNECT_S * const ci);
int usb_dev_ioctl_connect(const struct file *filp, unsigned long arg);
int usb_dev_ioctl_disconnect(const struct file *filp, unsigned long arg);
void usb_dev_dfx_refresh(void *arg);
int usb_dev_init(USB_COMPOSITE_DEV_S *dev);
void usb_dev_free_descs(USB_COMPOSITE_DEV_S * const dev);
void usb_dev_cleanup(USB_COMPOSITE_DEV_S * const dev);
unsigned short usb_dev_speed_value(const USB_COMPOSITE_DEV_S *dev);
USB_FUNCTION_S *usb_dev_ctrlrequest2function(USB_COMPOSITE_DEV_S * const dev, const struct usb_ctrlrequest *ctrl);
int usb_dev_gen_dt_product(USB_COMPOSITE_DEV_S *dev);
void usb_dev_set_vender_id(USB_COMPOSITE_DEV_S *dev);
unsigned int usb_dev_get_max_id(void);
int usb_dev_hold(USB_COMPOSITE_DEV_S * const dev);
int usb_dev_read(USB_COMPOSITE_DEV_S * const dev, USB_COMP_BUFFER_S *ri);
void usb_dev_put(USB_COMPOSITE_DEV_S * const dev);
int usb_dev_check_for_flist(USB_COMPOSITE_DEV_S * const dev, unsigned int *flist, unsigned int fcnt);
void usb_dev_function_update(USB_COMPOSITE_DEV_S * const dev, const unsigned int *flist, unsigned int fcnt);
int usb_dev_attach_driver(USB_COMPOSITE_DEV_S *dev);

#endif /* __VIRTUAL_USB_COMPOSITER_H__ */