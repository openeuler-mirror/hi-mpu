// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * uart driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <asm/io.h>
#include <linux/module.h>
#include <linux/ioport.h>
#include <linux/init.h>
#include <linux/console.h>
#include <linux/sysrq.h>
#include <linux/device.h>
#include <linux/tty.h>
#include <linux/serial_core.h>
#include <linux/serial.h>
#include <linux/platform_device.h>
#include <linux/of_platform.h>
#include <linux/delay.h>
#include <linux/clk.h>
#include <linux/clkdev.h>
#include <linux/slab.h>
#include <linux/of.h>
#include "hisi_uart_ker.h"
#include "lp_subsys.h"
#include "lp_subsys_csr_addr_define.h"
#include "hisi_uart_core.h"

static struct hisi_uart_core g_uart_core;

static struct uart_driver g_uart_driver = {
    .owner       = THIS_MODULE,
    .driver_name = "ttySS",
    .dev_name    = "ttySS",
    .major       = 0, /* 让内核自动分配 */
    .minor       = SERIAL_DW_MINOR,
    .nr          = UART_NR2,
    .cons        = NULL,
};

static struct uart_driver *hisi_uart_get_uart_driver(void)
{
    return &g_uart_driver;
}

static s32 hisi_uart_get_srst_req_ctrl(u32 uart_no, u32 *reg_offset, u32 *mask)
{
    switch (uart_no) {
        case 2: /* uart2, for codestyle */
        case 3: /* uart3, for codestyle */
        case 4: /* uart4, for codestyle */
        case 5: /* uart5, for codestyle */
        case 6: /* uart6, for codestyle */
        case 7: /* uart7, for codestyle */
        case 8: /* uart8, for codestyle */
        case 9: /* uart9, for codestyle */
        case 10: /* uart10, for codestyle */
        case 11: /* uart11, for codestyle */
        case 12: /* uart12, for codestyle */
            *mask = (1UL << ((uart_no - 2) + 14)); /* BIT14-24 is used to reset uart2-12 */
            break;
        default:
            return -EINVAL;
    }

    *reg_offset = LP_SUBSYS_CSR_LPSC_SRST_REQ1_OFFSET_ADDR;

    return 0;
}

/*****************************************************************************
 函 数 名  : hisi_uart_core_connect
 功能描述  : 连接UART的管脚
 输入参数  : u32 uart_no: uart号,connect_mode = 1 连接, connect_mode = 0, 不连接
 输出参数  : 无
 返 回 值  : int
*****************************************************************************/
s32 hisi_uart_core_connect(u32 uart_no, u32 connect_mode)
{
    u32 reg_mask, offset;

    if (g_uart_core.core_init == 0) {
        LOG(LOG_ERROR, "uart core not inited");
        return -EFAULT;
    }

    if (uart_no >= MAX_UART_NUM) {
        LOG(LOG_ERROR, "invalid uart no(%u)", uart_no);
        return -EINVAL;
    }

    if (connect_mode != 0 && connect_mode != 1) {
        LOG(LOG_ERROR, "invalid connect mode(%u)", connect_mode);
        return -EINVAL;
    }

    offset = LP_SUBSYS_CSR_LPSC_UART_SEL_ENABLE_OFFSET_ADDR;

    reg_mask = (1UL << uart_no);
    lp_subsys_reg_set_bits(offset, reg_mask, connect_mode);

    return 0;
}
EXPORT_SYMBOL(hisi_uart_core_connect);

s32 hisi_uart_core_reset_port(u32 uart_no)
{
    u32 srst_reg_mask = 0;
    u32 srst_reg_off = 0;

    if (g_uart_core.core_init == 0) {
        LOG(LOG_ERROR, "uart core not inited");
        return -EFAULT;
    }

    if (uart_no >= MAX_UART_NUM) {
        LOG(LOG_ERROR, "inval param port(%u)", uart_no);
        return -EINVAL;
    }

    if (hisi_uart_get_srst_req_ctrl(uart_no, &srst_reg_off, &srst_reg_mask)) {
        return -EINVAL;
    }

    return m_reset_handle_atomic(srst_reg_off, srst_reg_mask);
}
EXPORT_SYMBOL(hisi_uart_core_reset_port);

s32 hisi_uart_core_get_uartclk(u32 *uartclk)
{
    if (g_uart_core.core_init == 0) {
        LOG(LOG_ERROR, "uart core not inited");
        return -EFAULT;
    }

    if (uartclk == NULL) {
        return -EINVAL;
    }

    *uartclk = g_uart_core.uartclk;
    return 0;
}
EXPORT_SYMBOL(hisi_uart_core_get_uartclk);

s32 hisi_uart_core_unregister_port(struct uart_dw_port *udp)
{
    if (g_uart_core.core_init == 0) {
        LOG(LOG_ERROR, "uart core not inited");
        return -EFAULT;
    }

    if (udp == NULL) {
        LOG(LOG_ERROR, "inval param port");
        return -EINVAL;
    }

    if (test_and_clear_bit(udp->port_no, &g_uart_core.port_registered) == 0) {
        LOG(LOG_WARN, "uart %u not registered", udp->port_no);
        return 0;
    }

    (void)uart_remove_one_port(hisi_uart_get_uart_driver(), &udp->port);

    return 0;
}
EXPORT_SYMBOL(hisi_uart_core_unregister_port);

s32 hisi_uart_core_register_port(struct uart_dw_port *udp)
{
    s32 ret;

    if (g_uart_core.core_init == 0) {
        LOG(LOG_ERROR, "uart core not inited");
        return -EFAULT;
    }

    if (udp == NULL) {
        LOG(LOG_ERROR, "inval param port");
        return -EINVAL;
    }

    if (test_and_set_bit(udp->port_no, &g_uart_core.port_registered) != 0) {
        LOG(LOG_WARN, "uart %u already registered", udp->port_no);
        return 0;
    }

    ret = uart_add_one_port(hisi_uart_get_uart_driver(), &udp->port);
    if (ret) {
        clear_bit(udp->port_no, &g_uart_core.port_registered);
        LOG(LOG_ERROR, "uart_add_one_port error %d", ret);
        return ret;
    }

    return 0;
}
EXPORT_SYMBOL(hisi_uart_core_register_port);

static s32 uart_core_of_probe(struct platform_device *pdev)
{
    u32 val = 0;
    s32 ret;

    ret = of_property_read_u32(pdev->dev.of_node, "clock-frequency", &val);
    if (ret) {
        LOG(LOG_ERROR, "cannot get clock-frequency for uart core, ret: %d", ret);
        return -ENODEV;
    }

    if (val == 0) {
        LOG(LOG_ERROR, "invalid clock-frequency(%u) for uart core", val);
        return -EFAULT;
    }

    g_uart_core.uartclk = val;

    /* 注册uart驱动 */
    ret = uart_register_driver(hisi_uart_get_uart_driver());
    if (ret) {
        LOG(LOG_ERROR, "uart_register_driver failed (%d)", ret);
        return ret;
    }

    g_uart_core.core_init = 1;

    return 0;
}

static int uart_core_of_remove(struct platform_device *pdev)
{
    if (g_uart_core.core_init) {
        if (g_uart_core.port_registered) {
            /* One or more uart port exist, cannot remove g_uart_driver */
            return -EBUSY;
        }

        uart_unregister_driver(hisi_uart_get_uart_driver());
        g_uart_core.core_init = 0;
    }

    return 0;
}

static const struct of_device_id g_hisi_uart_core_of_match[] = {
    { .compatible = "hisilicon,hisi-uart-core" }, {}
};

static struct platform_driver g_hisi_uart_core_driver = {
    .driver = {
        .name = "hisi-uart-core",
        .of_match_table = g_hisi_uart_core_of_match,
    },
    .probe = uart_core_of_probe,
    .remove = uart_core_of_remove,
};

module_platform_driver(g_hisi_uart_core_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("uart core driver");