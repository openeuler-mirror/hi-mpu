// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is define serdes register read or write functions.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#ifndef SERDESREG_HANDLE_H
#define SERDESREG_HANDLE_H


#include "hilink_ubmc_api.h"
#include "hilink_common_type.h"

u32 hisds_write_reg_by_addr(const chip_info_s *chip_info,
    u32 reg_addr, u32 value);
u32 hisds_read_reg_by_addr(const chip_info_s *chip_info,
    u32 reg_addr, u32 *value);
u32 hisds_write_reg(const chip_info_s *chip_info,
    u32 reg_id, u32 field_id, u32 value);
u32 hisds_read_reg(const chip_info_s *chip_info,
    u32 reg_id, u32 field_id, u32 *value);
u32 hisds_name_read(const chip_info_s *chip_info,
    const char *field_name, u32 *reg_value);
u32 hisds_name_write(const chip_info_s *chip_info,
    const char *field_name, u32 reg_value);
u32 hisds_dump_reg(const chip_info_s *chip_info,
    u32 field_start, u32 field_end, hilink_out_s *result);
s32 hisds_abs_unsigned_to_signed(u32 field_value, u32 width);
s32 hisds_signed_abs_value(const chip_info_s *chip_info,
    u32 reg_value, u32 field_id);
u32 hisds_unsigned_abs_value(const chip_info_s *chip_info,
    u32 reg_value, u32 field_id);
void hisds_set_field(const chip_info_s *chip_info,
    u32 *reg_value, u32 field_id, u32 field_value);
u32 hisds_get_field(const chip_info_s *chip_info,
    u32 reg_value, u32 field_id);
u32 hisds_read_reg_with_sign(const chip_info_s *chip_info,
    u32 reg_id, u32 field_id, s32 *value);
u32 hisds_write_reg_with_sign(const chip_info_s *chip_info,
    u32 reg_id, u32 field_id, s32 value);
u32 hisds_comple_signed_to_unsigned(s32 field_value, u32 width);
s32 hisds_comple_unsigned_to_signed(u32 field_value, u32 width);
s32 hisds_comple_get_filed_signed(const chip_info_s *chip_info,
    u32 field_value, u32 field_id);
u32 hisds_init_reg_write_ensure(const chip_info_s *chip_info,
    u32 reg_id, u32 field_id, u32 value);

u32 inner_hisds_wait_reg_value(const chip_info_s *chip_info, u32 reg_id, u32 field_id,
    u32 expect_value, u32 times_and_delay);

#define HISDS_WAIT_REG_VALUE(chip_info, reg_id, field_id, expect_value, max_wait_times, delay_per_loop_us) \
    inner_hisds_wait_reg_value(chip_info, reg_id, field_id, expect_value, \
    (((max_wait_times) << 16) | (delay_per_loop_us)))

#endif
