// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * dfx core Driver interface Driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */
#ifndef DFX_DDR_H
#define DFX_DDR_H

#define DDR_ECC_ADDR              0x18c36800
#define DFX_MAP_SIZE              0x10000
#define IECC_DFX_HA_ERR_CNT0      0x180
#define IECC_CFG_MODE             0x4

typedef union {
    struct {
        /* IECC HA多Bit错误统计个数。 */
        unsigned int ha_derr_cnt : 16; /* [15:0] */
        /* IECC HA单Bit错误统计个数。 */
        unsigned int ha_serr_cnt : 16; /* [31:16] */
    } bits;

    unsigned int val;
} iecc_dfx_ha_err_cnt0_u;

s32 dfx_ddr_init(void);

#endif
