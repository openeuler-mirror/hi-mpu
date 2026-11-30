// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: KCS driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef _KCS_KER_H_
#define _KCS_KER_H_

#include <linux/types.h>
#include <linux/wait.h>
#include <linux/spinlock.h>
#include <linux/semaphore.h>
#include <linux/interrupt.h>
#include <linux/cdev.h>

#include "comm_knl_api.h"
#include "kcs_usr_api.h"
#include "kcs_csr_addr_define.h"
#include "kcs_c_union_define.h"
#include "hisi_kcs_protocol.h"

#define DEV_KCS_KER_NAME        "kcs"
#define DEV_ESPI1_KCS_KER_NAME  "espi1_kcs"

typedef enum {
    KCS_GROUP_0,
    KCS_GROUP_1,
    KCS_GROUP_MAX,
} kcs_group_e;

#define KCS_LPC_NODE_OFFSET 0x0
#define KCS_ESPI_NODE_OFFSET 0x4

#define KCS_MAX_TRANS_TIMEOUT 0xffff

#define KCS_MASK_ID_IN_INIT    0x3
#define KCS_MASK_ID_IN_CLOSE   0x3
#define KCS_MASK_ID_IN_SETATN  0x6
#define KCS_SHIFT_ID_IN_SETATN 1
#define KCS_MASK_ATN_IN_SETATN 0x1

typedef struct {
    unsigned char xfer_state;             /* 0 indicate idle 1 indicate under transfering */
    unsigned char xfer_len;               /* want to send how many byte */
    unsigned char xfer_cnt;               /* has Transfer count */
    unsigned char xfer_buf[KCS_BUF_SIZE];
} kcs_buf_s;

typedef struct {
    void __iomem *base;
    u16 kcs_id;
    kcs_buf_s buf;
    struct semaphore write_access_sem;
    struct semaphore read_access_sem;
    wait_queue_head_t rwait_queue;
    wait_queue_head_t wwait_queue;
    spinlock_t r_lock;
    spinlock_t reg_lock;
    u32 irq;
} kcs_priv_s;

typedef struct {
    struct device *dev;
    cdev_st kcs_cdev;
    wait_queue_head_t check_queue;
    u32 kcs_group;
    kcs_priv_s kcs_priv[MAX_KCS_NUM];
}kcs_dev_s;

#endif
