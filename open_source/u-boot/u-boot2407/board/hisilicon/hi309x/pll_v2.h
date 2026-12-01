// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: none
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef PLL_V2_H
#define PLL_V2_H

#define PLL_POWER_ON 0x0
#define PLL_POWER_DOWN 0x1

#define PLL_BYPASS_ENABLE 0x0
#define PLL_BYPASS_DISABLE 0x1

#define CPLL_DYNAMIC_BYPASS BIT(0)
#define PLL0_DYNAMIC_BYPASS BIT(1)
#define PLL1_DYNAMIC_BYPASS BIT(2)
#define PLL2_DYNAMIC_BYPASS BIT(3)
#define CPLL_STATIC_BYPASS BIT(4)
#define PLL0_STATIC_BYPASS BIT(5)
#define PLL1_STATIC_BYPASS BIT(6)
#define PLL2_STATIC_BYPASS BIT(7)

/* bsbc flag init pll flag */
#define PPLL0_V2_INIT_SUCCESS 0x5a
#define PPLL0_V2_INIT_FAIL 0x37

/* pll lock retry */
#define PLL_LOCK_CHECK_CNT 3 /* FS:连续三次回读lock, 此处每次间隔2us */
#define PLL_LOCK_CHECK_TMOUT_CNT 30 /* 30 * PLL_LOCK_CHECK_CNT * 2 = 180us, FS:查询超时时间为160us */
#define PLL_INIT_RETRY_CNT 3 /* FS:PLL未锁定失败门限3次,若失败则不再重试 */

typedef union {
    struct {
        u32 core_clk_bypass : 1;     /* BIT[0] */
        u32 bus_clk_bypass : 1;      /* BIT[1] */
        u32 utmi_clk_bypass : 1;     /* BIT[2] */
        u32 gpu_clk_bypass : 1;      /* BIT[3] */
        u32 cpll_out_bypass : 1;     /* BIT[4] */
        u32 ppll0_out_bypass : 1;    /* BIT[5] */
        u32 ppll1_out_bypass : 1;    /* BIT[6] */
        u32 ppll2_out_bypass : 1;    /* BIT[7] */
        u32 rsvd : 24;               /* BIT[8-31] */
    } bits;
    u32 reg32;
} clk_bypass_ctl_u;

typedef union {
    struct {
        u32 frac : 24;          /* BIT[0-23] */
        u32 config_24 : 1;      /* BIT[24] */
        u32 config_25 : 1;      /* BIT[25] */
        u32 rsvd0 : 6;          /* BIT[26-31] */
    } bits;
    u32 reg32;
} pll_ctl0_reg_u;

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
} pll_ctl1_reg_u;

typedef union {
    struct {
        u32 ctrl_table_vld : 16; /* BIT[0-15] */
        u32 frac_mask : 1;       /* BIT[16] */
        u32 postdiv1_mask : 1;   /* BIT[17] */
        u32 postdiv2_mask : 1;   /* BIT[18] */
        u32 fbdiv_mask : 1;      /* BIT[19] */
        u32 refdiv_mask : 1;     /* BIT[20] */
        u32 mode_mask : 1;       /* BIT[21] */
        u32 rsvd : 10;           /* BIT[22-31] */
    } bits;
    u32 reg32;
} pll2_ctl_remap_table_vld_u;

typedef union {
    struct {
        u32 cpll_clk_dis : 1;   /* BIT[0] */
        u32 ppll0_clk_dis : 1;  /* BIT[1] */
        u32 ppll1_clk_dis : 1;  /* BIT[2] */
        u32 ppll2_clk_dis : 1;  /* BIT[3] */
        u32 ref_clk_dis : 1;     /* BIT[4] */
        u32 rsvd : 27;          /* BIT[5-31] */
    } bits;
    u32 reg32;
} sys_clk_dis_u;

typedef union {
    struct {
        u32 cpll_clk_en : 1;   /* BIT[0] */
        u32 ppll0_clk_en : 1;  /* BIT[1] */
        u32 ppll1_clk_en : 1;  /* BIT[2] */
        u32 ppll2_clk_en : 1;  /* BIT[3] */
        u32 ref_clk_en : 1;     /* BIT[4] */
        u32 rsvd : 27;          /* BIT[5-31] */
    } bits;
    u32 reg32;
} sys_clk_en_u;

typedef struct {
    u32 freq_index;
    u8 refdiv;
    u8 postdiv1;
    u8 postdiv2;
    u8 pll_mode;
    u32 fbdiv;
    u32 frac;
} pll_freq_param_s;

typedef enum {
    CPLL_1191_936_M,
    CPLL_1196_6976_M,
    CPLL_1200_M,
    CPLL_1490_2272_M,
    CPLL_1499_136_M,
    CPLL_1500_M,
    CPLL_1600_M,
    CPLL_MAX,
} cpll_freq_e;

typedef enum {
    PLL0_2000_M,
    PLL0_MAX,
} pll0_freq_e;

typedef enum {
    PLL1_2400_M,
    PLL1_MAX,
} pll1_freq_e;

typedef enum {
    PPLL2_LOCAL_DISPLAY_SCENE,
    PPLL2_HOST_DISPLAY_SCENE,
    PPLL2_SCENE_MAX,
} ppll2_scene_e;

void sys_pll_v2_init(void);

#endif