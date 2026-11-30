// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * dual boot startup information interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include "dboot_ker.h"

#include "sysctrl_csr_addr_define.h"
#include "sysctrl.h"
#include "dboot_usr_api.h"
#include "dfx_module_api.h"
#include "a5x_subsys.h"

static dboot_ctrl_s g_dboot_ctrl = { 0 };

/*****************************************************************************
 函 数 名  : dboot_get_boot_status
 功能描述  : 获取双boot驱动状态
 输入参数  : void
 输出参数  : u32 *boot_status: 返回双boot启动状态
 返 回 值  : 无
 修改历史      :
  1.日    期   : 2019年03月20日
    修改内容   : 修改函数名

*****************************************************************************/
static inline void dboot_get_boot_status(u32 *boot_status)
{
    sysctrl_reg_read(SYSCTRL_CSR_DBOOT_STATUS_REG_OFFSET_ADDR, boot_status);

    return;
}

/*****************************************************************************
 函 数 名  : dboot_get_rst_cnt
 功能描述  : 获取系统复位此处统计(BMC域，BMC非安全域，HOST域以及CHIP域)
 输入参数  : void
 输出参数  : u32 *bmc_rst_cnt: BMC域复位统计
             u32 *bmc_unsec_rst_cnt: BMC非安全域复位统计
             u32 *host_rst_cnt: HOST域复位统计
             u32 *chip_rst_cnt: CHIP域复位统计
 返 回 值  : 无
 修改历史      :
  1.日    期   : 2019年03月20日
    修改内容   : 修改函数名

*****************************************************************************/
static void dboot_get_rst_cnt(u32 *bmc_rst_cnt, u32 *bmc_unsec_rst_cnt, u32 *host_rst_cnt, u32 *chip_rst_cnt)
{
    u32 reg_val = 0;

    sysctrl_reg_read(SYSCTRL_CSR_BMC_RST_RECORD_OFFSET_ADDR, &reg_val);
    *bmc_rst_cnt = (reg_val & BMC_RESET_COUNT_MASK) >> BMC_RESET_COUNT_OFFSET;

    sysctrl_reg_read(SYSCTRL_CSR_BMC_UNSE_RST_RECORD_OFFSET_ADDR, &reg_val);
    *bmc_unsec_rst_cnt = (reg_val & BMC_UNSEC_RESET_COUNT_MASK) >> BMC_UNSEC_RESET_COUNT_OFFSET;

    sysctrl_reg_read(SYSCTRL_CSR_HS_RST_RECORD_OFFSET_ADDR, &reg_val);
    *host_rst_cnt = (reg_val & HOST_RESET_COUNT_MASK) >> HOST_RESET_COUNT_OFFSET;

    sysctrl_reg_read(SYSCTRL_CSR_INNER_CHIP_RST_RECORD_OFFSET_ADDR, &reg_val);
    *chip_rst_cnt = (reg_val & CHIP_RESET_COUNT_MASK) >> CHIP_RESET_COUNT_OFFSET;

    return;
}

static s32 dboot_get_boot_strap_info(void __user *strap_info)
{
    u_sysctl_strap_status strap_status = {0};
    dboot_strap_info_s info = {0};

    sysctrl_reg_read(SYSCTRL_CSR_STRAP_STATUS_REG_OFFSET_ADDR, &strap_status.val);

    info.jtag_mode = strap_status.bits_2.jtag_mode;
    info.emmc_boot_mode = strap_status.bits_2.emmc_boot_mode;
    info.boot_flash_freq_sel = strap_status.bits_2.boot_flash_freq_sel;
    info.sfc_addr_mode = strap_status.bits_2.sfc0_addr_mode;
    info.boot_size = strap_status.bits_2.boot_size;
    info.boot_dbios = strap_status.bits_2.boot_dbios;
    info.us_boot_core =  strap_status.bits_2.us_boot_core;
    info.boot_mode = strap_status.bits_2.boot_mode;
    if (copy_to_user(strap_info, &info, sizeof(dboot_strap_info_s))) {
        LOG(LOG_ERROR, "dboot get strap copy to user failed!");
        return -EFAULT;
    }

    return 0;
}

/* Check if it is guided by firmware. */
bool dboot_is_boot_core_secure(void)
{
    void *boot_core_node = NULL;
    u32 np_val = 0;
    s32 ret;

    /*
     * Hiboot will add "boot_core" and "boot_core_secure" device node to DTS.
     * here cann't get "boot_core" node if BMC system isn't guided by firmware
     * rather than A55 core.
     */
    boot_core_node = of_find_node_by_name(NULL, "boot_core");
    if (boot_core_node == NULL) {
        LOG(LOG_ERROR, "Get boot_core node failed!");
        return false;
    }

    ret = of_property_read_u32(boot_core_node, "boot_core_secure", &np_val);
    if (ret) {
        LOG(LOG_ERROR, "Read boot core failed, ret(%d)!", ret);
        of_node_put(boot_core_node);
        return false;
    }
    of_node_put(boot_core_node);

    return np_val ? true : false;
}
EXPORT_SYMBOL(dboot_is_boot_core_secure);

static s32 dboot_get_l0fw_ver(sec_fw_ver_s *ver)
{
    struct device_node *np = g_dboot_ctrl.np_l0fw_ver;
    const char *np_val = NULL;
    s32 ret;

    ret = of_property_read_string(np, "active", &np_val);
    if (ret) {
        LOG(LOG_ERROR, "Read l0fw active version failed");
        return ret;
    }
    (void)strncpy_s(ver->l0fw_active_ver, sizeof(ver->l0fw_active_ver), np_val, SECFW_VER_LEN - 1);

    ret = of_property_read_string(np, "gold", &np_val);
    if (ret) {
        LOG(LOG_ERROR, "Read l0fw gold version failed");
        return ret;
    }
    (void)strncpy_s(ver->l0fw_gold_ver, sizeof(ver->l0fw_gold_ver), np_val, SECFW_VER_LEN - 1);

    ret = of_property_read_string(np, "active_build_time", &np_val);
    if (ret) {
        LOG(LOG_ERROR, "Read l0fw active build time failed");
        return ret;
    }
    (void)strncpy_s(ver->l0fw_active_build_time, sizeof(ver->l0fw_active_build_time), np_val, SECFW_BUILD_TIME_LEN - 1);

    ret = of_property_read_string(np, "gold_build_time", &np_val);
    if (ret) {
        LOG(LOG_ERROR, "Read l0fw gold build time failed");
        return ret;
    }
    (void)strncpy_s(ver->l0fw_gold_build_time, sizeof(ver->l0fw_gold_build_time), np_val, SECFW_BUILD_TIME_LEN - 1);

    return 0;
}

static s32 dboot_get_l1fw_ver(sec_fw_ver_s *ver)
{
    struct device_node *np = g_dboot_ctrl.np_l1fw_ver;
    const char *np_val = NULL;
    s32 ret;

    ret = of_property_read_string(np, "active", &np_val);
    if (ret) {
        LOG(LOG_ERROR, "Read l1fw active version failed");
        return ret;
    }
    (void)strncpy_s(ver->l1fw_active_ver, sizeof(ver->l1fw_active_ver), np_val, SECFW_VER_LEN - 1);

    ret = of_property_read_string(np, "gold", &np_val);
    if (ret) {
        LOG(LOG_ERROR, "Read l1fw gold version failed");
        return ret;
    }
    (void)strncpy_s(ver->l1fw_gold_ver, sizeof(ver->l1fw_gold_ver), np_val, SECFW_VER_LEN - 1);

    ret = of_property_read_string(np, "active_build_time", &np_val);
    if (ret) {
        LOG(LOG_ERROR, "Read l1fw active build time failed");
        return ret;
    }
    (void)strncpy_s(ver->l1fw_active_build_time, sizeof(ver->l1fw_active_build_time), np_val, SECFW_BUILD_TIME_LEN - 1);

    ret = of_property_read_string(np, "gold_build_time", &np_val);
    if (ret) {
        LOG(LOG_ERROR, "Read l1fw gold build time failed");
        return ret;
    }
    (void)strncpy_s(ver->l1fw_gold_build_time, sizeof(ver->l1fw_gold_build_time), np_val, SECFW_BUILD_TIME_LEN - 1);

    return 0;
}

static s32 dboot_get_sec_fw_ver(void __user *sec_ver)
{
    sec_fw_ver_s ver = { 0 };
    s32 ret;

    if (dboot_is_boot_core_secure()) {
        ret = dboot_get_l0fw_ver(&ver);
        if (ret) {
            LOG(LOG_ERROR, "Get l0 version failed");
            return ret;
        }

        ret = dboot_get_l1fw_ver(&ver);
        if (ret) {
            LOG(LOG_ERROR, "Get l1 version failed");
            return ret;
        }
    } else {
        LOG(LOG_WARN, "Boot from service core, scfw version not support!");
    }

    if (copy_to_user(sec_ver, &ver, sizeof(sec_fw_ver_s))) {
        LOG(LOG_ERROR, "Copy scfw version failed");
        return -EFAULT;
    }

    return 0;
}

static s32 dboot_get_bootloader_name(struct device_node *np, char **bootloader_name)
{
    const char *bootloader;
    s32 ret = of_property_read_string(np, "bootloader", &bootloader);
    if (ret == 0) {
        /* 属性存在，校验值是否合法 */
        if (strcmp(bootloader, "uboot") == 0) {
            *bootloader_name = "uboot";
            return 0;
        }
        /* 属性存在但值无法识别，返回错误 */
        return -EINVAL;
    }

    /* 属性不存在，默认使用 HiBoot */
    *bootloader_name = "HiBoot";
    return 0;
}

static s32 dboot_read_version_property(struct device_node *np,
                                       const char *prop_name,
                                       char *dest,
                                       size_t dest_size)
{
    const char *np_val;
    s32 ret = of_property_read_string(np, prop_name, &np_val);
    if (!ret) {
        (void)strncpy_s(dest, dest_size, np_val, dest_size - 1);
    }
    return ret;
}

static void dboot_print_version_info(const char *bootloader_name,
                                     const uboot_ver *ver_info)
{
    LOG(LOG_PRINT, "%s0 Version: %s Built: %s",
        bootloader_name,
        ver_info->uboot0_ver,
        ver_info->uboot0_build_time);
    LOG(LOG_PRINT, "%s1 Version: %s Built: %s",
        bootloader_name,
        ver_info->uboot1_ver,
        ver_info->uboot1_build_time);
}

static s32 dboot_copy_version_info(unsigned long arg, const uboot_ver *ver_info)
{
    if (copy_to_user((void __user *)(uintptr_t)arg, ver_info, sizeof(*ver_info))) {
        LOG(LOG_ERROR, "Get %s version copy to user failed", "HiBoot");
        return -EFAULT;
    }
    return 0;
}

/*****************************************************************************
 函 数 名  : dboot_get_hiboot_ver
 功能描述  : 获取mtd0和mtd2，即hiboot0及hiboot1的版本号.
 输入参数  : unsigned long arg: 数据拷贝地址.
           unsigned s8 print: 仅做打印, 不拷贝数据.
 输出参数  : 无
 返 回 值  : static s32

 修改历史      :
  1.日    期   : 2014年3月4日
    修改内容   : 新生成函数

*****************************************************************************/
static s32 dboot_get_hiboot_ver(unsigned long arg, u8 print)
{
    struct device_node *np = g_dboot_ctrl.np_hiboot_ver;
    uboot_ver ver_info = {};
    char *bootloader_name = "HiBoot";  // 默认名称
    s32 ret;

    if (!np) {
        LOG(LOG_ERROR, "no device node for np_hiboot_ver");
        return -ENODEV;
    }

    // 1. 获取启动器名称
    ret = dboot_get_bootloader_name(np, &bootloader_name);
    if (ret) {
        LOG(LOG_ERROR, "Read bootloader name failed");
        return ret;
    }

    // 2. 读取所有版本属性
    ret = dboot_read_version_property(np, "active", ver_info.uboot0_ver, sizeof(ver_info.uboot0_ver));
    if (ret) {
        LOG(LOG_ERROR, "Read %s active version failed", bootloader_name);
        return ret;
    }

    ret = dboot_read_version_property(np, "active_build_time",
                                      ver_info.uboot0_build_time,
                                      sizeof(ver_info.uboot0_build_time));
    if (ret) {
        LOG(LOG_ERROR, "Read %s active build time failed", bootloader_name);
        return ret;
    }

    ret = dboot_read_version_property(np, "gold",
                                      ver_info.uboot1_ver,
                                      sizeof(ver_info.uboot1_ver));
    if (ret) {
        LOG(LOG_ERROR, "Read %s gold version failed", bootloader_name);
        return ret;
    }

    ret = dboot_read_version_property(np, "gold_build_time",
                                      ver_info.uboot1_build_time,
                                      sizeof(ver_info.uboot1_build_time));
    if (ret) {
        LOG(LOG_ERROR, "Read %s gold build time failed", bootloader_name);
        return ret;
    }

    // 3. 执行打印或拷贝
    if (print) {
        dboot_print_version_info(bootloader_name, &ver_info);
    } else if (arg) {
        return dboot_copy_version_info(arg, &ver_info);
    }

    return 0;
}

static s32 dboot_get_boot_cfg_regs(unsigned long arg)
{
    boot_cfg_regs_info_s regs_info = {0};

    /* 获取管脚映射寄存器 */
    sysctrl_reg_read(SYSCTRL_CSR_INITIAL_INF_REG_OFFSET_ADDR, &regs_info.initial_inf);
    sysctrl_reg_read(SYSCTRL_CSR_INITIAL_INF_REG2_OFFSET_ADDR, &regs_info.initial_inf2);
    sysctrl_reg_read(SYSCTRL_CSR_INITIAL_INF_REG3_OFFSET_ADDR, &regs_info.initial_inf3);
    sysctrl_reg_read(SYSCTRL_CSR_STRAP_STATUS_REG_OFFSET_ADDR, &regs_info.strap_status);

    if (copy_to_user((void __user *)(uintptr_t)arg, &regs_info, sizeof(regs_info))) {
        LOG(LOG_ERROR, "Get boot config regs copy to user failed");
        return -EFAULT;
    }

    return 0;
}

static s32 dboot_get_info(void __user *info)
{
    dboot_info_s dboot_info = {};
    u32 dboot_status = 0;

    dboot_get_boot_status(&dboot_status);

    dboot_info.cur_no = dboot_status & 0x1; /* 获取当前boot启动区域 */
    dboot_info.boot0_cnt = (dboot_status >> BOOT_CNT0_SHIFT) & GET_BOOT_CNT_OPS;
    dboot_info.boot1_cnt = (dboot_status >> BOOT_CNT1_SHIFT) & GET_BOOT_CNT_OPS;
    if (copy_to_user(info, &dboot_info, sizeof(dboot_info))) {
        LOG(LOG_ERROR, "Get dboot info copy to user failed");
        return -EFAULT;
    }

    return 0;
}

/*****************************************************************************
 函 数 名  : dboot_open
 功能描述  : 挂给io层的copen钩子
 输入参数  : struct inode *pnode: dboot设备inode描述符指针
           struct file *pfile: dboot设备file指针
 输出参数  : 无
 返 回 值  : s32

 修改历史      :
  1.日    期   : 2013年6月27日
    修改内容   : 新生成函数

*****************************************************************************/
static s32 dboot_open(struct inode *pnode, struct file *pfile)
{
    if (g_dboot_ctrl.cdev != NULL) {
        pfile->private_data = g_dboot_ctrl.cdev;
    }

    return 0;
}

/*****************************************************************************
 函 数 名  : dboot_release
 功能描述  : 挂给io层的close钩子
 输入参数  : struct inode *pnode: dboot设备inode描述符指针
           struct file *pfile: dboot设备file指针
 输出参数  : 无
 返 回 值  : s32

 修改历史      :
  1.日    期   : 2013年6月27日
    修改内容   : 新生成函数

*****************************************************************************/
static s32 dboot_release(struct inode *pnode, struct file *pfile)
{
    pfile->private_data = NULL;
    return 0;
}

/*****************************************************************************
 函 数 名  : dboot_ioctl
 功能描述  : 挂给io层的ioctl钩子
 输入参数  : struct inode *pnode: dboot设备inode描述符指针
           struct file *pfile: dboot设备file指针
           u32 cmd： ioctl命令号
           unsigned long arg：ioctl参数
 输出参数  : 无
 返 回 值  : static s32

 修改历史      :
  1.日    期   : 2013年6月27日
    修改内容   : 新生成函数

*****************************************************************************/
static long dboot_ioctl(struct file *filp, u32 cmd, unsigned long arg)
{
    s32 ret;

    ret = down_interruptible(&g_dboot_ctrl.sema);
    if (ret) {
        LOG(LOG_ERROR, "call down_interruptible error!");
        return ret;
    }

    switch (cmd) {
        case DBOOT_CMD_GET_INFO:
            ret = dboot_get_info((void *)(uintptr_t)arg);
            break;

        case DBOOT_CMD_VER_INFO:
            ret = dboot_get_hiboot_ver(arg, 0);
            break;

        case DBOOT_GET_STRAP_STATUS:
            ret = dboot_get_boot_strap_info((void *)(uintptr_t)arg);
            break;

        case DBOOT_GET_SEC_FW_VER:
            ret = dboot_get_sec_fw_ver((void *)(uintptr_t)arg);
            break;

        case DBOOT_GET_BOOT_CFG_REG:
            ret = dboot_get_boot_cfg_regs(arg);
            break;

        default:
            ret = -EINVAL;
            LOG(LOG_ERROR, "dboot ioctl invalid cmd(0x%x)!", cmd);
            break;
    }

    up(&g_dboot_ctrl.sema);

    return ret;
}

static void dboot_version_np_deinit(void)
{
    if (g_dboot_ctrl.np_l0fw_ver) {
        of_node_put(g_dboot_ctrl.np_l0fw_ver);
        g_dboot_ctrl.np_l0fw_ver = NULL;
    }

    if (g_dboot_ctrl.np_l1fw_ver) {
        of_node_put(g_dboot_ctrl.np_l1fw_ver);
        g_dboot_ctrl.np_l1fw_ver = NULL;
    }

    if (g_dboot_ctrl.np_hiboot_ver) {
        of_node_put(g_dboot_ctrl.np_hiboot_ver);
        g_dboot_ctrl.np_hiboot_ver = NULL;
    }

    return;
}

const struct file_operations g_dboot_fops = {
    .owner = THIS_MODULE,
    .open = dboot_open,
    .release = dboot_release,
    .unlocked_ioctl = dboot_ioctl,
};

/*****************************************************************************
 函 数 名  : dboot_exit
 功能描述  : 双boot驱动退出
 输入参数  : void
 输出参数  : 无
 返 回 值  : void __exit

 修改历史      :
  1.日    期   : 2013年6月27日
    修改内容   : 新生成函数

*****************************************************************************/
static void __exit dboot_exit(void)
{
    /* 字符设备清除 */
    if (g_dboot_ctrl.cdev) {
        comm_cleanup_dev(g_dboot_ctrl.cdev);
    }

    dfx_dump_unregister(DFX_DUMP_IDX_A5X_SUBSYS);
    dfx_dump_unregister(DFX_DUMP_IDX_DBOOT);

    dboot_version_np_deinit();

    if (g_dboot_ctrl.cdev) {
        kfree(g_dboot_ctrl.cdev);
        g_dboot_ctrl.cdev = NULL;
    }

    return;
}

static s32 dboot_version_np_init(void)
{
    if (dboot_is_boot_core_secure()) {
        /* Get hiboot version device node */
        g_dboot_ctrl.np_l0fw_ver = of_find_node_by_name(NULL, "l0fw_ver");
        if (g_dboot_ctrl.np_l0fw_ver == NULL) {
            LOG(LOG_ERROR, "Get l0fw device node failed");
            goto err_exit;
        }

        /* Get l0&l1 version device node */
        g_dboot_ctrl.np_l1fw_ver = of_find_node_by_name(NULL, "l1fw_ver");
        if (g_dboot_ctrl.np_l1fw_ver == NULL) {
            LOG(LOG_ERROR, "Get l1fw device node failed");
            /* node会统一释放 */
            goto err_exit;
        }
    }

    /* Get hiboot version device node */
    g_dboot_ctrl.np_hiboot_ver = of_find_node_by_name(NULL, "hiboot_ver");
    if (g_dboot_ctrl.np_hiboot_ver == NULL) {
        LOG(LOG_ERROR, "Get hiboot device node failed");
        goto err_exit;
    }

    return 0;

err_exit:
    dboot_version_np_deinit();

    return -ENODEV;
}
/*****************************************************************************
 函 数 名  : dboot_probe
 功能描述  : dboot_probe子接口
 输入参数  : void
 输出参数  : 无
 返 回 值  : s32

 修改历史      :
  1.日    期   : 2020年6月5日
    修改内容   : 新生成函数

*****************************************************************************/
static s32 dboot_probe_info(void)
{
    u32 bmc_unsec_rst_cnt = 0;
    u32 host_rst_cnt = 0;
    u32 chip_rst_cnt = 0;
    u32 bmc_rst_cnt = 0;
    u32 val = 0;
    s32 ret;

    dboot_get_boot_status(&val);
    g_dboot_ctrl.boot_area = (val & 0x1);
    LOG(LOG_PRINT, "boot from hiboot %u", g_dboot_ctrl.boot_area);

    dboot_get_rst_cnt(&bmc_rst_cnt, &bmc_unsec_rst_cnt, &host_rst_cnt, &chip_rst_cnt);
    LOG(LOG_PRINT, "BMC reset count: %u", bmc_rst_cnt);
    LOG(LOG_PRINT, "BMC unsec reset count: %u", bmc_unsec_rst_cnt);
    LOG(LOG_PRINT, "HOST reset count: %u", host_rst_cnt);
    LOG(LOG_PRINT, "CHIP reset count: %u", chip_rst_cnt);

    ret = dboot_get_hiboot_ver(0, 0);
    if (ret) {
        LOG(LOG_ERROR, "Get hiboot version failed, ret(%d)!", ret);
        return ret;
    }

    return 0;
}

/*****************************************************************************
 函 数 名  : dboot_probe
 功能描述  : 双boot驱动入口函数
 输入参数  : void
 输出参数  : 无
 返 回 值  : s32 __init

 修改历史      :
  1.日    期   : 2013年6月27日
    修改内容   : 新生成函数

*****************************************************************************/
static s32 __init dboot_probe(void)
{
    s32 ret;

    LOG(LOG_PRINT, "dboot probe start.");

    sema_init(&g_dboot_ctrl.sema, 1);

    g_dboot_ctrl.cdev = (cdev_st *)kzalloc(sizeof(cdev_st), GFP_KERNEL);
    if (!g_dboot_ctrl.cdev) {
        LOG(LOG_ERROR, "dboot dev kmalloc cdev failed!");
        return -ENOMEM;
    }

    ret = dboot_version_np_init();
    if (ret) {
        LOG(LOG_ERROR, "dboot dboot_init_ver_np failed, ret(%d)!", ret);
        goto err_version_np_init;
    }

    ret = dboot_probe_info();
    if (ret) {
        LOG(LOG_ERROR, "dboot dboot_probe_info failed, ret(%d)!", ret);
        goto err_probe_info;
    }

    ret = dfx_dump_register("dboot", DFX_DUMP_IDX_DBOOT, dboot_boot_info_dump, NULL);
    if (ret) {
        LOG(LOG_ERROR, "dboot boot info dfx dump register failed, ret(%d)!", ret);
        goto err_register_dboot_dump;
    }

    ret = dfx_dump_register("a5x_subsys", DFX_DUMP_IDX_A5X_SUBSYS, a5x_subsys_ras_dump, NULL);
    if (ret) {
        LOG(LOG_ERROR, "dboot dfx_dump_register failed, ret(%d)!", ret);
        goto err_register_a5x_dump;
    }

    ret = comm_init_dev(g_dboot_ctrl.cdev, &g_dboot_fops, "dboot");
    if (ret) {
        LOG(LOG_ERROR, "dboot comm_init_dev failed, ret(%d)!", ret);
        goto err_comm_init_dev;
    }

    LOG(LOG_PRINT, "dboot init ok!");

    return 0;

err_comm_init_dev:
    dfx_dump_unregister(DFX_DUMP_IDX_A5X_SUBSYS);

err_register_a5x_dump:
    dfx_dump_unregister(DFX_DUMP_IDX_DBOOT);
err_register_dboot_dump:
err_probe_info:
    dboot_version_np_deinit();

err_version_np_init:
    kfree(g_dboot_ctrl.cdev);
    g_dboot_ctrl.cdev = NULL;

    return ret;
}

MODULE_LICENSE("GPL v2");
MODULE_AUTHOR("HiSilicon Tech. Co., Ltd.");
MODULE_DESCRIPTION("dual boot startup information interface");
module_init(dboot_probe);
module_exit(dboot_exit);
