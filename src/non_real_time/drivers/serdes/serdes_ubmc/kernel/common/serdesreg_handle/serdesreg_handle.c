// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: This file is define serdes register read or write functions.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_log.h"
#include "reg_common_handle.h"
#include "chip_data.h"
#include "serdesreg_handle.h"

u32 hisds_write_reg_by_addr(const chip_info_s *chip_info, u32 reg_addr, u32 value)
{
    chip_reg_info_s chip_reg_info = {(chip_info_s*)chip_info, g_hilink_serdes_reg};
    return hilink_write_reg_by_addr(&chip_reg_info, reg_addr, value);
}

u32 hisds_read_reg_by_addr(const chip_info_s *chip_info, u32 reg_addr, u32 *value)
{
    chip_reg_info_s chip_reg_info = {(chip_info_s*)chip_info, g_hilink_serdes_reg};
    return hilink_read_reg_by_addr(&chip_reg_info, reg_addr, value);
}

u32 hisds_write_reg(const chip_info_s *chip_info, u32 reg_id, u32 field_id, u32 value)
{
    chip_reg_info_s chip_reg_info = {(chip_info_s*)chip_info, g_hilink_serdes_reg};
    return hilink_write_reg(&chip_reg_info, reg_id, field_id, value);
}

u32 hisds_read_reg(const chip_info_s *chip_info, u32 reg_id, u32 field_id, u32 *value)
{
    chip_reg_info_s chip_reg_info = {(chip_info_s*)chip_info, g_hilink_serdes_reg};
    return hilink_read_reg(&chip_reg_info, reg_id, field_id, value);
}

u32 hisds_name_read(const chip_info_s *chip_info, const char *field_name, u32 *reg_value)
{
    chip_reg_info_s chip_reg_info = {(chip_info_s*)chip_info, g_hilink_serdes_reg};
    return hilink_name_read(&chip_reg_info, field_name, reg_value);
}

u32 hisds_name_write(const chip_info_s *chip_info, const char *field_name, u32 reg_value)
{
    chip_reg_info_s chip_reg_info = {(chip_info_s*)chip_info, g_hilink_serdes_reg};
    return hilink_name_write(&chip_reg_info, field_name, reg_value);
}

u32 hisds_dump_reg(const chip_info_s *chip_info,
    u32 field_start, u32 field_end, hilink_out_s *result)
{
    chip_reg_info_s chip_reg_info = {(chip_info_s*)chip_info, g_hilink_serdes_reg};
    return hilink_dump_reg(&chip_reg_info, field_start, field_end, result);
}

/*
 * The following THREE functions are used for register conversions
 *     where the MSB is the sign bit and the lower bit is the absolute value.
 */
s32 hisds_abs_unsigned_to_signed(u32 field_value, u32 width)
{
    return hilink_abs_unsigned_to_signed(field_value, width);
}

/*
 * Getting the Absolute Value of a Signed Number.
 * Input the value of the entire register and the field ID.
 */
s32 hisds_signed_abs_value(const chip_info_s *chip_info, u32 reg_value, u32 field_id)
{
    chip_reg_info_s chip_reg_info = {(chip_info_s*)chip_info, g_hilink_serdes_reg};
    return hilink_signed_abs_value(&chip_reg_info, reg_value, field_id);
}

/* Getting the Absolute Value of a Unsigned Number. */
u32 hisds_unsigned_abs_value(const chip_info_s *chip_info, u32 reg_value, u32 field_id)
{
    chip_reg_info_s chip_reg_info = {(chip_info_s*)chip_info, g_hilink_serdes_reg};
    return hilink_unsigned_abs_value(&chip_reg_info, reg_value, field_id);
}

void hisds_set_field(const chip_info_s *chip_info,
    u32 *reg_value, u32 field_id, u32 field_value)
{
    chip_reg_info_s chip_reg_info = {(chip_info_s*)chip_info, g_hilink_serdes_reg};
    hilink_set_field(&chip_reg_info, reg_value, field_id, field_value);
}

u32 hisds_get_field(const chip_info_s *chip_info, u32 reg_value, u32 field_id)
{
    chip_reg_info_s chip_reg_info = {(chip_info_s*)chip_info, g_hilink_serdes_reg};
    return hilink_get_field(&chip_reg_info, reg_value, field_id);
}

u32 hisds_read_reg_with_sign(const chip_info_s *chip_info,
    u32 reg_id, u32 field_id, s32 *value)
{
    chip_reg_info_s chip_reg_info = {(chip_info_s*)chip_info, g_hilink_serdes_reg};
    return hilink_read_reg_with_sign(&chip_reg_info, reg_id, field_id, value);
}

u32 hisds_write_reg_with_sign(const chip_info_s *chip_info,
    u32 reg_id, u32 field_id, s32 value)
{
    chip_reg_info_s chip_reg_info = {(chip_info_s*)chip_info, g_hilink_serdes_reg};
    return hilink_write_reg_with_sign(&chip_reg_info, reg_id, field_id, value);
}

/* Signed_num TO Unsigned_num: need input the width */
u32 hisds_comple_signed_to_unsigned(s32 field_value, u32 width)
{
    return hilink_signed2complement(field_value, width);
}

/* Unsigned_num TO Signed_num: need input the width */
s32 hisds_comple_unsigned_to_signed(u32 field_value, u32 width)
{
    return hilink_complement2signed(field_value, width);
}

/* Unsigned_num TO Signed_num: need input the field_id */
s32 hisds_comple_get_filed_signed(const chip_info_s *chip_info,
    u32 field_value, u32 field_id)
{
    chip_reg_info_s chip_reg_info = {(chip_info_s*)chip_info, g_hilink_serdes_reg};
    return hilink_comple_get_filed_signed(&chip_reg_info, field_value, field_id);
}

/* This function used read-after-write operation to ensure that the value is written to the register. */
#define HILINK_INIT_REG_TRY_MAX   20
u32 hisds_init_reg_write_ensure(const chip_info_s *chip_info,
    u32 reg_id, u32 field_id, u32 value)
{
#if !defined(CONFIG_SERDES_LLT) && !defined(CONFIG_SERDES_FPGA)
    u32 ret = 0;
    u32 i;
    u32 reg_value = 0;

    for (i = 0; i < HILINK_INIT_REG_TRY_MAX; i++) {
        ret |= hisds_write_reg(chip_info, reg_id, field_id, value);
        ret |= hisds_read_reg(chip_info, reg_id, field_id, &reg_value);
        if ((ret == SERDES_OK) && (value == reg_value)) {
            return SERDES_OK;
        }
        osal_us_delay(5UL);
    }

    HILINK_ERROR("\n chip%u macro%u ds%u [0x%x, 0x%x] write fail, expect 0x%x : but 0x%x ",
                 chip_info->chip_id, chip_info->macro_id, chip_info->csds_id,
                 reg_id, field_id, value, reg_value);
    return HILINK_ERR_CODE_01;
#else
    return hisds_write_reg(chip_info, reg_id, field_id, value);
#endif
}

/*
 * Wait until the field_id of the reg_id changes to a expect_value
 *      within max_wait_times * delay_per_loop_us times.
 * Otherwise, a failure message is returned.
 */
u32 inner_hisds_wait_reg_value(const chip_info_s *chip_info, u32 reg_id, u32 field_id,
    u32 expect_value, u32 times_and_delay)
{
#if !defined(CONFIG_SERDES_LLT) && !defined(CONFIG_SERDES_FPGA)
    u32 ret;
    u32 read_value = 0;
    u32 i;
    u32 max_wait_times = times_and_delay >> 16; /* 16:MSB 16bit */
    u32 delay_per_loop_us = times_and_delay & 0xFFFF;
    for (i = 0; i < max_wait_times; i++) {
        ret = hisds_read_reg(chip_info, reg_id, field_id, &read_value);
        if (ret != 0) {
            goto wait_reg_to_val_;
        }

        if (read_value == expect_value) {
            return SERDES_OK;
        }
        osal_us_delay((unsigned long)delay_per_loop_us * 2); /* 2: 等done时间加倍 */
    }

wait_reg_to_val_:
    HILINK_ERROR("\nchip%u macro_id%u cs/ds%u wait reg[0x%x] turn to 0x%x fail,real value 0x%x! ",
                 chip_info->chip_id, chip_info->macro_id, chip_info->csds_id,
                 reg_id, expect_value, read_value);

    return SERDES_ERROR;
#else
    return SERDES_OK;
#endif
}
