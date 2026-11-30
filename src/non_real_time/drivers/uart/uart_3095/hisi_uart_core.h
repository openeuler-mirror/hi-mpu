// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * uart driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef _HISI_UART_CORE_H_
#define _HISI_UART_CORE_H_

struct uart_isr_stat {
    s32 tx_empty; /* DW_TRANSEMP */
    s32 rx_valid; /* DW_RECEIVEAVA: RX_FIFO FULL or RBR full */
    s32 rx_err;   /* DW_RECEIVERR:parity , overflow, frame error, rx exception */
    s32 busy;     /* DW_BUSY:transmiting or receiving, and operating on LCR */
    s32 timeout;  /* DW_RECTIMEOUT: no transmition occurs in 4 continious tx/rx time */
};

/*
 * We wrap our port structure around the generic uart_port.
 */
struct uart_dw_port {
    struct uart_port port;
    struct clk *clk;
    u32 im; /* interrupt mask */
    u32 old_status;
    u32 port_no; /* port number(parsed from device tree property "port-no") */
    struct uart_isr_stat isr_stat;
};


s32 hisi_uart_core_connect(u32 uart_no, u32 connect_mode);
s32 hisi_uart_core_reset_port(u32 uart_no);
s32 hisi_uart_core_get_uartclk(u32 *uartclk);
s32 hisi_uart_core_unregister_port(struct uart_dw_port *udp);
s32 hisi_uart_core_register_port(struct uart_dw_port *udp);

#endif
