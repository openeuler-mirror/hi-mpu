// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * uart driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef __HISI_UART_OPS_H__
#define __HISI_UART_OPS_H__

#define WAIT_MAX_TIME     100
#define UART_DUMMY_DR_RX  BIT(16)
#define UART_DRIVER_NAME  "hisi_dw_uart"

/* RS485收发流控处理注册函数类型 */
typedef void (*rs485_flow_register_handler)(void *);

void uart_rs485_register_handle_tx(rs485_flow_register_handler handler);
void uart_rs485_register_handle_rx(rs485_flow_register_handler handler);
void uart_stop_tx(struct uart_port *port);
struct uart_ops *hisi_uart_get_serial_ops(void);

#endif // __HISI_UART_OPS_H__