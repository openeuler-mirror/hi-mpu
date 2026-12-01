// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: Block Transfer ucmi Driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/of_irq.h>
#include <linux/spinlock.h>
#include <linux/types.h>
#include "comm_knl_api.h"
#include "bt_protocol.h"
#include "physic_bt_comm.h"
#include "bt_adapter.h"
#include "dfx_module_api.h"
#include "ucmi_bus.h"
#include "bt_core.h"
#include "ucmi_bt.h"

static s32 ucmi_bt_user_init(void *p)
{
    phy_bt_priv_s *priv = p;
    bt_dev_s *dev = (bt_dev_s *)priv->parent;
    ucmi_bus_dev_s *ucmi_dev = (ucmi_bus_dev_s *)dev->bus;
    s32 ret;

    ret = ucmi_slave_user_init(ucmi_dev);
    if (ret) {
        return ret;
    }

    return physic_bt_init(priv);
}

static irqreturn_t ucmi_bt_isr(s32 irq, void *p)
{
    phy_bt_priv_s *priv = NULL;
    u_bt_ctrl bt_ctrl;
    bt_dev_s *dev = p;
    u32 i;

    for (i = 0; i < dev->priv_count; i++) {
        priv = (phy_bt_priv_s *)dev->priv[i];
        bt_ctrl.val = readl(priv->base + BT_CSR_CTRL_OFFSET_ADDR);
        if (bt_ctrl.bits.h2b_ant) {
            (void)physic_bt_irq_handler(priv);
        }
    }

    return IRQ_HANDLED;
}

static irqreturn_t ucmi_err_isr(s32 irq, void *p)
{
    phy_bt_priv_s *priv = NULL;
    bt_dev_s *dev = p;
    u8 bt_rst_flag = 0;
    u32 i;

    if (ucmi_irq_process(dev->bus, &bt_rst_flag)) {
        LOG(LOG_ERROR, "ucmi err isr group id %u process failed", dev->group_id);
        return IRQ_HANDLED;
    }

    if (bt_rst_flag) {
        for (i = 0; i < dev->priv_count; i++) {
            priv = (phy_bt_priv_s *)dev->priv[i];
            physic_bt_init(priv);
        }
    }

    return IRQ_HANDLED;
}

static s32 ucmi_bt_reset_handler(unsigned long para)
{
    bt_dev_s *bt_dev = (bt_dev_s *)(uintptr_t)para;
    phy_bt_priv_s *priv = NULL;
    u32 i;

    if (ucmi_slave_rst_init(bt_dev->bus)) {
        LOG(LOG_ERROR, "ucmi:%u rst init failed", bt_dev->group_id);
        return -EFAULT;
    }

    for (i = 0; i < bt_dev->priv_count; i++) {
        priv = (phy_bt_priv_s *)bt_dev->priv[i];
        physic_bt_init(priv);
    }

    return 0;
}

static void ucmi_bt_ops_init(bt_dev_s *bt_dev)
{
    bt_dev->ops.init = ucmi_bt_user_init;
    bt_dev->ops.exit = physic_bt_exit;
    bt_dev->ops.read = physic_bt_recv_data;
    bt_dev->ops.write = physic_bt_send_data;
    bt_dev->ops.set_atn = physic_bt_set_sms_ant;
}

static void ucmi_bt_irq_deinit(bt_dev_s *bt_dev)
{
    ucmi_bus_dev_s *ucmi_dev = (ucmi_bus_dev_s *)bt_dev->bus;

    if (ucmi_dev->bt_irq) {
        free_irq(ucmi_dev->bt_irq, bt_dev);
        ucmi_dev->bt_irq = 0;
    }

    if (ucmi_dev->ucmi_irq) {
        free_irq(ucmi_dev->ucmi_irq, bt_dev);
        ucmi_dev->ucmi_irq = 0;
    }
}

static s32 ucmi_bt_irq_init(bt_dev_s *bt_dev)
{
    ucmi_bus_dev_s *ucmi_dev = (ucmi_bus_dev_s *)bt_dev->bus;
    u32 irq_bt, irq_ucmi;

    irq_bt = irq_of_parse_and_map(bt_dev->dev->of_node, 0);
    irq_ucmi = irq_of_parse_and_map(bt_dev->dev->of_node, 1);
    if (!irq_bt || !irq_ucmi) {
        LOG(LOG_ERROR, "bt[group id:%u] parse irq failed. irq_bt[%u], irq_ucmi[%u]", bt_dev->group_id,
            irq_bt, irq_ucmi);
        return -ENODEV;
    }

    if (request_irq(irq_bt, ucmi_bt_isr, 0, dev_name(bt_dev->dev), bt_dev)) {
        LOG(LOG_ERROR, "bt[group id:%u] request irq_bt failed.", bt_dev->group_id);
        return -ENODEV;
    }

    if (request_irq(irq_ucmi, ucmi_err_isr, 0, dev_name(bt_dev->dev), bt_dev)) {
        LOG(LOG_ERROR, "bt[group id:%u] request irq_ucmi failed.", bt_dev->group_id);
        free_irq(irq_bt, bt_dev);
        return -ENODEV;
    }

    ucmi_dev->bt_irq = irq_bt;
    ucmi_dev->ucmi_irq = irq_ucmi;

    return 0;
}

static void ucmi_info_dump(ucmi_dfx_info_s *dfx_info)
{
    KBOX_MSG(KBOX_DUMP, "MST_MODE_ERR_CNT:%llu\n", dfx_info->mst_mode_err_cnt);
    KBOX_MSG(KBOX_DUMP, "MST_INVAL_RD_CNT:%llu\n", dfx_info->mst_invalid_rd_cnt);
    KBOX_MSG(KBOX_DUMP, "MST_INVAL_WR_CNT:%llu\n", dfx_info->mst_invalid_wr_cnt);
    KBOX_MSG(KBOX_DUMP, "MST_RD_OT_ERR_CNT:%llu\n", dfx_info->mst_rd_ot_err_cnt);
    KBOX_MSG(KBOX_DUMP, "MST_RD_CRC_ERR_CNT:%llu\n", dfx_info->mst_rd_crc_err_cnt);
    KBOX_MSG(KBOX_DUMP, "SLV_WR_DISCARD_ERR_CNT:%llu\n", dfx_info->slv_wr_discard_err_cnt);
    KBOX_MSG(KBOX_DUMP, "SLV_RD_CRC_ERR_CNT:%llu\n", dfx_info->slv_rd_crc_err_cnt);
    KBOX_MSG(KBOX_DUMP, "SLV_WR_CRC_ERR_CNT:%llu\n", dfx_info->slv_wr_crc_err_cnt);
    KBOX_MSG(KBOX_DUMP, "SLV_AXI_RESP_ERR_CNT:%llu\n", dfx_info->slv_axi_resp_err_cnt);
    KBOX_MSG(KBOX_DUMP, "SLV_AXI_OT_ERR_ERR_CNT:%llu\n", dfx_info->slv_axi_ot_err_cnt);
    KBOX_MSG(KBOX_DUMP, "SLV_PKT_ERR_CNT:%llu\n", dfx_info->slv_pkt_err_cnt);
    KBOX_MSG(KBOX_DUMP, "SLV_RX_FIFO_FULL_CNT:%llu\n", dfx_info->slv_rx_fifo_full_cnt);
    KBOX_MSG(KBOX_DUMP, "SLV_FSM_ERR_CNT:%llu\n", dfx_info->slv_fsm_err_cnt);
    KBOX_MSG(KBOX_DUMP, "MST_RX_FIFO_FULL_CNT:%llu\n", dfx_info->mst_rx_fifo_full_cnt);
    KBOX_MSG(KBOX_DUMP, "UCMI_PARE_CHECK_ERR_CNT:%llu\n", dfx_info->ucmi_pare_check_err_cnt);
    KBOX_MSG(KBOX_DUMP, "AXI_M_POISON_ERR_CNT:%llu\n", dfx_info->axi_m_poison_err_cnt);
    KBOX_MSG(KBOX_DUMP, "UCMI_SOFT_RST_CNT:%llu\n", dfx_info->ucmi_soft_rst_cnt);
}

static void ucmi_dfx_dump(void *arg)
{
    ucmi_bus_dev_s *ucmi_dev = (ucmi_bus_dev_s *)arg;
    
    if (!ucmi_dev) {
        LOG(LOG_ERROR, "ucmi_dev is null");
        return;
    }
    
    LOG(LOG_PRINT, "ucmi-%u dfx dump", ucmi_dev->ucmi_id);
    ucmi_info_dump(&ucmi_dev->dfx_info);

    return;
}

static int init_priv_data(bt_dev_s *bt_dev)
{
    phy_bt_priv_s *priv_bt;  // 将变量声明移到循环外部

    for (u32 i = 0; i < bt_dev->priv_count; i++) {
        bt_dev->priv[i] = devm_kzalloc(bt_dev->dev, sizeof(phy_bt_priv_s), GFP_KERNEL);
        if (bt_dev->priv[i] == NULL) {
            LOG(LOG_ERROR, "ucmi bt priv:%u alloc failed", i);
            return -ENOMEM;
        }

        priv_bt = (phy_bt_priv_s *)(bt_dev->priv[i]);  // 使用已声明的变量
        if (bt_priv_init(bt_dev->dev, priv_bt, i)) {
            LOG(LOG_ERROR, "ucmi bt priv:%u init failed", i);
            return -ENODEV;
        }
        priv_bt->parent = bt_dev;
    }
    return 0;
}

static int init_resources(bt_dev_s *bt_dev)
{
    if (ucmi_slave_resource_init(bt_dev)) {
        return -ENOMEM;
    }

    if (ucmi_bt_irq_init(bt_dev)) {
        ucmi_slave_resource_deinit(bt_dev);
        return -ENOMEM;
    }

    return 0;
}

static int register_dfx_and_reset(bt_dev_s *bt_dev, subsys_rst_callbacks_s *rst_handle)
{
    if (dfx_dump_register(bt_dev->group_id ? "ucmi1" : "ucmi0",
                          bt_dev->group_id ? DFX_DUMP_IDX_UCMI1 : DFX_DUMP_IDX_UCMI0, ucmi_dfx_dump, bt_dev->bus)) {
        LOG(LOG_ERROR, "ucmi-%u dfx dump register failed!", bt_dev->group_id);
        ucmi_bt_irq_deinit(bt_dev);
        ucmi_slave_resource_deinit(bt_dev);
        return -EINVAL;
    }

    rst_handle->raise_handle = ucmi_bt_reset_handler;
    if (subsys_rst_callback_register(bt_dev->group_id ? SUBSYS_RST_PCIE1 : SUBSYS_RST_PCIE0,
                                     CB_ID_UCMI_BT, rst_handle, (uintptr_t)bt_dev)) {
        LOG(LOG_ERROR, "ucmi:%u rst callback register failed", bt_dev->group_id);
        dfx_dump_unregister(bt_dev->group_id ? DFX_DUMP_IDX_UCMI1 : DFX_DUMP_IDX_UCMI0);
        ucmi_bt_irq_deinit(bt_dev);
        ucmi_slave_resource_deinit(bt_dev);
        return -EINVAL;
    }

    return 0;
}

s32 ucmi_bt_init(bt_dev_s *bt_dev)
{
    subsys_rst_callbacks_s rst_handle = { NULL };
    int ret;

    bt_dev->priv_count = bt_dev->group_id == 0 ? UCMI0_BT_MAX : UCMI1_BT_MAX;

    bt_dev->priv = devm_kzalloc(bt_dev->dev, sizeof(void *) * bt_dev->priv_count, GFP_KERNEL);
    if (bt_dev->priv == NULL) {
        LOG(LOG_ERROR, "ucmi bt priv alloc failed");
        return -ENOMEM;
    }

    ret = init_priv_data(bt_dev);
    if (ret) {
        return ret;
    }

    ret = init_resources(bt_dev);
    if (ret) {
        return ret;
    }

    ucmi_bt_ops_init(bt_dev);

    ret = register_dfx_and_reset(bt_dev, &rst_handle);
    if (ret) {
        return ret;
    }

    return 0;
}

void ucmi_bt_deinit(bt_dev_s *bt_dev)
{
    subsys_rst_callbacks_s rst_handle = { NULL };

    if (subsys_rst_callback_register(bt_dev->group_id ? SUBSYS_RST_PCIE1 : SUBSYS_RST_PCIE0,
                                     CB_ID_UCMI_BT, &rst_handle, 0)) {
        LOG(LOG_ERROR, "ucmi:%u rst callback unregister failed", bt_dev->group_id);
    }
    dfx_dump_unregister(bt_dev->group_id ? DFX_DUMP_IDX_UCMI1 : DFX_DUMP_IDX_UCMI0);
    ucmi_bt_irq_deinit(bt_dev);
    ucmi_slave_resource_deinit(bt_dev);
}
