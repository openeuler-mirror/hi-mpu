// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * uart connect user api
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#ifndef _UART_CONNECT_USR_API_H_
#define _UART_CONNECT_USR_API_H_

#define DEV_UART_CONNECT_NAME "uart_connect"

/* 使用标准的ioctl命令 */
#define UART_IOC_MAGIC 'u'
#define SET_UART_CONNECT            _IOWR(UART_IOC_MAGIC, 0, int)  /* 设置串口互联 */
#define GET_UART_CONNECT_INFO       _IOWR(UART_IOC_MAGIC, 1, int)  /* 获取UART连接状态 */
#define GET_PORT_CONNECT_INFO       _IOWR(UART_IOC_MAGIC, 2, int)  /* 获取PORT连接状态 */
/* 支持连接状态查询 */
#define GET_HOST_BAUDRATE_INFO       _IOWR(UART_IOC_MAGIC, 3, int)
#define RESET_UART_CONNECT          _IOWR(UART_IOC_MAGIC, 4, int)

enum host_baud_status {
    HOST_UART_IDLE,
    HOST_UART_WORKING
};

typedef enum uart_connect_mode {
    UART_2_UART,
    UART_2_PORT,
    PORT_2_PORT,
    UART_DISCONNECT,
    PORT_DISCONNECT,
    UART_FROM_UART_RAW,
    UART_FROM_PORT_RAW,
    PORT_FROM_UART_RAW,
    PORT_FROM_PORT_RAW,
    INVAL_CONNECT_MODE
}uart_connect_mode_t;

/*
 * uart互联配置结构
 * mode: 参考uart_connect_mode_t说明
 * src:  如果模式是UART_2_UART,UART_2_PORT,UART_DISCONNECT，则为UART号(0-7)
         如果模式是PORT_2_PORT,PORT_DISCONNECT,则为PORT号(0-7)
 * dst:  如果模式是UART_2_UART，则为UART号
         如果模式是UART_2_PORT, PORT_2_PORT，则为PORT号
         如果为UART_DISCONNECT或PORT_DISCONNECT，则无效
 */
struct uart_connect_cfg {
    uart_connect_mode_t mode;
    unsigned int src;
    unsigned int dst;
};

struct host_uart_baud_info {
    unsigned int host_uart_chan;
    unsigned int uart_baud;
    unsigned int *baud_constant_list;
};

#endif

