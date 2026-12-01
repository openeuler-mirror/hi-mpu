// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: usb driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef __USB_DRV_H__
#define __USB_DRV_H__

int usb_id2name(unsigned int id, char *name, unsigned int max_len);
int usb_name2id(const char *name, unsigned int *id);

#endif /* __USB_DRV_H__ */

