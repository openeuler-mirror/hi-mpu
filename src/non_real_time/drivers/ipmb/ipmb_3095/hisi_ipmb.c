// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * ipmb module sdk interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */


#include <asm/io.h>
#include <asm/uaccess.h>
#include <linux/module.h>
#include <linux/types.h>
#include <linux/errno.h>
#include <linux/wait.h>
#include <linux/spinlock.h>
#include <linux/poll.h>
#include <linux/cdev.h>
#include <linux/ioctl.h>
#include <linux/interrupt.h>
#include <linux/jiffies.h>
#include <linux/sched.h>
#include <linux/slab.h>
#include <linux/kthread.h>
#include <linux/of_irq.h>
#include <linux/of_address.h>
#include "comm_knl_api.h"
#include "lp_subsys_csr_addr_define.h"
#include "lp_subsys_c_union_define.h"
#include "lp_subsys.h"
#include "ipmb_addr_define.h"
#include "hisi_ipmb_interrupt.h"
#include "hisi_ipmb_ioctl.h"
#include "../../dfx/dfx_3095/dfx_module_api.h"
#include "hisi_ipmb.h"

static ipmb_mgr_s g_ipmb_mgr;

ipmb_mgr_s *ipmb_get_mgr(void)
{
    return &g_ipmb_mgr;
}

void ipmb_core_enable(u32 bus_id)
{
    void __iomem *ipmb_base_addr;
    unsigned long flags = 0;
    u32 status;

    ipmb_base_addr = g_ipmb_mgr.infra_ipmb_map_addr[bus_id];

    spin_lock_irqsave(&g_ipmb_mgr.ipmb_devp.ipmb_core_lock[bus_id], flags);
    status = readl(ipmb_base_addr + IPMB_CTR_OFFSET_ADDR);
    status |= IPMB_CTR_CORE_EN;
    writel(status, ipmb_base_addr + IPMB_CTR_OFFSET_ADDR);
    spin_unlock_irqrestore(&g_ipmb_mgr.ipmb_devp.ipmb_core_lock[bus_id], flags);

    return;
}

void ipmb_interrupt_enable(u32 bus_id)
{
    void __iomem *ipmb_base_addr;
    unsigned long flags = 0;
    u32 status;

    ipmb_base_addr = g_ipmb_mgr.infra_ipmb_map_addr[bus_id];

    spin_lock_irqsave(&g_ipmb_mgr.ipmb_devp.ipmb_core_lock[bus_id], flags);
    status = readl(ipmb_base_addr + IPMB_CTR_OFFSET_ADDR);
    status |= IPMB_CTR_IEN | IPMB_CTR_TRAN_IEN;
    writel(status, ipmb_base_addr + IPMB_CTR_OFFSET_ADDR);
    spin_unlock_irqrestore(&g_ipmb_mgr.ipmb_devp.ipmb_core_lock[bus_id], flags);

    return;
}

void ipmb_core_disable(u32 bus_id)
{
    void __iomem *ipmb_base_addr;
    unsigned long flags = 0;
    u32 status;

    ipmb_base_addr = g_ipmb_mgr.infra_ipmb_map_addr[bus_id];
    /*
     * 当前中断禁能已经拆开，保持当前软件处理，没有问题。
     * ps:增加用例在数据收发过程中主动dis int 和 core观察，后续数据收发能否正常
     */
    spin_lock_irqsave(&g_ipmb_mgr.ipmb_devp.ipmb_core_lock[bus_id], flags);
    status = readl(ipmb_base_addr + IPMB_CTR_OFFSET_ADDR) & 0xff;
    status &= ~IPMB_CTR_CORE_EN;
    writel(status, ipmb_base_addr + IPMB_CTR_OFFSET_ADDR);
    spin_unlock_irqrestore(&g_ipmb_mgr.ipmb_devp.ipmb_core_lock[bus_id], flags);

    return;
}

void ipmb_interrupt_disable(u32 bus_id)
{
    void __iomem *ipmb_base_addr;
    unsigned long flags = 0;
    u32 status;

    ipmb_base_addr = g_ipmb_mgr.infra_ipmb_map_addr[bus_id];

    spin_lock_irqsave(&g_ipmb_mgr.ipmb_devp.ipmb_core_lock[bus_id], flags);
    status = readl(ipmb_base_addr + IPMB_CTR_OFFSET_ADDR) & 0x7;
    status &= IPMB_CTR_CORE_EN;
    writel(status, ipmb_base_addr + IPMB_CTR_OFFSET_ADDR);
    spin_unlock_irqrestore(&g_ipmb_mgr.ipmb_devp.ipmb_core_lock[bus_id], flags);

    return;
}

u32 ipmb_get_rx_fifo_len(void __iomem *ipmb_base_addr)
{
    u32 reg_val = readl(ipmb_base_addr + IPMB_RCV_NUM_OFFSET_ADDR);
    u32 is_full;

    is_full = ((reg_val >> IPMB_RXFULL_OFF) & 0x01);
    if (is_full) {
        return MAX_IPMB_FIFO_LEN;
    }

    return reg_val & 0xff;
}

void ipmb_fifo_read(void __iomem *ipmb_base_addr, u8 *buf, u8 len)
{
    u8 tmp[IPMB_MAX_RD_LEN];
    u8 *data = (buf == NULL) ? tmp : buf;

    while (len--) {
        *(data++) = (u8)(readl(ipmb_base_addr + IPMB_TXR_OFFSET_ADDR) & 0xff);
    }
}

static s32 ipmb_init_irq(struct device_node *node)
{
    s32 ret;
    u32 id;

    for (id = 0; id < g_ipmb_mgr.max_ipmb_bus_num; id++) {
        /* 先关闭中断，再注册IRQ，因为芯片默认中断是开的 */
        ipmb_interrupt_disable(id);

        ret = sprintf_s(g_ipmb_mgr.ipmb_irq_name[id], IPMB_NAME_LEN, "ipmb%u", id);
        if (ret == -1) {
            LOG(LOG_ERROR, "get ipmb_irq_name failed, id(%u)", id);
            goto err_exit;
        }

        g_ipmb_mgr.irq_flag[id] = id;
        g_ipmb_mgr.ipmb_virq[id] = irq_of_parse_and_map(node, id);
        if (g_ipmb_mgr.ipmb_virq[id] == 0) {
            ret = -EINVAL;
            LOG(LOG_ERROR, "ipmb irq_of_parse_and_map is invalid, id(%u)", id);
            goto err_exit;
        }

        ret = request_irq(g_ipmb_mgr.ipmb_virq[id], ipmb_irq_handler, 0, g_ipmb_mgr.ipmb_irq_name[id],
                          &g_ipmb_mgr.irq_flag[id]);
        if (ret) {
            g_ipmb_mgr.ipmb_virq[id] = 0;
            LOG(LOG_ERROR, "can't get assigned irq ipmb%d, Return code is %d", id, ret);
            goto err_exit;
        }
    }

    return 0;

err_exit:
    while (id) {
        id--;
        free_irq(g_ipmb_mgr.ipmb_virq[id], &g_ipmb_mgr.irq_flag[id]);
        g_ipmb_mgr.ipmb_virq[id] = 0;
    }

    return ret;
}

static void ipmb_free_irq(void)
{
    u32 i;

    /* 释放中断处理函数 */
    for (i = 0; i < g_ipmb_mgr.max_ipmb_bus_num; i++) {
        if (g_ipmb_mgr.ipmb_virq[i] == 0) {
            continue;
        }
        free_irq(g_ipmb_mgr.ipmb_virq[i], &g_ipmb_mgr.irq_flag[i]);
        g_ipmb_mgr.ipmb_virq[i] = 0;
    }

    return;
}

static void ipmb_ioremap_exit(void)
{
    u32 drv_id;

    for (drv_id = 0; drv_id < g_ipmb_mgr.max_ipmb_bus_num; drv_id++) {
        if (g_ipmb_mgr.infra_ipmb_map_addr[drv_id]) {
            iounmap(g_ipmb_mgr.infra_ipmb_map_addr[drv_id]);
            g_ipmb_mgr.infra_ipmb_map_addr[drv_id] = NULL;
        }
    }

    return;
}

static s32 ipmb_ioremap(struct device_node *node)
{
    u32 drv_id;

    for (drv_id = 0; drv_id < g_ipmb_mgr.max_ipmb_bus_num; drv_id++) {
        g_ipmb_mgr.infra_ipmb_map_addr[drv_id] = of_iomap(node, drv_id);
        if (!g_ipmb_mgr.infra_ipmb_map_addr[drv_id]) {
            LOG(LOG_ERROR, "of_iomap error, drv_id: %u", drv_id);
            goto err_exit;
        }
    }

    return 0;

err_exit:
    ipmb_ioremap_exit();
    return -EIO;
}

static void ipmb_clear_rx_fifo(u32 bus_id)
{
    void __iomem *ipmb_base_addr;
    u8 data_len;

    ipmb_base_addr = g_ipmb_mgr.infra_ipmb_map_addr[bus_id];
    data_len = (u8)ipmb_get_rx_fifo_len(ipmb_base_addr);
    ipmb_fifo_read(ipmb_base_addr, NULL, data_len);
}

s32 ipmb_reset_buffer(u32 bus)
{
    s32 ret;

    ret = down_interruptible(&g_ipmb_mgr.ipmb_devp.ipmb_w_sem[bus]);
    if (ret) {
        LOG(LOG_ERROR, "get ipmb write sem failed, bus: %u", bus);
        return ret;
    }
    g_ipmb_mgr.ipmb_data_buf.w_flag[bus] = 0;
    up(&g_ipmb_mgr.ipmb_devp.ipmb_w_sem[bus]);

    spin_lock_irq(&g_ipmb_mgr.ipmb_devp.ipmb_r_lock[bus]);
    g_ipmb_mgr.ipmb_data_buf.ipmb_msg_queue[bus].cnt = 0;
    g_ipmb_mgr.ipmb_data_buf.ipmb_msg_queue[bus].head = 0;
    g_ipmb_mgr.ipmb_data_buf.ipmb_msg_queue[bus].tail = 0;
    g_ipmb_mgr.ipmb_data_buf.ipmb_msg_queue[bus].vld = false;
    /* 清空ipmb 接收fifo的残留数据 */
    ipmb_clear_rx_fifo(bus);
    spin_unlock_irq(&g_ipmb_mgr.ipmb_devp.ipmb_r_lock[bus]);
    return 0;
}

s32 ipmb_buf_init(u32 bus)
{
    s32 ret;
    u8 idx;

    ret = ipmb_reset_buffer(bus);
    if (ret) {
        return ret;
    }
    spin_lock_irq(&g_ipmb_mgr.ipmb_devp.ipmb_r_lock[bus]);
    if (g_ipmb_mgr.ipmb_data_buf.ipmb_msg_queue[bus].ipmb_msg_buf[0].buf != NULL) {
        g_ipmb_mgr.ipmb_data_buf.ipmb_msg_queue[bus].vld = true;
        spin_unlock_irq(&g_ipmb_mgr.ipmb_devp.ipmb_r_lock[bus]);
        return 0;
    }
    spin_unlock_irq(&g_ipmb_mgr.ipmb_devp.ipmb_r_lock[bus]);

    for (idx = 0; idx < MAX_IPMB_MSG_NUM; idx++) {
        g_ipmb_mgr.ipmb_data_buf.ipmb_msg_queue[bus].ipmb_msg_buf[idx].buf = (u8 *)kzalloc(MAX_MSG_LEN, GFP_KERNEL);
        if (!g_ipmb_mgr.ipmb_data_buf.ipmb_msg_queue[bus].ipmb_msg_buf[idx].buf) {
            break;
        }
    }

    if (idx >= MAX_IPMB_MSG_NUM) {
        spin_lock_irq(&g_ipmb_mgr.ipmb_devp.ipmb_r_lock[bus]);
        g_ipmb_mgr.ipmb_data_buf.ipmb_msg_queue[bus].vld = true;
        spin_unlock_irq(&g_ipmb_mgr.ipmb_devp.ipmb_r_lock[bus]);
        return 0;
    }

    while ((idx--) > 0) {
        kfree(g_ipmb_mgr.ipmb_data_buf.ipmb_msg_queue[bus].ipmb_msg_buf[idx].buf);
        g_ipmb_mgr.ipmb_data_buf.ipmb_msg_queue[bus].ipmb_msg_buf[idx].buf = NULL;
    }
    return -ENOMEM;
}

static void ipmb_buf_clean(void)
{
    u8 i, j;

    for (i = 0; i < g_ipmb_mgr.max_ipmb_bus_num; i++) {
        for (j = 0; j < MAX_IPMB_MSG_NUM; j++) {
            if (g_ipmb_mgr.ipmb_data_buf.ipmb_msg_queue[i].ipmb_msg_buf[j].buf) {
                kfree(g_ipmb_mgr.ipmb_data_buf.ipmb_msg_queue[i].ipmb_msg_buf[j].buf);
                g_ipmb_mgr.ipmb_data_buf.ipmb_msg_queue[i].ipmb_msg_buf[j].buf = NULL;
            }
        }
    }

    return;
}

s32 ipmb_reset(u32 bus_id)
{
    void __iomem *ipmb_base_addr;
    u32 rst_cfg_val, sr;
    u32 times = 0;
    s32 ret;

    rst_cfg_val = BIT(bus_id + IPMB_RST_START_BIT);

    ipmb_base_addr = g_ipmb_mgr.infra_ipmb_map_addr[bus_id];

    for (;;) {
        if (times > IPMB_WAIT_IDLE_TIMEOUT) {
            LOG(LOG_WARN, "wait bus(%u) sr2 timeout", bus_id);
            break;
        }
        sr = readl(ipmb_base_addr + IPMB_SR_OFFSET_ADDR);
        if ((sr & IPMB_SR_TRANS_BUSY) == 0) {
            break;
        }
        times += MSLEEP_MIN_MS;
        msleep(MSLEEP_MIN_MS);
    }

    spin_lock_irq(&g_ipmb_mgr.ipmb_devp.ipmb_core_lock[bus_id]);
    ret = m_reset_handle(LP_SUBSYS_CSR_LPSC_SRST_REQ1_OFFSET_ADDR, rst_cfg_val);
    spin_unlock_irq(&g_ipmb_mgr.ipmb_devp.ipmb_core_lock[bus_id]);
    if (ret) {
        LOG(LOG_ERROR, "ipmb_reset: bus[%u] error, ret = %d", bus_id, ret);
        return ret;
    }

    /* 复位，相应通道上的存放IPMB数据的空间置为0 */
    ret = ipmb_reset_buffer(bus_id);
    if (ret) {
        return ret;
    }

    return 0;
}

s32 ipmb_force_reset(u32 bus_id)
{
    u32 rst_cfg_val;
    s32 ret;

    rst_cfg_val = BIT(bus_id + IPMB_RST_START_BIT);
    spin_lock_irq(&g_ipmb_mgr.ipmb_devp.ipmb_core_lock[bus_id]);
    ret = m_reset_handle(LP_SUBSYS_CSR_LPSC_SRST_REQ1_OFFSET_ADDR, rst_cfg_val);
    spin_unlock_irq(&g_ipmb_mgr.ipmb_devp.ipmb_core_lock[bus_id]);
    if (ret) {
        LOG(LOG_ERROR, "ipmb_reset: bus[%u] error, ret = %d", bus_id, ret);
        return ret;
    }

    /* 复位，相应通道上的存放IPMB数据的空间置为0 */
    ret = ipmb_reset_buffer(bus_id);
    if (ret) {
        return ret;
    }

    return 0;
}

static void ipmb_sem_init(void)
{
    u32 i;

    for (i = 0; i < g_ipmb_mgr.max_ipmb_bus_num; i++) {
        init_mutex(&g_ipmb_mgr.ipmb_devp.ipmb_write_access_sem[i]);
        init_mutex(&g_ipmb_mgr.ipmb_devp.ipmb_read_access_sem[i]);
        init_mutex(&g_ipmb_mgr.ipmb_devp.ipmb_cfg_sem[i]);
        init_mutex(&g_ipmb_mgr.ipmb_devp.ipmb_w_sem[i]);
    }

    return;
}

static void ipmb_queue_init(void)
{
    u32 i;

    for (i = 0; i < g_ipmb_mgr.max_ipmb_bus_num; i++) {
        init_waitqueue_head(&g_ipmb_mgr.ipmb_devp.ipmb_w_wait[i]);
        init_waitqueue_head(&g_ipmb_mgr.ipmb_devp.ipmb_r_wait[i]);
    }

    init_waitqueue_head(&g_ipmb_mgr.ipmb_check_wait);

    return;
}

static void ipmb_spin_lock_init(void)
{
    u32 i;

    for (i = 0; i < g_ipmb_mgr.max_ipmb_bus_num; i++) {
        spin_lock_init(&g_ipmb_mgr.ipmb_devp.ipmb_r_lock[i]);
        spin_lock_init(&g_ipmb_mgr.ipmb_devp.ipmb_core_lock[i]);
    }

    return;
}

static s32 ipmb_get_bus_num(const struct device_node *node, u32 *bus_num)
{
    s32 ret;

    ret = of_property_read_u32(node, "max_ipmb_bus_num", bus_num);
    if (ret) {
        LOG(LOG_ERROR, "cannot get max_ipmb_bus_num from dtb!");
        return ret;
    }

    if (*bus_num > MAX_IPMB_NUM) {
        LOG(LOG_ERROR, "get bus num(%u) out of range[0, %u]", *bus_num, MAX_IPMB_NUM);
        return -EINVAL;
    }

    return 0;
}

static const struct file_operations g_ipmc_ipmb_fops = {
    .unlocked_ioctl = ipmb_ioctl,
    .owner = THIS_MODULE,
};

static s32 ipmb_probe(struct platform_device *pdev)
{
    struct device_node *node = pdev->dev.of_node;
    s32 ret;

    ret = ipmb_get_bus_num(node, &g_ipmb_mgr.max_ipmb_bus_num);
    if (ret) {
        return ret;
    }

    ret = ipmb_ioremap(node);
    if (ret) {
        return ret;
    }

    ret = ipmb_init_irq(node);
    if (ret) {
        LOG(LOG_ERROR, "ipmb_init_irq err");
        goto irq_err;
    }

    ipmb_sem_init();
    ipmb_queue_init();
    ipmb_spin_lock_init();

    ret = dfx_dump_register("ipmb", DFX_DUMP_IDX_IPMB, ipmb_dfx_dump, NULL);
    if (ret) {
        LOG(LOG_ERROR, "ipmb dfx dump register failed, ret(%d)", ret);
        goto dfx_err;
    }

    dev_set_drvdata(&pdev->dev, &g_ipmb_mgr);
    ret = comm_init_dev(&g_ipmb_mgr.ipmb_dev, &g_ipmc_ipmb_fops, DEV_IPMB_NAME_KER);
    if (ret) {
        LOG(LOG_ERROR, "comm_init_dev err");
        goto dev_err;
    }

    LOG(LOG_INFO, "ipmb dev init success");
    return 0;

dev_err:
    dfx_dump_unregister(DFX_DUMP_IDX_IPMB);

dfx_err:
    ipmb_free_irq();

irq_err:
    ipmb_ioremap_exit();

    return ret;
}

static s32 ipmb_remove(struct platform_device *pdev)
{
    u32 i;

    /* 字符设备清除 */
    comm_cleanup_dev(&g_ipmb_mgr.ipmb_dev);
    dfx_dump_unregister(DFX_DUMP_IDX_IPMB);
    ipmb_free_irq();
    /* 卸载ipmb时，复位ipmb */
    for (i = 0; i < g_ipmb_mgr.max_ipmb_bus_num; i++) {
        (void)ipmb_reset(i);
    }
    ipmb_ioremap_exit();
    ipmb_buf_clean();
    return 0;
}

static const struct of_device_id g_ipmb_dt_its[] = {
    { .compatible = "hisilicon, hisi-ipmb"}, {}
};

static struct platform_driver g_ipmb_driver = {
    .driver = {
        .name = DEV_IPMB_NAME_KER,
        .of_match_table = g_ipmb_dt_its,
    },
    .probe = ipmb_probe,
    .remove = ipmb_remove,
};
module_platform_driver(g_ipmb_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("ipmb driver");
