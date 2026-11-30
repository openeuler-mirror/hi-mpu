// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * system interface header files
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef __SYSINFO_DCIP_H__
#define __SYSINFO_DCIP_H__

#define DCIP_BCBIST1_FLAG       BIT(15)
#define DCIP_BCBIST1_TRIM_1     BIT(14)
#define DCIP_BCBIST1_TRIM_0     BIT(13)
#define DCIP_BCBIST1_FORCE_ERR  BIT(12)
#define DCIP_BCBIST1_ENABLE     BIT(11)
#define DCIP_BCBIST0_FLAG       BIT(10)
#define DCIP_BCBIST0_TRIM_1     BIT(9)
#define DCIP_BCBIST0_TRIM_0     BIT(8)
#define DCIP_BCBIST0_FORCE_ERR  BIT(7)
#define DCIP_BCBIST0_ENABLE     BIT(6)
#define DCIP_FLAG_MOS           BIT(5)
#define DCIP_FLAG_HIR           BIT(4)
#define DCIP_TRIM_1             BIT(3)
#define DCIP_TRIM_0             BIT(2)
#define DCIP_FORCE_ERR          BIT(1)
#define DCIP_ENABLE             BIT(0)

struct dcip_vector {
    u32 cfg;
    u32 res;
    bool check;
};

s32 sys_info_cmd_dcip_check(u32 cmd, unsigned long arg);

#endif  // __SYSINFO_DCIP_H__
