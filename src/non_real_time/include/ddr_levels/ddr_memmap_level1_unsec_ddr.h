// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * none
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef __DDR_MEMMAP_LEVEL1_UNSEC_DDR_H__
#define __DDR_MEMMAP_LEVEL1_UNSEC_DDR_H__

#include "ddr_memmap_level0.h"

/***********************************************************************************************/
/***************         SUB DEFINE OF UNSECURE DEF DDR RUN TIME (1MB)       *******************/
/***********************************************************************************************/
#define DDR_A55_CONN_PARAM_ADDR     (DDR_UNSEC_DEF_ADDR)
#define DDR_A55_CONN_PARAM_SIZE     (0x00000400) /* 0x87020000, 1KB, boot parameters(fw version) to be passed to A55 */

#define DDR_LOG_INDEX_ADDR          (DDR_A55_CONN_PARAM_ADDR + DDR_A55_CONN_PARAM_SIZE) /* 1KB for fw ver */
#define DDR_LOG_INDEX_SIZE          (0x0005fc00) /* 0x87020400, 383KB, secfw log index space */

#define DDR_SECFW_LOG_ADDR          (DDR_LOG_INDEX_ADDR + DDR_LOG_INDEX_SIZE)
#define DDR_SECFW_LOG_SIZE          (0x0007f000) /* 0x87080000, 508KB, M3 log space */

#define DDR_ENV_PARAM_ADDR          (DDR_SECFW_LOG_ADDR + DDR_SECFW_LOG_SIZE)
#define DDR_ENV_PARAM_SIZE          (0x00001000) /* 0x870ff000, 4KB, env param data reserved */

#define DDR_MEMMAP_LEVEL1_UNSEC_DDR_END 1

#endif