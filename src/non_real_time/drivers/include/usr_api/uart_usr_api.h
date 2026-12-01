// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * uart user api
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#ifndef _UART_USR_API_H
#define _UART_USR_API_H

#define DEV_NAME   "uart_connect"

struct uart_connect_allinfo {
    unsigned int uart;
    unsigned int port_or_uart;
};

#endif