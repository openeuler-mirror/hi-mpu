// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * MCTP Controller Driver interface header.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef MCTP_PRIV_H
#define MCTP_PRIV_H

#include "ddr_memmap.h"

#define MSG_TYPE_NUM             3
#define MCTP_UNIT_SIZE_MIN       128
#define MCTP_UNIT_SIZE_MID       256
#define MCTP_UNIT_SIZE_MAX       512

#define MCTP_RSV_BASE_ADDR0      (DDR_HOST0_MCTP_ADDR)
#define MCTP_RSV_BASE_ADDR1      (DDR_HOST1_MCTP_ADDR)
#define PCIE_AP_GLOBAL_ADDR0     0x1e108000
#define PCIE_AP_GLOBAL_ADDR1     0x1e208000
#define PCIE_AP_GLOBAL_SIZE      0x2000
#define PCIE_TL_REG_ADDR0        0x1e120000
#define PCIE_TL_REG_ADDR1        0x1e220000
#define PCIE_TL_REG_SIZE         0x1000
#define PCIE_TL_CFGSPACE_BDF_OFF 0xA44
#define PCIE_CORE_REG_ADDR0      0x1e15e000
#define PCIE_CORE_REG_ADDR1      0x1e25e000
#define PCIE_CORE_REG_SIZE       0x1000
#define PCIE_CORE_MODE_SEL_OFF   0x434
#define MCTP_QUEUE_SIZE          0x8000
#define HIGH_ADDRESS_OFFSET      32
#define MCTP_DEFAULT_INT_MAPPING 0x7f8
#define MCTP_DEFAULT_INT_MSK     0x7ff

/* 打印无效busid的次数，防止日志冲刷 */
#define MAX_PRINT_INVALID_BUS_ID_CNT     10

#define MCTP_DUMP_MSG(format, args...) KBOX_MSG(KBOX_DUMP, format, ##args)

enum {
    EP_MODE = 0x0,
    RC_MODE = 0x1,
};

enum {
    BYTES128   = 0,
    BYTES256   = 1,
    BYTES512   = 2
};

enum {
    BASE_MSG = 0,
    MCTP_MSG = 1,
    OTHER_MSG = 2,
    ALL_MSG = 3,
};

typedef struct {
    u8  mode;
    u32 unit_size;
    u32 queue_depth;
    u64 rx_q_base;
    u64 tx_q_base;
    void __iomem *rx_vir_base;
    void __iomem *tx_vir_base;
    spinlock_t rx_reglock;
    spinlock_t tx_reglock;
    u32 write_pending;
    wait_queue_head_t wwait_queue;
    volatile unsigned long long cout_in;
    volatile unsigned long long cout_out;
    volatile unsigned long long cout_drop;
    volatile unsigned long long invalid_bus_id_cnt;
    mctp_error_statistics_s error_info;
} mctp_queue_info_s;

s32 init_mctp_dev(void *dev);
ssize_t mctp_send(struct file *filp, const char __user *buf, size_t len, loff_t *arg);
ssize_t mctp_receive(struct file *filp, char __user *buf, size_t len, loff_t *arg);
void mctp_dump_unregister(void *dev);

#endif