// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * uart connect driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#ifndef _UART_CONNECT__H_
#define _UART_CONNECT__H_

#include "lp_subsys_csr_addr_define.h"
#include "c80_csr_addr_define.h"
#include "uart_connect_usr_api.h"

#define UART_CONNECTOR_MODULE_NAME        "[uart-connector]:"
#define UART_CONNECT_DEV_NAME_LEN         32

#define STATUS_ENABLE      1
#define STATUS_DISABLE     0

#define WORD_TO_BYTES_CNT           4

#define UART_CTRL_CNT               3
#define CTRL_REG_INDEX_2            2
#define CTRL_REG_INDEX_1            1
#define CTRL_REG_INDEX_0            0
#define UART_CONNECT_MAX_PORT_NUM   15
#define UART_CONNECT_MAX_UART_NUM   UART_CONNECT_MAX_PORT_NUM
/* Bit15-29 represents the port */
#define UART_PORT_ID_OFF            15

/* 每个寄存器最大可配置uart或port的个数 */
#define UART_PORT_CONFIG_MAX_NUMS   6

/* every port or uart take 5/4 bit width in reg */
#define UART_PORT_WIDTH_BITS        5
#define UART_PORT_WIDTH_MASK        0x1F
#define UART_PORT_MAX_GROUP         6  /* 一个寄存器最多有6组uart或port */

#define UART_CONNECT_ENABLE_REG_RST_VAL   0x3FFFFFFF

#define UART_CONNECT_UART_SEL0_REG_RST_VAL  0x0A418820
#define UART_CONNECT_UART_SEL1_REG_RST_VAL  0x16A4A0E6
#define UART_CONNECT_UART_SEL2_REG_RST_VAL  0x000039AC

#define UART_CONNECT_PORT_SEL0_REG_RST_VAL  0x0A418820
#define UART_CONNECT_PORT_SEL1_REG_RST_VAL  0x16A4A0E6
#define UART_CONNECT_PORT_SEL2_REG_RST_VAL  0x000039AC

#define UART_CONNECT_UART_SEL_REG_RST_VAL 0x76543210
#define UART_CONNECT_PORT_SEL_REG_RST_VAL 0x76543210

#define UART_SEL_REG_OFFSET_BASE    LP_SUBSYS_CSR_LPSC_UART_CTRL3_OFFSET_ADDR
#define PORT_SEL_REG_OFFSET_BASE    LP_SUBSYS_CSR_LPSC_UART_CTRL0_OFFSET_ADDR
#define UART_PORT_ENABLE_REG_OFFSET LP_SUBSYS_CSR_LPSC_UART_SEL_ENABLE_OFFSET_ADDR

#define HOST_UART_ESPI1_REG         C80_CSR_ESPI1_BASE_ADDR
#define HOST_UART_ESPI_REG          C80_CSR_ESPI_BASE_ADDR
#define HOST_UART_LPC_REG           C80_CSR_LPC_BASE_ADDR
#define HOST_UART_ESPI_BAUD_REG     (HOST_UART_ESPI_REG + C80_CSR_HOSTUART0_DIVSR_OFFSET_ADDR)
#define HOST_UART_ESPI1_BAUD_REG    (HOST_UART_ESPI1_REG + C80_CSR_HOSTUART0_DIVSR_OFFSET_ADDR)
#define HOST_UART_LPC_BAUD_REG      (HOST_UART_LPC_REG + C80_CSR_HOSTUART0_DIVSR_OFFSET_ADDR)


#define HOST_UART_REG_SIZE          0x100 /* 寄存器空间 */
#define HOST_UART_CLK_RATE          1846100
#define HOST_UART_CLK_RATIO         54
#define HOST_UART_MAX_BAUD          115200
#define HOST_UART_MAX_CHAN          3
#define HOST_UART_ESPI1_UART_BEGIN  2

#define HOST_UART_BAUD_LIST_LEN 11

#endif /* _UART_CONNECT__H_ */
