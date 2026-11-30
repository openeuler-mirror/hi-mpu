// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: UART PRINTF header file
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */
#ifndef UART_PRINTF
#define UART_PRINTF

#define UART_PRINTF(buf, buf_size, fmt, ...)   do { \
    int cnt = snprintf(buf, sizeof(buf), fmt, ##__VA_ARGS__); \
    if (cnt < 0) { \
        uart_early_puts(CONFIG_SYS_UART_NUM, "Formatting error in snprintf\r\n"); \
    } else if (cnt >= sizeof(buf)) { \
        uart_early_puts(CONFIG_SYS_UART_NUM, "Buffer truncation in message\r\n"); \
    } else { \
        uart_early_puts(CONFIG_SYS_UART_NUM, buf); \
    } \
} while (0)

#endif