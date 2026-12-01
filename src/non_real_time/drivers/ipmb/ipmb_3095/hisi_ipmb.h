// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * ipmb module sdk interface header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef _IPMB_KER_H_
#define _IPMB_KER_H_

#include "ipmb_usr_api.h"

#define DEV_IPMB_NAME_KER "ipmb"

#define IPMB_NAME_LEN 10

#define MAX_IPMB_MSG_NUM 10

#define MAX_IPMB_BUS_NUM 8

#define IPMB_100K_DIV_NUM 0x23
#define IPMB_400K_DIV_NUM 0x8

#define IPMB_SPEED_100K 100
#define IPMB_SPEED_400K 400

#define MAX_IPMB_FIFO_LEN 255
#define IPMB_MAX_RD_LEN MAX_IPMB_FIFO_LEN

#define IPMB_RST_START_BIT 0

#define IPMB_BUSY_WAIT_TIME 10 /* 10ms */

#define MAX_PRINT_BUSY_INFO_NUM 3

#define MAX_IPMB_LOOP_NUM 3

#define SR_STATUS 0x108
#define MTSR_LOSS BIT(4)

#define IPMB_RXFULL_OFF 8

#define IPMB_MTSR_TEST_BUSY 0x08

#define IPMB_CTR_CORE_EN            BIT(0)
#define IPMB_CTR_IEN                BIT(1)
#define IPMB_CTR_TRAN_IEN           BIT(2)
#define IPMB_SR_TRANS_FLG           BIT(0)
#define IPMB_SR_RCV_FLG             BIT(1)
#define IPMB_SR_TRANS_BUSY          BIT(2)

#define IPMB_CLR_INTR      0x02

#define IPMB_MIN_WAIT_TIME 50
#define IPMB_MAX_WAIT_TIME 60000 /* 60s */
#define IPMB_RX_WAIT_CNT 1000
#define IPMB_WAIT_IDLE_TIMEOUT 400
#define IPMB_BUS_KEEP_TIME 0x1000

#define IPMB_TM_FLAG                BIT(8)
#define IPMB_SDA_HI                 BIT(7)
#define IPMB_SCL_HI                 BIT(6)
#define IPMB_SDA_LO                 BIT(5)
#define IPMB_SCL_LO                 BIT(4)
#define IPMB_STO_EXCEPT             BIT(3)
#define IPMB_TRANS_BUSY             BIT(2)

typedef struct {
    struct semaphore ipmb_write_access_sem[MAX_IPMB_BUS_NUM];
    struct semaphore ipmb_read_access_sem[MAX_IPMB_BUS_NUM];
    struct semaphore ipmb_cfg_sem[MAX_IPMB_BUS_NUM];
    struct semaphore ipmb_w_sem[MAX_IPMB_BUS_NUM];
    wait_queue_head_t ipmb_r_wait[MAX_IPMB_BUS_NUM];
    wait_queue_head_t ipmb_w_wait[MAX_IPMB_BUS_NUM];
    spinlock_t ipmb_r_lock[MAX_IPMB_BUS_NUM];
    spinlock_t ipmb_core_lock[MAX_IPMB_BUS_NUM];
} ipmc_ipmb_dev_s;

typedef struct {
    u8 head;
    u8 tail;
    u8 cnt;
    bool vld;
    ipmb_msg_s ipmb_msg_buf[MAX_IPMB_MSG_NUM];
} ipmb_queue_s, *pipmb_queue_s;

typedef struct {
    u8 w_flag[MAX_IPMB_BUS_NUM];
    u32 sr_status[MAX_IPMB_BUS_NUM];
    u32 mtsr_test[MAX_IPMB_BUS_NUM];
    ipmb_queue_s ipmb_msg_queue[MAX_IPMB_BUS_NUM];
} ipmb_recv_data_buf, *pipmb_recv_data_buf;

#define IPMB_MAX_SLAVERADDR 255

typedef struct {
    u32 irq_flag[MAX_IPMB_BUS_NUM];
    u32 ipmb_virq[MAX_IPMB_BUS_NUM];
    char ipmb_irq_name[MAX_IPMB_BUS_NUM][IPMB_NAME_LEN];
    u64 send_irq_time;
    void __iomem *infra_ipmb_map_addr[MAX_IPMB_BUS_NUM];
    ipmb_recv_data_buf ipmb_data_buf;
    cdev_st ipmb_dev;
    wait_queue_head_t ipmb_check_wait;
    ipmc_ipmb_dev_s ipmb_devp;
    u8 print_info_num[MAX_IPMB_BUS_NUM];
    u32 max_ipmb_bus_num;
    ipmb_err_info_s ipmb_err_info[MAX_IPMB_BUS_NUM];
} ipmb_mgr_s;

extern void ipmb_core_enable(u32 bus_id);
extern void ipmb_core_disable(u32 bus_id);
extern u32 ipmb_get_rx_fifo_len(void __iomem *ipmb_base_addr);
extern void ipmb_fifo_read(void __iomem *ipmb_base_addr, u8 *buf, u8 len);
extern ipmb_mgr_s *ipmb_get_mgr(void);
extern void ipmb_interrupt_disable(u32 bus_id);
extern void ipmb_interrupt_enable(u32 bus_id);
extern s32 ipmb_buf_init(u32 bus);
extern s32 ipmb_reset(u32 bus_id);
extern s32 ipmb_reset_buffer(u32 bus);
extern s32 ipmb_force_reset(u32 bus_id);
#endif
