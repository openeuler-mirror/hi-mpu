// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * GPIO Pin Configuration Initialization for Pin 1712
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026 All rights reserved.
 */

#include "gpio_config_v2.h"
#include "io_cfg_api.h"

static gpio_func_set_s g_io_func_set_v2[MAX_GPIO_CNT_V2] = { 0 };

static gpio_int_mgr_s g_gpio_int_mgr = {
    .init_flag = 0,
    .ext_int_pin_mask = { 0 }, /* 根据ext_int_info进行pinmask初始化 */
    .ext_int_info = {
        { 0, 130 }, { 1, 0 }, { 2, 1 }, { 3, 2 }, { 4, 3 }, { 5, 4 }, { 6, 5 }, { 7, 6 }, { 8, 7 }, { 9, 8 }, { 10, 9 },
        { 11, 10 }, { 12, 11 }, { 13, 12 }, { 14, 13 }, { 15, 107 }, { 16, 108 }, { 17, 73 }, { 18, 74 }, { 19, 75 }
    },
};

static void init_gpio_io_func_set(void)
{
    u32 i;

    LOG(LOG_INFO, "gpio io_func_set init start.");

    for (i = 0; i < MAX_GPIO_CNT_V2; i++) {
        gpio_func_set_s io_func_set = { 0 };
        io_func_set.reg_off[0] = 0;
        if (i <= GPIO_IO_RAW_MAX_ID) {
            io_func_set.reg_off[0] = GPIO_0_REG_OFFSET_BASE + i * GPIO_IO_OFFSET_MULTI;
            io_func_set.reg_val[0] = GPIO_RAW_REUSED_VAL;
        } else if (i < GPIO_INVALID_ST) {
            io_func_set.reg_off[0] = GPIO_10_REG_OFFSET_BASE + (i - GPIO_IO_RAW_MAX_ID - 1) * GPIO_IO_OFFSET_MULTI;
            io_func_set.reg_val[0] = GPIO_REG_REUSED_VAL;
        } else if (i > GPIO_INVALID_END) {
            io_func_set.reg_off[0] = GPIO_140_REG_OFFSET_BASE + (i - GPIO_INVALID_END - 1) * GPIO_IO_OFFSET_MULTI;
            io_func_set.reg_val[0] = GPIO_REG_REUSED_VAL;
        }

        /* gpio在[0,147]之间的无效管脚:[125,132~139] */
        if ((i >= GPIO_INVALID_ST && i <= GPIO_INVALID_END) || i == GPIO_INVALID_SPEC_PIN) {
            io_func_set.pin = 0;
            g_io_func_set_v2[i] = io_func_set;
            continue;
        }

        io_func_set.pin = i;
        io_func_set.func_cnt = FUNC_GPIO;
        io_func_set.func[0] = FUNC_GPIO;
        io_func_set.reg_mask[0] = GPIO_REUSED_REG_MASK;
        g_io_func_set_v2[i] = io_func_set;
    }

    LOG(LOG_PRINT, "gpio io_func_set init finished.g_io_func_set_v2[%d].pin=%d", MAX_GPIO_CNT_V2 - 1,
        g_io_func_set_v2[MAX_GPIO_CNT_V2 - 1].pin);
}

gpio_int_mgr_s* get_ext_int_v2(void)
{
    return  &g_gpio_int_mgr;
}

gpio_func_set_s *get_init_pin_mult_tbl(void)
{
    if (g_io_func_set_v2[0].func_cnt == 0) {
        init_gpio_io_func_set();
    }
    return g_io_func_set_v2;
}

bool gpio_pin_num_valid_v2(u32 pin)
{
    if (pin > IO_MAX_ID_V2) {
        LOG(LOG_ERROR, "gpio%u out of max gpio pin=%u ", pin, IO_MAX_ID_V2);
        return false;
    }

    /* gpio无效管脚：[125, 132~139] */
    if (pin == GPIO_INVALID_SPEC_PIN || (pin >= GPIO_INVALID_ST && pin <= GPIO_INVALID_END)) {
        LOG(LOG_ERROR, "gpio%u out of range[0-124,126-131,140-147]", pin);
        return false;
    }

    return true;
}

s32 gpio_set_drive_config_v2(const io_drive_config_info_s *io_drive_config_info)
{
    return iocfg_drv_write((u32)io_drive_config_info->id, (u32)io_drive_config_info->drive_value);
}

s32 gpio_get_drive_config_v2(io_drive_config_info_s *io_drive_config_info)
{
    u32 reg_val = 0;
    s32 ret;

    ret = iocfg_drv_read((u32)io_drive_config_info->id, &reg_val);
    if (ret) {
        LOG(LOG_ERROR, "iocfg_drv_read failed, ret=%d", ret);
        return ret;
    }

    io_drive_config_info->drive_value = (u8)(reg_val & 0xFF);

    return 0;
}

s32 gpio_check_pin_v2(const gpio_info_s *gpio_info)
{
    /* gpio无效管脚：[125, 132~139] */
    if ((gpio_info->gpio_mask[GROUP3_INDEX] & GROUP3_INVALID_MASK_V2) ||
        (gpio_info->gpio_value[GROUP3_INDEX] & GROUP3_INVALID_MASK_V2)) {
        LOG(LOG_ERROR, "gpio 125 is invalid, mask=%u, value=%u", gpio_info->gpio_mask[GROUP3_INDEX],
            gpio_info->gpio_value[GROUP3_INDEX]);
        return -EINVAL;
    }

    if ((gpio_info->gpio_mask[GROUP4_INDEX] & GROUP4_INVALID_MASK_V2) ||
        (gpio_info->gpio_value[GROUP4_INDEX] & GROUP4_INVALID_MASK_V2)) {
        LOG(LOG_ERROR, "gpio [132,139],[148,159] is invalid, mask=%u, value=%u", gpio_info->gpio_mask[GROUP4_INDEX],
            gpio_info->gpio_value[GROUP4_INDEX]);
        return -EINVAL;
    }

    if (gpio_info->gpio_mask[GROUP5_INDEX] || gpio_info->gpio_value[GROUP5_INDEX]) {
        LOG(LOG_ERROR, "gpio >=160 is invalid, mask=%u, value=%u", gpio_info->gpio_mask[GROUP5_INDEX],
            gpio_info->gpio_value[GROUP5_INDEX]);
        return -EINVAL;
    }

    return 0;
}

u32 get_group_pin_count_v2(u32 group_num)
{
    /* 第0~3组32个脚, 第4组20个脚(128-147) */
    if (group_num <= GROUP4_INDEX) {
        return GPIO_GROUP_MAX_PIN_NUM;
    } else if (group_num == GROUP4_INDEX) {
        return GPIO_GROUP4_MAX_PIN_NUM_v2;
    }

    return 0;
}

u32 get_group_pin_mask_v2(u32 group_num, u32 pin_no)
{
    if (group_num == GROUP4_INDEX && pin_no >= GPIO_GROUP4_NONE_MIN_PIN_NUM && pin_no <= GPIO_GROUP4_NONE_MAX_PIN_NUM) {
        return 0U;
    }

    if (group_num == GROUP3_INDEX && pin_no == GPIO_GROUP3_NONE_PIN_NUM) {
        return 0U;
    }

    return GPIO_BIT0 << pin_no;
}

s32 io_cfg_reg_read_write_by_type_v2(u32 reg_type, u32 off, u32 mask, u32 val)
{
    return iocfg_reg_read_write(off, mask, val);
}

s32 io_cfg_reg_read_by_type_v2(u32 reg_type, u32 off, u32 mask, u32 *val)
{
    u32 temp_val = 0;

    iocfg_reg_read(off, &temp_val);
    *val = mask & temp_val;

    return 0;
}