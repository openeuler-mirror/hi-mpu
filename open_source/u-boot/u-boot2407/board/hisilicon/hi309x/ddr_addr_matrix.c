// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR address matrix APIs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#include "ddr2.h"
#include "bd_info.h"
#include "ddr_addr_matrix.h"

/* Table of mapping between system address and dram physical address
    index: phyiscal address, see phy_addr_u
    value: valid bit in system address, see Hi1712 address map.excel
    all of the matrix map will be initialize 2Gb(single DRAM) at first,
    this array will be overwritten after invoking addr_map_init() function.
*/
#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

static void fill_map_by_dram_size(u32 *map, u32 map_cnt)
{
    u32 fill_size = 0;
    s32 idx = 0;
    s32 ret;
    s32 tmp;
    u32 ddr_type = bdinfo_get_ddr_type();
    u32 rank = bdinfo_get_ddr_rank();
    u32 width = bdinfo_get_dram_width();

    u32 g_matrix_map_ddr4_1rx8[] = DDR4_1RX8_MATRIX_MAP;
    u32 g_matrix_map_ddr4_1rx16[] = DDR4_1RX16_MATRIX_MAP;
    u32 g_matrix_map_ddr4_2rx8[] = DDR4_2RX8_MATRIX_MAP;
    u32 g_matrix_map_ddr4_2rx16[] = DDR4_2RX16_MATRIX_MAP;
    u32 g_matrix_map_ddr5_1rx8[] = DDR5_1RX8_MATRIX_MAP;
    u32 g_matrix_map_ddr5_1rx16[] = DDR5_1RX16_MATRIX_MAP;
    u32 g_matrix_map_ddr5_2rx8[] = DDR5_2RX8_MATRIX_MAP;
    u32 g_matrix_map_ddr5_2rx16[] = DDR5_2RX16_MATRIX_MAP;

    u32 *g_matrix_map_ptr[DDR_TYPE_END][DDR_RANK_TYPE_END][DDR_WIDTH_TYPE_END] = {
        [DDR4] = {
            [DDR_1RANK] = {g_matrix_map_ddr4_1rx16, g_matrix_map_ddr4_1rx8},
            [DDR_2RANK] = {g_matrix_map_ddr4_2rx16, g_matrix_map_ddr4_2rx8}
        },

        [DDR5] = {
            [DDR_1RANK] = {g_matrix_map_ddr5_1rx16, g_matrix_map_ddr5_1rx8},
            [DDR_2RANK] = {g_matrix_map_ddr5_2rx16, g_matrix_map_ddr5_2rx8}
        }
    };

    memcpy(map, g_matrix_map_ptr[ddr_type][rank][width], sizeof(u32) * ADDR_MATRIX_LEN);

    tmp = (s32)(map_cnt - 1);
    /* Only row bit vary in different DRAM volume, so find the last non-zero value, and add 1 in order */
    for (s32 i = tmp; i >= 0; i--) {
        if (map[i] != 0) {
            idx = i;
            break;
        }
    }

    fill_size = bdinfo_get_single_dram_size();
    for (u32 i = 0; i < fill_size; i++) {
        map[idx + 1] = map[idx] + 1;
        idx++;
    }
}

/* convert system address to physical address */
u64 sa_2_pa(u64 addr)
{
    if (addr < HI1712_DDR_FIRST_ADDR) {
        return INVALID_DATA;
    }

    u32 map[ADDR_MATRIX_LEN] = {0};
    fill_map_by_dram_size(map, ARRAY_SIZE(map));
    u64 tmp_addr = addr - HI1712_DDR_FIRST_ADDR;
    u64 val = 0;

    for (u32 i = 0; i < ADDR_MATRIX_LEN; i++) {
        if (map[i] && (BIT_(map[i] - 1) & tmp_addr)) {
            SET_BIT(val, i);
        }
    }

    return val;
}

/* convert system address to physical address */
u64 pa_2_sa(u32 rank, u32 bank, u32 row, u32 col)
{
    u32 map[ADDR_MATRIX_LEN] = {0};
    phy_addr_u phy_addr = {
        .bits.ra = rank,
        .bits.bg = GET_BITS(bank, 0x2, 0x3),
        .bits.ba = GET_BITS(bank, 0x0, 0x2),
        .bits.row = row,
        .bits.col = col,
    };
    u64 sa = 0;

    fill_map_by_dram_size(map, ARRAY_SIZE(map));

    for (u32 i = 0; i < ADDR_MATRIX_LEN; i++) {
        if (GET_BIT(phy_addr.val, i)) {
            SET_BIT(sa, map[i] - 1);
        }
    }

    return sa;
}

/* get address matrix cfg by various dram type */
void get_addr_matrix(u64 *matrix, u32 len)
{
    u32 map[ADDR_MATRIX_LEN] = {0};

    fill_map_by_dram_size(map, ARRAY_SIZE(map));

    for (u32 i = 0; i < len; i++) {
        if (map[i]) {
            matrix[i] = BIT_(map[i] - 1);
        }
    }
}
