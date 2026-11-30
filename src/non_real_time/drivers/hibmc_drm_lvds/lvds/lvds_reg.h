// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * GPU and lvds linux driver, which can be used with the Linux drm framework.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef LVDS_REG_H
#define LVDS_REG_H

#define HAL_HISI_CRG_CLK_DIV_12           1
#define HAL_HISI_DPHY_READ_PCTRL_P        0x0
#define HAL_HISI_DPHY_READ_PCTRL_N        0x1
#define HAL_HISI_APHY_REF_PLL_CK_SEL_1782 0x2
#define HAL_HISI_APHY_REF_PLL_CK_SEL_891  0x0

typedef enum {
    HISI_COLOR_BAR_MULTICHN_EN_1PPC = 0x0,
    HISI_COLOR_BAR_MULTICHN_EN_2PPC = 0x1,
    HISI_COLOR_BAR_MULTICHN_EN_4PPC = 0x3
} hal_hisi_color_bar_multichn_en;

typedef enum {
    HISI_COLOR_BAR_MODE_H,
    HISI_COLOR_BAR_MODE_V,
} hal_hisi_color_bar_mode;

typedef enum {
    HISI_COLOR_BAR_SEL_RGB = 0x0,
    HISI_COLOR_BAR_SEL_YUV = 0x1
} hal_hisi_color_bar_select;

typedef enum {
    HISI_LVDS_INV_DATA  = 0x0,
    HISI_LVDS_INV_HSYNC = 0x1,
    HISI_LVDS_INV_VSYNC = 0x2,
    HISI_LVDS_INV_DE    = 0x3,
    HISI_LVDS_INV_RESV  = 0x4,
    HISI_LVDS_INV_MAX,
} hisi_lvds_inv;

typedef enum {
    EXT_HISI_BIT_DEPTH_6BIT,
    EXT_HISI_BIT_DEPTH_8BIT,
    EXT_HISI_BIT_DEPTH_10BIT,
} ext_hisi_bit_depth;

typedef enum {
    EXT_DRV_HISI_LINKTYPE_1LINK,
    EXT_DRV_HISI_LINKTYPE_2LINK,
    EXT_DRV_HISI_LINKTYPE_4LINK,
    EXT_DRV_HISI_LINKTYPE_8LINK,
    EXT_DRV_HISI_LINKTYPE_16LINK,
    EXT_DRV_HISI_LINKTYPE_32LINK,
    EXT_DRV_HISI_LINKTYPE_64LINK,
    EXT_DRV_HISI_LINKTYPE_MAX,
} ext_drv_hisi_link_type;

typedef enum {
    EXT_HISI_LVDS_LINK_MAP_PIXEL0,
    EXT_HISI_LVDS_LINK_MAP_PIXEL1,
    EXT_HISI_LVDS_LINK_MAP_MAX,
} ext_hisi_lvds_link_map;

typedef struct {
    ext_hisi_lvds_link_map link_map0;
    ext_hisi_lvds_link_map link_map1;
} ext_hisi_lvds_link;

typedef enum {
    HAL_HISI_LVDS_LINKMODE_PHYINOUT_1366_60_HZ,
    HAL_HISI_LVDS_LINKMODE_PHYOUT_1080_60_HZ,
    HAL_HISI_LVDS_LINKMODE_PHYOUT_1080_120_HZ,
    HAL_HISI_LVDS_LINKMODE_TEST_PATTERN,
    HAL_HISI_LVDS_LINKMODE_MAX,
} hal_hisi_lvds_linkmode;

typedef enum {
    EXT_HISI_LVDS_FORMAT_VESA,
    EXT_HISI_LVDS_FORMAT_JEIDA,
    EXT_HISI_LVDS_FORMAT_FP,
    EXT_HISI_LVDS_FORMAT_MAX,
} ext_hisi_lvds_format;

/* Define the union hisi_lvds_cbar_ctrl */
typedef union {
    /* Define the struct bits */
    struct {
        unsigned int cbar_data_en : 1;   /* [0] */
        unsigned int cbar_timing_en : 1; /* [1] */
        unsigned int cbar_sel : 1;       /* [2] */
        unsigned int cbar_mode : 1;      /* [3] */
        unsigned int multichn_en : 2;    /* [5..4] */
        unsigned int manual_mode : 1;    /* [6] */
        unsigned int reserved_0 : 25;    /* [31..7] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} hisi_lvds_cbar_ctrl;

/* Define the union hisi_lvds_ctrl */
typedef union {
    /* Define the struct bits */
    struct {
        unsigned int reserved_0 : 14;  /* [13..0] */
        unsigned int eve_odd_sel : 1;  /* [14] */
        unsigned int msb_lsb_mode : 1; /* [15] */
        unsigned int resv_inv : 1;     /* [16] */
        unsigned int de_inv : 1;       /* [17] */
        unsigned int vsync_inv : 1;    /* [18] */
        unsigned int hsync_inv : 1;    /* [19] */
        unsigned int data_inv : 1;     /* [20] */
        unsigned int sync_out : 1;     /* [21] */
        unsigned int bit_sel : 2;      /* [23..22] */
        unsigned int lvds_map : 2;     /* [25..24] */
        unsigned int test_mode : 3;    /* [28..26] */
        unsigned int mode : 2;         /* [30..29] */
        unsigned int lvds_en : 1;      /* [31] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} hisi_lvds_ctrl;

/* Define the union hisi_lvds_swap0 */
typedef union {
    /* Define the struct bits */
    struct {
        unsigned int comp_swap : 3;  /* [2..0] */
        unsigned int reserved_0 : 5; /* [7..3] */
        unsigned int ch0_swap : 3;   /* [10..8] */
        unsigned int ch1_swap : 3;   /* [13..11] */
        unsigned int ch2_swap : 3;   /* [16..14] */
        unsigned int ch3_swap : 3;   /* [19..17] */
        unsigned int ch4_swap : 3;   /* [22..20] */
        unsigned int reserved_1 : 1; /* [23] */
        unsigned int linka_swap : 2; /* [25..24] */
        unsigned int linkb_swap : 2; /* [27..26] */
        unsigned int linkc_swap : 2; /* [29..28] */
        unsigned int linkd_swap : 2; /* [31..30] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} hisi_lvds_swap0;

#endif // ! LVDS_REG_H
