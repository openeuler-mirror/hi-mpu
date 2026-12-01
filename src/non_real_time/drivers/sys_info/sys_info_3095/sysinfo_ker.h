// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * system interface header files
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef __SYS_INFO_KER_H__
#define __SYS_INFO_KER_H__

#include <linux/seq_file.h>
#include <linux/proc_fs.h>
#include <linux/version.h>

#define DEV_SYS_INFO_NAME_KER         "sys_info"
#define PROC_NAME_APP_DDR_START       "app_reserved_ddr_start"
#define PROC_NAME_APP_DDR_SIZE        "app_reserved_ddr_size"
#define PROC_NAME_RSVMEM_FREE_SUPPORT "rsvmem_free_support"
#define PROC_NAME_DATAFS_RESET_FLAG   "datafs_flag"
#define PROC_NAME_PLATFORM_ID         "platform_id"
#define PROC_NAME_BOARD_ID            "board_id"
#define PROC_NAME_PCB_VER             "pcb_ver"

#define RSVMEM_RELEASE_FLAG_MAGIC 0x171A1314
#define DATAFS_RESET_FLAG_MAGIC   0x171A6666


#define BUCKLE_PLID_SHIFT  4

typedef struct {
    struct proc_dir_entry *file;
    struct proc_ops ops;
} sys_info_proc_file;

typedef struct {
    struct proc_dir_entry *root_dir;
    sys_info_proc_file rsvd_ddr_start;
    sys_info_proc_file rsvd_ddr_size;
    sys_info_proc_file rsvd_mem_release_flag;
    sys_info_proc_file datafs_reset_flag;
    sys_info_proc_file platform_id;
    sys_info_proc_file board_id;
    sys_info_proc_file pcb_ver;
    sys_info_proc_file boot_core_secure;
} sys_info_procfs_t;

typedef struct {
    u32 startup_times;       /* 用于存放rootfs启动失败统计计数 */
    u32 ddr_test_result;     /* 用于存放DDR测试结果 */
    u32 ddr_init_flag;       /* 用于存放DDR是否初始化标志 */
    u32 rsvmem_release_flag; /* 保留内存中记录是否支持保留内存释放功能(VCE内存)标志的偏移 */
    u32 datafs_reset_flag;   /* hiboot下保留内存记录开启datafs reset功能的值 */
} sys_misc_info;

typedef struct {
    /* OS related interfaces */
    cdev_st *cdev;          /* 字符设备属性指针 */
    const s8 *cdev_name;          /* SYS_INFO控制器字符设备节点名称 */
    sys_info_procfs_t proc; /* proc文件系统目录 */

    /* System infomation */
    sys_misc_info *misc_info; /* 保留内存中记录启动次数，ddr测试结果等信息的空间指针 */
    mem_info_s rsv_ddr_addr;
    mem_info_s pme_ddr_addr;
    mem_info_s pcie0_ddr_addr;
    mem_info_s pcie1_ddr_addr;
    u32 system_type;
    u32 rsvmem_release_flag; /* 保留内存中记录是否支持保留内存释放功能(VCE内存)标志的偏移 */
    u32 datafs_reset_flag;   /* hiboot下保留内存记录开启datafs reset功能的值 */
} sys_info_dev_t;

typedef struct {
    u32 cmd;
    s32 (*func)(u32, unsigned long);
} sysinfo_ioctl_func_table_s;

sys_info_dev_t *sysinfo_get_dev(void);

#endif  // _SYS_INFO_KER_H_
