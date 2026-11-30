// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Hisilicon I3C master internel header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef I3C_MASTER_INIT_H
#define I3C_MASTER_INIT_H

#include "i3c_master_api.h"

s32 i3c_master_dev_init(hibmc_i3c_master *host, dev_i3c_ioctl_init *init);

#endif /* I3C_MASTER_INIT_H */
