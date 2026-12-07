// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: usb_common.h -- Common Header File for usb driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef __USB_COMMON_H
#define __USB_COMMON_H

#include "usb_dfx.h"
#include "usb_hal.h"
#include "usb_debugfs.h"

#ifndef MIN
#define MIN(a, b)       ((a) < (b) ? (a) : (b))
#endif

#define USB_DFX_FLAGS_ERR_INT BIT(0)
#define USB_DFX_FLAGS_BIT_ERR BIT(1)
#define USB_DFX_FLAGS_SRST_EN BIT(2)
#define USB_DFX_FLAGS_MPU_EN  BIT(3)

#define USBC_NAME_MAX       32

/* The maximum number of USB device controller on platform is six. */
#define UDC_MAX_NUM          6

#define USBC_INVALID_ID    (-1)

enum {
    USB_MODE_HOST = 0,
    USB_MODE_DEVICE,
    USB_MODE_OTG,
    USB_MODE_MAX,
};

enum {
    USB_TYPE_U2 = 0,
    USB_TYPE_U3,
    USB_TYPE_MAX,
};

enum {
    USB_SUBSYS_HP = 0,
    USB_SUBSYS_HOST,
    USB_SUBSYS_UHUB,
    USB_SUBSYS_MAX,
};

struct usb_dev_info {
    const char *name;
    int dev_id;
    struct platform_device *pdev;
    struct platform_device *child;
    struct device_node *child_np;
    int usb_id;
    unsigned int usb_mode;
    unsigned int usb_type;
    unsigned int usb_subsys;
    void __iomem *regs;
    void __iomem *misc;
    void __iomem *phy;
    void __iomem *pcs;
    const struct usb_hal_ops *hal_ops;
    unsigned int flags;
    struct usb_dfx dfx;
    struct usb_hal hal;
    struct usb_debugfs debugfs;
    struct list_head irq_list;
    struct list_head entry;
};

struct usb_dev_manager {
    struct usb_dev_info **udc;
    unsigned int udc_nums;
    unsigned long id_bitmap;
    unsigned int flags;
    struct list_head udev_list;
    struct mutex lock;
};

struct usb_dev_manager *to_udev_manager(void);

int usb_set_drd_mode(struct device * const dev, unsigned int usb_mode);
void usb_set_perf(struct usb_dev_info *udev);
bool usb_controller_work_on_host_side(struct platform_device *pdev);
bool usb_host_usbc_u3_disabled(struct usb_dev_info *udev);

#endif /* __USB_COMMON_H */
