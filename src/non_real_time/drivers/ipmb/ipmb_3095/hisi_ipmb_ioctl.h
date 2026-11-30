// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * ipmb module ioctl header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */


#ifndef _HISI_IPMB_IOCTL_H_
#define _HISI_IPMB_IOCTL_H_

#define DELAY_US 500
#define BIT_OFFSET 5

extern long ipmb_ioctl(struct file *filp, u32 cmd, unsigned long arg);

#endif
