// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: virtual usb driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef __VIRTUAL_USB_DESCRIPTOR_H__
#define __VIRTUAL_USB_DESCRIPTOR_H__

#include "virtual_usb.h"

int usb_dev_function_copy_descriptors__(USB_FUNCTION_S *f);
int usb_dev_function_copy_ss_descriptors__(USB_FUNCTION_S * const f);
int usb_dev_get_hid_report_descriptor(USB_COMPOSITE_DEV_S *dev, const struct usb_ctrlrequest *ctrl);
int usb_dev_get_dt_string(USB_COMPOSITE_DEV_S *dev, const struct usb_ctrlrequest *ctrl);
int usb_dev_copy_descs(USB_COMPOSITE_DEV_S *dev);
inline const char *usb_dev_function_keboard_hid(USB_FUNCTION_S *f);
inline const char *usb_dev_function_mouse_hid(USB_FUNCTION_S *f);

#endif /* __VIRTUAL_USB_DESCRIPTOR_H__ */