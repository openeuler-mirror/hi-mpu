/*
* Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
* Description: none
* Author: fengzheng
* Create: 2025-04-10
* Notes: none
*/

#ifndef __DDR_MEMMAP_LEVEL1_SOL_H__
#define __DDR_MEMMAP_LEVEL1_SOL_H__

#include "ddr_memmap_level0.h"

/***********************************************************************************************/
/***************         SUB DEFINE OF SOL REGION0 DDR RUN TIME (14MB)       *******************/
/***********************************************************************************************/
#define DDR_SOL_UART1_TX_ADDR          (DDR_SOL_REGION0_ADDR)
#define DDR_SOL_UART1_TX_SIZE          (0x00400000) /* 0x86000000, 4MB, sol uart1 tx */

#define DDR_SOL_UART1_RX_ADDR          (DDR_SOL_UART1_TX_ADDR + DDR_SOL_UART1_TX_SIZE)
#define DDR_SOL_UART1_RX_SIZE          (0x00100000) /* 0x86400000, 1MB, sol uart1 rx */

#define DDR_SOL_UART2_TX_ADDR          (DDR_SOL_UART1_RX_ADDR + DDR_SOL_UART1_RX_SIZE)
#define DDR_SOL_UART2_TX_SIZE          (0x00100000) /* 0x86500000, 1MB, sol uart2 tx */

#define DDR_SOL_UART2_RX_ADDR          (DDR_SOL_UART2_TX_ADDR + DDR_SOL_UART2_TX_SIZE)
#define DDR_SOL_UART2_RX_SIZE          (0x00200000) /* 0x86600000, 2MB, sol uart2 rx */

#define DDR_SOL_UART3_TX_ADDR          (DDR_SOL_UART2_RX_ADDR + DDR_SOL_UART2_RX_SIZE)
#define DDR_SOL_UART3_TX_SIZE          (0x00100000) /* 0x86800000, 1MB, sol uart3 tx */

#define DDR_SOL_UART3_RX_ADDR          (DDR_SOL_UART3_TX_ADDR + DDR_SOL_UART3_TX_SIZE)
#define DDR_SOL_UART3_RX_SIZE          (0x00200000) /* 0x86900000, 2MB, sol uart3 rx */

#define DDR_SOL_UART4_TX_ADDR          (DDR_SOL_UART3_RX_ADDR + DDR_SOL_UART3_RX_SIZE)
#define DDR_SOL_UART4_TX_SIZE          (0x00100000) /* 0x86b00000, 1MB, sol uart4 tx */

#define DDR_SOL_UART4_RX_ADDR          (DDR_SOL_UART4_TX_ADDR + DDR_SOL_UART4_TX_SIZE)
#define DDR_SOL_UART4_RX_SIZE          (0x00200000) /* 0x86c00000, 2MB, sol uart4 rx */

/***********************************************************************************************/
/***************         SUB DEFINE OF SOL REGION1 DDR RUN TIME (28MB)       *******************/
/***********************************************************************************************/
#define DDR_SOL_UART5_TX_ADDR          (DDR_SOL_REGION1_ADDR)
#define DDR_SOL_UART5_TX_SIZE          (0x00800000) /* 0x8a000000, 8MB, sol uart5 tx */

#define DDR_SOL_UART5_RX_ADDR          (DDR_SOL_UART5_TX_ADDR + DDR_SOL_UART5_TX_SIZE)
#define DDR_SOL_UART5_RX_SIZE          (0x00200000) /* 0x8a800000, 2MB, sol uart5 rx */

#define DDR_SOL_UART6_TX_ADDR          (DDR_SOL_UART5_RX_ADDR + DDR_SOL_UART5_RX_SIZE)
#define DDR_SOL_UART6_TX_SIZE          (0x00400000) /* 0x8aa00000, 4MB, sol uart6 tx */

#define DDR_SOL_UART6_RX_ADDR          (DDR_SOL_UART6_TX_ADDR + DDR_SOL_UART6_TX_SIZE)
#define DDR_SOL_UART6_RX_SIZE          (0x00200000) /* 0x8ae00000, 2MB, sol uart6 rx */

#define DDR_SOL_UART7_TX_ADDR          (DDR_SOL_UART6_RX_ADDR + DDR_SOL_UART6_RX_SIZE)
#define DDR_SOL_UART7_TX_SIZE          (0x00200000) /* 0x8b000000, 2MB, sol uart7 tx */

#define DDR_SOL_UART7_RX_ADDR          (DDR_SOL_UART7_TX_ADDR + DDR_SOL_UART7_TX_SIZE)
#define DDR_SOL_UART7_RX_SIZE          (0x00400000) /* 0x8b200000, 4MB, sol uart7 rx */

#define DDR_SOL_UART8_TX_ADDR          (DDR_SOL_UART7_RX_ADDR + DDR_SOL_UART7_RX_SIZE)
#define DDR_SOL_UART8_TX_SIZE          (0x00400000) /* 0x8b600000, 4MB, sol uart8 tx */

#define DDR_SOL_UART8_RX_ADDR          (DDR_SOL_UART8_TX_ADDR + DDR_SOL_UART8_TX_SIZE)
#define DDR_SOL_UART8_RX_SIZE          (0x00100000) /* 0x8ba00000, 1MB, sol uart8 rx */

#define DDR_MEMMAP_LEVEL1_SOL_END 1

#endif