// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: virtual usb driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef __VIRTUAL_USB_FUNC_H__
#define __VIRTUAL_USB_FUNC_H__

#include "virtual_usb.h"

const char *usb_dev_function_name(unsigned int function);
USB_FUNCTION_S *usb_dev_function(USB_COMPOSITE_DEV_S * const dev, unsigned int function);
int usb_dev_function_abs(const USB_FUNCTION_S *f);
int usb_dev_function_keyboard(const USB_FUNCTION_S *f);
int usb_dev_function_mouse(const USB_FUNCTION_S *f);
void usb_dev_function_free_buffers(USB_FUNCTION_S * const f);
int usb_dev_function_init(USB_COMPOSITE_DEV_S *dev, USB_FUNCTION_S *f);
void usb_dev_function_free_descs(USB_FUNCTION_S *f);
int usb_dev_function_copy_descs(USB_FUNCTION_S *f, unsigned char intfn);
void usb_dev_disable_function(USB_FUNCTION_S *f);
int usb_dev_enable_function(USB_FUNCTION_S *f);
void usb_dev_free_ep_request(USB_FUNCTION_S * const f);
int usb_dev_read_handle(USB_FUNCTION_S *f, USB_COMP_BUFFER_S *ri);
int usb_dev_write_handle(USB_FUNCTION_S *f, USB_COMP_BUFFER_S *wi);
int usb_dev_copy_descriptor(void **dst, const void *src);

#endif /* __VIRTUAL_USB_FUNC_H__ */