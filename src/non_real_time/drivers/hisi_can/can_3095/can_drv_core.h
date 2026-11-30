// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 and
 * only version 2 as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef _CAN_DRV_CORE_H__
#define _CAN_DRV_CORE_H__

#include <linux/net_tstamp.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/errno.h>
#include <linux/gfp.h>
#include <linux/delay.h>
#include <linux/kfifo.h>
#include <linux/mempool.h>
#include <linux/list.h>
#include <linux/workqueue.h>
#include <linux/can/dev.h>
#include <linux/atomic.h>

#include "can_drv_mttcan.h"
#include "can_drv_fault_mgr.h"
#include "mttcan_usr_api.h"

#define TIMEBASE_PRE_MAX       256
#define TIMEBASE_BITS          32
#define DEFAULT_BITRATE        250000
#define COUNTS_PER_BERR        8
#define RESET_REG_LEN          8
#define PLATFORM_REG_LEN       8

/* according to 5 kbps, need 284 ms */
#define BUS_OFF_SEQ_MS         300
#define TIMER_PERIOD_MS        100
#define RESET_WIDTH_US         20

#define CAN_CTRL_MODE_MASK    0x03
#define NORMAL_WORK_MODE      0 /* normal work mode */
#define EXT_LOOPBACK_MODE     1 /* external loopback mode */
#define BUS_MONITOR_MODE      2 /* listen only mode */
#define INT_LOOPBACK_MODE     3 /* internal loopback mode */

#define AUDIT_LOG_MAX_LEN     256
#define MAX_CAN_NUN   3

/* can_bittiming_const of nominal */
#define TSEG1_MIN      1
#define TSEG1_MAX      256
#define TSEG2_MIN      1
#define TSEG2_MAX      128
#define BRP_MIN        1
#define BRP_MAX        512
#define BRP_INC        1
#define SJW_MAX        128

/* can_bittiming_const of data */
#define FD_TSEG1_MIN  1
#define FD_TSEG1_MAX  32
#define FD_TSEG2_MIN  1
#define FD_TSEG2_MAX  16
#define FD_BRP_MIN    1
#define FD_BRP_MAX    32
#define FD_BRP_INC    1
#define FD_SJW_MAX    16

#ifdef LLT_TEST
#define BUSOFF_RECONVER_TIMEOUT_US  10
#else
#define BUSOFF_RECONVER_TIMEOUT_US  1000000
#endif
#define ERROR_PASSIVE_ERR_COUNTER   128

#define MTTCAN_RCV_QUEUE_MAX       1024

#define CAN_SDF_STUFF_LEN     48    /* CAN standard framed stuff is 47, Adapter canoe add 1 */
#define CAN_EXF_STUFF_LEN     67
#define CANFD_SDF_LS_STUFF_LEN   29 /* CANFD standard framed stuff is 30, Adapter canoe sub 1 */
#define CANFD_SDF_HS_STUFF_LEN   33
#define CANFD_EXF_LS_STUFF_LEN   47 /* CANFD extended framed stuff is 49, Adapter canoe sub 2 */
#define CANFD_EXF_HS_STUFF_LEN   33

#define SKB_KFIFO_SIZE              1024
#define PERF_RECORD_SIZE            40

#define BUSLOAD_MULTIPLES 100
#define BUSLOAD_PERCENT_MAX 100
#define RECV_THRESHOLD      (15 * 1000)  /* ns */
#define XMIT_THRESHOLD      (280 * 1000)  /* ns */

#define S_TO_MS  1000
#define MS_TO_US 1000
#define US_TO_NS 1000

#define TDC_FLAG_AUTOADAPTER    0
#define TDC_FLAG_DISABLE        1
#define TDC_FLAG_ENABLE         2

typedef enum {
    CAN_SUSPEND_START = 0,
    CAN_SUSPEND_STOP_WORK,
    CAN_SUSPEND_RESET_KFIFO,
    CAN_SUSPEND_EXPECT = 32
} CAN_SNAPSHOT_SUSPEND;

typedef enum {
    CAN_RESUME_START = 0,
    CAN_RESUMU_MODULE_INIT,
    CAN_RESUMU_BITRATE,
    CAN_RESUMU_SET_WORKMODE,
    CAN_RESUME_EXPECT = 32
} CAN_SNAPSHOT_RESUME;

struct element_config_size {
    u16 rxf0; /* rx fifo 0 */
    u16 rxf1; /* rx fifo 1 */
    u16 rxb;  /* rx buffer */
    u16 txb;  /* tx buffer */
};

struct element_config_param {
    u32 off; /* unit bytes */
    u32 num; /* unit elements */
};

struct frame_stats {
    u64 can_ext_packets;
    u64 can_std_packets;
    u64 can_payload_bits;

    u64 canfd_ext_brs_packets;
    u64 canfd_ext_brs_bits;
    u64 canfd_ext_normal_packets;
    u64 canfd_ext_normal_bits;

    u64 canfd_std_brs_packets;
    u64 canfd_std_brs_bits;
    u64 canfd_std_normal_packets;
    u64 canfd_std_normal_bits;

    s64 busload_last_time;
};

struct busload_warning_param {
    struct timer_list cheking_timer;
    u16 threshold;      /* percent   */
    u16 interval;       /* msec unit */
    u16 idle_times_to_clear;
    bool busload_warning;
    unsigned long continuous_idle_nums;
    struct frame_stats stats;  /* current can frame count */
};

struct busoff_config_param {
    u32 busoff_quick;
    u32 busoff_slow;
    u32 busoff_quick_times;
    u32 busoff_report_threshold;
};

typedef enum {
    CAN_RECV,
    CAN_XMIT,
    MTTCAN_ACTION_MAX,
} MTTCAN_PERF_ACTION;

struct delay_data {
    ktime_t start_time;
    s64 latency;
};

struct perf_record {
    s64 latency_threshold;
    struct delay_data data[PERF_RECORD_SIZE];
    u32 index;
};

typedef struct {
    u32 total;
    u32 head;
    u32 tail;
    spinlock_t lock;
    struct canfd_frame frames[0];
} frame_queue_s;

struct mttcan_priv {
    struct can_priv can; /* can_priv must be first */
    struct device *dev;
    struct net_device *ndev;
    struct timecounter tc;
    raw_spinlock_t tc_lock; /* lock to protect timecounter tc */
    raw_spinlock_t tx_complete; /* lock to protect timecounter tc */
    spinlock_t tx_lock;     /* lock to get tx index */
    struct mutex flt_lock;
    struct mutex reset_lock;
    s32 irq;
    u32 dedicated_txb_mask;
    s64 busoff_ts;
    s32 busoff_restart_ms;
    struct mttcan_base_addr addr;
    struct element_config_size elmt_size; /* unit bytes */
    struct element_config_param elmt_param[ELMT_TYPE_MAX];
    u64 tx_obj;
    struct mttcan_config cfg;
    mttcan_status_cnt_s status_cnt;
    u32 busoff_counter;
    struct busoff_config_param busoff_cfg_param;
    bool busoff_warning;
    bool multi_frame;
    frame_queue_s *rcv_queue;
    
    struct can_bittiming old_bittiming; /* Save the last valid bittiming */
    struct can_bittiming old_data_bittiming;  /* Save the last valid data_bittiming */

    DECLARE_KFIFO_PTR(rx_skb_kfifo, struct sk_buff*);
    DECLARE_KFIFO_PTR(tx_skb_kfifo, struct sk_buff*);
    struct tasklet_struct rx_tasklet;
    struct tasklet_struct tx_tasklet;
    struct perf_record can_perf_record[MTTCAN_ACTION_MAX];
    unsigned char tdc_flag;
};

static inline bool mttcan_tx_fifo_full(const struct mttcan_priv *priv)
{
    u32 txbrp = mttcan_read_reg(&priv->addr, REG_TXBRP);
    if (((~txbrp) & (priv->dedicated_txb_mask)) != 0) {
        return false;
    }
    return !!(mttcan_read_reg(&priv->addr, REG_TXFQS) & TXFQS_TFQF_BIT);
}

static inline u16 mttcan_tx_fifo_free_level(const struct mttcan_priv *priv)
{
    return (mttcan_read_reg(&priv->addr, REG_TXFQS) & TXFQS_TFFL_MASK);
}

static inline bool mttcan_tx_buff_free_less_one(const struct mttcan_priv *priv)
{
    u32 txbrp = mttcan_read_reg(&priv->addr, REG_TXBRP);
    u32 ded_txb_free = (~txbrp) & priv->dedicated_txb_mask;

    if (ded_txb_free == 0 || (ffs(ded_txb_free) == fls(ded_txb_free))) {
        return true;
    }
    return false;
}

static inline bool mttcan_working(const struct mttcan_priv *priv)
{
    enum can_state state = priv->can.state;

    return state == CAN_STATE_ERROR_ACTIVE || state == CAN_STATE_ERROR_PASSIVE || state == CAN_STATE_ERROR_WARNING;
}

s32 mttcan_init(const struct net_device *ndev, u32 mttcan_id);
void mttcan_init_perf_record(struct mttcan_priv *priv);
s32 mttcan_close(struct net_device *ndev);
s32 mttcan_open(struct net_device *ndev);
s32 mttcan_cmd_send_one(struct net_device *ndev, mttcan_send_frame_s *frame);
void mttcan_rcvq_reset(struct mttcan_priv *priv);

#endif    /* _CAN_DRV_CORE_H__ */
