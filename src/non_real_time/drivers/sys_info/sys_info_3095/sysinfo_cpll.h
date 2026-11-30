// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * none
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */
#ifndef __SYSINFO_CPLL_H__
#define __SYSINFO_CPLL_H__

#define REF_CLOCK 100 /* 外部晶振参考时钟100Mhz */
#define CPLL_CONFIG_FREQ_STEP 50 /* 调频步长50Mhz */
#define MAX_CPLL_DEFAULT_FREQ 1500 /* 默认支持最大规格1500Mhz */
#define MAX_CPLL_HIGH_FREQ 1600 /* 用户开启高频配置时，支持最大规格1600Mhz */
#define MIN_CPLL_CONFIG_FREQ 1200 /* 支持最小规格1200Mhz */
#define CPLL_DEFAULT_FBDIV1 1
#define CPLL_DEFAULT_FBDIV2 0

#define SYSCTL_CPLL_CTRL0_OFFSET 0x20
#define SYSCTL_CPLL_CTRL1_OFFSET 0x24

typedef enum {
    SYS_CPLL_HIGH_FREQ_SEL_OFF = 0,
    SYS_CPLL_HIGH_FREQ_SEL_ON,
    SYS_CPLL_HIGH_FREQ_SEL_MAX,
} cpll_env_high_freq_sel_e;

typedef union {
    struct {
        u32 fbdiv : 12;         /* BIT[0-11] */
        u32 refdiv : 6;         /* BIT[12-17] */
        u32 fout2xpd : 1;       /* BIT[18] */
        u32 foutpostdivpd : 1;  /* BIT[19] */
        u32 fout4phasepd : 1;   /* BIT[20] */
        u32 mode : 1;           /* BIT[21] */
        u32 rsvd0 : 1;          /* BIT[22] */
        u32 pd : 1;             /* BIT[23] */
        u32 bypass : 1;         /* BIT[24] */
        u32 postdiv1 : 3;       /* BIT[25-27] */
        u32 postdiv2 : 3;       /* BIT[28-30] */
        u32 rsvd1 : 1;          /* BIT[31] */
    } bits;
    u32 reg32;
} cpll_ctl_reg1_u;

typedef union {
    struct {
        u32 frac : 24;          /* BIT[0-23] */
        u32 config_24 : 1;      /* BIT[24] */
        u32 config_25 : 1;      /* BIT[25] */
        u32 rsvd0 : 6;          /* BIT[26-31] */
    } bits;
    u32 reg32;
} cpll_ctl_reg0_u;

void cpll_config_res_init(void);
s32 sysinfo_cpll_frequency_handle(u32 cmd, unsigned long arg);

#endif