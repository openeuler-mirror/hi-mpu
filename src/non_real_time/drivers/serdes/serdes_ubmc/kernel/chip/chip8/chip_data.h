// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is define chip info and reg_handle functions.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#ifndef HILINK_CHIP_DATA_H
#define HILINK_CHIP_DATA_H

#include "osal.h"
#include "hilink_ubmc_api.h"
#include "reg_common_handle.h"

typedef enum {
    MACRO0 = 0,
    MACRO1,
    MACRO2,
    MACRO3,
    MACRO4,
    MACRO5,
    MACRO6,
    MACRO_ID_END
} macro_id_e;

typedef enum {
    BIT0 = 0,
    BIT1,
    BIT2,
    BIT3,
    BIT4,
    BIT5,
    BIT6,
    BIT7,
    BIT8,
    BIT9,
    BIT10,
    BIT11,
    BIT12,
    BIT13,
    BIT14,
    BIT15,
    BIT16,
    BIT17,
    BIT18,
    BIT19,
    BIT20,
    BIT21,
    BIT22,
    BIT23,
    BIT24,
    BIT25,
    BIT26,
    BIT27,
    BIT28,
    BIT29,
    BIT30,
    BIT31,
    BIT_END
} bit_e;

#ifndef CHIP_NUM_MAX
#define CHIP_NUM_MAX                                1
#endif

#define CHIP_SERDES_ALL_MACRO_NUM                   7
#define H10_MACRO_NUM                               6

#define DS_MAX_NUM                                  2
#define H10_MACRO_REG_SIZE 0x10000
#define H25_MACRO_REG_SIZE 0x80000
#define CHIP_OFFSET 0

#define H10_FULL_LANE_MASK                          0x3
#define H25_FULL_LANE_MASK                          0x3

typedef u32 CHIP_SERDES_BASE_ADDR;

u32 chip_subctrl_write(void *addr, u32 high, u32 low, u32 data);
void chip_subctrl_read(void *addr, u32 high, u32 low, u32 *data);

extern hilink_reg_info_s g_hilink_serdes_reg[HILINK_SERDES_MODEL_END];
extern hilink_reg_info_s g_hilink_subctrl_reg[HILINK_SERDES_MODEL_END];

#endif /* HILINK_CHIP_DATA_H */
