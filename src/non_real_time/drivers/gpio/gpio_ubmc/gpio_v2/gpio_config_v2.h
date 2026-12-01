// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * GPIO Pin Configuration Initialization for Pin 1712
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026 All rights reserved.
 */

#ifndef _GPIO_CONFIG_V2_H
#define _GPIO_CONFIG_V2_H
#include "comm_knl_api.h"
#include "gpio_ker.h"

#define GPIO_GROUP4_MAX_PIN_NUM_v2  20
/* gpio_4中[4,11]管脚无效 */
#define GPIO_GROUP4_NONE_MIN_PIN_NUM  4
#define GPIO_GROUP4_NONE_MAX_PIN_NUM  11
#define GPIO_GROUP3_NONE_PIN_NUM  29

#define GPIO_INVALID_ST 132
#define GPIO_INVALID_END 139
#define GPIO_INVALID_SPEC_PIN 125
#define GPIO_IO_RAW_MAX_ID 9
#define GPIO_IO_OFFSET_MULTI 4

#define GPIO_REUSED_REG_MASK 0x007
#define GPIO_RAW_REUSED_VAL 0x000
#define GPIO_REG_REUSED_VAL 0x4
#define GPIO_0_REG_OFFSET_BASE 0x0218
#define GPIO_10_REG_OFFSET_BASE 0x000
#define GPIO_140_REG_OFFSET_BASE 0x01F8

/* 125管脚无效 */
#define GROUP3_INVALID_MASK_V2 0x20000000
/* 132~139,148~159管脚无效 */
#define GROUP4_INVALID_MASK_V2 0xFFF00FF0

gpio_int_mgr_s* get_ext_int_v2(void);
gpio_func_set_s* get_init_pin_mult_tbl(void);
bool gpio_pin_num_valid_v2(u32 pin);
s32 gpio_set_drive_config_v2(const io_drive_config_info_s *io_drive_config_info);
s32 gpio_get_drive_config_v2(io_drive_config_info_s *io_drive_config_info);
u32 gpio_is_spec_pin_skip_process_v2(u32 pin);
s32 gpio_check_pin_v2(const gpio_info_s *gpio_info);
u32 get_group_pin_count_v2(u32 group_num);
u32 get_group_pin_mask_v2(u32 group_num, u32 pin_no);
s32 io_cfg_reg_read_write_by_type_v2(u32 reg_type, u32 off, u32 mask, u32 val);
s32 io_cfg_reg_read_by_type_v2(u32 reg_type, u32 off, u32 mask, u32 *val);

#endif // _GPIO_CONFIG_V2_H
