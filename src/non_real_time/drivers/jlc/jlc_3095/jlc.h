// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * cpld linux kernel interface header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef _JLC_CPLD_H
#define _JLC_CPLD_H

#define  GET_BIT(val, bit) (((val) >> (bit)) & 0x1)
#define  JLC_CLOCK_EN      1
#define  JLC_CLOCK_DIS_EN  0

typedef struct {
    u32 channel_id;
    u32 mode;       /* 0:master; 1:slave */
} jlc_mode_info_s;

typedef struct {
    u32 send_mode;
    u32 tms_auto;
} jlc_tms_auto_info_s;

typedef struct {
    spinlock_t lock;
    u32 tck_rate;
    void __iomem *base_addr;
} jlc_mgr_s;

void jlc_std_set_tms(u8 value, u32 bus_id);
void jlc_std_set_tdi(u8 value, u32 bus_id);
s32 jlc_std_get_tdo(u32 bus_id, u32 *tdo_val);
int jlc_std_exit(u32 bus_id);
int jlc_std_init_mode1_manual(u32 bus_id);
void jlc_clear_tdo_before_send(u32 bus_id);
void jlc_wait_send_finish(u32 bus_id);
s32 jlc_set_mode(jlc_mode_info_s jlc_mode);
int jlc_set_reset_mode(u32 reset_mode);
int jlc_set_clockgate_mode(u32 clock_gate);
int jlc_set_tck_freq(u32 tck_freq_div, u32 bus_id);
int jlc_set_tdo_dly(u32 tdo_delay, u32 bus_id);
int jlc_set_use_mode(u32 use_mode, u32 bus_id);
int jlc_set_tms_auto(jlc_tms_auto_info_s tms_auto_info, u32 bus_id);

#endif