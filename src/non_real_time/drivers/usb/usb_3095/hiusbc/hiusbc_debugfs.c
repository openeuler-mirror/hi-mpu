// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: hiusbc_debugfs.c -- Debugfs for Hisilicon USB Controller.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include <linux/securec.h>
#include <linux/delay.h>
#include <linux/debugfs.h>
#include <linux/seq_file.h>
#include <linux/uaccess.h>
#include <linux/rwlock_types.h>
#include <linux/usb.h>
#include <linux/usb/ch9.h>
#include "hiusbc_core.h"
#include "hiusbc_debug.h"
#include "hiusbc_gadget.h"
#include "hiusbc_setup.h"
#include "hiusbc_debugfs.h"

#define MAX_BUF_SIZE    32
#define HIUSBC_LOG_LEVEL_HIGHEST    0xffffffff
#define HIUSBC_LOG_LEVEL_LOWEST     0

u32 hiusbc_log_level = HIUSBC_DEBUG_ERR;

static DEFINE_RWLOCK(hiusbc_log_level_lock);

#define HIUSBC_RW_MODE  0644

struct hiusbc_log_level_type {
    const char *name;
    u32 val;
    void (*call)(u32 val);
};

struct hiusbc_create_file_type {
    const char *name;
    umode_t mode;
    const struct file_operations *fops;
};

struct hiusbc_debugfs_item {
    u32 val;
    const char *string;
};

struct hiusbc_debugfs_cb {
    const char *string;
    void (*cb)(struct hiusbc *hiusbc);
};

#define dump_register_dev(nm ...)           \
{                       \
    .name   = #nm,              \
    .offset = MPI_APP_DEVICE_REG_BASE_ADDR +    \
        nm##_OFFSET - HIUSBC_DEVICE_MODE_REG_BASE,  \
}

#define dump_register_com(nm ...)           \
{                       \
    .name   = #nm,              \
    .offset = MPI_APP_COM_REG_BASE_ADDR +   \
        nm##_OFFSET - HIUSBC_DEVICE_MODE_REG_BASE,  \
}

static struct debugfs_reg32 hiusbc_regs[] = {
    dump_register_dev(MPI_APP_DEVICE_REG_DEV_USB3_U1EL),
    dump_register_dev(MPI_APP_DEVICE_REG_DEV_USB3_U2EL),
    dump_register_dev(MPI_APP_DEVICE_REG_DEV_CFG),
    dump_register_dev(MPI_APP_DEVICE_REG_DEV_CTL),
    dump_register_dev(MPI_APP_DEVICE_REG_DEV_RST),
    dump_register_dev(MPI_APP_DEVICE_REG_DEV_STATUS),
    dump_register_dev(MPI_APP_DEVICE_REG_DEV_EVENT_EN),
    dump_register_dev(MPI_APP_DEVICE_REG_DEV_EVENT),
    dump_register_dev(MPI_APP_DEVICE_REG_DEV_U2_PORTSC),
    dump_register_dev(MPI_APP_DEVICE_REG_DEV_U3_PORTSC),
    dump_register_dev(MPI_APP_DEVICE_REG_DEV_U2PORT_TEST_MODE),

    dump_register_com(MPI_APP_COM_REG_DRD_MODE),
    dump_register_com(MPI_APP_COM_REG_CSR_RST_N),
    dump_register_com(MPI_APP_COM_REG_U3_CONTINUE_MODE),
};

static int hiusbc_log_level_show(struct seq_file *s, void *reserved)
{
    unsigned long flags;

    read_lock_irqsave(&hiusbc_log_level_lock, flags);
    seq_printf(s, "current log_level 0x%x\n", hiusbc_log_level);
    read_unlock_irqrestore(&hiusbc_log_level_lock, flags);

    return 0;
}

static int hiusbc_log_level_open(struct inode *inode,
    struct file *file)
{
    return single_open(file, hiusbc_log_level_show, inode->i_private);
}

static void hiusbc_log_level_set(u32 val)
{
    unsigned long flags;

    write_lock_irqsave(&hiusbc_log_level_lock, flags);
    hiusbc_log_level |= val;
    write_unlock_irqrestore(&hiusbc_log_level_lock, flags);
}

static void hiusbc_log_level_clr(u32 val)
{
    unsigned long flags;

    write_lock_irqsave(&hiusbc_log_level_lock, flags);
    hiusbc_log_level &= ~val;
    write_unlock_irqrestore(&hiusbc_log_level_lock, flags);
}

static struct hiusbc_log_level_type log_level_type[] = {
    {"log_on",         HIUSBC_LOG_LEVEL_HIGHEST,   hiusbc_log_level_set},
    {"log_off",        HIUSBC_LOG_LEVEL_HIGHEST,   hiusbc_log_level_clr},
    {"err_on",         HIUSBC_DEBUG_ERR,           hiusbc_log_level_set},
    {"err_off",        HIUSBC_DEBUG_ERR,           hiusbc_log_level_clr},
    {"sys_on",         HIUSBC_DEBUG_SYS,           hiusbc_log_level_set},
    {"sys_off",        HIUSBC_DEBUG_SYS,           hiusbc_log_level_clr},
    {"ep_on",          HIUSBC_DEBUG_EP,            hiusbc_log_level_set},
    {"ep_off",         HIUSBC_DEBUG_EP,            hiusbc_log_level_clr},
    {"cmd_on",         HIUSBC_DEBUG_CMD,           hiusbc_log_level_set},
    {"cmd_off",        HIUSBC_DEBUG_CMD,           hiusbc_log_level_clr},
    {"event_on",       HIUSBC_DEBUG_EVENT,         hiusbc_log_level_set},
    {"event_off",      HIUSBC_DEBUG_EVENT,         hiusbc_log_level_clr},
    {"xfer_on",        HIUSBC_DEBUG_XFER,          hiusbc_log_level_set},
    {"xfer_off",       HIUSBC_DEBUG_XFER,          hiusbc_log_level_clr},
    {"ctrl_on",        HIUSBC_DEBUG_CTRL,          hiusbc_log_level_set},
    {"ctrl_off",       HIUSBC_DEBUG_CTRL,          hiusbc_log_level_clr},
    {"isoc_on",        HIUSBC_DEBUG_ISOC,          hiusbc_log_level_set},
    {"isoc_off",       HIUSBC_DEBUG_ISOC,          hiusbc_log_level_clr},
    {"bulk_on",        HIUSBC_DEBUG_BULK,          hiusbc_log_level_set},
    {"bulk_off",       HIUSBC_DEBUG_BULK,          hiusbc_log_level_clr},
    {"int_on",         HIUSBC_DEBUG_INT,           hiusbc_log_level_set},
    {"int_off",        HIUSBC_DEBUG_INT,           hiusbc_log_level_clr},
    {"temp_on",        HIUSBC_DEBUG_TEMP,          hiusbc_log_level_set},
    {"temp_off", 	   HIUSBC_DEBUG_TEMP,          hiusbc_log_level_clr},
    {"evt_ring_on",    HIUSBC_DEBUG_EVT_RING,      hiusbc_log_level_set},
    {"evt_ring_off",   HIUSBC_DEBUG_EVT_RING,      hiusbc_log_level_clr},
    {"xfer_ring_on",   HIUSBC_DEBUG_XFER_RING,     hiusbc_log_level_set},
    {"xfer_ring_off",  HIUSBC_DEBUG_XFER_RING,     hiusbc_log_level_clr},
};

static ssize_t hiusbc_log_level_write(struct file *file,
    const char __user *ubuf, size_t count, loff_t *ppos)
{
    u32 i;
    char buf[MAX_BUF_SIZE] = {0};
    struct hiusbc_log_level_type *llt;

    if (copy_from_user(buf, ubuf, min_t(size_t, sizeof(buf) - 1, count)))
        return -EFAULT;

    for (i = 0; i < ARRAY_SIZE(log_level_type); i++) {
        llt = &log_level_type[i];
        if (!strncmp(buf, llt->name, strlen(llt->name))) {
            llt->call(llt->val);
            break;
        }
    }
    if (i == ARRAY_SIZE(log_level_type))
        return -EINVAL;

    return count;
}

static const struct file_operations hiusbc_log_level_fops = {
    .open           = hiusbc_log_level_open,
    .write          = hiusbc_log_level_write,
    .read           = seq_read,
    .llseek         = seq_lseek,
    .release        = single_release,
};

static const struct hiusbc_debugfs_item testmode[] = {
    {.val = 0, .string = "no test\n"},
    {.val = USB_TEST_J, .string = "test_j\n"},
    {.val = USB_TEST_K, .string = "test_k\n"},
    {.val = USB_TEST_SE0_NAK, .string = "test_se0_nak\n"},
    {.val = USB_TEST_PACKET, .string = "test_packet\n"},
    {.val = USB_TEST_FORCE_ENABLE, .string = "test_force_enable\n"}
};

static int hiusbc_testmode_show(struct seq_file *s, void *unused)
{
    struct hiusbc *hiusbc = s->private;
    unsigned long flags;
    u32 reg, mode, i;

    spin_lock_irqsave(&hiusbc->lock, flags);
    reg = hiusbc_readl(hiusbc->dev_regs,
        MPI_APP_DEVICE_REG_DEV_U2PORT_TEST_MODE_OFFSET);
    spin_unlock_irqrestore(&hiusbc->lock, flags);

    mode = hiusbc_get_u2_test_mode(reg);

    for (i = 0; i < ARRAY_SIZE(testmode); i++) {
        if (mode == testmode[i].val) {
            seq_printf(s, "testmode: %s\n", testmode[i].string);
            break;
        }
    }

    if (i == ARRAY_SIZE(testmode))
        seq_printf(s, "UNKNOWN %u\n", mode);

    return 0;
}

static int hiusbc_testmode_open(struct inode *inode,
    struct file *file)
{
    return single_open(file, hiusbc_testmode_show, inode->i_private);
}

static const struct file_operations hiusbc_testmode_fops = {
    .open           = hiusbc_testmode_open,
    .read           = seq_read,
    .llseek         = seq_lseek,
    .release        = single_release,
};

static const struct hiusbc_debugfs_item u2_link_state_string[] = {
    {.val = HIUSBC_LINK_STATE_L3, .string = "L3"},
    {.val = HIUSBC_LINK_STATE_RESET, .string = "RESET"},
    {.val = HIUSBC_LINK_STATE_L1, .string = "L1"},
    {.val = HIUSBC_LINK_STATE_L2, .string = "L2"},
    {.val = HIUSBC_LINK_STATE_L0, .string = "L0"},
    {.val = HIUSBC_LINK_STATE_TEST, .string = "TEST"},
    {.val = HIUSBC_LINK_STATE_L1_RESUME, .string = "L1 RESUME"},
    {.val = HIUSBC_LINK_STATE_L2_RESUME, .string = "L2 RESUME"}
};

static const struct hiusbc_debugfs_item u3_link_state_string[] = {
    {.val = HIUSBC_LINK_STATE_U0, .string = "U0"},
    {.val = HIUSBC_LINK_STATE_U1, .string = "U1"},
    {.val = HIUSBC_LINK_STATE_U2, .string = "U2"},
    {.val = HIUSBC_LINK_STATE_U3, .string = "U3"},
    {.val = HIUSBC_LINK_STATE_ESS_DIS, .string = "eSS.Disabled"},
    {.val = HIUSBC_LINK_STATE_RX_DET, .string = "RX.Detect"},
    {.val = HIUSBC_LINK_STATE_ESS_INAC, .string = "eSS.Inactive"},
    {.val = HIUSBC_LINK_STATE_POLLING, .string = "Polling"},
    {.val = HIUSBC_LINK_STATE_RECOVERY, .string = "Recovery"},
    {.val = HIUSBC_LINK_STATE_HOT_RESET, .string = "Hot Reset"},
    {.val = HIUSBC_LINK_STATE_COMPLIANCE, .string = "Compliance"},
    {.val = HIUSBC_LINK_STATE_LOOPBACK, .string = "Loopback"}
};

static const char *hiusbc_link_string(enum usb_device_speed link_speed,
    enum hiusbc_link_state link_state)
{
    u32 i, size;
    const struct hiusbc_debugfs_item *string = NULL;

    switch (link_speed) {
        case USB_SPEED_UNKNOWN:
        case USB_SPEED_WIRELESS:
            return "UNKNOWN link speed\n";
        case USB_SPEED_LOW:
        case USB_SPEED_FULL:
        case USB_SPEED_HIGH:
            size = ARRAY_SIZE(u2_link_state_string);
            string = u2_link_state_string;
            break;
        case USB_SPEED_SUPER:
        case USB_SPEED_SUPER_PLUS:
            size = ARRAY_SIZE(u3_link_state_string);
            string = u3_link_state_string;
            break;
        default:
            return "UNKNOWN link speed\n";
    }

    for (i = 0; i < size; i++) {
        if (link_state == string[i].val)
            return string[i].string;
    }
    return "UNKNOWN link state\n";
}

static int hiusbc_link_state_show(struct seq_file *s, void *unused)
{
    struct hiusbc *hiusbc = s->private;
    unsigned long flags;
    enum usb_device_speed speed;
    enum hiusbc_link_state state;

    spin_lock_irqsave(&hiusbc->lock, flags);
    speed = hiusbc_get_link_speed(hiusbc);
    state = hiusbc_get_link_state(hiusbc, speed);
    spin_unlock_irqrestore(&hiusbc->lock, flags);

    seq_printf(s, "%s\n", hiusbc_link_string(speed, state));

    return 0;
}

static int hiusbc_link_state_open(struct inode *inode,
    struct file *file)
{
    return single_open(file, hiusbc_link_state_show, inode->i_private);
}

static const struct file_operations hiusbc_link_state_fops = {
    .open       = hiusbc_link_state_open,
    .read       = seq_read,
    .llseek     = seq_lseek,
    .release    = single_release,
};

static int hiusbc_maximum_speed_show(struct seq_file *s, void *reserved)
{
    struct hiusbc *hiusbc = s->private;
    unsigned long flags;

    spin_lock_irqsave(&hiusbc->lock, flags);
    seq_printf(s, "current maximum_speed %s\n", usb_speed_string(hiusbc->max_speed));
    spin_unlock_irqrestore(&hiusbc->lock, flags);

    return 0;
}

static int hiusbc_maximum_speed_open(struct inode *inode,
    struct file *file)
{
    return single_open(file, hiusbc_maximum_speed_show, inode->i_private);
}

static const struct file_operations hiusbc_maximum_speed_fops = {
    .open           = hiusbc_maximum_speed_open,
    .read           = seq_read,
    .llseek         = seq_lseek,
    .release        = single_release,
};

static int hiusbc_current_speed_show(struct seq_file *s, void *reserved)
{
    struct hiusbc *hiusbc = s->private;
    enum usb_device_speed current_speed;
    unsigned long flags;

    spin_lock_irqsave(&hiusbc->lock, flags);
    current_speed = hiusbc_get_link_speed(hiusbc);
    seq_printf(s, "current speed:%s\n", usb_speed_string(current_speed));
    spin_unlock_irqrestore(&hiusbc->lock, flags);

    return 0;
}

static int hiusbc_current_speed_open(struct inode *inode, struct file *file)
{
    return single_open(file, hiusbc_current_speed_show, inode->i_private);
}

static const struct file_operations hiusbc_current_speed_fops = {
    .open           = hiusbc_current_speed_open,
    .read           = seq_read,
    .llseek         = seq_lseek,
    .release        = single_release,
};

static int hiusbc_lpm_show(struct seq_file *s, void *reserved)
{
    struct hiusbc *hiusbc = s->private;
    unsigned long flags;

    spin_lock_irqsave(&hiusbc->lock, flags);
    seq_printf(s, "u2 host lpm is %s\n"
              "u2 device lpm is %s\n"
              "u3 host lpm is %s\n"
              "u3 device lpm is %s\n"
              "u3 device lpm u1 accept is %s\n"
              "u3 device lpm u2 accept is %s\n"
              "u3 device lpm u1 initiate is %s\n"
              "u3 device lpm u2 initiate is %s\n",
              hiusbc->usb2_host_lpm_capable ? "on" : "off",
              hiusbc->usb2_dev_lpm_capable ? "on" : "off",
              hiusbc->usb3_host_lpm_capable ? "on" : "off",
              hiusbc->usb3_dev_lpm_capable ? "on" : "off",
              hiusbc->usb3_dev_lpm_u1_accept ? "on" : "off",
              hiusbc->usb3_dev_lpm_u2_accept ? "on" : "off",
              hiusbc->usb3_dev_lpm_u1_initiate ? "on" : "off",
              hiusbc->usb3_dev_lpm_u2_initiate ? "on" : "off");
    spin_unlock_irqrestore(&hiusbc->lock, flags);

    return 0;
}

static int hiusbc_lpm_open(struct inode *inode, struct file *file)
{
    return single_open(file, hiusbc_lpm_show, inode->i_private);
}

static const struct file_operations hiusbc_lpm_fops = {
    .open       = hiusbc_lpm_open,
    .read       = seq_read,
    .llseek     = seq_lseek,
    .release    = single_release,
};

static void ltssm_dump_on(struct hiusbc *hiusbc)
{
    unsigned long flags;
    u32 reg;

    spin_lock_irqsave(&hiusbc->lock, flags);
    hiusbc->ltssm_dump = 1;

    reg = hiusbc_readl(hiusbc->u3_link_regs,
        MPI_U3_LINK_REG_CSR_DFX_STATE_CFG_OFFSET);
    reg |= MPI_U3_LINK_REG_CSR_DFX_STATE_WR_EN_MASK;
    hiusbc_writel(reg, hiusbc->u3_link_regs,
        MPI_U3_LINK_REG_CSR_DFX_STATE_CFG_OFFSET);

    spin_unlock_irqrestore(&hiusbc->lock, flags);
}

static void ltssm_dump_off(struct hiusbc *hiusbc)
{
    unsigned long flags;
    u32 reg;

    spin_lock_irqsave(&hiusbc->lock, flags);
    hiusbc->ltssm_dump = 0;

    reg = hiusbc_readl(hiusbc->u3_link_regs,
        MPI_U3_LINK_REG_CSR_DFX_STATE_CFG_OFFSET);
    reg &= ~MPI_U3_LINK_REG_CSR_DFX_STATE_WR_EN_MASK;
    hiusbc_writel(reg, hiusbc->u3_link_regs,
        MPI_U3_LINK_REG_CSR_DFX_STATE_CFG_OFFSET);

    spin_unlock_irqrestore(&hiusbc->lock, flags);
}

static void ltssm_dump_clear(struct hiusbc *hiusbc)
{
    unsigned long flags;
    u32 reg_dfx;

    spin_lock_irqsave(&hiusbc->lock, flags);
    reg_dfx = hiusbc_readl(hiusbc->u3_link_regs,
        MPI_U3_LINK_REG_CSR_DFX_STATE_CFG_OFFSET);
    reg_dfx |= MPI_U3_LINK_REG_CSR_DFX_STATE_CLR_MASK;
    hiusbc_writel(reg_dfx, hiusbc->u3_link_regs,
        MPI_U3_LINK_REG_CSR_DFX_STATE_CFG_OFFSET);

    udelay(10); /* 10: 10us */

    reg_dfx &= ~MPI_U3_LINK_REG_CSR_DFX_STATE_CLR_MASK;
    hiusbc_writel(reg_dfx, hiusbc->u3_link_regs,
        MPI_U3_LINK_REG_CSR_DFX_STATE_CFG_OFFSET);

    spin_unlock_irqrestore(&hiusbc->lock, flags);
}

static const struct hiusbc_debugfs_cb ltssm_dump_opt[] = {
    {.string = "on", .cb = ltssm_dump_on},
    {.string = "off", .cb = ltssm_dump_off},
    {.string = "clear", .cb = ltssm_dump_clear},
};

static ssize_t hiusbc_ltssm_opt_write(struct file *file,
                                      const char __user *ubuf, size_t count,
                                      loff_t *ppos)
{
    struct seq_file *s = file->private_data;
    struct hiusbc *hiusbc = s->private;
    char buf[MAX_BUF_SIZE] = {0};
    u32 i;

    if (copy_from_user(buf, ubuf, min_t(size_t, sizeof(buf) - 1, count)))
        return -EFAULT;

    for (i = 0; i < ARRAY_SIZE(ltssm_dump_opt); i++) {
        if (!strncmp(buf, ltssm_dump_opt[i].string, strlen(ltssm_dump_opt[i].string))) {
            ltssm_dump_opt[i].cb(hiusbc);
            return count;
        }
    }

    return -EINVAL;
}

const char *ltssm_state_string[0x7f] = {
    "EDD_INIT", "EDD_RST", "EDD_PWC", "EDD_MAIN",
    "EDD_DEFAULT", "EDD_ERROR", "EI_PWC", "EI_QUIET",
    "EI_DIS_DET", "RXD_INIT", "RXD_PWC0", "RXD_RST",
    "RXD_WR0", "RXD_PWC1", "RXD_WR1", "RXD_PWC2",
    "RXD_ACTIVE", "RXD_QUIET", "POLL_PWC", "POLL_LFPS",
    "POLL_LPFSP", "POLL_PM", "POLL_RATEC", "POLL_PC",
    "POLL_RXEQ", "POLL_ACTIVE", "POLL_CONFIG", "POLL_IDLE",
    "RECOV_ACTIVE", "RECOV_CONFIG", "RECOV_IDLE", "HR_ACTIVE",
    "HR_EXIT", "CP_RATE", "CP_NORMAL", "LPBK_M",
    "LPBK_S", "LPBK_EXIT_IV_STAGE1", "LPBK_EXIT_IV_STAGE2", "LPBK_EXIT_PV",
    "U0", "U1_ENTRY_PWC", "U1_MAIN", "U1_WAIT_PV",
    "U1_EXIT_PWC0", "U1_EXIT_PWC1", "U1_EXIT_IV_STAGE1", "U1_EXIT_IV_STAGE2",
    "U1_EXIT_PV", "U2_ENTRY_PWC", "U2_MAIN", "U2_RXD",
    "U2_WAIT_PV", "U2_EXIT_PWC0", "U2_EXIT_PV", "U2_EXIT_PWC1",
    "U2_EXIT_IV_STAGE1", "U2_EXIT_IV_STAGE2", "U3_ENTRY_PWC", "U3_MAIN",
    "U3_RXD", "U3_WAIT_PV", "U3_EXIT_PWC0", "U3_EXIT_PV",
    "U3_EXIT_PWC1", "U3_EXIT_IV_STAGE1", "U3_EXIT_IV_STAGE2", "U3_FAIL_PWC",
    "RECOV_RXD_TMP", "RXD_WAIT_PHY_READY", "RXD_PWR_CHG", "RXD_RATE_CHG",
    "LPBK_PWR_CHG", "LPBK_RATE_CHG", "FAKE_U0", "EDD_RXD_P3",
    "EDD_RXD_P2", "POLL_LPFS_RATEC"
};

static void hiusbc_ltssm_read_regs(struct hiusbc *hiusbc, u32 *ltssm_dump, int dump_size)
{
#define HIUSBC_CSR_STATE_DFX_REG_NUM 33
    int index;

    for (index = 0; index < dump_size ; index++) { /* 32: max value of index */
        ltssm_dump[index] = hiusbc_readl(
            hiusbc->u3_link_regs,
            MPI_U3_LINK_REG_CSR_STATE_DFX_REG0_OFFSET + index * 4); /* 4: offset */
    }
}

static void hiusbc_ltssm_dump_regs(struct seq_file *s, u32 *ltssm_dump, int dump_size)
{
    int index;

    /* dump LTSSM DFX REGS value */
    for (index = dump_size - 1; index >= 4; index -= 4) { /* 32: initial value, 4: offset */
        seq_printf(s, "0x%x, 0x%x, 0x%x, 0x%x, \n",
                   ltssm_dump[index],
                   ltssm_dump[index - 1],  /* 1: offset */
                   ltssm_dump[index - 2],  /* 2: offset */
                   ltssm_dump[index - 3]); /* 3: offset */
    }

    if (index >= 0)
        seq_printf(s, "0x%x\n", ltssm_dump[index]);
}

static void hiusbc_ltssm_parse_state(u32 *ltssm_dump, int dump_size, u8 *state, int state_size)
{
    u64 ltssm_tmp;
    int index;
    u8 count = 0;
    u8 print_index;

    /* convert to hardware link state machine */
    for (index = dump_size - 1; index >= 0; index -= 2) { /* 32: initial value of index */
        if (count == 0)
            ltssm_tmp = ((u64)ltssm_dump[index] << (32 - count)) | /* 32: offset */
                        (ltssm_dump[index - 1] >> count);
        else if (count == 16) /* 16: value */
            ltssm_tmp = ((u64)ltssm_dump[index + 1] << (64 - count)) | /* 64: offset */
                        ((u64)ltssm_dump[index] << (32 - count)); /* 32: offset */
        else
            ltssm_tmp = ((u64)ltssm_dump[index + 1] << (64 - count)) | /* 64: offset */
                        ((u64)ltssm_dump[index] << (32 - count)) | /* 32: offset */
                        (ltssm_dump[index - 1] >> count);

        for (print_index = 1; print_index <= 9; print_index++) { /* 9: offset */
            state[count * 9 + print_index - 1] = /* 9: offset */
                (u8)(ltssm_tmp >> (64 - (print_index * 7))) & 0x7f; /* 64: offset, 7: offset */
        }
        count++;
    }
}

static void hiusbc_ltssm_print_state(struct seq_file *s, u8 *state, int state_size)
{
#define HIUSBC_ITSSM_STATE_MAX_NUM 150
    int index;

    seq_printf(s, "show ltssm:\n");

    for (index = 0; index < HIUSBC_ITSSM_STATE_MAX_NUM; index += 3) { /* 3: offset, 150: max value of index */
        seq_printf(s, "%u.%s << %u.%s << %u.%s <<\n",
                   state[index], ltssm_state_string[state[index]],
                   state[index + 1], ltssm_state_string[state[index + 1]], /* 1: offset */
                   state[index + 2], ltssm_state_string[state[index + 2]]); /* 2: offset */
    }
}

static int hiusbc_ltssm_opt_show(struct seq_file *s, void *reserved)
{
    u32 ltssm_dump[HIUSBC_CSR_STATE_DFX_REG_NUM] = {0};
    struct hiusbc *hiusbc = s->private;
    u8 state[155] = {0};
    unsigned long flags;

    spin_lock_irqsave(&hiusbc->lock, flags);

    seq_printf(s, "start dump ltssm (%s):\n",
               hiusbc->ltssm_dump ? "on" : "off");

    hiusbc_ltssm_read_regs(hiusbc, ltssm_dump, HIUSBC_CSR_STATE_DFX_REG_NUM);
    hiusbc_ltssm_dump_regs(s, ltssm_dump, HIUSBC_CSR_STATE_DFX_REG_NUM);
    hiusbc_ltssm_parse_state(ltssm_dump, HIUSBC_CSR_STATE_DFX_REG_NUM, state, sizeof(state));
    hiusbc_ltssm_print_state(s, state, sizeof(state));

    spin_unlock_irqrestore(&hiusbc->lock, flags);

    return 0;
}

static int hiusbc_ltssm_opt_open(struct inode *inode, struct file *file)
{
    return single_open(file, hiusbc_ltssm_opt_show, inode->i_private);
}

static const struct file_operations hiusbc_ltssm_fops = {
    .open       = hiusbc_ltssm_opt_open,
    .write      = hiusbc_ltssm_opt_write,
    .read       = seq_read,
    .llseek     = seq_lseek,
    .release    = single_release,
};

static int hiusbc_dev_event_counter_show(struct seq_file *s, void *reserved)
{
    struct hiusbc *hiusbc = s->private;
    unsigned long flags;

    spin_lock_irqsave(&hiusbc->lock, flags);
    seq_printf(s, "dev event counter:\n"
               "disconnect: %u\n"
               "connect: %u\n"
               "rst: %u\n"
               "plc: %u\n"
               "suspend: %u\n"
               "resume: %u\n"
               "l1_suspend: %u\n"
               "l1_resume: %u\n"
               "sof: %u\n"
               "phy_err: %u\n"
               "eb_full: %u\n"
               "unsuccess: %u\n"
               "dev_evt_interrupt: %u\n"
               "combo: %u\n",
               hiusbc->stat.disconnect_num,
               hiusbc->stat.connect_num,
               hiusbc->stat.rst_num,
               hiusbc->stat.plc_num,
               hiusbc->stat.suspend_num,
               hiusbc->stat.resume_num,
               hiusbc->stat.l1_suspend_num,
               hiusbc->stat.l1_resume_num,
               hiusbc->stat.sof_num,
               hiusbc->stat.phy_err_num,
               hiusbc->stat.eb_full_num,
               hiusbc->stat.unsuccess_num,
               hiusbc->stat.dev_event_total_num,
               hiusbc->stat.combo_num);
    spin_unlock_irqrestore(&hiusbc->lock, flags);

    return 0;
}

static int hiusbc_dev_event_open(struct inode *inode, struct file *file)
{
    return single_open(file, hiusbc_dev_event_counter_show, inode->i_private);
}

static const struct file_operations hiusbc_dev_event_fops = {
    .open       = hiusbc_dev_event_open,
    .read       = seq_read,
    .llseek     = seq_lseek,
    .release    = single_release,
};

static struct hiusbc_create_file_type create_file_type[] = {
    {"log_level",     0644,    &hiusbc_log_level_fops     },
    {"testmode",      0444,    &hiusbc_testmode_fops      },
    {"link_state",    0444,    &hiusbc_link_state_fops    },
    {"maximum_speed", 0444,    &hiusbc_maximum_speed_fops },
    {"current_speed", 0444,    &hiusbc_current_speed_fops },
    {"lpm",           0444,    &hiusbc_lpm_fops           },
    {"dev_event",     0444,    &hiusbc_dev_event_fops     },
};

void hiusbc_debugfs_init(struct hiusbc *hiusbc)
{
    struct dentry *root = NULL;
    struct dentry *file = NULL;
    struct hiusbc_create_file_type *ft = NULL;
    u32 i;

    root = debugfs_create_dir(dev_name(hiusbc->dev), usb_debug_root);
    if (IS_ERR(root)) {
        hiusbc_dbg(HIUSBC_DEBUG_ERR,
                   "Can't create 'hiusbc' debugfs\n");
        return;
    }
    hiusbc->root = root;

    hiusbc->regset = kzalloc(sizeof(*hiusbc->regset), GFP_KERNEL);
    if (!hiusbc->regset) {
        hiusbc_dbg(HIUSBC_DEBUG_ERR, "alloc regset fail!");
        debugfs_remove_recursive(root);
        hiusbc->root = NULL;
        hiusbc_dbg(HIUSBC_DEBUG_ERR, "Alloc memory failed\n");
        return;
    }

    hiusbc->regset->regs = hiusbc_regs;
    hiusbc->regset->nregs = ARRAY_SIZE(hiusbc_regs);
    hiusbc->regset->base = hiusbc->regs;

    debugfs_create_regset32("regdump", 0444, root, hiusbc->regset); /* 0444: mode */

    for (i = 0; i < ARRAY_SIZE(create_file_type); i++) {
        ft = &create_file_type[i];
        file = debugfs_create_file(ft->name, ft->mode, root, hiusbc, ft->fops);
        if (!file)
            pr_err("Can't create '%s' debugfs\n", ft->name);
    }

    if (hiusbc->max_speed == USB_SPEED_SUPER) {
        file = debugfs_create_file("ltssm_opt", HIUSBC_RW_MODE, root, hiusbc, &hiusbc_ltssm_fops);
        if (!file) {
            pr_err("Can't create '%s' debugfs\n", "ltssm_opt");
        }
    }
}

void hiusbc_debugfs_exit(struct hiusbc *hiusbc)
{
    if (hiusbc->root) {
        debugfs_remove_recursive(hiusbc->root);
    }

    if (hiusbc->regset) {
        kfree(hiusbc->regset);
        hiusbc->regset = NULL;
    }
}
