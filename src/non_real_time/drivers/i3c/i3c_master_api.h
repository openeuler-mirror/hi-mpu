// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Hisilicon I3C master internel header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef I3C_MASTER_API_H
#define I3C_MASTER_API_H

#include <linux/miscdevice.h>
#include <linux/i3c/master.h>
#include "i3c_usr_api.h"

#define MAX_I3C_OD_HCNT  __GENMASK(5, 0)
#define MAX_I3C_PP_HCNT  __GENMASK(7, 0)
long i3c_dev_ioctl(struct file *pfile, u32 cmd, unsigned long arg);

#endif /* I3C_MASTER_API_H */
