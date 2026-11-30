// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * none
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef __DDR_MEMMAP_LEVEL2_SECFWLOG_H__
#define __DDR_MEMMAP_LEVEL2_SECFWLOG_H__

#include "ddr_memmap_level1_unsec_ddr.h"

/***********************************************************************************************/
/***************           SUB DEFINE OF SECFWLOG DDR RUN TIME (508KB)       *******************/
/***********************************************************************************************/
#define DDR_SECFW_LOG_BASE             (DDR_SECFW_LOG_ADDR)
#define DDR_SECFW_LOG_PART_SIZE        (0x0003F800) /* 0x87080000, 254KB, for active/gold region */

#define DDR_SECFW_LOG_PARAM_BASE_A     (DDR_SECFW_LOG_BASE)
#define DDR_SECFW_LOG_PARAM_SIZE       (0X00000400) /* 0x87080000, 1KB, save active param */

#define DDR_SECFW_L0_LOG_BASE_A        (DDR_SECFW_LOG_PARAM_BASE_A + DDR_SECFW_LOG_PARAM_SIZE)
#define DDR_SECFW_L0_LOG_SIZE          (0x00001400) /* 0x87080400, 5KB, save flag and l0fw boot log copied from sram */

#define DDR_SECFW_L1_LOG_BASE_A        (DDR_SECFW_L0_LOG_BASE_A + DDR_SECFW_L0_LOG_SIZE)
#define DDR_SECFW_L1_LOG_SIZE          (0x00002800) /* 0x87081800, 10KB, save l1fw boot log */

#define DDR_SECFW_L1_LOG_LOOP_BASE_A   (DDR_SECFW_L1_LOG_BASE_A + DDR_SECFW_L1_LOG_SIZE)
#define DDR_SECFW_L1_LOG_LOOP_SIZE     (0x0003a800) /* 0x87084000, 234KB, save l1fw service log */

#define DDR_SECFW_L1_LOG_FATAL_BASE_A  (DDR_SECFW_L1_LOG_LOOP_BASE_A + DDR_SECFW_L1_LOG_LOOP_SIZE)
#define DDR_SECFW_L1_LOG_FATAL_SIZE    (0x00001000) /* 0x870be800, 4KB, save fatal log */

#define DDR_SECFW_LOG_PARAM_BASE_B     (DDR_SECFW_L1_LOG_FATAL_BASE_A + DDR_SECFW_L1_LOG_FATAL_SIZE) /* 0x870bf800 */

#define DDR_SECFW_L0_LOG_BASE_B        (DDR_SECFW_LOG_PARAM_BASE_B + DDR_SECFW_LOG_PARAM_SIZE) /* 0x870bfc00 */

#define DDR_SECFW_L1_LOG_BASE_B        (DDR_SECFW_L0_LOG_BASE_B + DDR_SECFW_L0_LOG_SIZE) /* 0x870c1000 */

#define DDR_SECFW_L1_LOG_LOOP_BASE_B   (DDR_SECFW_L1_LOG_BASE_B + DDR_SECFW_L1_LOG_SIZE) /* 0x870c3800 */

#define DDR_SECFW_L1_LOG_FATAL_BASE_B  (DDR_SECFW_L1_LOG_LOOP_BASE_B + DDR_SECFW_L1_LOG_LOOP_SIZE) /* 0x870fe000 */

#define DDR_MEMMAP_LEVEL2_SECFWLOG_END 1

#endif // __DDR_MEMMAP_LEVEL2_SECFWLOG_H__