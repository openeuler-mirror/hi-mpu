// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Gpio(3095) iomux table.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#include "comm_knl_api.h"
#include "io_config.h"
#include "gpio_hi309x.h"

/*
 * Gpio iomux table.
 * Currently, the operation set contains only the GPIO configuration function.
 * You can add the supported configuration function set.
 */
gpio_func_set_s g_io_func_set_3095[MAX_GPIO_CNT_3095] = {
    {
        .pin      = 0, /* gpio 0 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0218},
        .reg_mask = {0x0007},
        .reg_val  = {0x0000}
    },
    {
        .pin      = 1, /* gpio 1 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x021C},
        .reg_mask = {0x0007},
        .reg_val  = {0x0000}
    },
    {
        .pin      = 2, /* gpio 2 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0220},
        .reg_mask = {0x0007},
        .reg_val  = {0x0000}
    },
    {
        .pin      = 3, /* gpio 3 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0224},
        .reg_mask = {0x0007},
        .reg_val  = {0x0000}
    },
    {
        .pin      = 4, /* gpio 4 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0228},
        .reg_mask = {0x0007},
        .reg_val  = {0x0000}
    },
    {
        .pin      = 5, /* gpio 5 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x022C},
        .reg_mask = {0x0007},
        .reg_val  = {0x0000}
    },
    {
        .pin      = 6, /* gpio 6 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0230},
        .reg_mask = {0x0007},
        .reg_val  = {0x0000}
    },
    {
        .pin      = 7, /* gpio 7 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0234},
        .reg_mask = {0x0007},
        .reg_val  = {0x0000}
    },
    {
        .pin      = 8, /* gpio 8 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0238},
        .reg_mask = {0x0007},
        .reg_val  = {0x0000}
    },
    {
        .pin      = 9, /* gpio 9 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x023C},
        .reg_mask = {0x0007},
        .reg_val  = {0x0000}
    },
    {
        .pin      = 10, /* gpio 10 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0000},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 11, /* gpio 11 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0004},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 12, /* gpio 12 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0008},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 13, /* gpio 13 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x000C},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 14, /* gpio 14 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0010},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 15, /* gpio 15 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0014},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 16, /* gpio 16 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0018},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 17, /* gpio 17 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x001C},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 18, /* gpio 18 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0020},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 19, /* gpio 19 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0024},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 20, /* gpio 20 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0028},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 21, /* gpio 21 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x002C},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 22, /* gpio 22 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0030},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 23, /* gpio 23 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0034},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 24, /* gpio 24 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0038},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 25, /* gpio 25 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x003C},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 26, /* gpio 26 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0040},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 27, /* gpio 27 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0044},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 28, /* gpio 28 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0048},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 29, /* gpio 29 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x004C},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 30, /* gpio 30 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0050},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 31, /* gpio 31 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0054},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 32, /* gpio 32 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0058},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 33, /* gpio 33 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x005C},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 34, /* gpio 34 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0060},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 35, /* gpio 35 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0064},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 36, /* gpio 36 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0068},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 37, /* gpio 37 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x006C},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 38, /* gpio 38 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0070},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 39, /* gpio 39 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0074},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 40, /* gpio 40 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0078},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 41, /* gpio 41 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x007C},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 42, /* gpio 42 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0080},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 43, /* gpio 43 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0084},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 44, /* gpio 44 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0088},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 45, /* gpio 45 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x008C},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 46, /* gpio 46 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0090},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 47, /* gpio 47 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0094},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 48, /* gpio 48 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0098},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 49, /* gpio 49 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x009C},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 50, /* gpio 50 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x00A0},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 51, /* gpio 51 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x00A4},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 52, /* gpio 52 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x00A8},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 53, /* gpio 53 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x00AC},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 54, /* gpio 54 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x00B0},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 55, /* gpio 55 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x00B4},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 56, /* gpio 56 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x00B8},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 57, /* gpio 57 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x00BC},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 58, /* gpio 58 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x00C0},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 59, /* gpio 59 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x00C4},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 60, /* gpio 60 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x00C8},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 61, /* gpio 61 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x00CC},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 62, /* gpio 62 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x00D0},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 63, /* gpio 63 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x00D4},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 64, /* gpio 64 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x00D8},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 65, /* gpio 65 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x00DC},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 66, /* gpio 66 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x00E0},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 67, /* gpio 67 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x00E4},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 68, /* gpio 68 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x00E8},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 69, /* gpio 69 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x00EC},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 70, /* gpio 70 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x00F0},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 71, /* gpio 71 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x00F4},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 72, /* gpio 72 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x00F8},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 73, /* gpio 73 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x00FC},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 74, /* gpio 74 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0100},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 75, /* gpio 75 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0104},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 76, /* gpio 76 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0108},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 77, /* gpio 77 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x010C},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 78, /* gpio 78 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0110},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 79, /* gpio 79 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0114},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 80, /* gpio 80 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0118},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 81, /* gpio 81 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x011C},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 82, /* gpio 82 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0120},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 83, /* gpio 83 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0124},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 84, /* gpio 84 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0128},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 85, /* gpio 85 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x012C},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 86, /* gpio 86 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0130},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 87, /* gpio 87 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0134},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 88, /* gpio 88 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0138},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 89, /* gpio 89 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x013C},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 90, /* gpio 90 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0140},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 91, /* gpio 91 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0144},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 92, /* gpio 92 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0148},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 93, /* gpio 93 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x014C},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 94, /* gpio 94 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0150},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 95, /* gpio 95 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0154},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 96, /* gpio 96 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0158},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 97, /* gpio 97 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x015C},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 98, /* gpio 98 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0160},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 99, /* gpio 99 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0164},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 100, /* gpio 100 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0168},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 101, /* gpio 101 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x016C},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 102, /* gpio 102 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0170},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 103, /* gpio 103 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0174},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 104, /* gpio 104 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0178},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 105, /* gpio 105 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x017C},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 106, /* gpio 106 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0180},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 107, /* gpio 107 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0184},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 108, /* gpio 108 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0188},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 109, /* gpio 109 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x018C},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 110, /* gpio 110 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0190},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 111, /* gpio 111 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0194},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 112, /* gpio 112 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0198},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 113, /* gpio 113 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x019C},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 114, /* gpio 114 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x01A0},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 115, /* gpio 115 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x01A4},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 116, /* gpio 116 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x01A8},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 117, /* gpio 117 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x01AC},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 118, /* gpio 118 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x01B0},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 119, /* gpio 119 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x01B4},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 120, /* gpio 120 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x01B8},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 121, /* gpio 121 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x01BC},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 122, /* gpio 122 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x01C0},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 123, /* gpio 123 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x01C4},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 124, /* gpio 124 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x01C8},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 0, /* gpio 0 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x01CC},
        .reg_mask = {0x0000},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 126, /* gpio 126 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x01D0},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 127, /* gpio 127 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x01D4},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 128, /* gpio 128 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x01D8},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 129, /* gpio 129 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x01DC},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 130, /* gpio 130 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x01E0},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 131, /* gpio 131 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x01E4},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 0, /* gpio 0 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0000},
        .reg_mask = {0x0000},
        .reg_val  = {0x0000}
    },
    {
        .pin      = 0, /* gpio 0 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0000},
        .reg_mask = {0x0000},
        .reg_val  = {0x0000}
    },
    {
        .pin      = 0, /* gpio 0 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0000},
        .reg_mask = {0x0000},
        .reg_val  = {0x0000}
    },
    {
        .pin      = 0, /* gpio 0 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0000},
        .reg_mask = {0x0000},
        .reg_val  = {0x0000}
    },
    {
        .pin      = 0, /* gpio 0 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0000},
        .reg_mask = {0x0000},
        .reg_val  = {0x0000}
    },
    {
        .pin      = 0, /* gpio 0 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0000},
        .reg_mask = {0x0000},
        .reg_val  = {0x0000}
    },
    {
        .pin      = 0, /* gpio 0 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0000},
        .reg_mask = {0x0000},
        .reg_val  = {0x0000}
    },
    {
        .pin      = 0, /* gpio 0 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0000},
        .reg_mask = {0x0000},
        .reg_val  = {0x0000}
    },
    {
        .pin      = 140, /* gpio 140 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x01F8},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 141, /* gpio 141 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x01FC},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 142, /* gpio 142 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0200},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 143, /* gpio 143 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0204},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 144, /* gpio 144 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0208},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 145, /* gpio 145 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x020C},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 146, /* gpio 146 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0210},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    },
    {
        .pin      = 147, /* gpio 147 */
        .func_cnt = 1,
        .func     = {FUNC_GPIO},
        .reg_type = {IOCFG_DRV_RW},
        .reg_off  = {0x0214},
        .reg_mask = {0x0007},
        .reg_val  = {0x0004}
    }
};