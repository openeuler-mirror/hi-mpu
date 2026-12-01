// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * cpld gpio process code
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include "comm_knl_api.h"
#include "cpld_usr_api.h"
#include "cpld_gpio.h"

u8 g_tck_gpio = INVALID_GPIO;
u8 g_tms_gpio = INVALID_GPIO;
u8 g_tdi_gpio = INVALID_GPIO;
u8 g_tdo_gpio = INVALID_GPIO;
u8 g_reset_gpio = INVALID_GPIO;
u8 g_cpld_mainboard_update_support = 0;
u8 g_cpld_reset_support = 0;

s32 cpld_mainboard_support_get(void)
{
    return g_cpld_mainboard_update_support;
}

s32 cpld_port_init_mainboard(void)
{
    s32 ret = 0;

    do {
        ret = gpio_config(g_tms_gpio);
        if (ret) {
            break;
        }

        ret = gpio_config(g_tck_gpio);
        if (ret) {
            break;
        }

        ret = gpio_config(g_tdi_gpio);
        if (ret) {
            break;
        }

        ret = gpio_config(g_tdo_gpio);
        if (ret) {
            break;
        }
    } while (0);

    return ret;
}

s32 cpld_port_exit_mainboard(void)
{
    s32 ret = 0;
    u8 val = 0;

    /* 将几个GPIO配置为输入, 只需调用一下gpio_read即可 */
    ret |= gpio_read(g_tms_gpio, &val);
    ret |= gpio_read(g_tck_gpio, &val);
    ret |= gpio_read(g_tdi_gpio, &val);
    ret |= gpio_read(g_tdo_gpio, &val);

    return ret;
}

/* gpio模拟的jlc接口函数 */
void set_tms_mainboard(u8 value)
{
    (void)gpio_write(g_tms_gpio, value);
}

void set_tck_mainboard(u8 value)
{
    (void)gpio_write(g_tck_gpio, value);
}

void set_tdi_mainboard(u8 value)
{
    (void)gpio_write(g_tdi_gpio, value);
}

u8 get_tdo_mainboard(void)
{
    u8 value = 0;
    u8 ret_val;

    if (gpio_read(g_tdo_gpio, &value) < 0) {
        LOG(LOG_ERROR, "gpio_read fail!");
    }
    ret_val = (value == 0) ? 0x00 : 0x01;

    return ret_val;
}

s32 cpld_set_update_gpio(const void __user *arg)
{
    struct cpld_update_gpio_cfg_t gpio_cfg;
    u8 val = 0;
    s32 ret;

    if (copy_from_user(&gpio_cfg, (u8 __user *)arg, sizeof(gpio_cfg))) {
        LOG(LOG_ERROR, "copy_from_user fail!");
        return -EFAULT;
    }

    /* 配置为GPIO */
    ret = gpio_config(gpio_cfg.tck);
    if (ret) {
        LOG(LOG_ERROR, "tck(%hhu) is invalid!", gpio_cfg.tck);
        return ret;
    }

    ret = gpio_config(gpio_cfg.tms);
    if (ret) {
        LOG(LOG_ERROR, "tms(%hhu) is invalid!", gpio_cfg.tms);
        return ret;
    }

    ret = gpio_config(gpio_cfg.tdo);
    if (ret) {
        LOG(LOG_ERROR, "tdo(%hhu) is invalid!", gpio_cfg.tdo);
        return ret;
    }

    ret = gpio_config(gpio_cfg.tdi);
    if (ret) {
        LOG(LOG_ERROR, "tdi(%hhu) is invalid!", gpio_cfg.tdi);
        return ret;
    }

    /* 调用gpio_read将这几个管脚配置为输入 */
    (void)gpio_read(gpio_cfg.tck, &val);
    (void)gpio_read(gpio_cfg.tms, &val);
    (void)gpio_read(gpio_cfg.tdo, &val);
    (void)gpio_read(gpio_cfg.tdi, &val);

    g_tck_gpio = gpio_cfg.tck;
    g_tms_gpio = gpio_cfg.tms;
    g_tdo_gpio = gpio_cfg.tdo;
    g_tdi_gpio = gpio_cfg.tdi;
    g_cpld_mainboard_update_support = 1;

    return 0;
}

s32 cpld_set_reset_gpio(const void __user *arg)
{
    u32 rst_gpio = 0;
    s32 ret;

    if (copy_from_user(&rst_gpio, (void __user *)arg, sizeof(rst_gpio))) {
        LOG(LOG_ERROR, "copy_from_user fail!");
        return -EFAULT;
    }

    /* 配置为GPIO */
    ret = gpio_config(rst_gpio);
    if (ret) {
        LOG(LOG_ERROR, "gpio(0x%x) is invalid!", rst_gpio);
        return ret;
    }

    /* 先将GPIO寄存器写高, 避免产生跳变, 此函数不会将GPIO配置为输出 */
    (void)gpio_write_regs(rst_gpio, 1);

    /* 调用gpio_write将GPIO配置为输出并写高 */
    (void)gpio_write(rst_gpio, 1);

    g_reset_gpio = (u8)rst_gpio;
    g_cpld_reset_support = 1;

    return 0;
}

s32 cpld_reset(const void __user *arg, u32 cmd)
{
    s32 ret;
    u8 val;

    if (!g_cpld_reset_support) {
        LOG(LOG_ERROR, "do not support reset operation!");
        return -EINVAL;
    }

    /* 写0让CPLD复位, 等待20ms以上, 写1恢复. */
    val = 0;
    ret = gpio_write(g_reset_gpio, val);
    if (!ret) {
        msleep(20);
        val = 1;
        ret = gpio_write(g_reset_gpio, val);
        if (ret) {
            LOG(LOG_ERROR, "gpio_write(index %u,val %u) fail!!!", g_reset_gpio, val);
        }
    } else {
        LOG(LOG_ERROR, "gpio_write(index %u,val %u) fail!!!", g_reset_gpio, val);
    }

    return ret;
}