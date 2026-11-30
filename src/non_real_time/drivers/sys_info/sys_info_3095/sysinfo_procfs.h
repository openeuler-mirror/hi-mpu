// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * system interface header files
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef __SYSINFO_PROCFS_H__
#define __SYSINFO_PROCFS_H__

#define PROC_FILE_MODE        0444
#define PROC_FILE_ROOT_MODE   0600

#define PROC_NAME_APP_DDR_START       "app_reserved_ddr_start"
#define PROC_NAME_APP_DDR_SIZE        "app_reserved_ddr_size"
#define PROC_NAME_RSVMEM_FREE_SUPPORT "rsvmem_free_support"
#define PROC_NAME_DATAFS_RESET_FLAG   "datafs_flag"
#define PROC_NAME_PLATFORM_ID         "platform_id"
#define PROC_NAME_BOARD_ID            "board_id"
#define PROC_NAME_PCB_VER             "pcb_ver"
#define PROC_NAME_BOOT_CORE_SECURE    "boot_core_secure"

s32 sys_info_proc_init(void);
void sys_info_proc_deinit(void);

#endif  // __SYSINFO_PROC_FS_H__
