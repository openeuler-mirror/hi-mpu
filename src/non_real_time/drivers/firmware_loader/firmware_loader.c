// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Firmware_loader linux driver, load firmware bin and start firmware(CA5X work offloading)
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#include <linux/module.h>
#include <linux/slab.h>
#include <linux/init.h>
#include <linux/io.h>
#include <linux/platform_device.h>
#include <linux/interrupt.h>
#include "comm_knl_api.h"
#include "sysctrl.h"
#include "sysctrl_csr_addr_define.h"
#include "lp_subsys.h"
#include "lp_subsys_csr_addr_define.h"
#include "firmware_loader.h"

#define LINX170_BOOT_EN_MASK          BIT(2)
#define SC_LINX170_CTRL_WAITING       BIT(6)
#define M3_BOOT_EN_MASK               BIT(2)
#define M3_ADDR0_REMAP_EN_MASK        BIT(5)
#define M3_SRST_REQ_MASK              BIT(2)
#define SRST_DREQ_LINX170             BIT(31)

struct firmware_loader g_firmware_loader = { 0 };

static void prepare_m3_boot_context(void)
{
    /*
     * Set lpsubsys reg:
     * m3_srst_req = 1; set to reset state
     * Set sysctl boot define reg:
     * 1. m3_boot_en = 0;Hold M3 in non-boot mode
     * 2. m3_addr0_remap_en = 1; M3 address 0 map to M3_BOOT_ADDR
     */
    lp_subsys_reg_set_bits(LP_SUBSYS_CSR_LPSC_SRST_REQ0_OFFSET_ADDR, M3_SRST_REQ_MASK, 1);
    sysctrl_reg_set_bits(SYSCTRL_CSR_BOOT_DEFINE_REG_OFFSET_ADDR, M3_BOOT_EN_MASK, 0);
    sysctrl_reg_set_bits(SYSCTRL_CSR_BOOT_DEFINE_REG_OFFSET_ADDR, M3_ADDR0_REMAP_EN_MASK, 1);

    return;
}

static void do_m3_boot(void)
{
    /*
     * Set sysctl boto define reg:
     * m3_boto_en = 1; enable M3 boot
     * Set lpsubsys reg:
     * m3_srsr_reg = 0; deassert reset state
     */
    sysctrl_reg_set_bits(SYSCTRL_CSR_BOOT_DEFINE_REG_OFFSET_ADDR, M3_BOOT_EN_MASK, 1);
    lp_subsys_reg_set_bits(LP_SUBSYS_CSR_LPSC_RESET_DREQ0_OFFSET_ADDR, M3_SRST_REQ_MASK, 1);

    return;
}

static void do_linx170_boot(void)
{
    lp_subsys_reg_write(LP_SUBSYS_CSR_LPSC_LINX170_BOOT_ADDR, g_firmware_loader.phys_load_addr);
    lp_subsys_reg_set_bits(LP_SUBSYS_CSR_LPSC_LINX170_CFG_ADDR, SC_LINX170_CTRL_WAITING, 0);
    /* reset */
    sysctrl_reg_set_bits(SYSCTRL_CSR_BOOT_DEFINE_REG_OFFSET_ADDR, LINX170_BOOT_EN_MASK, 0);
    lp_subsys_reg_set_bits(LPSC_SRST_REQ4, SRST_DREQ_LINX170, 1);
    /* wait 20us */
    udelay(20);
    /* dreset */
    sysctrl_reg_set_bits(SYSCTRL_CSR_BOOT_DEFINE_REG_OFFSET_ADDR, LINX170_BOOT_EN_MASK, 1);
    lp_subsys_reg_set_bits(LPSC_RESET_DREQ4, SRST_DREQ_LINX170, 1);

    return;
}

static int firmware_start(struct firmware_firmware *firmware_fw)
{
    unsigned int tmp;
    u8 *firmware_data = firmware_fw->firmware_data;
    u32 firmware_len = firmware_fw->firmware_len;

    if ((firmware_data == NULL) || (firmware_len > g_firmware_loader.load_len)) {
        return -EINVAL;
    }

    memset_s(g_firmware_loader.virt_load_addr, FIRMWARE_BIN_MAX_SIZE, 0, FIRMWARE_BIN_MAX_SIZE);

    if (comm_hibmc_get_chip_version() == CHIP_HI1711) {
        prepare_m3_boot_context();

        tmp = copy_from_user(g_firmware_loader.virt_load_addr, firmware_data, firmware_len);
        if (tmp) {
            /* discuss wheather we should restart M3 */
            do_m3_boot();
            return -EFAULT;
        }

        do_m3_boot();
    } else {
        tmp = copy_from_user(g_firmware_loader.virt_load_addr, firmware_data, firmware_len);
        if (tmp) {
            LOG(LOG_ERROR, "copy from user failed");
            return -EFAULT;
        }

        do_linx170_boot();
    }

    return 0;
}

static int firmware_loader_open(struct inode *pnode, struct file *pfile)
{
    if (g_firmware_loader.cdev != NULL) {
        pfile->private_data = g_firmware_loader.cdev;
    }

    return 0;
}

static int firmware_loader_release(struct inode *pnode, struct file *pfile)
{
    if (g_firmware_loader.cdev != NULL) {
        pfile->private_data = NULL;
    }

    return 0;
}

static long firmware_loader_ioctl(struct file *pfile, u32 cmd, unsigned long arg)
{
    long ret;
    u32 temp;
    struct firmware_loader_ctrl firmware_ctrl;

    temp = copy_from_user(&firmware_ctrl, (void *)(uintptr_t)arg, sizeof(struct firmware_loader_ctrl));
    if (temp) {
        LOG(LOG_ERROR, FIRMWARE_LOADER_MODULE_NAME, "ioctl: copy_from_user error %d", temp);
        return -EFAULT;
    }

    if (cmd != FIRMWARE_LOADER_IOCTL) {
        LOG(LOG_ERROR, FIRMWARE_LOADER_MODULE_NAME, "ioctl: invalid cmd 0x%x", _IOC_NR(cmd));
        return -EINVAL;
    }

    switch (firmware_ctrl.opcode) {
        case M3_START:
            ret = firmware_start(&firmware_ctrl.args.firmware);
            if (ret) {
                LOG(LOG_ERROR, FIRMWARE_LOADER_MODULE_NAME, "ioctl: failed to start M3(%d)\n", ret);
                return ret;
            }
            break;

        case M3_RESET:
            lp_subsys_reg_set_bits(LP_SUBSYS_CSR_LPSC_SRST_REQ0_OFFSET_ADDR, M3_SRST_REQ_MASK, 1);
            mdelay(2000); /* just delay 2s between reset and dreset, 2000ms */
            lp_subsys_reg_set_bits(LP_SUBSYS_CSR_LPSC_RESET_DREQ0_OFFSET_ADDR, M3_SRST_REQ_MASK, 1);
            break;

        case M3_SRST_REQ:
            lp_subsys_reg_set_bits(LP_SUBSYS_CSR_LPSC_SRST_REQ0_OFFSET_ADDR, M3_SRST_REQ_MASK, 1);
            break;

        case M3_RESET_DREQ:
            lp_subsys_reg_set_bits(LP_SUBSYS_CSR_LPSC_RESET_DREQ0_OFFSET_ADDR, M3_SRST_REQ_MASK, 1);
            break;

        case LINX170_START:
            ret = firmware_start(&firmware_ctrl.args.firmware);
            if (ret) {
                LOG(LOG_ERROR, FIRMWARE_LOADER_MODULE_NAME, "ioctl: fail to start LINX170(%d)", ret);
                return ret;
            }
            break;

        case LINX170_RESET:
            /* reset */
            lp_subsys_reg_set_bits(LP_SUBSYS_CSR_LPSC_LINX170_CFG_ADDR, SC_LINX170_CTRL_WAITING, 0);
            sysctrl_reg_set_bits(SYSCTRL_CSR_BOOT_DEFINE_REG_OFFSET_ADDR, LINX170_BOOT_EN_MASK, 0);
            lp_subsys_reg_set_bits(LPSC_SRST_REQ4, SRST_DREQ_LINX170, 1);
            mdelay(2000); /* just delay 2s between reset and dreset, 2000ms */
            break;

        default:
            LOG(LOG_ERROR, FIRMWARE_LOADER_MODULE_NAME, "not supported opcode");
            break;
    }

    return 0;
}

const struct file_operations g_firmware_loader_fops = {
    .owner = THIS_MODULE,
    .open = firmware_loader_open,
    .release = firmware_loader_release,
    .unlocked_ioctl = firmware_loader_ioctl
};

static int __init firmware_loader_init(void)
{
    int ret;

    /* FIRMWARE loader will use sysctrl module,check if the module is ready */
    if (!sysctrl_ready()) {
        /* Since comm_drv.ko is inserted at first, this condition means that system has a critical error */
        LOG(LOG_ERROR, FIRMWARE_LOADER_MODULE_NAME, "sysctrl module not initialized");
        return -ENODEV;
    }

    g_firmware_loader.cdev = (cdev_st *)kzalloc(sizeof(cdev_st), GFP_KERNEL);
    if (g_firmware_loader.cdev == NULL) {
        LOG(LOG_ERROR, FIRMWARE_LOADER_MODULE_NAME, "Fail to alloc firmware_loader.cdev");
        return -ENOMEM;
    }

    /* create char dev */
    ret = comm_init_dev(g_firmware_loader.cdev, &g_firmware_loader_fops, "firmware_loader");
    if (ret) {
        LOG(LOG_ERROR, FIRMWARE_LOADER_MODULE_NAME, "Fail to init dev %d", ret);
        goto out_comm_init_dev;
    }

    g_firmware_loader.phys_load_addr = FIRMWARE_PHYS_LOAD_ADDR;
    g_firmware_loader.load_len = FIRMWARE_LOAD_SIZE;

    g_firmware_loader.virt_load_addr = ioremap_wc(FIRMWARE_PHYS_LOAD_ADDR, FIRMWARE_LOAD_SIZE);
    if (!g_firmware_loader.virt_load_addr) {
        LOG(LOG_ERROR, FIRMWARE_LOADER_MODULE_NAME, "Fail to map firmware load addr");
        ret = -EINVAL;
        goto out_remap_addr;
    }

    mutex_init(&g_firmware_loader.lock);
    LOG(LOG_INFO, FIRMWARE_LOADER_MODULE_NAME, "firmware_loader init OK");

    return 0;

out_remap_addr:
    comm_cleanup_dev(g_firmware_loader.cdev);

out_comm_init_dev:
    kfree(g_firmware_loader.cdev);
    g_firmware_loader.cdev = NULL;

    return ret;
}

static void __exit firmware_loader_exit(void)
{
    if (g_firmware_loader.virt_load_addr) {
        iounmap(g_firmware_loader.virt_load_addr);
        g_firmware_loader.virt_load_addr = NULL;
    }

    /* clean char dev */
    if (g_firmware_loader.cdev) {
        comm_cleanup_dev(g_firmware_loader.cdev);
        kfree(g_firmware_loader.cdev);
        g_firmware_loader.cdev = NULL;
    }

    LOG(LOG_INFO, FIRMWARE_LOADER_MODULE_NAME, "firmware_loader_exit ok!");

    return;
}

module_init(firmware_loader_init);
module_exit(firmware_loader_exit);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("firmware_loader driver");
