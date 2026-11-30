// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * none
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef __DDR_MEMMAP_H__
#define __DDR_MEMMAP_H__

#include "ddr_levels/ddr_memmap_level0.h"
#include "ddr_levels/ddr_memmap_level1_boot_time.h"
#include "ddr_levels/ddr_memmap_level1_rsvd.h"
#include "ddr_levels/ddr_memmap_level2_driver_rsvd.h"
#include "ddr_levels/ddr_memmap_level1_host.h"
#include "ddr_levels/ddr_memmap_level1_sec_ddr.h"
#include "ddr_levels/ddr_memmap_level1_unsec_ddr.h"
#include "ddr_levels/ddr_memmap_level2_secfwlog.h"
#include "ddr_levels/ddr_memmap_level1_sol.h"
#include "ddr_levels/ddr_memmap_level1_cop.h"
#include "ddr_levels/ddr_memmap_level2_hiboot.h"

/* just for code style, don't use it */
#define DDR_MEMMAP_END \
    DDR_MEMMAP_LEVEL0_END & \
    DDR_MEMMAP_LEVEL1_BOOT_TIME_END & \
    DDR_MEMMAP_LEVEL1_RSVD_END & \
    DDR_MEMMAP_LEVEL2_DRIVER_RSVD_END & \
    DDR_MEMMAP_LEVEL1_HOST_END & \
    DDR_MEMMAP_LEVEL1_SEC_DDR_END & \
    DDR_MEMMAP_LEVEL1_UNSEC_DDR_END & \
    DDR_MEMMAP_LEVEL2_SECFWLOG_END & \
    DDR_MEMMAP_LEVEL1_SOL_END & \
    DDR_MEMMAP_LEVEL1_COP_END & \
    DDR_MEMMAP_LEVEL2_HIBOOT_END

#endif