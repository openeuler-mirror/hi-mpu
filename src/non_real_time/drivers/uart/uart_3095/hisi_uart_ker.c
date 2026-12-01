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
#include "hisi_uart_ops.h"
#include "hisi_uart_ker.h"

#define DW_ISR_PASS_LIMIT 256
#define UART_DR_ERROR     (UART_DW_DR_OE | UART_DW_DR_BE | UART_DW_DR_PE | UART_DW_DR_FE)
#define HIST_UART_IRQ_NAME "hisi_uart_irq"
#define MAX_DEV_NAME_LEN  32
#define IGNORE_RX_CHAR    (-1)

// 16*8bits
#define UART_DEF_FIFO_SIZE      2

static struct uart_dw_port *uart_get_udp_by_port_no(u32 port)
{
    struct platform_device *pdev = NULL;
    char name[MAX_DEV_NAME_LEN] = {0};
    struct uart_dw_port *udp = NULL;
    struct device_node *np = NULL;

    (void)snprintf_s(name, sizeof(name), sizeof(name) - 1, "uart%u", port);
    np = of_find_node_by_name(NULL, name);
    if (np == NULL) {
        LOG(LOG_ERROR, "get device node failed, name: %s", name);
        return NULL;
    }

    pdev = of_find_device_by_node(np);
    if (pdev == NULL) {
        LOG(LOG_ERROR, "get pdev failed, name: %s", name);
        goto exit;
    }

    udp = (struct uart_dw_port *)platform_get_drvdata(pdev);
    if (udp == NULL) {
        LOG(LOG_ERROR, "get udp failed, name: %s", name);
    }

exit:
    if (np != NULL) {
        of_node_put(np);
    }

    if (pdev != NULL) {
        platform_device_put(pdev);
    }

    return udp;
}

s32 uart_register_by_port(u32 port)
{
    struct uart_dw_port *udp = NULL;

    udp = uart_get_udp_by_port_no(port);
    if (udp == NULL) {
        LOG(LOG_ERROR, "uart register by port, get udp failed, port: %u", port);
        return -ENODEV;
    }

    return hisi_uart_core_register_port(udp);
}
EXPORT_SYMBOL(uart_register_by_port);

s32 uart_unregister_by_port(u32 port)
{
    struct uart_dw_port *udp = NULL;

    udp = uart_get_udp_by_port_no(port);
    if (udp == NULL) {
        LOG(LOG_ERROR, "uart unregister by port, get udp failed, port: %u", port);
        return -ENODEV;
    }

    return hisi_uart_core_unregister_port(udp);
}
EXPORT_SYMBOL(uart_unregister_by_port);

s32 hisport_uart_init_by_port(u32 port)
{
    struct uart_dw_port *udp = NULL;
    u32 reg_val = 0;

    if (port != UART_HISPORT0_PORT && port != UART_HISPORT1_PORT) {
        LOG(LOG_ERROR, "port no invalid, hisport uart only support 0, 1.");
        return -EINVAL;
    }

    udp = uart_get_udp_by_port_no(port);
    if (udp == NULL) {
        LOG(LOG_ERROR, "uart unregister by port, get udp failed, port: %u", port);
        return -ENODEV;
    }

    reg_val = readl(udp->port.membase + DW_UART_LCR);
    reg_val |= DW_UART_DLAB;
    writel(reg_val, udp->port.membase + DW_UART_LCR);
    /* WO reg set rx_fifio_line: 0; fifo_en: 1 */
    writel(FIFOENA, udp->port.membase + DW_UART_FCR);
    reg_val = readl(udp->port.membase + DW_UART_LCR);
    reg_val &= (~DW_UART_DLAB);
    writel(reg_val, udp->port.membase + DW_UART_LCR);
    reg_val = readl(udp->port.membase + DW_UART_IER);
    reg_val |= ERBFI;
    writel(reg_val, udp->port.membase + DW_UART_IER);

    return 0;
}
EXPORT_SYMBOL(hisport_uart_init_by_port);

s32 hisport_uart_deinit_by_port(u32 port)
{
    struct uart_dw_port *udp = NULL;
    u32 reg_val = 0;

    if (port != UART_HISPORT0_PORT && port != UART_HISPORT1_PORT) {
        LOG(LOG_ERROR, "port no invalid, hisport uart only support 0, 1.");
        return -EINVAL;
    }

    udp = uart_get_udp_by_port_no(port);
    if (udp == NULL) {
        LOG(LOG_ERROR, "uart unregister by port, get udp failed, port: %u", port);
        return -ENODEV;
    }

    reg_val = readl(udp->port.membase + DW_UART_IER);
    reg_val &= ~ERBFI;
    writel(reg_val, udp->port.membase + DW_UART_IER);

    return 0;
}
EXPORT_SYMBOL(hisport_uart_deinit_by_port);

static void uart_record_isr(struct uart_dw_port *udp, u32 int_id)
{
    switch (int_id) {
        case DW_TRANSEMP:
            udp->isr_stat.tx_empty++;
            break;
        case DW_RECEIVEAVA:
            udp->isr_stat.rx_valid++;
            break;
        case DW_RECEIVERR:
            udp->isr_stat.rx_err++;
            break;
        case DW_BUSY:
            udp->isr_stat.busy++;
            break;
        case DW_RECTIMEOUT:
            udp->isr_stat.timeout++;
            break;
        default:
            break;
    }
}

static int uart_proc_rx_err(struct uart_dw_port *udp, u32 *status, u32 *flag)
{
    u32 raw_status;

    raw_status = *status;
    if (raw_status & UART_DW_DR_BE) {
        raw_status &= ~(UART_DW_DR_FE | UART_DW_DR_PE);
        udp->port.icount.brk++;
        if (uart_handle_break(&udp->port)) {
            return IGNORE_RX_CHAR;
        }
    } else if (raw_status & UART_DW_DR_PE) {
        udp->port.icount.parity++;
    } else if (raw_status & UART_DW_DR_FE) {
        udp->port.icount.frame++;
    }

    if (raw_status & UART_DW_DR_OE) {
        udp->port.icount.overrun++;
    }

    raw_status &= udp->port.read_status_mask;

    if (raw_status & UART_DW_DR_BE) {
        *flag = TTY_BREAK;
    } else if (raw_status & UART_DW_DR_PE) {
        *flag = TTY_PARITY;
    } else if (raw_status & UART_DW_DR_FE) {
        *flag = TTY_FRAME;
    }

    *status = raw_status;
    return 0;
}

/*****************************************************************************
 函 数 名  : uart_rx_chars
 功能描述  : 芯卡串口接收处理函数
 输入参数  : struct uart_dw_port *udp：DW UART端口结构体指针
 输出参数  : 无
 返 回 值  : void
*****************************************************************************/
static void uart_rx_chars(struct uart_dw_port *udp)
{
    struct tty_struct *tty = udp->port.state->port.tty;
    u32 max_count = DW_ISR_PASS_LIMIT;
    u32 status;
    u32 flag;
    u32 ch;

    status = readl(udp->port.membase + DW_UART_LSR);
    if (!(status & DW_DR)) {
        /* 接收FIFO中没有数据 */
        (void)readl(udp->port.membase + DW_UART_RBR); /* 清中断 */
    }

    while ((status & DW_DR) && max_count) {
        /* 接收FIFO中有数据 */
        ch = readl(udp->port.membase + DW_UART_RBR) | UART_DUMMY_DR_RX;
        flag = TTY_NORMAL;
        udp->port.icount.rx++;
        max_count--;
        /*
         * Note that the error handling code is
         * out of the main execution path
         */
        if (unlikely(status & UART_DR_ERROR)) {
            if (uart_proc_rx_err(udp, &status, &flag) == IGNORE_RX_CHAR) {
                goto ignore_char;
            }
        }

#ifdef SUPPORT_SYSRQ
        /* 处理sysrq字符 */
        if (uart_handle_sysrq_char(&udp->port, ch & 0xff)) {
            goto ignore_char;
        }
#endif
        /* 将该字符添加了tty设备的flip缓冲区中 */
        uart_insert_char(&udp->port, status, UART_DW_DR_OE, ch, flag);

ignore_char:
        status = readl(udp->port.membase + DW_UART_LSR);
    }

    tty_flip_buffer_push(tty->port); /* 刷新tty设备的flip 缓冲 */

    return;
}

/*****************************************************************************
 函 数 名  : uart_tx_chars
 功能描述  : 芯卡串口发送处理函数
 输入参数  : struct uart_dw_port *udp：DW UART端口结构体指针
 输出参数  : 无
 返 回 值  : void
*****************************************************************************/
static void uart_tx_chars(struct uart_dw_port *udp)
{
    struct circ_buf *xmit = &udp->port.state->xmit;
    s32 count;

    if (udp->port.x_char) {
        writel(udp->port.x_char, udp->port.membase + DW_UART_THR);
        udp->port.icount.tx++;
        udp->port.x_char = 0;
        return;
    }

    if (uart_circ_empty(xmit) || uart_tx_stopped(&udp->port)) {
        uart_stop_tx(&udp->port);
        return;
    }

    /* 内核驱动和此处不一样 */
    count = (s32)(udp->port.fifosize - 2); /* **2** */

    do {
        writel((u8)xmit->buf[xmit->tail], udp->port.membase + DW_UART_THR);
        xmit->tail = ((u32)(xmit->tail) + 1) & (UART_XMIT_SIZE - 1);
        udp->port.icount.tx++;
        if (uart_circ_empty(xmit)) {
            break;
        }
    } while (--count > 0);

    if (uart_circ_chars_pending(xmit) < WAKEUP_CHARS) {
        uart_write_wakeup(&udp->port);
    }

    if (uart_circ_empty(xmit)) {
        uart_stop_tx(&udp->port);
    }

    return;
}

static s32 uart_proc_other_isr(struct uart_dw_port *udp, u32 interrupt_id)
{
    if (interrupt_id == DW_MODEMSTA) {
        return 0;
    } else if (interrupt_id == DW_TRANSEMP) {
        uart_tx_chars(udp);
    } else if (interrupt_id == DW_BUSY) {
        readl(udp->port.membase + DW_UART_USR);
    } else if (interrupt_id == DW_RECEIVERR) {
        readl(udp->port.membase + DW_UART_LSR);
        return -EIO;
    } else {
        /* 中断服务程序中慎用 CPBSP_DEBUGOUTPUT */
        (void)readl(udp->port.membase + DW_UART_USR);
    }

    return 0;
}

/*****************************************************************************
 函 数 名  : uart_intr_server
 功能描述  : 芯卡串口中断处理函数
 输入参数  : s32 irq：　UART中断号
           void *dev_id：中断注册函数传递的指针
 输出参数  : 无
 返 回 值  : irqreturn_t 中断处理状态（提供给内核判断中断函数处理状态）
*****************************************************************************/
static irqreturn_t uart_intr_server(s32 irq, void *dev_id)
{
    struct uart_dw_port *udp = (struct uart_dw_port *)dev_id;
    u32 pass_counter = DW_ISR_PASS_LIMIT;
    s32 handled = IRQ_HANDLED;
    u32 interrupt_id;
    u32 status;
    u32 lsr;

    if (dev_id == NULL) {
        /* 中断服务程序中慎用 CPBSP_DEBUGOUTPUT */
        return IRQ_RETVAL(handled);
    }

    spin_lock(&udp->port.lock);
    status = readl(udp->port.membase + DW_UART_IIR);
    interrupt_id = 0x0F & status;

    lsr = readl(udp->port.membase + DW_UART_LSR);

    /* clear busy int */
    readl(udp->port.membase + DW_UART_USR);

    while (interrupt_id != DW_NOINTERRUPT) {
        uart_record_isr(udp, interrupt_id);

        if ((interrupt_id == DW_RECEIVEAVA) || (interrupt_id == DW_RECTIMEOUT)) {
            /* MPTG/UCIU单板复位开机过程中,打印出"Init System MMU...OK"后,
             * 偶尔会挂住;无任何打印;此时按任何键就可以继续打印并正常开
             * 机;
             */
            if ((lsr & 0x01) == 0) {
                readl(udp->port.membase + DW_UART_RBR);
                spin_unlock(&udp->port.lock);
                return IRQ_RETVAL(handled);
            }

            uart_rx_chars(udp);
        } else {
            /* For method complexity, however function name is not a best choice */
            if (uart_proc_other_isr(udp, interrupt_id)) {
                break;
            }
        }

        if (pass_counter-- == 0) {
            break;
        }

        status = readl(udp->port.membase + DW_UART_IIR);
        interrupt_id = 0x0F & status;
        handled = 1;
    }

    spin_unlock(&udp->port.lock);

    return IRQ_RETVAL(handled);
}

static s32 uart_parse_irq_and_iobase(struct platform_device *pdev, u32 *irq,
                                     void **base, resource_size_t *phys_base)
{
    struct resource *res = NULL;

    res = platform_get_resource(pdev, IORESOURCE_IRQ, 0);
    if (!res) {
        LOG(LOG_ERROR, "uart_parse_irq_and_iobase: no irq defined!");
        return -ENODEV;
    }

    *irq = res->start;
    res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
    if (!res) {
        LOG(LOG_ERROR, "uart_parse_irq_and_iobase: no mmio defined!");
        return -ENODEV;
    }

    *base = devm_ioremap(&pdev->dev, res->start, resource_size(res));
    if (*base == NULL) {
        LOG(LOG_ERROR, "uart_parse_irq_and_iobase: ioremap err!");
        return -EIO;
    }

    *phys_base = res->start;

    return 0;
}

static void uart_dw_port_init(struct uart_dw_port *udp, struct platform_device *pdev,
                              resource_size_t phys_base, u8 *base, u32 irq)
{
    udp->port.dev = &pdev->dev;
    udp->port.mapbase = phys_base;
    udp->port.membase = base;
    udp->port.iotype = UPIO_MEM32;
    udp->port.irq = irq;
    udp->port.fifosize = UART_DEF_FIFO_SIZE;
    udp->port.ops = hisi_uart_get_serial_ops();
    udp->port.flags = UPF_BOOT_AUTOCONF;
    // 此参数决定了最后的设备名的index，即设备名是ttySS0还是ttySS1
    udp->port.line = (u32)udp->port_no;
}

static s32 uart_of_probe(struct platform_device *pdev)
{
    struct device_node *np = pdev->dev.of_node;
    resource_size_t phys_base = 0;
    struct uart_dw_port *udp;
    char *irq_name = NULL;
    void __iomem *base;
    u32 irq = 0;
    s32 ret;

    udp = (struct uart_dw_port *)devm_kzalloc(&pdev->dev, sizeof(struct uart_dw_port), GFP_KERNEL);
    if (udp == NULL) {
        LOG(LOG_ERROR, "uart_probe: not enough memory!");
        return -ENOMEM;
    }

    ret = uart_parse_irq_and_iobase(pdev, &irq, &base, &phys_base);
    if (ret) {
        LOG(LOG_ERROR, "uart_probe: cannot parse irq and iobase (%d)", ret);
        return ret;
    }

    ret = of_property_read_u32(np, "port-no", &udp->port_no);
    if (ret) {
        LOG(LOG_ERROR, "uart_probe: cannot read port-no from DT (%d)", ret);
        return ret;
    }

    if (udp->port_no >= MAX_UART_NUM) {
        LOG(LOG_ERROR, "port no: %u", udp->port_no);
        return -EINVAL;
    }

    uart_dw_port_init(udp, pdev, phys_base, (u8 *)base, irq);
    /* disable  interrupts */
    writel(0, udp->port.membase + DW_UART_IER);

    irq_name = devm_kasprintf(&pdev->dev, GFP_KERNEL, "%s%u", HIST_UART_IRQ_NAME, udp->port_no);
    if (irq_name == NULL) {
        LOG(LOG_ERROR, "uart_probe: get irq name err %d", ret);
        return -ENOMEM;
    }

    ret = devm_request_irq(&pdev->dev, irq, uart_intr_server, 0, irq_name, udp);
    if (ret) {
        LOG(LOG_ERROR, "uart_probe: request_irq err %d", ret);
        return ret;
    }

    ret = hisi_uart_core_register_port(udp);
    if (ret == 0) {
        platform_set_drvdata(pdev, udp);
    } else {
        LOG(LOG_ERROR, "uart_probe: register_port err %d", ret);
    }

    return ret;
}

static s32 uart_of_remove(struct platform_device *pdev)
{
    struct uart_dw_port *udp = (struct uart_dw_port *)platform_get_drvdata(pdev);

    if (udp == NULL) {
        return 0;
    }

    (void)hisi_uart_core_unregister_port(udp);
    platform_set_drvdata(pdev, NULL);

    return 0;
}

static const struct of_device_id g_hisi_uart_of_match[] = {
    { .compatible = "hisilicon,hisi-uart" }, {}
};

static struct platform_driver g_hisi_uart_driver = {
    .driver = {
        .name = "hisi-uart",
        .of_match_table = g_hisi_uart_of_match,
    },
    .probe = uart_of_probe,
    .remove = uart_of_remove,
};

module_platform_driver(g_hisi_uart_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("uart driver");