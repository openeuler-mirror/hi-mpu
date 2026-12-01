// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: hiusbc_setup.h -- Device Mode Header File for Hisilicon USB Controller.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef __HIUSBC_REQ_H
#define __HIUSBC_REQ_H

#include <linux/usb/ch9.h>
#include "hiusbc_core.h"

int hiusbc_handle_std_req(struct hiusbc *hiusbc,
    const struct usb_ctrlrequest *setup);
int hiusbc_req_set_test_mode(struct hiusbc *hiusbc, u8 mode);

#endif /* __HIUSBC_REQ_H */
