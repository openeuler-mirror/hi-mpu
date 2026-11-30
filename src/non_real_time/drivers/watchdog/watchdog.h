// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * watchdog driver header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#ifndef _WATCHDOG_H
#define _WATCHDOG_H

#include <linux/miscdevice.h>
#include "comm_knl_api.h"

#define DEV_WATCHDOG_NAME "wdt"

#define WDG_MAX_NUM 6
#define WDG_FEED_TIME (30000UL)
#define WDG_APP_WAIT_COUNTER (120000UL / WDG_FEED_TIME)
#define WDG_DELAY_RESET_TIME 2000U

#define WDG_LOAD_OFFSET			0x0
#define WDG_VALUE_OFFSET		0x4
#define WDG_CONTROL_OFFSET		0x8
#define WDG_INTCLR_OFFSET		0xC
#define WDG_RIS_OFFSET			0x10
#define WDG_MIS_OFFSET			0x14
#define WDG_LOCK_OFFSET			0xC00
#define WDG_UNLOCK_CODE        0x1acce551

#define WDT_TIMEOUT 			150000U
#define WDT_TIMEOUT_IN_SECONDS 		150
#define WDT_MAX_TIMEOUT_IN_MILLISECONDS	170000 /* 32bit @25Mhz */
#define WDT_TIMEOUT_CFG	(WDT_TIMEOUT * (SYS_REF_CLOCK_FREQ / 1000))

#define WDT_DELAY_RST_TIME 2000U
#define WDT_DELAY_RST_CFG (WDT_DELAY_RST_TIME * (SYS_APB_CLOCK_FREQ / 1000))
#define WDT_MAX_DELAY_RST_TIME (WDT_CLR_VALUE / (SYS_APB_CLOCK_FREQ / 1000))
#define WDT_NO_A55_RESET				5

#define WDT_CTRL_MASK(id)		    (0xf << ((id) * 4))
#define WDT_CTRL_VAL(id, val)		(((val) & 0xf) << ((id) * 4))

#define WDT_OUT_EN			    (0x1 << 3)
#define WDT_RST_BMC 			(0x1 << 1)
#define WDT_RST_UNSC_BMC 		(0x2 << 1)
#define WDT_RST_CHIP 			(0x3 << 1)
#define WDT_MASK			    0x1

#define WDT_CLR_VALUE           0xffffffff

struct wdg_priv_info_s {
    u32 wdt_id;
    s32 virq;
    void __iomem *base;
    u32 feed_by_kernel;              /* 0: The user feeds the watchdog. 1: The kernel feeds the watchdog. */
    u32 stop_feed;                   /* Indicates whether to stop feeding the watchdog. 0: no; 1: yes. */
    spinlock_t irq_lock;            /* 命令互斥锁 */
    struct hisi_timer *feed_timer;   /* Dog feeding timer */
    u32 wait_counter;                /* Watchdog feeding timeout count */
    wait_queue_head_t wait_queue;    /* Waiting for the watchdog timeout queue */
};

typedef struct wdt_info {
    struct miscdevice miscdev;
    struct wdg_priv_info_s wdt[WDG_MAX_NUM];
} wdt_info_s;

#endif /* _WATCHDOG_H */
