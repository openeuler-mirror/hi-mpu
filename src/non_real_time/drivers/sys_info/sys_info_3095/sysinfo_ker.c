// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * external system interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include "sysctrl_csr_addr_define.h"
#include "sysctrl_csr_c_union_define.h"
#include "sys_info_usr_api.h"
#include "comm_knl_api.h"
#include "host_subsys.h"
#include "hp_subsys.h"
#include "board_info.h"
#include "bdinfo.h"
#include "version.h"
#include "sysctrl.h"
#include "sysinfo_cpll.h"
#include "sysinfo_tsensor.h"
#include "sysinfo_dcip.h"
#include "sysinfo_procfs.h"
#include "sysinfo_serdes1.h"
#include "sysinfo_system.h"
#include "sysinfo_ker.h"

static sys_info_dev_t g_sys_info_dev = { 0 };

sys_info_dev_t *sysinfo_get_dev(void)
{
    return &g_sys_info_dev;
}

static s32 sys_info_open(struct inode *pnode, struct file *pfile)
{
    if (g_sys_info_dev.cdev != NULL) {
        pfile->private_data = &g_sys_info_dev;
    }

    return 0;
}

static s32 sys_info_release(struct inode *pnode, struct file *pfile)
{
    return 0;
}

sysinfo_ioctl_func_table_s g_sysinfo_ioctls[] = {
    { .cmd = SYS_INFO_GET_CHIP_TEMP,             .func = sys_info_cmd_get_temp,                 },
    { .cmd = SYS_INFO_GET_DDR_TEST_RET,          .func = sys_info_cmd_get_ddr_test_ret,         },
    { .cmd = SYS_INFO_SET_VGA_DAC_CONFIG,        .func = sys_info_cmd_set_vga_config,           },

    { .cmd = SYS_INFO_GET_RESET_TYPE,            .func = sys_info_cmd_get_reset_type,           },
    { .cmd = SYS_INFO_GET_UNSC_BMC_RESET_TYPE,   .func = sys_info_cmd_get_reset_type,           },
    { .cmd = SYS_INFO_GET_BMC_RESET_TYPE,        .func = sys_info_cmd_get_reset_type,           },
    { .cmd = SYS_INFO_GET_CHIP_RESET_TYPE,       .func = sys_info_cmd_get_reset_type,           },
    { .cmd = SYS_INFO_GET_HOST_RESET_TYPE,       .func = sys_info_cmd_get_reset_type,           },
    { .cmd = SYS_INFO_GET_HOST1_RESET_TYPE,      .func = sys_info_cmd_get_reset_type,           },

    { .cmd = SYS_INFO_GET_SYSTEM_JIFFIES,        .func = sys_info_cmd_get_system_jiffies,       },
    { .cmd = SYS_INFO_GET_VERSION,               .func = sys_info_cmd_get_version,              },
    { .cmd = SYS_INFO_GET_BOARD_CFG_INFO,        .func = sys_info_cmd_get_board_cfg_info,       },

    { .cmd = SYS_INFO_GET_STARTUP_TIMES,         .func = sys_info_cmd_get_tartup_time,          },
    { .cmd = SYS_INFO_CLEAN_STARTUP_TIMES,       .func = sys_info_cmd_clean_tartup_time,        },

    { .cmd = SYS_INFO_SET_PCIE,                  .func = sys_info_cmd_set_misc_pf_off,          },
    { .cmd = SYS_INFO_GET_PCIE_DDR,             .func = sys_info_cmd_get_pcie0_ddr,            },
    { .cmd = SYS_INFO_GET_PCIE1_DDR,             .func = sys_info_cmd_get_pcie1_ddr,            },

    { .cmd = SYS_INFO_GET_SYSTEM_TYPE,           .func = sys_info_cmd_get_system_type,          },
    { .cmd = SYS_INFO_GET_PRODUCT_TYPE,          .func = sys_info_cmd_get_product_type,         },

    { .cmd = SYS_INFO_GET_APP_RESERVED_DDR,      .func = sys_info_cmd_get_app_reserved_ddr,     },
    { .cmd = SYS_INFO_GET_RSVMEM_FREE_SUPPORT,   .func = sys_info_cmd_get_rsvmem_free_support,  },

    { .cmd = SYS_INFO_GET_CHIP_VERSION,          .func = sys_info_cmd_get_chip_version,         },

    { .cmd = SYS_INFO_CPLL_FREQ_QUERY,           .func = sysinfo_cpll_frequency_handle,                 },
    { .cmd = SYS_INFO_CPLL_FREQ_CONFIG,          .func = sysinfo_cpll_frequency_handle,                 },
};

static long sys_info_ioctl(struct file *pfile, u32 cmd, unsigned long arg)
{
    s32 ret;
    u32 i;

    if (comm_ioc_parm_check(cmd, (void __user *)(uintptr_t)arg, SYS_INFO_IOC_MAGIC, SYS_INFO_CMD_MAXNR)) {
        LOG(LOG_ERROR, "sysinfo cmd(0x%x) ioc parm check failed!", cmd);
        return -EFAULT;
    }

    for (i = 0; i < ARRAY_SIZE(g_sysinfo_ioctls); i++) {
        if (cmd == g_sysinfo_ioctls[i].cmd) {
            break;
        }
    }

    if (i == ARRAY_SIZE(g_sysinfo_ioctls)) {
        LOG(LOG_ERROR, "sysinfo cmd(0x%x) not support!\n", _IOC_NR(cmd));
        return -EINVAL;
    }

    ret = g_sysinfo_ioctls[i].func(cmd, arg);
    if (ret) {
        LOG(LOG_ERROR, "sysinfo exec cmd(0x%x) failed, ret(%d)!", _IOC_NR(cmd), ret);
        return ret;
    }

    return 0;
}

static const struct file_operations g_sys_info_fops = {
    .owner = THIS_MODULE,
    .open = sys_info_open,
    .release = sys_info_release,
    .unlocked_ioctl = sys_info_ioctl
};

static void __exit sys_info_remove(void)
{
    /* 字符设备清除 */
    if (g_sys_info_dev.cdev) {
        comm_cleanup_dev(g_sys_info_dev.cdev);
    }

#ifdef CONFIG_PROC_FS
    sys_info_proc_deinit();
#endif

    if (g_sys_info_dev.cdev) {
        kfree(g_sys_info_dev.cdev);
        g_sys_info_dev.cdev = NULL;
    }

    if (g_sys_info_dev.misc_info) {
        iounmap((void __iomem *)g_sys_info_dev.misc_info);
        g_sys_info_dev.misc_info = NULL;
    }

    LOG(LOG_PRINT, "sysinfo deinit ok!");

    return;
}

static s32 __init sys_info_probe(void)
{
    s32 ret;

    ret = sys_info_init_board_info();
    if (ret) {
        LOG(LOG_ERROR, "sysinfo init board info failed, ret:%d!", ret);
        return -EFAULT;
    }

    g_sys_info_dev.cdev_name = DEV_SYS_INFO_NAME_KER;
    g_sys_info_dev.cdev = (cdev_st *)kzalloc(sizeof(cdev_st), GFP_KERNEL);
    if (!g_sys_info_dev.cdev) {
        LOG(LOG_ERROR, "sysinfo kzalloc dev failed!");
        ret = -ENOMEM;
        goto err_cdev_alloc;
    }

    cpll_config_res_init();
    sys_info_tsensor_res_init();

    /* 开启tsensor使能 */
    sys_info_enable_tsensor();

#ifdef CONFIG_PROC_FS
    ret = sys_info_proc_init();
    if (ret) {
        LOG(LOG_ERROR, "sysinfo proc init failed, ret:%d!", ret);
        goto err_proc_fs;
    }
#endif

    ret = comm_init_dev(g_sys_info_dev.cdev, &g_sys_info_fops, g_sys_info_dev.cdev_name);
    if (ret) {
        LOG(LOG_ERROR, "sysinfo comm_init_dev failed, ret:%d!", ret);
        goto err_comm_init;
    }

    LOG(LOG_PRINT, "sysinfo init ok!");

    return 0;

err_comm_init:
#ifdef CONFIG_PROC_FS
    sys_info_proc_deinit();
#endif

err_proc_fs:
    kfree(g_sys_info_dev.cdev);
    g_sys_info_dev.cdev = NULL;

err_cdev_alloc:
    iounmap((void __iomem *)g_sys_info_dev.misc_info);
    g_sys_info_dev.misc_info = NULL;

    return ret;
}

MODULE_LICENSE("GPL");
module_init(sys_info_probe);
module_exit(sys_info_remove);

