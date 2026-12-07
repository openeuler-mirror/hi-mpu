// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * uart driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <asm/io.h>
#include <asm/irq.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/ioport.h>
#include <linux/clk.h>
#include <linux/clkdev.h>
#include <linux/slab.h>
#include <linux/of.h>
#include <linux/delay.h>
#include <linux/platform_device.h>
#include <linux/of_platform.h>
#include <linux/sysrq.h>
#include <linux/device.h>
#include <linux/serial.h>
#include <linux/serial_core.h>
#include <linux/console.h>
#include <linux/tty_flip.h>
#include <linux/tty.h>
#include "hisi_uart_core.h"
#include "hisi_uart_ker.h"
#include "hisi_uart_ops.h"

static rs485_flow_register_handler g_rs485_flow_handler_tx = NULL;
static rs485_flow_register_handler g_rs485_flow_handler_rx = NULL;
#define DW_UART_SUPPORT_MODEM 0

/*****************************************************************************
 函 数 名  : uart_rs485_register_handle_tx
 功能描述  : 给产品注册与硬件相关的接口函数(具体由产品实现)
 输入参数  : rs485_flow_register_handler handler 发送数据后的回调函数
 输出参数  : 无
 返 回 值  : void
*****************************************************************************/
void uart_rs485_register_handle_tx(rs485_flow_register_handler handler)
{
    g_rs485_flow_handler_tx = handler;
}
EXPORT_SYMBOL(uart_rs485_register_handle_tx);

/*****************************************************************************
 函 数 名  : uart_rs485_register_handle_rx
 功能描述  : 给产品注册与硬件相关的接口函数(具体由产品实现)
 输入参数  : rs485_flow_register_handler handler 接收数据后的回调函数
 输出参数  : 无
 返 回 值  : void
*****************************************************************************/
void uart_rs485_register_handle_rx(rs485_flow_register_handler handler)
{
    g_rs485_flow_handler_rx = handler;
}
EXPORT_SYMBOL(uart_rs485_register_handle_rx);

/*****************************************************************************
 函 数 名  : uart_stop_tx
 功能描述  : 芯卡串口停止发送
 输入参数  : struct uart_port *port 内核UART端口结构体指针
 输出参数  : 无
 返 回 值  : void
*****************************************************************************/
void uart_stop_tx(struct uart_port *port)
{
    struct uart_dw_port *udp = container_of(port, struct uart_dw_port, port);

    udp->im &= ~(PTIME | ETBEI);
    writel(udp->im, udp->port.membase + DW_UART_IER);

    if (g_rs485_flow_handler_rx) {
        g_rs485_flow_handler_rx(port);
    }

    return;
}

/*****************************************************************************
 函 数 名  : uart_start_tx
 功能描述  : 芯卡串口开始发送函数
 输入参数  : struct uart_port *port内核UART端口结构体指针
 输出参数  : 无
 返 回 值  : void
*****************************************************************************/
static void uart_start_tx(struct uart_port *port)
{
    struct uart_dw_port *udp = (struct uart_dw_port *)(uintptr_t)port;

    if (g_rs485_flow_handler_tx) {
        g_rs485_flow_handler_tx(port);
    }

    udp->im |= ETBEI;
    writel(udp->im, udp->port.membase + DW_UART_IER);

    return;
}

/*****************************************************************************
 函 数 名  : uart_stop_rx
 功能描述  : 芯卡串口停止接收函数
 输入参数  : struct uart_port *port内核UART端口结构体指针
 输出参数  : 无
 返 回 值  : void
*****************************************************************************/
static void uart_stop_rx(struct uart_port *port)
{
    struct uart_dw_port *udp = (struct uart_dw_port *)(uintptr_t)port;

    udp->im &= ~(ELSI | ERBFI);
    writel(udp->im, udp->port.membase + DW_UART_IER);

    return;
}

/*****************************************************************************
 函 数 名  : uart_tx_empty
 功能描述  : 判断发送fifo是否为空
 输入参数  : struct uart_port *port 内核UART端口结构体指针
 输出参数  : 无
 返 回 值  : u32
*****************************************************************************/
static u32 uart_tx_empty(struct uart_port *port)
{
    struct uart_dw_port *udp = (struct uart_dw_port *)(uintptr_t)port;

    u32 status = readl(udp->port.membase + DW_UART_LSR);
    if (status & DW_TEMT) {
        return TIOCSER_TEMT;
    }

    return 0;
}

/*****************************************************************************
 函 数 名  : uart_get_mctrl
 功能描述  : uart线性状态寄存器控制信息
 输入参数  : struct uart_port *port 内核UART端口结构体指针
 输出参数  : 无
 返 回 值  : u32
*****************************************************************************/
static u32 uart_get_mctrl(struct uart_port *port)
{
    u32 result = 0;
#if DW_UART_SUPPORT_MODEM
    struct uart_dw_port *udp = (struct uart_dw_port *)port;
    u32 status = readl(udp->port.membase + DW_UART_MSR);

#define UART_BIT_CAL(uartbit, tiocmbit) \
    if (status & uartbit) {    \
        result |= tiocmbit     \
    }

    UART_BIT_CAL(DW_DCD, TIOCM_CAR);
    UART_BIT_CAL(DW_DSR, TIOCM_DSR);
    UART_BIT_CAL(DW_CTS, TIOCM_CTS);
    UART_BIT_CAL(DW_RI, TIOCM_RNG);
#undef UART_BIT_CAL
#endif

    return result;
}

/*****************************************************************************
 函 数 名  : uart_set_mctrl
 功能描述  : 设置uart线性状态寄存器
 输入参数  : struct uart_port *port 内核UART端口结构体指针
           u32 mctrl MODEM控制位掩码
 输出参数  : 无
 返 回 值  : void
*****************************************************************************/
static void uart_set_mctrl(struct uart_port *port, u32 mctrl)
{
#if DW_UART_SUPPORT_MODEM
    struct uart_dw_port *udp = (struct uart_dw_port *)port;
    u32 cr;

    cr = readl(udp->port.membase + DW_UART_MCR);

#define UART_BIT_CAL(tiocmbit, uartbit) \
    if (mctrl & tiocmbit) {    \
        cr |= uartbit;         \
    } else {                   \
        cr &= ~uartbit;        \
    }

    UART_BIT_CAL(TIOCM_RTS, DW_MC_RTS);
    UART_BIT_CAL(TIOCM_DTR, DW_MC_DTR);
    UART_BIT_CAL(TIOCM_OUT1, DW_MC_OUT1);
    UART_BIT_CAL(TIOCM_OUT2, DW_MC_OUT2);
    UART_BIT_CAL(TIOCM_LOOP, DW_MC_LOOP);
#undef BIT_CAL

    writel(cr, udp->port.membase + DW_UART_MCR);
#endif
}

static void uart_wait_idle(struct uart_dw_port *udp)
{
    s32 count = 0;

    while (readl(udp->port.membase + DW_UART_USR) & DW_UART_BUSY) {
        if (count++ >= WAIT_MAX_TIME) {
            LOG(LOG_INFO, "port is still busy");
            break;
        }
    }
}

/*****************************************************************************
 函 数 名  : uart_break_ctl
 功能描述  : 设置uart break控制
 输入参数  : struct uart_port *port 内核UART端口结构体指针
           s32 break_state BREAK信号状态
 输出参数  : 无
 返 回 值  : void
*****************************************************************************/
static void uart_break_ctl(struct uart_port *port, s32 break_state)
{
    struct uart_dw_port *udp = (struct uart_dw_port *)(uintptr_t)port;
    unsigned long flags = 0;
    u32 lcr_h;

    spin_lock_irqsave(&udp->port.lock, flags);

    uart_wait_idle(udp);

    lcr_h = readl(udp->port.membase + DW_UART_LCR);
    if (break_state) {
        lcr_h |= DW_UART_BREAK;
    } else {
        lcr_h &= ~DW_UART_BREAK;
    }

    writel(lcr_h, udp->port.membase + DW_UART_LCR);

    spin_unlock_irqrestore(&udp->port.lock, flags);
}

static void uart_fifo_reset(struct uart_port *port)
{
    struct uart_dw_port *udp = (struct uart_dw_port *)(uintptr_t)port;
    unsigned long old_cr;

    /* 写DW_UART_FCR寄存器，必须先置DW_UART_LCR DLAB位 */
    old_cr = readl(port->membase + DW_UART_LCR);
    old_cr |= DW_UART_DLAB;
    writel(old_cr, port->membase + DW_UART_LCR);

    /* disable fifo */
    writel(0, udp->port.membase + DW_UART_FCR);

    /* enable FIFO 使能接收/发送中断 */
    writel(0xd7, udp->port.membase + DW_UART_FCR);

    /* 写完DW_UART_FCR寄存器，回置W_UART_LCR DLAB位 */
    old_cr = readl(port->membase + DW_UART_LCR);
    old_cr &= ~DW_UART_DLAB;
    writel(old_cr, port->membase + DW_UART_LCR);

    return;
}

/*****************************************************************************
 函 数 名  : uart_restart
 功能描述  : 重新初始化port对应的uart，保留之前的发送接收使能状态
 输入参数  : struct uart_port *port 内核UART端口结构体指针
 输出参数  : 无
 返 回 值  : static void
*****************************************************************************/
static void uart_restart(struct uart_port *port)
{
    struct uart_dw_port *udp = (struct uart_dw_port *)(uintptr_t)port;
    /* disable FIFO and interrupt */
    writel(0, udp->port.membase + DW_UART_IER);
    (void)readl(udp->port.membase + DW_UART_USR);

#if DW_UART_SUPPORT_MODEM
    /*
     * initialise the old status of the modem signals
     */
    udp->old_status = readl(udp->port.membase + DW_UART_MSR) & DW_MSR_ANY;
#endif

    uart_fifo_reset(port);
    /* clear interrupt status */
    readl(udp->port.membase + DW_UART_LSR);

    writel(udp->im, udp->port.membase + DW_UART_IER);
}

/*****************************************************************************
 函 数 名  : uart_startup
 功能描述  : uart使能函数
 输入参数  : struct uart_port *port 内核UART端口结构体指针
 输出参数  : 无
 返 回 值  : 成功返回0，失败返回错误码
*****************************************************************************/
static s32 uart_startup(struct uart_port *port)
{
    struct uart_dw_port *udp = (struct uart_dw_port *)(uintptr_t)port;
    unsigned long flag;

    if (hisi_uart_core_get_uartclk(&udp->port.uartclk)) {
        LOG(LOG_ERROR, "uart_startup: uart core is not ready!");
        return -ENODEV;
    }

    /* disable FIFO and interrupt */
    writel(0, udp->port.membase + DW_UART_IER);

    (void)readl(udp->port.membase + DW_UART_USR);

#if DW_UART_SUPPORT_MODEM
    /*
     * initialise the old status of the modem signals
     */
    udp->old_status = readl(udp->port.membase + DW_UART_MSR) & DW_MSR_ANY;
#endif

    uart_fifo_reset(port);
    /* clear interrupt status */
    readl(udp->port.membase + DW_UART_LSR);

    spin_lock_irqsave(&udp->port.lock, flag);

    /* Finally, enable interrupts */
    udp->im = (ERBFI | ELSI);
    writel(udp->im, udp->port.membase + DW_UART_IER);

    uart_wait_idle(udp);

    spin_unlock_irqrestore(&udp->port.lock, flag);

    return 0;
}

/*****************************************************************************
 函 数 名  : uart_shutdown
 功能描述  : uart关闭函数
 输入参数  : struct uart_port *port 内核UART端口结构体指针
 输出参数  : 无
 返 回 值  : void
*****************************************************************************/
static void uart_shutdown(struct uart_port *port)
{
    struct uart_dw_port *udp = (struct uart_dw_port *)(uintptr_t)port;
    unsigned long flag;
    unsigned long val;

    spin_lock_irqsave(&udp->port.lock, flag);

    /*
     * disable/clear all interrupts
     */
    udp->im = 0;
    writel(udp->im, udp->port.membase + DW_UART_IER);
    readl(udp->port.membase + DW_UART_LSR);

    spin_unlock_irqrestore(&udp->port.lock, flag);

    /* disable break condition and fifos */
    uart_wait_idle(udp);

    /* 写DW_UART_FCR寄存器，必须先置DW_UART_LCR DLAB位 */
    val = readl(udp->port.membase + DW_UART_LCR);
    val &= ~(DW_UART_BREAK);
    val |= DW_UART_DLAB;
    writel(val, udp->port.membase + DW_UART_LCR);

    /* disable fifo */
    writel(0, udp->port.membase + DW_UART_FCR);

    /* 写完DW_UART_FCR寄存器，回置W_UART_LCR DLAB位 */
    val = readl(port->membase + DW_UART_LCR);
    val &= ~DW_UART_DLAB;
    writel(val, port->membase + DW_UART_LCR);

    return;
}

static u32 uart_get_termios_lcrh(struct ktermios *termios_arg)
{
    u32 lcr_h;

    switch (termios_arg->c_cflag & CSIZE) {
        case CS5:
            lcr_h = DW_UART_5bit;
            break;
        case CS6:
            lcr_h = DW_UART_6bit;
            break;
        case CS7:
            lcr_h = DW_UART_7bit;
            break;
        case CS8:
            lcr_h = DW_UART_8bit;
            break;
        default: /* default using 8-bit mode */
            lcr_h = DW_UART_8bit;
            break;
    }

    if (termios_arg->c_cflag & CSTOPB) {
        lcr_h |= DW_UART_STOP;
    }

    if (termios_arg->c_cflag & PARENB) {
        lcr_h |= DW_UART_PEN;

        if (termios_arg->c_cflag & CMSPAR) {
            lcr_h |= DW_UART_STICK;
        }

        if (!(termios_arg->c_cflag & PARODD)) {
            lcr_h |= DW_UART_EPS;
        }
    }

    return lcr_h;
}

static void uart_update_port_status_mask(struct uart_port *port, struct ktermios *termios_arg)
{
    port->read_status_mask = UART_DW_DR_OE;

    if (termios_arg->c_iflag & INPCK) {
        port->read_status_mask |= UART_DW_DR_FE | UART_DW_DR_PE;
    }

    if (termios_arg->c_iflag & (BRKINT | PARMRK)) {
        port->read_status_mask |= UART_DW_DR_BE;
    }

    /* Characters to ignore */
    port->ignore_status_mask = 0;
    if (termios_arg->c_iflag & IGNPAR) {
        port->ignore_status_mask |= UART_DW_DR_FE | UART_DW_DR_PE;
    }

    if (termios_arg->c_iflag & IGNBRK) {
        port->ignore_status_mask |= UART_DW_DR_BE;

        /*
         * If we're ignoring parity and break indicators,
         * ignore overruns too (for real raw support).
         */
        if (termios_arg->c_iflag & IGNPAR) {
            port->ignore_status_mask |= UART_DW_DR_OE;
        }
    }

    /* Ignore all characters if CREAD is not set. */
    if ((termios_arg->c_cflag & CREAD) == 0) {
        port->ignore_status_mask |= UART_DUMMY_DR_RX;
    }

    return;
}

/*****************************************************************************
 函 数 名  : uart_set_termios
 功能描述  : 设置芯卡串口具体参数信息
 输入参数  : struct uart_port *port 内核UART端口结构体指针
           struct ktermios *termios 内核终端IO信息结构体指针（要修改的配置）
           struct ktermios *old 内核终端IO信息结构体指针（原始的配置）
 输出参数  : 无
 返 回 值  : void
*****************************************************************************/
static void uart_set_termios(struct uart_port *port, struct ktermios *termios_arg, const struct ktermios *old)
{
    struct uart_dw_port *udp = (struct uart_dw_port *)(uintptr_t)port;
    u32 old_cr, lcr_h, baud, quot;
    unsigned long flags = 0;

    /* Ask the core to calculate the divisor for us. */
    baud = uart_get_baud_rate(port, termios_arg, old, 0, port->uartclk / 16); /* 波特率=内部总线时钟频率/(16*分频系数) */
    quot = DIV_ROUND_CLOSEST(port->uartclk, (16 * baud)); /* 分频系数=内部总线时钟频率/(16*波特率) */

    lcr_h = uart_get_termios_lcrh(termios_arg);

    spin_lock_irqsave(&port->lock, flags);

    /* Update the per-port timeout. */
    uart_update_timeout(port, termios_arg->c_cflag, baud);
    uart_update_port_status_mask(port, termios_arg);

    (void)hisi_uart_core_connect(udp->port_no, 0);
    /* Soft reset port */
    (void)hisi_uart_core_reset_port(udp->port_no);
    /* Enable DLL and DLH */
    old_cr = readl(port->membase + DW_UART_LCR);
    old_cr |= DW_UART_DLAB;
    writel(old_cr, port->membase + DW_UART_LCR);

    /* Set baud rate */
    writel(((quot & 0xFF00) >> 8), port->membase + DW_UART_DLH); /* 高位分频因子寄存器配置8-15位 */
    writel((quot & 0xFF), port->membase + DW_UART_DLL);

    old_cr &= ~DW_UART_DLAB;
    writel(old_cr, port->membase + DW_UART_LCR);

    writel(lcr_h, port->membase + DW_UART_LCR);
    /* 重新初始化uart寄存器 */
    uart_restart(port);
    (void)hisi_uart_core_connect(udp->port_no, 1);

    spin_unlock_irqrestore(&port->lock, flags);

    return;
}

/*****************************************************************************
 函 数 名  : uart_type
 功能描述  : uart_type
 输入参数  : struct uart_port *port 内核UART端口结构体指针
 输出参数  : 无
 返 回 值  : 返回端口类型字符串
*****************************************************************************/
static const char *uart_type(struct uart_port *port)
{
    return (port->type == PORT_AMBA) ? "AMBA/ttySS" : NULL;
}

/*****************************************************************************
 函 数 名  : uart_release_port
 功能描述  : 释放port
 输入参数  : struct uart_port *port 内核UART端口结构体指针
 输出参数  : 无
 返 回 值  : void
*****************************************************************************/
static void uart_release_port(struct uart_port *port)
{
    release_mem_region(port->mapbase, SZ_4K);
}

/*****************************************************************************
 函 数 名  : uart_request_port
 功能描述  : uart_request_port 申请UART端口memory region
 输入参数  : struct uart_port *port 内核UART端口结构体指针
 输出参数  : 无
 返 回 值  :申请成功返回0，失败返回-EBUSY
*****************************************************************************/
static s32 uart_request_port(struct uart_port *port)
{
    if (request_mem_region(port->mapbase, SZ_4K, UART_DRIVER_NAME) != NULL) {
        return 0;
    } else {
        return -EBUSY;
    }
}

/*****************************************************************************
 函 数 名  : uart_config_port
 功能描述  : Configure/autoconfigure the port
 输入参数  : struct uart_port *port 内核UART端口结构体指针
             s32 flags：UART端口配置flag
 输出参数  : 无
 返 回 值  : void
*****************************************************************************/
static void uart_config_port(struct uart_port *port, s32 flags)
{
    if ((u32)flags & UART_CONFIG_TYPE) {
        port->type = PORT_AMBA;
        (void)uart_request_port(port);
    }
}

/*****************************************************************************
 函 数 名  : uart_verify_port
 功能描述  : verify the new serial_struct (for TIOCSSERIAL)
 输入参数  : struct uart_port *port 内核UART端口结构体指针
           struct serial_struct *ser 内核serial结构体指针，带中断号，端口类型等信息
 输出参数  : 无
 返 回 值  : 成功返回0，失败返回错误码
*****************************************************************************/
static s32 uart_verify_port(struct uart_port *port, struct serial_struct *ser)
{
    s32 ret = 0;

    if (!ser) {
        LOG(LOG_ERROR, "uart_verify_port: invalid param");
        return -EINVAL;
    }

    if ((ser->type != PORT_UNKNOWN) && (ser->type != PORT_AMBA)) {
        LOG(LOG_ERROR, "serial type: %d", ser->type);
        ret = -EINVAL;
    }

    if ((ser->irq < 0) || (ser->irq >= NR_IRQS)) {
        LOG(LOG_ERROR, "serial irq: %d", ser->irq);
        ret = -EINVAL;
    }

    if (ser->baud_base < 9600) { /* 波特率最小为9600 */
        LOG(LOG_ERROR, "serial baud_base: %d", ser->baud_base);
        ret = -EINVAL;
    }

    return ret;
}

static struct uart_ops g_uart_serial_ops = {
    .tx_empty = uart_tx_empty,
    .set_mctrl = uart_set_mctrl,
    .get_mctrl = uart_get_mctrl,
    .stop_tx = uart_stop_tx,
    .start_tx = uart_start_tx,
    .stop_rx = uart_stop_rx,
    .break_ctl = uart_break_ctl,
    .startup = uart_startup,
    .shutdown = uart_shutdown,
    .set_termios = uart_set_termios,
    .type = uart_type,
    .release_port = uart_release_port,
    .request_port = uart_request_port,
    .config_port = uart_config_port,
    .verify_port = uart_verify_port,
};

struct uart_ops *hisi_uart_get_serial_ops(void)
{
    return &g_uart_serial_ops;
}

