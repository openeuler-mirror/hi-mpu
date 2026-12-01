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
#include "ddr_memmap.h"
#include "host_subsys.h"
#include "hp_subsys.h"
#include "board_info.h"
#include "bdinfo.h"
#include "version.h"
#include "sysctrl.h"
#include "sysinfo_ker.h"
#include "disp_subsys_csr_addr_define.h"
#include "disp_subsys.h"
#include "ddr_memmap.h"
#include "sysinfo_system.h"

s32 sys_info_get_system_type(u32 *type)
{
    sys_info_dev_t *sysinfo_dev = sysinfo_get_dev();

    if (!type) {
        return -EINVAL;
    }

    *type = sysinfo_dev->system_type;

    return 0;
}
EXPORT_SYMBOL(sys_info_get_system_type);

s32 sys_info_get_edma_ddr_info(mem_info_s *info)
{
    if (!info) {
        return -EINVAL;
    }

    info->start = DDR_HOST0_EDMA_ADDR;
    info->size = DDR_HOST0_EDMA_SIZE;

    return 0;
}
EXPORT_SYMBOL(sys_info_get_edma_ddr_info);


static s32 sys_info_get_unsec_rst_type(s32 *reset_type)
{
    u_bmc_unse_rst_record bmc_unse_rst_record = { 0 };

    sysctrl_reg_read(SYSCTRL_CSR_BMC_UNSE_RST_RECORD_OFFSET_ADDR, &bmc_unse_rst_record.val);

    switch (bmc_unse_rst_record.bits.last_bmc_unse_rst_src) {
        case 0x0:
            *reset_type = RST_TYPE_NO_RST;
            break;

        case 0x1:
            *reset_type = RST_TYPE_SOFTWARE_RST;
            break;

        case 0x2:
            *reset_type = RST_TYPE_WDT_RST;
            break;

        case 0x3:
            *reset_type = RST_TYPE_PAD_RST;
            break;

        default:
            *reset_type = 0xff;
            return -EFAULT;
    }

    return 0;
}

static s32 sys_info_get_bmc_rst_type(s32 *reset_type)
{
    u_bmc_rst_record bmc_rst_record = { 0 };

    sysctrl_reg_read(SYSCTRL_CSR_BMC_RST_RECORD_OFFSET_ADDR, &bmc_rst_record.val);

    switch (bmc_rst_record.bits.last_bmc_rst_src) {
        case 0x0:
            *reset_type = RST_TYPE_NO_RST;
            break;

        case 0x1:
            *reset_type = RST_TYPE_SOFTWARE_RST;
            break;

        case 0x2:
            *reset_type = RST_TYPE_WDT_RST;
            break;

        case 0x3:
            *reset_type = RST_TYPE_PAD_RST;
            break;

        case 0x4:
            *reset_type = RST_TYPE_EMPTY_TIMEOUT_RST;
            break;

        default:
            *reset_type = 0xff;
            return -EFAULT;
    }

    return 0;
}

static s32 sys_info_get_bmc_integrate_rst_type(s32 *reset_type)
{
    s32 ret;

    ret = sys_info_get_bmc_rst_type(reset_type);
    if (ret) {
        LOG(LOG_ERROR, "sysinfo get bmc integrate reset type failed(%d)", ret);
        return ret;
    }

    /* 默认是返回整BMC复位原因，但如果整BMC复位原因没有记录（上电后没有发生过整BMC复位），则返回非安全BMC复位原因 */
    if (*reset_type == 0) {
        return sys_info_get_unsec_rst_type(reset_type);
    }

    return 0;
}

static s32 sys_info_get_host_rst_type(u32 cmd, s32 *reset_type)
{
    u_hs_rst_record hs_rst_record = { 0 };
    u32 rst_reg = SYSCTRL_CSR_HS_RST_RECORD_OFFSET_ADDR;

    if (cmd == SYS_INFO_GET_HOST1_RESET_TYPE) {
        rst_reg = SYSCTRL_CSR_HS1_RST_RECORD_OFFSET_ADDR;
    }

    sysctrl_reg_read(rst_reg, &hs_rst_record.val);

    switch (hs_rst_record.bits.last_hs_rst_src) {
        case 0x0:
            *reset_type = RST_TYPE_NO_RST;
            break;

        case 0x1:
            *reset_type = RST_TYPE_SOFTWARE_RST;
            break;

        case 0x2:
            *reset_type = RST_TYPE_PAD_RST;
            break;

        default:
            *reset_type = 0xff;
            return -EFAULT;
    }

    return 0;
}

static s32 sys_info_get_chip_rst_type(s32 *reset_type)
{
    u_inner_chip_rst_record chip_rst_record = { 0 };

    sysctrl_reg_read(SYSCTRL_CSR_INNER_CHIP_RST_RECORD_OFFSET_ADDR, &chip_rst_record.val);

    switch (chip_rst_record.bits.last_in_chip_rst_src) {
        case 0x0:
            *reset_type = RST_TYPE_NO_RST;
            break;

        case 0x1:
            *reset_type = RST_TYPE_SOFTWARE_RST;
            break;

        case 0x2:
            *reset_type = RST_TYPE_WDT_RST;
            break;

        case 0x3:
            *reset_type = RST_TYPE_EMPTY_TIMEOUT_RST;
            break;

        case 0x4:
            *reset_type = RST_TYPE_PAD_RST;
            break;

        default:
            *reset_type = 0xff;
            return -EFAULT;
    }

    return 0;
}

s32 sys_info_init_board_info(void)
{
    sys_info_dev_t *sysinfo_dev = sysinfo_get_dev();

    sysinfo_dev->system_type = bdinfo_get_system_type();
    sysinfo_dev->rsv_ddr_addr.start = DDR_RSVD_ADDR;
    sysinfo_dev->rsv_ddr_addr.size = DDR_RSVMEM_SIZE;
    sysinfo_dev->pcie0_ddr_addr.start = DDR_PCIE_BOX_ADDR;
    sysinfo_dev->pcie0_ddr_addr.size = DDR_PCIE_BOX_SIZE;
    sysinfo_dev->pcie1_ddr_addr.start = DDR_PCIE_BOX1_ADDR;
    sysinfo_dev->pcie1_ddr_addr.size = DDR_PCIE_BOX1_SIZE;

    sysinfo_dev->pme_ddr_addr.start = DDR_PME_ADDR;
    sysinfo_dev->pme_ddr_addr.size = DDR_PME_SIZE;

    sysinfo_dev->misc_info = ioremap(DDR_DRIVER_RSVD_PART1_ADDR, DDR_DRIVER_RSVD_PART1_SIZE);
    if (!sysinfo_dev->misc_info) {
        LOG(LOG_ERROR, "Mapping system misc info memory failed.");
        return -EIO;
    }

    /* rsvmem_release_flag标志显示 */
    if (sysinfo_dev->misc_info->rsvmem_release_flag == RSVMEM_RELEASE_FLAG_MAGIC) {
        sysinfo_dev->rsvmem_release_flag = 1;
    } else {
        sysinfo_dev->rsvmem_release_flag = 0;
    }
    sysinfo_dev->misc_info->rsvmem_release_flag = 0;

    /* datafs_reset_flag标志显示 */
    if (sysinfo_dev->misc_info->datafs_reset_flag == DATAFS_RESET_FLAG_MAGIC) {
        sysinfo_dev->datafs_reset_flag = 1;
    } else {
        sysinfo_dev->datafs_reset_flag = 0;
    }
    sysinfo_dev->misc_info->datafs_reset_flag = 0;

    return 0;
}

static void sys_info_get_board_cfg_info(u32 *board_cfg_info)
{
    board_info_s board_info = {};
    boot_cfg_info_s boot_cfg_info;

    boot_cfg_info.val = bdinfo_get_boot_cfg_info();

    board_info.bits.pcb_ver = boot_cfg_info.v2_bits.pcb_ver;
    board_info.bits.board_id = boot_cfg_info.v2_bits.board_id;
    board_info.bits.ddr_size = boot_cfg_info.v2_bits.ddr_size;
    board_info.bits.ddr_bits = boot_cfg_info.v2_bits.ddr_bits;
    board_info.bits.debug_gmac = boot_cfg_info.v2_bits.debug_gmac;
    board_info.bits.system_type = boot_cfg_info.v2_bits.system_type;
    board_info.bits.ddr_ecc = boot_cfg_info.v2_bits.ddr_ecc;
    board_info.bits.is_espi = boot_cfg_info.v2_bits.is_espi;
    board_info.bits.platform_id = boot_cfg_info.v2_bits.platform_id;

    *board_cfg_info = board_info.val;

    return;
}

static s32 sys_info_set_vga_dac(u32 flag)
{
    if ((flag != VGA_DAC_OFF) && (flag != VGA_DAC_ON)) {
        LOG(LOG_ERROR, "sysinfo param(%u) is invalid!", flag);
        return -EINVAL;
    }

    disp_subsys_reg_read_write(DISP_SUBSYS_CSR_VDAC_CTRL2, SC_DAC_EN_MASK, flag ? SC_DAC_EN_MASK : 0);
    return 0;
}

s32 sys_info_cmd_get_reset_type(u32 cmd, unsigned long arg)
{
    s32 ret;
    s32 reset_type = 0;  /* 保存CPU的复位类型(0,上电复位；1，外部按键或外部看门狗复位；2，内部看门狗复位) */

    switch (cmd) {
        case SYS_INFO_GET_RESET_TYPE:
            ret = sys_info_get_bmc_integrate_rst_type(&reset_type);
            break;

        case SYS_INFO_GET_UNSC_BMC_RESET_TYPE:
            ret = sys_info_get_unsec_rst_type(&reset_type);
            break;

        case SYS_INFO_GET_BMC_RESET_TYPE:
            ret = sys_info_get_bmc_rst_type(&reset_type);
            break;

        case SYS_INFO_GET_CHIP_RESET_TYPE:
            ret = sys_info_get_chip_rst_type(&reset_type);
            break;

        case SYS_INFO_GET_HOST_RESET_TYPE:
        case SYS_INFO_GET_HOST1_RESET_TYPE:
            ret = sys_info_get_host_rst_type(cmd, &reset_type);
            break;

        default:
            ret = -EINVAL;
    }

    if (ret) {
        LOG(LOG_ERROR, "sysinfo get reset type failed, ret(%d), cmd(%u)", ret, _IOC_NR(cmd));
        return ret;
    }

    if (copy_to_user((void *)(uintptr_t)arg, &reset_type, sizeof(reset_type))) {
        LOG(LOG_ERROR, "sysinfo get reset type copy to user failed, cmd(%u)", _IOC_NR(cmd));
        return -EFAULT;
    }

    return 0;
}

s32 sys_info_cmd_get_tartup_time(u32 cmd, unsigned long arg)
{
    sys_info_dev_t *sysinfo_dev = sysinfo_get_dev();
    u32 sys_startup_times = sysinfo_dev->misc_info->startup_times;

    if (copy_to_user((void *)(uintptr_t)arg, &sys_startup_times, sizeof(sys_startup_times))) {
        LOG(LOG_ERROR, "sysinfo get startup times copy to user failed!");
        return -EFAULT;
    }

    return 0;
}

s32 sys_info_cmd_clean_tartup_time(u32 cmd, unsigned long arg)
{
    sys_info_dev_t *sysinfo_dev = sysinfo_get_dev();

    sysinfo_dev->misc_info->startup_times = 0;

    return 0;
}

s32 sys_info_cmd_get_system_type(u32 cmd, unsigned long arg)
{
    sys_info_dev_t *sysinfo_dev = sysinfo_get_dev();

    if (copy_to_user((void __user *)(uintptr_t)arg, &sysinfo_dev->system_type, sizeof(u32))) {
        LOG(LOG_ERROR, "sysinfo get system type copy to user failed!");
        return -EFAULT;
    }

    return 0;
}

s32 sys_info_cmd_get_product_type(u32 cmd, unsigned long arg)
{
    u32 product_type = V5_PRODUCT;

    if (copy_to_user((void *)(uintptr_t)arg, &product_type, sizeof(product_type))) {
        LOG(LOG_ERROR, "sysinfo get product type copy to user failed!");
        return -EFAULT;
    }

    return 0;
}

s32 sys_info_cmd_get_system_jiffies(u32 cmd, unsigned long arg)
{
    unsigned long sys_jiffies = jiffies;

    if (copy_to_user((void *)(uintptr_t)arg, &sys_jiffies, sizeof(sys_jiffies))) {
        LOG(LOG_ERROR, "sysinfo get system jiffies copy to user failed!");
        return -EFAULT;
    }

    return 0;
}

s32 sys_info_cmd_get_version(u32 cmd, unsigned long arg)
{
    sdk_ver_s sdk_ver = {};
    s32 ret;

    ret = strncpy_s((char *)sdk_ver.version, sizeof(sdk_ver.version), HISI_SDK_VER, strlen(HISI_SDK_VER));
    if (ret) {
        LOG(LOG_ERROR, "sysinfo get version strncpy_s failed(%d)!", ret);
        return -EFAULT;
    }

    ret = snprintf_s((char *)sdk_ver.build_time, SDK_VER_LEN, SDK_VER_LEN - 1, "%s %s", __TIME__, __DATE__);
    if (ret < 0) {
        LOG(LOG_ERROR, "sysinfo get version snprintf_s failed(%d)!", ret);
        return -EFAULT;
    }

    if (copy_to_user((char *)(uintptr_t)arg, &sdk_ver, sizeof(sdk_ver))) {
        LOG(LOG_ERROR, "sysinfo get version copy to user failed!");
        return -EFAULT;
    }

    return 0;
}

s32 sys_info_cmd_get_board_cfg_info(u32 cmd, unsigned long arg)
{
    u32 board_cfg_info = 0;

    sys_info_get_board_cfg_info(&board_cfg_info);

    if (copy_to_user((void *)(uintptr_t)arg, &board_cfg_info, sizeof(board_cfg_info))) {
        LOG(LOG_ERROR, "sysinfo get board config info copy to user failed!");
        return -EFAULT;
    }

    return 0;
}

s32 sys_info_cmd_get_pcie0_ddr(u32 cmd, unsigned long arg)
{
    sys_info_dev_t *sysinfo_dev = sysinfo_get_dev();

    if (copy_to_user((void __user *)(uintptr_t)arg, &sysinfo_dev->pcie0_ddr_addr, sizeof(mem_info_s))) {
        LOG(LOG_ERROR, "sysinfo get pcie0 ddr address copy to user failed!");
        return -EFAULT;
    }

    return 0;
}

s32 sys_info_cmd_get_pcie1_ddr(u32 cmd, unsigned long arg)
{
    sys_info_dev_t *sysinfo_dev = sysinfo_get_dev();

    if (copy_to_user((void __user *)(uintptr_t)arg, &sysinfo_dev->pcie1_ddr_addr, sizeof(mem_info_s))) {
        LOG(LOG_ERROR, "sysinfo get pcie1 ddr address copy to user failed!");
        return -EFAULT;
    }

    return 0;
}

s32 sys_info_cmd_get_app_reserved_ddr(u32 cmd, unsigned long arg)
{
    sys_info_dev_t *sysinfo_dev = sysinfo_get_dev();

    if (copy_to_user((void __user *)(uintptr_t)arg, &sysinfo_dev->pme_ddr_addr, sizeof(mem_info_s))) {
        LOG(LOG_ERROR, "sysinfo get app reserved memory addr copy to user failed!");
        return -EFAULT;
    }

    return 0;
}

s32 sys_info_cmd_get_rsvmem_free_support(u32 cmd, unsigned long arg)
{
    sys_info_dev_t *sysinfo_dev = sysinfo_get_dev();

    if (copy_to_user((void *)(uintptr_t)arg, &sysinfo_dev->rsvmem_release_flag, sizeof(u32))) {
        LOG(LOG_ERROR, "sysinfo get reserved memory free support copy to user failed!");
        return -EFAULT;
    }

    return 0;
}

s32 sys_info_cmd_set_vga_config(u32 cmd, unsigned long arg)
{
    s32 ret;
    u32 vga_dac_config;

    if (copy_from_user(&vga_dac_config, (void __user *)(uintptr_t)arg, sizeof(vga_dac_config))) {
        LOG(LOG_ERROR, "sysinfo set VGA config copy from user failed!");
        return -EFAULT;
    }

    ret = sys_info_set_vga_dac(vga_dac_config);
    if (ret) {
        LOG(LOG_ERROR, "sysinfo set VGA config failed!");
    }

    return ret;
}

s32 sys_info_cmd_get_ddr_test_ret(u32 cmd, unsigned long arg)
{
    sys_info_dev_t *sysinfo_dev = sysinfo_get_dev();
    u32 sys_ddr_test_ret;

    sys_ddr_test_ret = sysinfo_dev->misc_info->ddr_test_result;
    if (copy_to_user((void *)(uintptr_t)arg, &sys_ddr_test_ret, sizeof(sys_ddr_test_ret))) {
        LOG(LOG_ERROR, "sysinfo get ddr reset result copy to user failed!");
        return -EFAULT;
    }

    return 0;
}

s32 sys_info_cmd_get_chip_version(u32 cmd, unsigned long arg)
{
    struct chip_version_info chip_ver = {};
    u32 die_id9_vaule = 0;

    sysctrl_reg_read(SYSCTRL_CSR_EFUSE_DIEID9_REG, &die_id9_vaule);

    chip_ver.chip_name = die_id9_vaule & 0xFFFF; /* chip_name[15:0] = SYSCTL_DIEID9[15:0] */
    chip_ver.chip_version = (die_id9_vaule >> 16) & 0xFFF; /* chip_version[11:0] = SYSCTL_DIEID9[28:16] */

    if (copy_to_user((void *)(uintptr_t)arg, &chip_ver, sizeof(chip_ver))) {
        LOG(LOG_ERROR, "sysinfo get chip version copy to user failed");
        return -EFAULT;
    }

    return 0;
}
