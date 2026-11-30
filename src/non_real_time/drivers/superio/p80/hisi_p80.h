// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: P80 driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef _P80_KER_H_
#define _P80_KER_H_

#include <linux/semaphore.h>

#define DEV_P80_KER_NAME        "p80"
#define DEV_ESPI1_P80_KER_NAME "espi1_p80"

#define MAX_CARD80_DATA_LEN 512
#define CUR_CARD80_DATA_LEN 256

#define P80_LPC_NODE_OFFSET 0x0
#define P80_ESPI_NODE_OFFSET 0x1

typedef enum {
    P80_GROUP_0,
    P80_GROUP_1,
    P80_GROUP_MAX,
} p80_group_e;

typedef struct {
    struct device *dev;
    void __iomem *base_addr;
    cdev_st p80_cdev;
    u32 p80_group;
    struct semaphore read_access_sem;
} p80_private_s;

#endif /* _P80_KER_H_ */
