// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: usb_dfx.h -- DFX Header File for usb driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef __USB_DFX_H
#define __USB_DFX_H

#include <linux/platform_device.h>
#include <linux/seq_file.h>

struct usb_dfx {
    int state;
    struct platform_device *pdev;
    void __iomem *regs;
    void *seq_file;
    unsigned int flags;
    struct list_head int_list;
    struct list_head pcs_int_list;
};

void usb_dfx_bit_err_show(struct usb_dfx *dfx, void (*show)(struct seq_file *s, const char *f, ...));
int usb_dfx_bit_err_en(struct usb_dfx *dfx, bool on);
void usb_dfx_err_int(struct usb_dfx *dfx);
void usb_dfx_pcs_err_int(struct usb_dfx *dfx);
int usb_dfx_err_int_en(struct usb_dfx *dfx, bool on);
void usb_dfx_err_int_show(struct usb_dfx *dfx, void (*show)(struct seq_file *s, const char *f, ...));
int usb_dfx_init(struct usb_dfx *dfx);
void usb_dfx_exit(struct usb_dfx *dfx);
void usb_dfx_en_cfg(struct usb_dfx *dfx, bool en);

#endif /* __USB_DFX_H */
