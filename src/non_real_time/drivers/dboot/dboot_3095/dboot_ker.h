// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * dual boot startup information interface header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef __DBOOT_KER_H__
#define __DBOOT_KER_H__

#include "comm_knl_api.h"

#define BMC_RESET_COUNT_OFFSET       (12)
#define BMC_RESET_COUNT_MASK         (0xF << BMC_RESET_COUNT_OFFSET)
#define BMC_UNSEC_RESET_COUNT_OFFSET (8)
#define BMC_UNSEC_RESET_COUNT_MASK   (0xF << BMC_UNSEC_RESET_COUNT_OFFSET)
#define HOST_RESET_COUNT_OFFSET      (8)
#define HOST_RESET_COUNT_MASK        (0xF << HOST_RESET_COUNT_OFFSET)
#define CHIP_RESET_COUNT_OFFSET      (12)
#define CHIP_RESET_COUNT_MASK        (0xF << CHIP_RESET_COUNT_OFFSET)

#define BOOT_CNT0_SHIFT		8
#define BOOT_CNT1_SHIFT		16
#define GET_BOOT_CNT_OPS 	0xFF
#define HIBOOT_VERSION_LEN 	48

#define RST_SRC_TYPE_NUM            2

#define RST_4_SRC_TYPE              0
#define RST_5_SRC_TYPE              1
#define RST_4_COUNT_SHIFT           8
#define RST_4_COUNT_MASK            GEN_MASK(23, 8)
#define RST_4_FOURTH_SRC_SHIFT      6
#define RST_4_FOURTH_SRC_MASK       GEN_MASK(7, 6)
#define RST_4_THIRD_SRC_SHIFT       4
#define RST_4_THIRD_SRC_MASK        GEN_MASK(5, 4)
#define RST_4_SECOND_SRC_SHIFT      2
#define RST_4_SECOND_SRC_MASK       GEN_MASK(3, 2)
#define RST_4_LAST_SRC_SHIFT        0
#define RST_4_LAST_SRC_MASK         GEN_MASK(1, 0)

#define RST_5_SRC_TYPE              1
#define RST_5_COUNT_SHIFT           12
#define RST_5_COUNT_MASK            GEN_MASK(27, 12)
#define RST_5_FOURTH_SRC_SHIFT      9
#define RST_5_FOURTH_SRC_MASK       GEN_MASK(11, 9)
#define RST_5_THIRD_SRC_SHIFT       6
#define RST_5_THIRD_SRC_MASK        GEN_MASK(8, 6)
#define RST_5_SECOND_SRC_SHIFT      3
#define RST_5_SECOND_SRC_MASK       GEN_MASK(5, 3)
#define RST_5_LAST_SRC_SHIFT        0
#define RST_5_LAST_SRC_MASK         GEN_MASK(2, 0)

#define RST_SRC_TYPE_NUM            2
#define RST_4_SRC_TYPE              0
#define RST_5_SRC_TYPE              1

#define RST_SRC_CONT                5
#define RST_SRC_STR_MAX_LEN         10

typedef struct {
    cdev_st *cdev; /* 字符设备属性指针 */
    struct semaphore sema;
    s8 hiboot0_ver[HIBOOT_VERSION_LEN]; /* 从DTB中读取的hiboot version */
    s8 hiboot1_ver[HIBOOT_VERSION_LEN];
    u32 boot_area;      /* 记录从哪个区启动的 */
    void *np_hiboot_ver; /* 记录hiboot版本的DTB NODE */
    void *np_l0fw_ver;
    void *np_l1fw_ver;
} dboot_ctrl_s;

typedef union {
    /* Define the struct bits */
    struct {
        u32 boot_mode : 2;  /* [1-0] */
        u32 us_boot_core : 1;  /* [2] */
        u32 boot_dbios : 1;  /* [3] */
        u32 boot_size  : 1;  /* [4] */
        u32 sfc0_addr_mode : 1;  /* [5] */
        u32 lb_boot_offset : 1; /* [6] */
        u32 lb_boot_width : 1; /* [7] */
        u32 jtag_mode : 1; /* [8] */
        u32 espi_rst_pcie : 1; /* [9] */
        u32 pad_debug_out : 1; /* [10] */
        u32 reserve : 21;
    } bits_1;
    struct {
        u32 boot_mode : 2;  /* [1-0] */
        u32 us_boot_core : 1;  /* [2] */
        u32 boot_dbios : 1;  /* [3] */
        u32 boot_size  : 1;  /* [4] */
        u32 sfc0_addr_mode : 1;  /* [5] */
        u32 boot_flash_freq_sel : 1; /* [6] */
        u32 emmc_boot_mode : 1; /* [7] */
        u32 jtag_mode : 1; /* [8] */
        u32 espi_rst_pcie : 1; /* [9] */
        u32 pad_debug_out : 1; /* [10] */
        u32 reserve : 21;
    } bits_2;

    /* Define an unsigned member */
    u32 val;
} u_sysctl_strap_status;

bool dboot_is_boot_core_secure(void);
void a5x_subsys_ras_dump(void *arg);
void dboot_boot_info_dump(void *arg);

#endif
