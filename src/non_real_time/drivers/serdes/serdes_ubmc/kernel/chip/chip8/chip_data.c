// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is define chip info and reg_handle functions.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "chip_data.h"
#include "hilink_log.h"
#include "reg_common_handle.h"
#include "hilink_comm.h"
#include "serdes_ker.h"
#include "chip.h"
#ifdef HILINK_REG_DEBUG
#include "hilink_reg_data_h10.h"
#include "hilink_reg_data_h25.h"
#endif

static u32 chip_serdes_write(u32 chip_id, u32 macro_id, u32 reg, u32 data);
static u32 chip_serdes_read(u32 chip_id, u32 macro_id, u32 reg, u32 *data);

/* Chip_Macro info digitization */
static chip_macro_info_s g_chip_macro_info[] = {
    {NULL, HILINK_SERDES_MODEL_H10, 0, 1, 1, 1, 0}, /* 00 */
    {NULL, HILINK_SERDES_MODEL_H10, 0, 1, 1, 1, 0}, /* 01 */
    {NULL, HILINK_SERDES_MODEL_H10, 0, 1, 1, 1, 0}, /* 02 */
    {NULL, HILINK_SERDES_MODEL_H10, 0, 1, 1, 1, 0}, /* 03 */
    {NULL, HILINK_SERDES_MODEL_H10, 0, 1, 1, 1, 0}, /* 04 */
    {NULL, HILINK_SERDES_MODEL_H10, 0, 1, 2, 2, 0}, /* 05 */
    {NULL, HILINK_SERDES_MODEL_H25, 0, 2, 2, 2, 0}, /* 06 */
};

static u32 g_chip_num = 1;
void chip_set_chip_num(u32 chip_num)
{
    g_chip_num = chip_num < CHIP_NUM_MAX ? chip_num : CHIP_NUM_MAX;
}

u32 chip_get_chip_num(void)
{
    return g_chip_num;
}

static chip_serdes_info_s g_chip_serdes_info = {
    g_chip_macro_info,
    HILINK_ARRAY_CNT(g_chip_macro_info),
    NULL,
    NULL,
};

#ifndef HILINK_REG_DEBUG
hilink_reg_info_s g_hilink_serdes_reg[HILINK_SERDES_MODEL_END] = {
    {chip_serdes_write, chip_serdes_read, NULL, 4, 0}, /* 00-H10 */
    {chip_serdes_write, chip_serdes_read, NULL, 4, 0}, /* 01-H25 */
};
#else
hilink_reg_info_s g_hilink_serdes_reg[HILINK_SERDES_MODEL_END] = {
    {chip_serdes_write, chip_serdes_read, g_hilink_h10_reg, 4, HILINK_ARRAY_CNT(g_hilink_h10_reg)}, /* 00-H10 */
    {chip_serdes_write, chip_serdes_read, g_hilink_h25_reg, 4, HILINK_ARRAY_CNT(g_hilink_h25_reg)}, /* 01-H25 */
};
#endif

/*
 * Chipid is used when different chips are used to implement multi-chip interconnection.
 * This parameter is not used because this chip is a single-chip solution.
 */
void *chip_get_serdes_info(u32 chip_id)
{
    return (void *)&g_chip_serdes_info;
}

static u32 chip_serdes_write(u32 chip_id, u32 macro_id, u32 reg, u32 data)
{
    u32 macro_reg_size = (macro_id >= H10_MACRO_NUM) ? H25_MACRO_REG_SIZE : H10_MACRO_REG_SIZE;
    HILINK_CHECK_PARA(reg >= macro_reg_size, HILINK_ERR_CODE_01);

    osal_writel(data, (void *)(uintptr_t)(g_chip_serdes_base_addr[macro_id] + chip_id * CHIP_OFFSET + reg));
    return SERDES_OK;
}

static u32 chip_serdes_read(u32 chip_id, u32 macro_id, u32 reg, u32 *data)
{
    u32 macro_reg_size = (macro_id >= H10_MACRO_NUM) ? H25_MACRO_REG_SIZE : H10_MACRO_REG_SIZE;
    HILINK_CHECK_PARA(reg >= macro_reg_size, HILINK_ERR_CODE_01);

    *data = osal_readl((void *)(uintptr_t)(g_chip_serdes_base_addr[macro_id] + chip_id * CHIP_OFFSET + reg));
    return SERDES_OK;
}

u32 chip_subctrl_write(void *addr, u32 high, u32 low, u32 data)
{
    u32 reg_val = data;
    u32 highbit = high;
    u32 lowbit = low;
    u32 width;
    u32 max_val;

    if (highbit < lowbit) {
        highbit ^= lowbit;
        lowbit  ^= highbit;
        highbit ^= lowbit;
    }

    width = highbit - lowbit + 1;
    max_val = (width == 32) ? 0xffffffff : (u32)((1 << width) - 1); /* 32: max width */
    if (data > max_val) {
        HILINK_ERROR("subctrl write data is too large, data = 0x%x, max_val = 0x%x\n", data, max_val);
        return SERDES_ERROR;
    }

    if (width != WHOLE_REG_WIDTH) {
        reg_val = osal_readl((void *)(uintptr_t)addr);
        SERDES_SET_FIELD(reg_val, lowbit, width, data);
    }
    osal_writel(reg_val, (void *)(uintptr_t)addr);

    return SERDES_OK;
}

void chip_subctrl_read(void *addr, u32 high, u32 low, u32 *data)
{
    u32 reg_val;
    u32 width;
    u32 highbit = high;
    u32 lowbit = low;

    if (highbit < lowbit) {
        highbit ^= lowbit;
        lowbit  ^= highbit;
        highbit ^= lowbit;
    }
    width = highbit - lowbit + 1;
    reg_val = osal_readl((void *)(uintptr_t)addr);
    *data = SERDES_GET_FIELD(reg_val, lowbit, width);
}
