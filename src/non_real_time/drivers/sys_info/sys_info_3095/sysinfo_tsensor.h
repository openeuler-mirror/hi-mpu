// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * system interface header files
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef __SYSINFO_TSENSOR_H__
#define __SYSINFO_TSENSOR_H__

void sys_info_tsensor_res_init(void);
void sys_info_enable_tsensor(void);
s32 sys_info_cmd_get_temp(u32 cmd, unsigned long arg);

#endif  // __SYSINFO_TSENSOR_H__
