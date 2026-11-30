// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: usb_debugfs.c -- Debugfs for usb driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include <linux/securec.h>
#include <linux/delay.h>
#include <linux/debugfs.h>
#include <linux/seq_file.h>
#include <linux/uaccess.h>
#include <linux/platform_device.h>
#include <linux/usb.h>
#include <linux/usb/ch9.h>
#include <linux/slab.h>
#include <linux/io.h>
#include "usb_dfx.h"
#include "usb_common.h"
#include "hiusbc_core.h"
#include "usb_debugfs.h"

#define NAME_ELEMENT(element) [element] = #element

#define DEBUGFS_BUFSIZE  64
#define DEBUGFS_NAMELEN  64
#define DEBUGFS_FPGA_AHB_CLK  25
#define DEBUGFS_ASIC_AHB_CLK  200

static struct dentry *usb_debugfs_root;

enum {
    USB_MISC_REG,
    USB_PHY_REG,
    USB_PCS_REG,
};

enum {
    USB_HIUSBC_U2_REG,
    USB_HIUSBC_U3_REG,
};

struct usb_regset {
    char name[DEBUGFS_NAMELEN];
    struct debugfs_regset32 regset;
    size_t              nregs;
    struct list_head    list;
};

struct usb_create_file_type {
    const char *name;
    umode_t mode;
    const struct file_operations *fops;
};

struct usb_debugfs_cb {
    const char *string;
    void (*cb)(struct usb_debugfs *ufs);
};

static struct usb_dev_info *ufs_to_udev(struct usb_debugfs *ufs)
{
    return container_of(ufs, struct usb_dev_info, debugfs);
}

static const char * const stringify_usb_mode[USB_MODE_MAX + 1] = {
    // [0 ... USB_MODE_MAX] = NULL,
    NAME_ELEMENT(USB_MODE_HOST),
    NAME_ELEMENT(USB_MODE_DEVICE),
    NAME_ELEMENT(USB_MODE_OTG),
};

static const char * const stringify_usb_type[USB_TYPE_MAX + 1] = {
    // [0 ... USB_TYPE_MAX] = NULL,
    NAME_ELEMENT(USB_TYPE_U2),
    NAME_ELEMENT(USB_TYPE_U3),
};

static const char * const stringify_usb_subsys[USB_SUBSYS_MAX + 1] = {
    // [0 ... USB_SUBSYS_MAX] = NULL,
    NAME_ELEMENT(USB_SUBSYS_HP),
    NAME_ELEMENT(USB_SUBSYS_HOST),
    NAME_ELEMENT(USB_SUBSYS_UHUB),
};

static int usb_debugfs_attr_show(struct seq_file *s, void *reserved)
{
    struct usb_debugfs *ufs = s->private;
    struct usb_dev_info *udev = ufs_to_udev(ufs);

    seq_printf(s, "%-16s: %s\n", "name", udev->name);
    seq_printf(s, "%-16s: %s\n", "dev_name", udev->pdev ? dev_name(&udev->pdev->dev) : "null");
    seq_printf(s, "%-16s: %s\n", "child_name", udev->child ? dev_name(&udev->child->dev) : "null");
    seq_printf(s, "%-16s: %d\n", "usb_id", udev->usb_id);
    seq_printf(s, "%-16s: %s\n", "usb_mode", stringify_usb_mode[udev->usb_mode]);
    seq_printf(s, "%-16s: %s\n", "usb_type", stringify_usb_type[udev->usb_type]);
    seq_printf(s, "%-16s: %s\n", "usb_subsys", stringify_usb_subsys[udev->usb_subsys]);
    return 0;
}

static int usb_debugfs_attr_open(struct inode *inode, struct file *file)
{
    return single_open(file, usb_debugfs_attr_show, inode->i_private);
}

static const struct file_operations usb_debugfs_attrs_fops = {
    .open       = usb_debugfs_attr_open,
    .read       = seq_read,
    .llseek     = seq_lseek,
    .release    = single_release,
};

static int usb_debugfs_int_en_show(struct seq_file *s, void *reserved)
{
    struct usb_debugfs *ufs = s->private;
    struct usb_dev_info *udev = ufs_to_udev(ufs);

    udev->dfx.seq_file = s;
    usb_dfx_err_int_show(&udev->dfx, seq_printf);
    return 0;
}

static int usb_debugfs_int_en_open(struct inode *inode, struct file *file)
{
    return single_open(file, usb_debugfs_int_en_show, inode->i_private);
}

static const struct file_operations usb_debugfs_int_en_fops = {
    .open       = usb_debugfs_int_en_open,
    .read       = seq_read,
    .llseek     = seq_lseek,
    .release    = single_release,
};

static int usb_debugfs_bit_err_show(struct seq_file *s, void *reserved)
{
    struct usb_debugfs *ufs = s->private;
    struct usb_dev_info *udev = ufs_to_udev(ufs);

    udev->dfx.seq_file = s;
    usb_dfx_bit_err_show(&udev->dfx, seq_printf);
    return 0;
}

static int usb_debugfs_bit_err_open(struct inode *inode, struct file *file)
{
    return single_open(file, usb_debugfs_bit_err_show, inode->i_private);
}

static const struct file_operations usb_debugfs_bit_err_fops = {
    .open       = usb_debugfs_bit_err_open,
    .read       = seq_read,
    .llseek     = seq_lseek,
    .release    = single_release,
};

static struct usb_create_file_type create_file_type[] = {
    {"info",         0444,   &usb_debugfs_attrs_fops},
    {"err-int-en",   0444,   &usb_debugfs_int_en_fops},
    {"bit-err-stt",  0444,   &usb_debugfs_bit_err_fops},
};

static struct usb_regset *usb_debugfs_alloc_regset(struct usb_debugfs *ufs)
{
    struct usb_regset *regset;

    regset = kzalloc(sizeof(*regset), GFP_KERNEL);
    if (!regset) {
        return NULL;
    }

    /*
     * The allocation and free of regset are executed in order.
     * We needn't a lock here.
     */
    INIT_LIST_HEAD(&regset->list);
    list_add_tail(&regset->list, &ufs->regset_list);

    return regset;
}

static void usb_debugfs_free_regset(struct usb_regset *regset)
{
    if (!regset) {
        return;
    }

    list_del(&regset->list);
    kfree(regset);
}

__printf(6, 7)
static void usb_debugfs_regset(struct usb_debugfs *ufs, void __iomem *base,
    const struct debugfs_reg32 *regs,
    size_t nregs, struct dentry *parent,
    const char *fmt, ...)
{
    int ret;
    struct usb_regset *rgs;
    va_list args;
    struct debugfs_regset32	*regset;

    rgs = usb_debugfs_alloc_regset(ufs);
    if (!rgs) {
        pr_err("Failed to alloc regset\n");
        return;
    }

    va_start(args, fmt);
    ret = vsnprintf_s(rgs->name, sizeof(rgs->name),
        sizeof(rgs->name) - 1, fmt, args);
    if (ret < 0) {
        usb_debugfs_free_regset(rgs);
        va_end(args);
        return;
    }

    va_end(args);

    regset = &rgs->regset;
    regset->regs = regs;
    regset->nregs = (int)nregs;
    regset->base = base;
    debugfs_create_regset32((const char *)rgs->name, 0444, parent, regset);
}

static struct debugfs_reg32 usb_phy_regs[] = {
    dump_register(REG_USB_PHY_CRG0),
    dump_register(REG_USB_PHY_ANA_CFG3),
    dump_register(REG_USB_PHY_ANA_CFG4),
};

static struct debugfs_reg32 usb_misc_regs[] = {
    dump_register(REG_BOOT_DEFINE_REGISTER1),
    dump_register(REG_SC_RESET_ST0),
    dump_register(REG_SC_SERDES_CLKEN_CTRL0),
    dump_register(REG_SC_SERDES_CLKSTA_CTRL0),
    dump_register(REG_SC_SERDES_CLKSTA_CTRL1),
};

static struct debugfs_reg32 usb_pcs_regs[] = {
    dump_register(PCS_USB_CSR1),
    dump_register(PCS_USB_CSR3),
    dump_register(PCS_USB_CSR5),
    dump_register(PCS_USB_CSR12),
    dump_register(PCS_USB_CSR32),
    dump_register(PCS_USB_CSR33),
    dump_register(PCS_USB_CSR34),
};

static struct debugfs_reg32 usb_hiusbc_u2regs[] = {
    dump_register(HIUSBC_USBCMD),
    dump_register(HIUSBC_U2_PORTSC),
    dump_register(HIUSBC_USBSTS),
    dump_register(HIUSBC_PHY_DONE_STATUS),
    dump_register(HIUSBC_CUR_LOC_STATUS),
    dump_register(HIUSBC_PHY_SEL_MODE),
    dump_register(HIUSBC_CSR_COMM_STATE),
    dump_register(HIUSBC_CSR_HST_U2_U3_PHY_LP_EN),
    dump_register(HIUSBC_CSR_HST_POWERED_OFF_PHY_LP_EN),
    dump_register(HIUSBC_CSR_DEV_LP_CFG),
    dump_register(HIUSBC_U2_VBUS),
 };

static struct debugfs_reg32 usb_hiusbc_u3regs[] = {
    dump_register(HIUSBC_USBCMD),
    dump_register(HIUSBC_U2_PORTSC),
    dump_register(HIUSBC_U3_PORTSC),
    dump_register(HIUSBC_USBSTS),
    dump_register(HIUSBC_PHY_DONE_STATUS),
    dump_register(HIUSBC_CUR_LOC_STATUS),
    dump_register(HIUSBC_PHY_SEL_MODE),
    dump_register(HIUSBC_LTSSM_INT),
    dump_register(HIUSBC_CSR_COMM_STATE),
    dump_register(HIUSBC_CSR_HST_U2_U3_PHY_LP_EN),
    dump_register(HIUSBC_CSR_HST_POWERED_OFF_PHY_LP_EN),
    dump_register(HIUSBC_CSR_DEV_LP_CFG),
    dump_register(HIUSBC_U2_VBUS),
    dump_register(HIUSBC_U3_VBUS),
    dump_register(HIUSBC_U3_CONTINUE_MODE),
    dump_register(HIUSBC_CSR_LTSSM_SHARE_DEBUG_REG),
 };

static struct debugfs_reg32 hp_subsys_regs[] = {
    dump_register(REG_HP_SRST_ST2),
    dump_register(REG_HP_CLK_CFG),
    dump_register(REG_HP_USB_SUS_CLK_DIV),
    dump_register(REG_HP_USBC3_CTRL),
    dump_register(REG_HP_USBC2_CTRL),
    dump_register(REG_HP_USB_PMA_CTRL),
};

static struct debugfs_reg32 host_subsys_regs[] = {
    dump_register(REG_HOST_SRST_ST0),
    dump_register(REG_HOST_CLK_CFG),
    dump_register(REG_HOST_USB_SUS_CLK_DIV),
    dump_register(REG_HOST_USBC3_CTRL),
    dump_register(REG_HOST_USBC2_CTRL),
    dump_register(REG_HOST_USB_PMA_CTRL),
};

static struct debugfs_reg32 uhub_subsys_regs[] = {
    dump_register(REG_UHUB_USB_RAM_CFG_2),
    dump_register(REG_UHUB_USB_SUS_CLK_DIV),
    dump_register(REG_UHUB_USBC23_CTRL),
    dump_register(REG_UHUB_USBC20_CTRL),
    dump_register(REG_UHUB_USBC21_CTRL),
    dump_register(REG_UHUB_USBC22_CTRL),
    dump_register(REG_UHUB_SRST_ST),
    dump_register(REG_UHUB_CLK_CFG),
    dump_register(REG_UHUB_UTMI_CLK_SEL),
};

struct usb_debugfs_regs_operations {
    const struct debugfs_reg32 *regs;
    unsigned int regs_size;
    const char *regs_name;
};

static const struct usb_debugfs_regs_operations usb_regs_opts[] = {
    [USB_SUBSYS_HP] =   {hp_subsys_regs,   ARRAY_SIZE(hp_subsys_regs), "reg-hp-subsys"  },
    [USB_SUBSYS_HOST] = {host_subsys_regs, ARRAY_SIZE(host_subsys_regs), "reg-host-subsys"},
    [USB_SUBSYS_UHUB] = {uhub_subsys_regs, ARRAY_SIZE(uhub_subsys_regs), "reg-uhub-subsys"},
};

static const struct usb_debugfs_regs_operations usb_comm_regs_ops[] = {
    [USB_MISC_REG] = {usb_misc_regs, ARRAY_SIZE(usb_misc_regs), "reg-misc"},
    [USB_PHY_REG] = {usb_phy_regs, ARRAY_SIZE(usb_phy_regs), "reg-phy"},
    [USB_PCS_REG] = {usb_pcs_regs, ARRAY_SIZE(usb_pcs_regs), "reg-pcs"},
};

static const struct usb_debugfs_regs_operations usb_hiusbc_regs_ops[] = {
    [USB_TYPE_U2] = {usb_hiusbc_u2regs, ARRAY_SIZE(usb_hiusbc_u2regs), "reg-hiusbc-u2"},
    [USB_TYPE_U3] = {usb_hiusbc_u3regs, ARRAY_SIZE(usb_hiusbc_u3regs), "reg-hiusbc-u3"},
};

static void usb_debugfs_create_comm_regset(struct usb_debugfs *ufs)
{
    struct usb_dev_info *udev = ufs_to_udev(ufs);
    struct dentry *parent = ufs->debugfs_root;

    usb_debugfs_regset(ufs, udev->regs,
        usb_regs_opts[udev->usb_subsys].regs, usb_regs_opts[udev->usb_subsys].regs_size,
        ufs->debugfs_root, "%s", usb_regs_opts[udev->usb_subsys].regs_name);

    if (udev->misc) {
        usb_debugfs_regset(ufs, udev->misc,
            usb_misc_regs, ARRAY_SIZE(usb_misc_regs),
            parent, "%s", usb_comm_regs_ops[USB_MISC_REG].regs_name);
    }

    if (udev->phy) {
        usb_debugfs_regset(ufs, udev->phy,
            usb_phy_regs, ARRAY_SIZE(usb_phy_regs),
            parent, "%s", usb_comm_regs_ops[USB_PHY_REG].regs_name);
    }

    if (udev->pcs) {
        usb_debugfs_regset(ufs, udev->pcs,
            usb_pcs_regs, ARRAY_SIZE(usb_pcs_regs),
            parent, "%s", usb_comm_regs_ops[USB_PCS_REG].regs_name);
    }

    if (udev->dfx.regs) {
        usb_debugfs_regset(ufs, udev->dfx.regs,
            usb_hiusbc_regs_ops[udev->usb_type].regs,
            usb_hiusbc_regs_ops[udev->usb_type].regs_size,
            parent, "%s", usb_hiusbc_regs_ops[udev->usb_type].regs_name);
    }
}

void usb_debugfs_init(struct usb_debugfs *ufs)
{
    unsigned int i;
    struct dentry *file = NULL;
    struct usb_create_file_type *ft = NULL;
    struct usb_dev_info *udev = ufs_to_udev(ufs);

    ufs->ahb_clk = DEBUGFS_ASIC_AHB_CLK;

    ufs->debugfs_root = debugfs_create_dir(dev_name(&udev->pdev->dev),
        usb_debugfs_root);

    INIT_LIST_HEAD(&ufs->regset_list);

    usb_debugfs_create_comm_regset(ufs);

    for (i = 0; i < ARRAY_SIZE(create_file_type); i++) {
        ft = &create_file_type[i];
        file = debugfs_create_file(ft->name, ft->mode, ufs->debugfs_root, ufs, ft->fops);
        if (IS_ERR(file)) {
            pr_err("Can't create '%s' debugfs\n", ft->name);
        }
    }
    return;
}

void usb_debugfs_exit(struct usb_debugfs *ufs)
{
    struct usb_regset *rgs, *tmp;

    debugfs_remove_recursive(ufs->debugfs_root);
    ufs->debugfs_root = NULL;

    list_for_each_entry_safe(rgs, tmp, &ufs->regset_list, list)
        usb_debugfs_free_regset(rgs);
}

void usb_debugfs_create_root(void)
{
    usb_debugfs_root = debugfs_create_dir("wrapper", usb_debug_root);
}

void usb_debugfs_remove_root(void)
{
    debugfs_remove_recursive(usb_debugfs_root);
    usb_debugfs_root = NULL;
}
