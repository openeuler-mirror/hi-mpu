// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * external system interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include "sys_info_usr_api.h"
#include "comm_knl_api.h"
#include "board_info.h"
#include "bdinfo.h"
#include "dboot_ker.h"
#include "sysctrl.h"
#include "sysinfo_ker.h"
#include "sysinfo_procfs.h"

#ifdef CONFIG_PROC_FS
static s32 proc_start_file_ops_show(struct seq_file *m, void *v)
{
    sys_info_dev_t *sysinf_dev = sysinfo_get_dev();

    seq_printf(m, "0x%x\n", sysinf_dev->pme_ddr_addr.start);

    return 0;
}

static s32 proc_start_file_ops_open(struct inode *inodes, struct file *files)
{
    return single_open(files, proc_start_file_ops_show, NULL);
}

static s32 proc_size_file_ops_show(struct seq_file *m, void *v)
{
    sys_info_dev_t *sysinf_dev = sysinfo_get_dev();

    seq_printf(m, "0x%x\n", sysinf_dev->pme_ddr_addr.size);

    return 0;
}

static s32 proc_size_file_ops_open(struct inode *inodes, struct file *files)
{
    return single_open(files, proc_size_file_ops_show, NULL);
}

static s32 proc_rsvmem_support_file_ops_show(struct seq_file *m, void *v)
{
    sys_info_dev_t *sysinf_dev = sysinfo_get_dev();

    seq_printf(m, "0x%x\n", sysinf_dev->rsvmem_release_flag);

    return 0;
}

static s32 proc_rsvmem_support_file_ops_open(struct inode *inodes, struct file *files)
{
    return single_open(files, proc_rsvmem_support_file_ops_show, NULL);
}

static ssize_t proc_datafs_reset_file_ops_write(struct file *filp, const char __user *buff, size_t len, loff_t *data)
{
    sys_info_dev_t *sysinf_dev = sysinfo_get_dev();

    sysinf_dev->misc_info->datafs_reset_flag = DATAFS_RESET_FLAG_MAGIC;
    LOG(LOG_PRINT, "user set datafs_reset flag!");

    return (int)len;
}

static s32 proc_datafs_reset_file_ops_show(struct seq_file *m, void *v)
{
    sys_info_dev_t *sysinf_dev = sysinfo_get_dev();

    seq_printf(m, "%u", sysinf_dev->datafs_reset_flag);

    return 0;
}

static s32 proc_datafs_reset_file_ops_open(struct inode *inodes, struct file *files)
{
    return single_open(files, proc_datafs_reset_file_ops_show, NULL);
}

static s32 proc_platform_id_file_ops_show(struct seq_file *m, void *v)
{
    boot_cfg_info_s boot_cfg_info;
    u32 platform_id;

    boot_cfg_info.val = bdinfo_get_boot_cfg_info();
    platform_id = boot_cfg_info.v2_bits.platform_id;

    seq_printf(m, "0x%x\n", platform_id);

    return 0;
}

static s32 proc_platform_id_file_ops_open(struct inode *inodes, struct file *files)
{
    return single_open(files, proc_platform_id_file_ops_show, NULL);
}

static s32 proc_board_id_file_ops_show(struct seq_file *m, void *v)
{
    boot_cfg_info_s boot_cfg_info;

    boot_cfg_info.val = bdinfo_get_boot_cfg_info();
    seq_printf(m, "0x%x\n", boot_cfg_info.v2_bits.board_id);

    return 0;
}

static s32 proc_board_id_file_ops_open(struct inode *inodes, struct file *files)
{
    return single_open(files, proc_board_id_file_ops_show, NULL);
}

static s32 proc_pcb_ver_file_ops_show(struct seq_file *m, void *v)
{
    boot_cfg_info_s boot_cfg_info;

    boot_cfg_info.val = bdinfo_get_boot_cfg_info();
    seq_printf(m, "0x%x\n", (u32)boot_cfg_info.v2_bits.pcb_ver);

    return 0;
}

static s32 proc_pcb_ver_file_ops_open(struct inode *inodes, struct file *files)
{
    return single_open(files, proc_pcb_ver_file_ops_show, NULL);
}

static s32 proc_boot_core_secure_file_ops_show(struct seq_file *m, void *v)
{
    bool boot_core_secure = dboot_is_boot_core_secure();

    seq_printf(m, "%u\n", (u32)boot_core_secure);

    return 0;
}

static s32 proc__boot_core_secure_file_ops_open(struct inode *inodes, struct file *files)
{
    return single_open(files, proc_boot_core_secure_file_ops_show, NULL);
}

void sys_info_proc_deinit(void)
{
    sys_info_dev_t *sysinf_dev = sysinfo_get_dev();
    sys_info_procfs_t *procfs = &sysinf_dev->proc;

    if (procfs->datafs_reset_flag.file) {
        remove_proc_entry(PROC_NAME_DATAFS_RESET_FLAG, procfs->root_dir);
        procfs->datafs_reset_flag.file = NULL;
    }

    if (procfs->rsvd_mem_release_flag.file) {
        remove_proc_entry(PROC_NAME_RSVMEM_FREE_SUPPORT, procfs->root_dir);
        procfs->rsvd_mem_release_flag.file = NULL;
    }

    if (procfs->rsvd_ddr_size.file) {
        remove_proc_entry(PROC_NAME_APP_DDR_SIZE, procfs->root_dir);
        procfs->rsvd_ddr_size.file = NULL;
    }

    if (procfs->rsvd_ddr_start.file) {
        remove_proc_entry(PROC_NAME_APP_DDR_START, procfs->root_dir);
        procfs->rsvd_ddr_start.file = NULL;
    }

    if (procfs->platform_id.file) {
        remove_proc_entry(PROC_NAME_PLATFORM_ID, procfs->root_dir);
        procfs->platform_id.file = NULL;
    }

    if (procfs->board_id.file) {
        remove_proc_entry(PROC_NAME_BOARD_ID, procfs->root_dir);
        procfs->board_id.file = NULL;
    }

    if (procfs->pcb_ver.file) {
        remove_proc_entry(PROC_NAME_PCB_VER, procfs->root_dir);
        procfs->pcb_ver.file = NULL;
    }

    if (procfs->boot_core_secure.file) {
        remove_proc_entry(PROC_NAME_BOOT_CORE_SECURE, procfs->root_dir);
        procfs->boot_core_secure.file = NULL;
    }

    if (procfs->root_dir) {
        remove_proc_entry(DEV_SYS_INFO_NAME_KER, NULL);
        procfs->root_dir = NULL;
    }

    return;
}

static s32 sys_info_proc_create_sys_info(sys_info_procfs_t *procfs)
{
    procfs->root_dir = proc_mkdir(DEV_SYS_INFO_NAME_KER, NULL);
    if (!procfs->root_dir) {
        LOG(LOG_ERROR, "Can not create /proc/%s.", DEV_SYS_INFO_NAME_KER);
        return -ENOMEM;
    }

    return 0;
}

static s32 sys_info_proc_create_ddr_start(sys_info_procfs_t *procfs)
{
    procfs->rsvd_ddr_start.ops.proc_open = proc_start_file_ops_open;
    procfs->rsvd_ddr_start.ops.proc_release = single_release;
    procfs->rsvd_ddr_start.ops.proc_read = seq_read;
    procfs->rsvd_ddr_start.file = proc_create(PROC_NAME_APP_DDR_START, PROC_FILE_ROOT_MODE,
                                              procfs->root_dir, &procfs->rsvd_ddr_start.ops);
    if (!procfs->rsvd_ddr_start.file) {
        LOG(LOG_ERROR, "Can not create /proc/%s/%s.", DEV_SYS_INFO_NAME_KER, PROC_NAME_APP_DDR_START);
        return -ENOMEM;
    }

    return 0;
}

static s32 sys_info_proc_create_ddr_size(sys_info_procfs_t *procfs)
{
    procfs->rsvd_ddr_size.ops.proc_open = proc_size_file_ops_open;
    procfs->rsvd_ddr_size.ops.proc_release = single_release;
    procfs->rsvd_ddr_size.ops.proc_read = seq_read;
    procfs->rsvd_ddr_size.file = proc_create(PROC_NAME_APP_DDR_SIZE, PROC_FILE_ROOT_MODE,
                                             procfs->root_dir, &procfs->rsvd_ddr_size.ops);
    if (!procfs->rsvd_ddr_size.file) {
        LOG(LOG_ERROR, "Can not create /proc/%s/%s.", DEV_SYS_INFO_NAME_KER, PROC_NAME_APP_DDR_SIZE);
        return -ENOMEM;
    }

    return 0;
}

static s32 sys_info_proc_create_rsvmem_free_support(sys_info_procfs_t *procfs)
{
    procfs->rsvd_mem_release_flag.ops.proc_open = proc_rsvmem_support_file_ops_open;
    procfs->rsvd_mem_release_flag.ops.proc_release = single_release;
    procfs->rsvd_mem_release_flag.ops.proc_read = seq_read;
    procfs->rsvd_mem_release_flag.file = proc_create(PROC_NAME_RSVMEM_FREE_SUPPORT, PROC_FILE_MODE, procfs->root_dir,
                                                     &procfs->rsvd_mem_release_flag.ops);
    if (!procfs->rsvd_mem_release_flag.file) {
        LOG(LOG_ERROR, "Can not create /proc/%s/%s.", DEV_SYS_INFO_NAME_KER, PROC_NAME_RSVMEM_FREE_SUPPORT);
        return -ENOMEM;
    }

    return 0;
}

static s32 sys_info_proc_create_datafs_flag(sys_info_procfs_t *procfs)
{
    procfs->datafs_reset_flag.ops.proc_open = proc_datafs_reset_file_ops_open;
    procfs->datafs_reset_flag.ops.proc_release = single_release;
    procfs->datafs_reset_flag.ops.proc_read = seq_read;
    procfs->datafs_reset_flag.ops.proc_write = proc_datafs_reset_file_ops_write;
    procfs->datafs_reset_flag.file = proc_create(PROC_NAME_DATAFS_RESET_FLAG, PROC_FILE_MODE,
                                                 procfs->root_dir, &procfs->datafs_reset_flag.ops);
    if (!procfs->datafs_reset_flag.file) {
        LOG(LOG_ERROR, "Can not create /proc/%s/%s.", DEV_SYS_INFO_NAME_KER, PROC_NAME_DATAFS_RESET_FLAG);
        return -ENOMEM;
    }

    return 0;
}

static s32 sys_info_proc_create_platform_id(sys_info_procfs_t *procfs)
{
    procfs->platform_id.ops.proc_open = proc_platform_id_file_ops_open;
    procfs->platform_id.ops.proc_release = single_release;
    procfs->platform_id.ops.proc_read = seq_read;
    procfs->platform_id.file = proc_create(PROC_NAME_PLATFORM_ID, PROC_FILE_MODE,
                                           procfs->root_dir, &procfs->platform_id.ops);
    if (!procfs->platform_id.file) {
        LOG(LOG_ERROR, "Can not create /proc/%s/%s.", DEV_SYS_INFO_NAME_KER, PROC_NAME_PLATFORM_ID);
        return -ENOMEM;
    }

    return 0;
}

static s32 sys_info_proc_create_board_id(sys_info_procfs_t *procfs)
{
    procfs->board_id.ops.proc_open = proc_board_id_file_ops_open;
    procfs->board_id.ops.proc_release = single_release;
    procfs->board_id.ops.proc_read = seq_read;
    procfs->board_id.file = proc_create(PROC_NAME_BOARD_ID, PROC_FILE_MODE, procfs->root_dir, &procfs->board_id.ops);
    if (!procfs->board_id.file) {
        LOG(LOG_ERROR, "Can not create /proc/%s/%s.", DEV_SYS_INFO_NAME_KER, PROC_NAME_BOARD_ID);
        return -ENOMEM;
    }

    return 0;
}

static s32 sys_info_proc_create_pcb_ver(sys_info_procfs_t *procfs)
{
    procfs->pcb_ver.ops.proc_open = proc_pcb_ver_file_ops_open;
    procfs->pcb_ver.ops.proc_release = single_release;
    procfs->pcb_ver.ops.proc_read = seq_read;
    procfs->pcb_ver.file = proc_create(PROC_NAME_PCB_VER, PROC_FILE_MODE, procfs->root_dir, &procfs->pcb_ver.ops);
    if (!procfs->pcb_ver.file) {
        LOG(LOG_ERROR, "Can not create /proc/%s/%s.", DEV_SYS_INFO_NAME_KER, PROC_NAME_PCB_VER);
        return -ENOMEM;
    }

    return 0;
}

static s32 sys_info_proc_create_boot_core_secure(sys_info_procfs_t *procfs)
{
    procfs->boot_core_secure.ops.proc_open = proc__boot_core_secure_file_ops_open;
    procfs->boot_core_secure.ops.proc_release = single_release;
    procfs->boot_core_secure.ops.proc_read = seq_read;
    procfs->boot_core_secure.file = proc_create(PROC_NAME_BOOT_CORE_SECURE, PROC_FILE_MODE,
                                                procfs->root_dir, &procfs->boot_core_secure.ops);
    if (!procfs->boot_core_secure.file) {
        LOG(LOG_ERROR, "Can not create /proc/%s/%s.", DEV_SYS_INFO_NAME_KER, PROC_NAME_BOOT_CORE_SECURE);
        return -ENOMEM;
    }

    return 0;
}

s32 sys_info_proc_init(void)
{
    sys_info_dev_t *sysinf_dev = sysinfo_get_dev();
    sys_info_procfs_t *procfs = &sysinf_dev->proc;
    s32 ret;
    u32 i;

    s32 (*sys_info_create_funs[])(sys_info_procfs_t *) = {
        sys_info_proc_create_sys_info,              /* create /proc/sys_info */
        sys_info_proc_create_ddr_start,             /* create /proc/sys_info/app_reserved_ddr_start */
        sys_info_proc_create_ddr_size,              /* create /proc/sys_info/app_reserved_ddr_size */
        sys_info_proc_create_rsvmem_free_support,   /* create /proc/sys_info/rsvmem_free_support */
        sys_info_proc_create_datafs_flag,           /* create /proc/sys_info/datafs_flag */
        sys_info_proc_create_platform_id,           /* create /proc/sys_info/platform_id */
        sys_info_proc_create_board_id,              /* create /proc/sys_info/board_id */
        sys_info_proc_create_pcb_ver,               /* create /proc/sys_info/pcb_ver */
        sys_info_proc_create_boot_core_secure,      /* create /proc/sys_info/boot_core_secure */
    };

    for (i = 0; i < ARRAY_SIZE(sys_info_create_funs); i++) {
        ret = sys_info_create_funs[i](procfs);
        if (ret) {
            sys_info_proc_deinit();
            return ret;
        }
    }

    return 0;
}
#endif
