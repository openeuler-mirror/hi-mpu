// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * SOL driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef _SOL_KER_H_
#define _SOL_KER_H_

#define DEV_SOL_KER_NAME "sol"

#define HOST_UART1_SOL  0
#define BMC_UART2_SOL   1
#define BMC_UART3_SOL   2
#define BMC_UART4_SOL   3
#define BMC_UART5_SOL   4
#define BMC_UART6_SOL   5
#define BMC_UART7_SOL   6
#define HOST_UART14_SOL   7
#define HISPORT0_UART_SOL   8
#define HISPORT1_UART_SOL   9
#define SOL_MAX_DEV_NUM 10

#define SOL_READ_MAX_LEN 0x2000000 /* 最长读32M */

#define SOL_RECEIVE_CUR 1
#define SOL_SEND_CUR    0

#define BURST_LEN            4

typedef struct {
    unsigned int tx_start_addr;
    unsigned int tx_size;
    unsigned int rx_start_addr;
    unsigned int rx_size;
} sol_mem_info;

typedef struct {
    cdev_st cdev;
    struct platform_device *pdev;
    void __iomem *reg_base[SOL_MAX_DEV_NUM];
    void __iomem *tx_mem_base[SOL_MAX_DEV_NUM];
    void __iomem *rx_mem_base[SOL_MAX_DEV_NUM];
    struct semaphore sem[SOL_MAX_DEV_NUM];
} uart_sol_dev_s;

#endif /* _SOL__H_ */

