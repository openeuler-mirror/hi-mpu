// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: usb_hal.h -- Hareware layer header file for usb driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef __USB_HAL_H
#define __USB_HAL_H

#define USB3_CTRL        0x0238
#define USBC3_U3_DISABLE BIT(4)

enum {
    USB_HAL_UNINITIALIZED,
    USB_HAL_INITIALIZED,
};

struct usb_hal {
    int state;
};

struct usb_hal_ops {
    int (*setup)(struct usb_hal *hal);
    void (*cleanup)(struct usb_hal *hal);
    int (*update)(struct usb_hal *hal);
};

extern const struct usb_hal_ops usb_hal_generic_ops;
#endif /* __USB_HAL_H */
