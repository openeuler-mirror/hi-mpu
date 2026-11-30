// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: mdio pdata header files
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef _MDIO_PDATA_H_
#define _MDIO_PDATA_H_

#define MDIO_DEV_NAME_LEN 32

struct mdio_pdata {
    cdev_st *mdio_dev;
    void __iomem *base;
    struct semaphore mdio_wr_sem;
    u32 mdio_virq;
    u32 mdio_id;
    char dev_name[MDIO_DEV_NAME_LEN];
};

s32 mdio_set_pdata(struct mdio_pdata *pdata);
void mdio_clear_pdata(u32 mdio_id);
struct mdio_pdata *mdio_get_pdata_by_id(u32 mdio_id);

#endif
