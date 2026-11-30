// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: virtual usb driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef __VIRTUAL_USB_DEV_DRV_H__
#define __VIRTUAL_USB_DEV_DRV_H__

#include "virtual_usb_usr_api.h"

#define USB_FUNC_KEYBOARD        0x01
#define USB_FUNC_MOUSE           0x02
#define USB_FUNC_CDROM           0x04
#define USB_FUNC_FLOPPY          0x08
#define USB_FUNC_STORAGE         0x10
#define USB_FUNC_LCD             0x20
#define USB_FUNC_ID_MASK         0x3F
#define USB_FUNC_MOUSE_ABS_MODE  0x40
#define USB_FUNC_MOUSE_RELA_MODE 0x80
#define USB_FUNC_MODE_MASK       0xC0
#define USB_FUNC_NONBLOCK        0x100
#define USB_FUNC_LCD_INDEX       2

#define USB_CONFIG_DES_SHIFT         8
#define USB_CONFIG_DES               2 /* 表示获取配置描述符 */

#define USB_DEV_NAME_LEN 32

/* 最大USB device数目 */
#define USB_DEV_NUM_MAX          6
/* 最小超时时间，上层传入超时时间值小于最小超时时间且不为0，驱动自动修改为最小超时时间 */
#define USB_DEV_MIN_TIMEOUT      10
/* 最大超时时间，上层传入超时时间值大于最大超时时间或为0，驱动自动修改为最大超时时间 */
#define USB_DEV_MAX_TIMEOUT      10000

#define HWUSB_DEVRESET    (-1)
#define HWUSB_ERESTARTSYS (-2)
#define HWUSB_EINVAL      (-3)
#define HWUSB_ETIMEOUT    (-4)
#define HWUSB_EFAULT      (-5)
#define HWUSB_EAGAIN      (-6)

#define VIRTUAL_USB_IN_DIR   0
#define VIRTUAL_USB_OUT_DIR  1

#endif  // __VIRTUAL_USB_DEV_DRV_H__
