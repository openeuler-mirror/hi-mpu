// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Public module disp_subsys interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#include <linux/module.h>
#include <linux/slab.h>
#include <linux/init.h>
#include <linux/platform_device.h>
#include <linux/types.h>
#include <linux/spinlock_types.h>
#include <linux/io.h>
#include "disp_subsys_csr_addr_define.h"
#include "comm_knl_api.h"
#include "disp_subsys.h"

static disp_subsys_mgr_s g_disp_subsys_mgr = { 0 };

s32 disp_subsys_init(void)
{
    if (atomic_read(&g_disp_subsys_mgr.init_flag)) {
        return 0;
    }

    g_disp_subsys_mgr.virt_base = (unsigned long)(uintptr_t)ioremap(DISP_SUBSYS_REG_BASE_ADDR, DISP_SUBSYS_REG_SIZE);
    if (!g_disp_subsys_mgr.virt_base) {
        return -ENOMEM;
    }

    spin_lock_init(&g_disp_subsys_mgr.lock);
    atomic_set(&g_disp_subsys_mgr.init_flag, 1);

    return 0;
}

s32 disp_subsys_exit(void)
{
    if (atomic_read(&g_disp_subsys_mgr.init_flag)) {
        atomic_set(&g_disp_subsys_mgr.init_flag, 0);
        iounmap((void *)(uintptr_t)g_disp_subsys_mgr.virt_base);
    }

    return 0;
}

s32 disp_subsys_reg_read(u32 reg_offset, u32 *reg_val)
{
    unsigned long irqflags = 0;

    if (reg_offset >= DISP_SUBSYS_REG_SIZE || reg_val == NULL) {
        LOG(LOG_ERROR, "display reg read reg_offset(0x%x) or reg_val invalid!", reg_offset);
        return -EINVAL;
    }

    if (atomic_read(&g_disp_subsys_mgr.init_flag) == 0 || g_disp_subsys_mgr.virt_base == 0) {
        return -ENODEV;
    }

    spin_lock_irqsave(&g_disp_subsys_mgr.lock, irqflags);
    *reg_val = readl((void *)(uintptr_t)(g_disp_subsys_mgr.virt_base + reg_offset));
    spin_unlock_irqrestore(&g_disp_subsys_mgr.lock, irqflags);

    return 0;
}
EXPORT_SYMBOL(disp_subsys_reg_read);


s32 disp_subsys_reg_write(u32 reg_offset, u32 reg_val)
{
    unsigned long irqflags = 0;

    if (atomic_read(&g_disp_subsys_mgr.init_flag) == 0 || g_disp_subsys_mgr.virt_base == 0) {
        printk("write error!");
        return -ENODEV;
    }

    spin_lock_irqsave(&g_disp_subsys_mgr.lock, irqflags);
    writel(reg_val, (void *)(uintptr_t)(g_disp_subsys_mgr.virt_base + reg_offset));
    spin_unlock_irqrestore(&g_disp_subsys_mgr.lock, irqflags);

    return 0;
}
EXPORT_SYMBOL(disp_subsys_reg_write);

s32 disp_subsys_reg_read_write(u32 reg_offset, u32 reg_mask, u32 val)
{
    unsigned long irqflags = 0;
    u32 reg_val;

    if (reg_offset >= DISP_SUBSYS_REG_SIZE) {
        LOG(LOG_ERROR, "display reg read reg_offset(0x%x) invalid!", reg_offset);
        return -ENODEV;
    }

    if (atomic_read(&g_disp_subsys_mgr.init_flag) == 0 || g_disp_subsys_mgr.virt_base == 0) {
        return -ENODEV;
    }

    spin_lock_irqsave(&g_disp_subsys_mgr.lock, irqflags);
    reg_val = readl((void *)(uintptr_t)(g_disp_subsys_mgr.virt_base + reg_offset));
    reg_val &= ~reg_mask;
    reg_val |= (val & reg_mask);
    writel(reg_val, (void *)(uintptr_t)(g_disp_subsys_mgr.virt_base + reg_offset));
    spin_unlock_irqrestore(&g_disp_subsys_mgr.lock, irqflags);

    return 0;
}
EXPORT_SYMBOL(disp_subsys_reg_read_write);

s32 disp_subsys_reg_set_bits(u32 reg_offset, u32 reg_mask, u32 set_bit)
{
    unsigned long irqflags = 0;
    u32 reg_val;

    if (reg_offset >= DISP_SUBSYS_REG_SIZE) {
        LOG(LOG_ERROR, "display reg read reg_offset(0x%x) invalid!", reg_offset);
        return -ENODEV;
    }

    if (atomic_read(&g_disp_subsys_mgr.init_flag) == 0 || g_disp_subsys_mgr.virt_base == 0) {
        return -ENODEV;
    }

    spin_lock_irqsave(&g_disp_subsys_mgr.lock, irqflags);
    reg_val = readl((void *)(uintptr_t)(g_disp_subsys_mgr.virt_base + reg_offset));
    reg_val &= ~reg_mask;

    if (set_bit) {
        reg_val |= reg_mask;
    }

    writel(reg_val, (void *)(uintptr_t)(g_disp_subsys_mgr.virt_base + reg_offset));
    spin_unlock_irqrestore(&g_disp_subsys_mgr.lock, irqflags);

    return 0;
}
EXPORT_SYMBOL(disp_subsys_reg_set_bits);

s32 disp_subsys_ready(void)
{
    if (atomic_read(&g_disp_subsys_mgr.init_flag)) {
        return 1;
    }

    return 0;
}
EXPORT_SYMBOL(disp_subsys_ready);
