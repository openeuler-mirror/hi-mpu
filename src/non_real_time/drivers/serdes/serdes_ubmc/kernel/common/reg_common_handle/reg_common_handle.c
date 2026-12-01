// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is define hilink reg common handle functions.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_comm.h"
#include "hilink_log.h"
#include "reg_common_handle.h"

u32 hilink_write_reg_by_addr(const chip_reg_info_s *chip_reg_info, u32 reg_addr, u32 value)
{
    u32 chip_id = chip_reg_info->chip_info->chip_id;
    u32 macro_id = chip_reg_info->chip_info->macro_id;
    u32 hilink_model = chip_reg_info->chip_info->serdes_info->macro_info[macro_id].hilink_model;
    serdes_write_reg write_reg = chip_reg_info->reg_info[hilink_model].write_reg;

    HILINK_CHK_RET(write_reg(chip_id, macro_id, reg_addr, value), HILINK_ERR_CODE_01);
    return SERDES_OK;
}

u32 hilink_read_reg_by_addr(const chip_reg_info_s *chip_reg_info, u32 reg_addr, u32 *value)
{
    u32 chip_id = chip_reg_info->chip_info->chip_id;
    u32 macro_id = chip_reg_info->chip_info->macro_id;
    u32 hilink_model = chip_reg_info->chip_info->serdes_info->macro_info[macro_id].hilink_model;
    serdes_read_reg read_reg = chip_reg_info->reg_info[hilink_model].read_reg;

    HILINK_CHK_RET(read_reg(chip_id, macro_id, reg_addr, value), HILINK_ERR_CODE_01);
    return SERDES_OK;
}

static u32 hilink_check_input_parameters(const chip_reg_info_s *chip_reg_info,
    u32 reg_id, u32 field_id, const u32 *value)
{
#if (defined CONFIG_SERDES_FPGA) && (defined HILINK_REG_DEBUG)
    serdes_reg_s *reg = hilink_reginfo_get_regdata(chip_reg_info);
    chip_info_s *chip_info = chip_reg_info->chip_info;
    u32 max_val, width;
    HILINK_CHECK_PARA(reg == NULL, HILINK_ERR_CODE_01);

    /* Check whether the input field value matches the register field value. */
    if ((reg_id != reg[field_id].reg_id) || (field_id != reg[field_id].field_id)) {
        HILINK_ERROR("\nserdes not match! reg_id:%u table_reg_id:%u "
                     "field_id:%u table_field_id:%u %s  ",
                     (u32)reg_id, reg[field_id].reg_id, field_id, reg[field_id].field_id, reg[field_id].name);
        HILINK_FAIL_RET(HILINK_ERR_CODE_02);
    }

    /* Check the input val */
    width = reg[field_id].width;
    max_val = (width == 32) ? 0xffffffff : ((1 << width) - 1); /* 32: max width */
    if ((value != NULL) && ((u32)(*value) > max_val)) {
        HILINK_ERROR("\nchip%u, macro%u serdes write reg fail, "
                     "field value:%u too big, width=%u field_id:%u,%s",
                     chip_info->chip_id, chip_info->macro_id, *value, reg[field_id].width, field_id,
                     reg[field_id].name);
        HILINK_FAIL_RET(HILINK_ERR_CODE_03);
    }
#endif
    return SERDES_OK;
}

void get_field_pos_and_width(u32 field_id, u32 *pos, u32 *width)
{
    u32 field_id_val = field_id;

    if (field_id_val == 0) {
        *pos = 0;
        *width = 0;
        HILINK_ERROR("invalid field_id\n");
        return;
    }

    while ((field_id_val & 0x1) == 0) {
        field_id_val = field_id_val >> 1;
        (*pos)++;
    }
    while ((field_id_val & 0x1) == 1) {
        field_id_val = field_id_val >> 1;
        (*width)++;
    }
}

static void hilink_get_field_pos_and_width(const chip_reg_info_s *chip_reg_info,
    u32 field_id, u32 *pos, u32 *width)
{
    serdes_reg_s *reg = hilink_reginfo_get_regdata(chip_reg_info);
    if (reg != NULL) {
        *pos = reg[field_id].pos;
        *width = reg[field_id].width;
    } else {
        get_field_pos_and_width(field_id, pos, width);
    }
}

static u32 hilink_get_reg_addr(const serdes_reg_s *reg,
    u32 reg_id, u32 field_id, u32 csds_id)
{
    u32 ds_offset;

    if (reg != NULL) {
        return (u32)((s32)(reg[field_id].reg_addr) + ((reg[field_id].offset) * (s32)csds_id));
    }

    ds_offset = reg_id >> 20; /* offset 20 to check field */
    if (ds_offset <= 0x800) {           /* 0x800--cs/ds-reg less than0x800; api-reg greater than 0x800 */
        return ((reg_id & 0xFFFFF) + ds_offset * csds_id);
    }
    return ((reg_id & 0xFFFFF) - (ds_offset & 0x7FF) * csds_id);
}

u32 hilink_write_reg(const chip_reg_info_s *chip_reg_info,
    u32 reg_id, u32 field_id, u32 value)
{
    u32 ret = 0;
    u32 addr;
    u32 pos = 0;
    u32 width = 0;
    u32 reg_value = value;
    serdes_reg_s *reg = hilink_reginfo_get_regdata(chip_reg_info);

    if (reg != NULL) {
        HILINK_CHK_RET(hilink_check_input_parameters(chip_reg_info, reg_id, field_id, &value),
            HILINK_ERR_CODE_01);
    }

    addr = hilink_get_reg_addr(reg, reg_id, field_id, chip_reg_info->chip_info->csds_id);
    hilink_get_field_pos_and_width(chip_reg_info, field_id, &pos, &width);
    if (width != WHOLE_REG_WIDTH) {
        /* for the reg filed, use read-modify-write */
        ret |= hilink_read_reg_by_addr(chip_reg_info, addr, &reg_value);
        SERDES_SET_FIELD(reg_value, pos, width, value);
    }
    ret |= hilink_write_reg_by_addr(chip_reg_info, addr, reg_value);
    HILINK_CHK_RET(ret, HILINK_ERR_CODE_02);
    return SERDES_OK;
}

u32 hilink_read_reg(const chip_reg_info_s *chip_reg_info,
    u32 reg_id, u32 field_id, u32 *value)
{
    u32 addr;
    u32 pos = 0;
    u32 width = 0;
    u32 reg_value = 0;
    serdes_reg_s *reg = hilink_reginfo_get_regdata(chip_reg_info);

    if (reg != NULL) {
        HILINK_CHK_RET(hilink_check_input_parameters(chip_reg_info, reg_id, field_id, NULL),
            HILINK_ERR_CODE_01);
    }
    addr = hilink_get_reg_addr(reg, reg_id, field_id, chip_reg_info->chip_info->csds_id);
    HILINK_CHK_RET(hilink_read_reg_by_addr(chip_reg_info, addr, &reg_value), HILINK_ERR_CODE_02);
    hilink_get_field_pos_and_width(chip_reg_info, field_id, &pos, &width);
    *value = SERDES_GET_FIELD(reg_value, pos, width);
    return SERDES_OK;
}

static u32 hilink_name_search(const chip_reg_info_s *chip_reg_info,
    const char *field_name, serdes_reg_s **reg_search)
{
    u32 reg_index;
    u32 reg_num = hilink_reginfo_get_regnum(chip_reg_info);
    serdes_reg_s *reg_data = hilink_reginfo_get_regdata(chip_reg_info);
    serdes_reg_s *reg_field = NULL;

    HILINK_CHECK_PARA(reg_data == NULL, HILINK_ERR_CODE_01);
    for (reg_index = 0; reg_index < reg_num; reg_index++) {
        reg_field = &reg_data[reg_index];
        if (osal_stricmp(field_name, reg_field->name) == 0) {
            *reg_search = reg_field;
            return SERDES_OK;
        }
    }
    HILINK_FAIL_RET(HILINK_ERR_CODE_02);
}

u32 hilink_name_read(const chip_reg_info_s *chip_reg_info,
    const char *field_name, u32 *reg_value)
{
    serdes_reg_s *reg = NULL;

    HILINK_CHK_RET(hilink_name_search(chip_reg_info, field_name, &reg), HILINK_ERR_CODE_01);
    HILINK_CHK_RET(hilink_read_reg(chip_reg_info, reg->reg_id, reg->field_id, reg_value), HILINK_ERR_CODE_02);

    return SERDES_OK;
}

u32 hilink_name_write(const chip_reg_info_s *chip_reg_info,
    const char *field_name, u32 reg_value)
{
    serdes_reg_s *reg = NULL;

    HILINK_CHK_RET(hilink_name_search(chip_reg_info, field_name, &reg), HILINK_ERR_CODE_01);
    HILINK_CHK_RET(hilink_write_reg(chip_reg_info, reg->reg_id, reg->field_id, reg_value), HILINK_ERR_CODE_02);

    return SERDES_OK;
}

static u32 hilink_dump_reg_arraymode(const chip_reg_info_s *chip_reg_info,
    u32 field_start, u32 field_end, hilink_out_s *result)
{
    u32 macro_id = chip_reg_info->chip_info->macro_id;
    u32 csds_id = chip_reg_info->chip_info->csds_id;
    u32 field_id;
    u32 reg_value = 0;
    u32 reg_addr;
    u32 ret = 0;
    char reg_type[3];

    serdes_reg_s *reg_data = hilink_reginfo_get_regdata(chip_reg_info);
    HILINK_CHECK_PARA(reg_data == NULL, HILINK_ERR_CODE_01);

    for (field_id = field_start; field_id <= field_end; field_id++) {
        serdes_reg_s *reg_field = &reg_data[field_id];
        reg_type[0] = reg_field->name[0];
        reg_type[1] = reg_field->name[1];
        reg_type[2] = '\0'; /* 2: end char index */
        if (reg_field->reg_flag != 1) {
            HILINK_DEBUG("\t%s[%d:%u] 0x%x", reg_field->name, reg_field->pos + reg_field->width - 1, reg_field->pos,
                SERDES_GET_FIELD(reg_value, reg_field->pos, reg_field->width));
            continue;
        }
        reg_addr = (u32)((s32)reg_field->reg_addr + (reg_field->offset * (s32)csds_id));
        HILINK_CHK_RET(hilink_read_reg_by_addr(chip_reg_info, reg_addr, &reg_value), HILINK_ERR_CODE_02);
        HILINK_DEBUG("[Macro%u%s%u]%s:0x%x", macro_id, reg_type, csds_id, reg_field->name, reg_value);
    }
    HILINK_DEBUG("\n");
    ret |= log_append_str_to_out((hilink_out_s *)result, 0, "\n");

    return ret;
}

static u32 hilink_dump_reg_macromode(const chip_reg_info_s *chip_reg_info,
    u32 field_start, u32 field_end, hilink_out_s *result)
{
    u32 reg_id;
    u32 reg_val = 0;
    u32 temp_reg_id;
    const u32 field_id = 0xFFFFFFFFU; /* 0xFFFFFFFFU: read Reg */
    u32 macro_id = chip_reg_info->chip_info->macro_id;
    u32 hilink_model = chip_reg_info->chip_info->serdes_info->macro_info[macro_id].hilink_model;

    for (reg_id = field_start; reg_id <= field_end; reg_id += chip_reg_info->reg_info[hilink_model].reg_addr_ofst) {
        HILINK_CHK_RET(hilink_read_reg(chip_reg_info, reg_id, field_id, &reg_val), HILINK_ERR_CODE_01);
        temp_reg_id = reg_id & 0xFFFFF;
        HILINK_CHK_RET(log_append_data_to_out((hilink_out_s *)result, 0, (void *)&temp_reg_id, sizeof(u32)),
            HILINK_ERR_CODE_02);
        HILINK_CHK_RET(log_append_data_to_out((hilink_out_s *)result, 0, (void *)&reg_val, sizeof(u32)),
            HILINK_ERR_CODE_03);
    }

    return SERDES_OK;
}

u32 hilink_dump_reg(const chip_reg_info_s *chip_reg_info,
    u32 field_start, u32 field_end, hilink_out_s *result)
{
    serdes_reg_s *reg_data = hilink_reginfo_get_regdata(chip_reg_info);

    if (reg_data != NULL) {
        return hilink_dump_reg_arraymode(chip_reg_info, field_start, field_end, result);
    }
    return hilink_dump_reg_macromode(chip_reg_info, field_start, field_end, result);
}

/*
 * The following THREE functions are used for register conversions
 *     where the MSB is the sign bit and the lower bit is the absolute value.
 */

s32 hilink_abs_unsigned_to_signed(u32 field_value, u32 width)
{
    return (s32)(((field_value & (1UL << (width - 1UL))) != 0) ?
        ((1UL << (width - 1UL)) - field_value) : field_value);
}

/*
 * Getting the Absolute Value of a Signed Number.
 * Input the value of the entire register and the field ID.
 */
s32 hilink_signed_abs_value(const chip_reg_info_s *chip_reg_info,
    u32 reg_value, u32 field_id)
{
    u32 field_value;
    u32 sign_value;
    u32 pos = 0;
    u32 width = 0;

    hilink_get_field_pos_and_width(chip_reg_info, field_id, &pos, &width);

    sign_value = (u32)1 << (width - 1);
    field_value = SERDES_GET_FIELD(reg_value, pos, width);
    if (field_value < sign_value) {
        return (s32)field_value;
    }
    return (s32)(sign_value - field_value);
}

/* Getting the Absolute Value of a Unsigned Number. */
u32 hilink_unsigned_abs_value(const chip_reg_info_s *chip_reg_info,
    u32 reg_value, u32 field_id)
{
    u32 pos = 0;
    u32 width = 0;

    hilink_get_field_pos_and_width(chip_reg_info, field_id, &pos, &width);
    return SERDES_GET_FIELD(reg_value, pos, width);
}


void hilink_set_field(const chip_reg_info_s *chip_reg_info,
    u32 *reg_value, u32 field_id, u32 field_value)
{
    u32 pos = 0;
    u32 width = 0;

    hilink_get_field_pos_and_width(chip_reg_info, field_id, &pos, &width);
    SERDES_SET_FIELD(*reg_value, pos, width, field_value);
}

u32 hilink_get_field(const chip_reg_info_s *chip_reg_info,
    u32 reg_value, u32 field_id)
{
    u32 pos = 0;
    u32 width = 0;

    hilink_get_field_pos_and_width(chip_reg_info, field_id, &pos, &width);
    return SERDES_GET_FIELD(reg_value, pos, width);
}

u32 hilink_read_reg_with_sign(const chip_reg_info_s *chip_reg_info,
    u32 reg_id, u32 field_id, s32 *value)
{
    u32 reg_val = 0;
    u32 pos = 0;
    u32 width = 0;

    hilink_get_field_pos_and_width(chip_reg_info, field_id, &pos, &width);
    HILINK_CHK_RET(hilink_read_reg(chip_reg_info, reg_id, field_id, &reg_val), HILINK_ERR_CODE_01);
    if (value != NULL) {
        *value = hilink_abs_unsigned_to_signed(reg_val, width);
    }

    return SERDES_OK;
}

u32 hilink_write_reg_with_sign(const chip_reg_info_s *chip_reg_info,
    u32 reg_id, u32 field_id, s32 value)
{
    u32 reg_val = (u32)value;
    u32 pos = 0;
    u32 width = 0;

    hilink_get_field_pos_and_width(chip_reg_info, field_id, &pos, &width);
    if (value < 0) {
        reg_val = ((u32)(0 - value)) | (1U << (width - 1U));
    }

    return hilink_write_reg(chip_reg_info, reg_id, field_id, reg_val);
}

/* Signed_num TO Unsigned_num: need input the width */
u32 hilink_signed2complement(s32 field_value, u32 width)
{
    return (u32)((field_value < 0) ? (field_value + (s32)(1UL << width)) : field_value);
}

/* Unsigned_num TO Signed_num: need input the width */
s32 hilink_complement2signed(u32 field_value, u32 width)
{
    return (s32)(((field_value & (1UL << (width - 1UL))) > 0) ? (field_value - (1UL << width)) : field_value);
}

/* Unsigned_num TO Signed_num: need input the field_id */
s32 hilink_comple_get_filed_signed(const chip_reg_info_s *chip_reg_info,
    u32 field_value, u32 field_id)
{
    u32 pos = 0;
    u32 width = 0;

    hilink_get_field_pos_and_width(chip_reg_info, field_id, &pos, &width);
    return hilink_complement2signed(field_value, width);
}
