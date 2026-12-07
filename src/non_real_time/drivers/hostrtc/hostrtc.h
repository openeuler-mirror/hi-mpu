/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026. All rights reserved.
 */

#ifndef __HOSTRTC_H__
#define __HOSTRTC_H__

#include <linux/spinlock.h>
#include <linux/types.h>

/* HOSTRTC register offset */
#define HOSTRTC_LTIME0      0x00
#define HOSTRTC_LTIME1      0x04
#define HOSTRTC_STATUS      0x08
#define HOSTRTC_EMDA_INT    0x10

/* STATUS (0x08): pair flags clear after the pair completes. */
#define HOSTRTC_ST_RD_L     BIT(0)
#define HOSTRTC_ST_RD_H     BIT(1)
#define HOSTRTC_ST_WR_L     BIT(2)
#define HOSTRTC_ST_WR_H     BIT(3)
#define HOSTRTC_ST_CLR_FLG  BIT(4)

/* supported input clock, see guide/30_host_rtc.md:15 */
#define HOSTRTC_FREQ_8K     8000U
#define HOSTRTC_FREQ_2M     2000000U
#define HOSTRTC_FREQ_10M    10000000U
#define HOSTRTC_FREQ_MAX    25000000U   /* Datasheet maximum; larger values are rejected. */

/* 9999-12-31 23:59:59 UTC, SRS calendar upper bound. */
#define RTC_CAL_MAX_SEC     253402300799ULL

struct rtc_device;

struct hostrtc_info_s {
    struct device *dev;         /* for dev_* logs */
    void __iomem *virt_base;    /* HOSTRTC register base */
    struct rtc_device *rtc;
    spinlock_t lock;            /* protect the 64bit read/write pair */
    u32 freq;                   /* input clock in Hz */
};

#endif
