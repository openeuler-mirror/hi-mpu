// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: UCMI Controller bus Driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include "comm_knl_api.h"
#include "lp_subsys.h"
#include "ucmi_hw.h"
#include "bt_adapter.h"
#include "io_cfg_api.h"
#include "ucmi_bus.h"

static u32 g_ucmi_bus_lane = UCMI_BUS_LANE_2;
module_param(g_ucmi_bus_lane, uint, 0600);
MODULE_PARM_DESC(g_ucmi_bus_lane, "UCMI slv mode lane set");

static ucmi_iocfg_table_s g_ucmi_iocfg_table[2][UCMI_SLAVE_IO_NUM] = {
    {
        {0x184, 0x3, 0x4}, /* ucmi0 rdylast */
        {0x188, 0x3, 0x4}, /* ucmi0 bt1 int */
        {0x18c, 0x3, 0x4}, /* ucmi0 cs */
        {0x190, 0x3, 0x4}, /* ucmi0 d0 */
        {0x194, 0x3, 0x4}, /* ucmi0 d1 */
        {0x19c, 0x3, 0x4}, /* ucmi0 rclk */
        {0x1a0, 0x3, 0x4}, /* ucmi0 bt0 int */
    },
    {
        {0x1a4, 0x3, 0x4}, /* ucmi1 d0 */
        {0x1a8, 0x3, 0x4}, /* ucmi1 d1 */
        {0x1ac, 0x6, 0x4}, /* ucmi1 bt0 int */
        {0x1b0, 0x6, 0x4}, /* ucmi1 bt1 int */
        {0x1b8, 0x3, 0x4}, /* ucmi1 rclk */
        {0x1bc, 0x3, 0x4}, /* ucmi1 rdylast */
        {0x1c0, 0x3, 0x4}, /* ucmi1 cs */
    }
};

static bool check_ucmi_io_cfged(ucmi_bus_dev_s *ucmi_dev)
{
    u32 i, off, value;
    u32 reg_val = 0;

    for (i = 0; i < UCMI_SLAVE_IO_NUM; i++) {
        off = ucmi_dev->iocfg_table[i].offset;
        value = ucmi_dev->iocfg_table[i].ucmi_val;
        iocfg_reg_read(off, &reg_val);
        if (reg_val != value) {
            return false;
        }
    }

    return true;
}

static void ucmi_iocfg_handle(ucmi_bus_dev_s *ucmi_dev, u32 handle_flag)
{
    u32 i, off, value;

    for (i = 0; i < UCMI_SLAVE_IO_NUM; i++) {
        off = ucmi_dev->iocfg_table[i].offset;
        if (handle_flag == UCMI_IO_SWITCH_AWAY) {
            value = ucmi_dev->iocfg_table[i].gpio_val;
        } else {
            value = ucmi_dev->iocfg_table[i].ucmi_val;
        }
        (void)iocfg_reg_read_write(off, 0, value);
    }
}

static inline bool check_ucmi_init_flag(ucmi_bus_dev_s *ucmi_dev)
{
    return ucmi_dev->init_flag ? true : false;
}

static inline void set_ucmi_init_flag(ucmi_bus_dev_s *ucmi_dev)
{
    ucmi_dev->init_flag = 1;
}

static s32 ucmi_controller_soft_reset(ucmi_bus_dev_s *ucmi_dev)
{
    u32 val = 0;

    lp_subsys_reg_write(UCMI_SOFTRST_REQ_OFFSET, UCMI_SOFT_RST(ucmi_dev->ucmi_id));
    udelay(UCMI_SOFT_RST_TIMEOUT_US);
    lp_subsys_reg_write(UCMI_SOFTRST_DREQ_OFFSET, UCMI_SOFT_RST(ucmi_dev->ucmi_id));
    udelay(UCMI_SOFT_RST_TIMEOUT_US);
    lp_subsys_reg_read(UCMI_SOFTRST_ST_OFFSET, &val);
    if (val & UCMI_SOFT_RST(ucmi_dev->ucmi_id)) {
        LOG(LOG_ERROR, "ucmi soft reset fail, val:%u", val);
        return -EFAULT;
    }
    ucmi_dev->dfx_info.ucmi_soft_rst_cnt++;

    return 0;
}

static void ucmi_controller_init(ucmi_bus_dev_s *ucmi_dev)
{
    ucmi_ctrl_u ucmi_ctrl = { 0 };
    ucmi_slv_rx_cfg_u rx_cfg = { 0 };
    u32 ucmi_bus_lane = g_ucmi_bus_lane;

    /* LP SUBSYS CONFIG slave mode */
    lp_subsys_reg_write(LP_UCMI_CTRL(ucmi_dev->ucmi_id), LP_UCMI_CTRL_SLV_DW(ucmi_bus_lane));

    writel(UCMI_UNLOCK_KEY, ucmi_dev->base + UCMI_LOCK);

    ucmi_ctrl.bits.ucmi_work_mode = 0x0;
    ucmi_ctrl.bits.ucmi_slv_crc_en = 0x1;
    ucmi_ctrl.bits.ucmi_slv_dw_sel = ucmi_bus_lane; /* bmc supports default val: 2bit data width */
    writel(ucmi_ctrl.reg32, ucmi_dev->base + UCMI_CTRL);
    LOG(LOG_PRINT, "ucmi slave:0x%x lane:0x%x, control config:0x%x", ucmi_dev->ucmi_id,
        ucmi_bus_lane, ucmi_ctrl.reg32);

    writel(0x1, ucmi_dev->base + UCMI_REG_CFG_EN); /* ucmi can access inter reg */
    rx_cfg.bits.high_addr_window_en = 0x0;
    rx_cfg.bits.ucmi_slv_rx_cfg = 0x3; /* use wireless mode fifo */
    rx_cfg.bits.ucmi_slv_rx_fifo_af_level = 0x5f;
    writel(rx_cfg.reg32, ucmi_dev->base + UCMI_SLV_RX_CFG);

    writel(0x33, ucmi_dev->base + UCMI_SLV_TX_CFG); /* single clock config */
    writel(0xffff, ucmi_dev->base + UCMI_RAS_CE_EN);
    writel(0x0, ucmi_dev->base + UCMI_RAS_NFE_EN);
    writel(0x0, ucmi_dev->base + UCMI_RAS_FE_EN);
    writel(0x601e, ucmi_dev->base + UCMI_ABNOR_IMSK); /* mask master mode isr */
    writel(UCMI_LOCK_KEY, ucmi_dev->base + UCMI_LOCK);
}

static s32 ucmi_slave_init_core(ucmi_bus_dev_s *ucmi_dev)
{
    if (!check_ucmi_io_cfged(ucmi_dev)) {
        LOG(LOG_ERROR, "UCMI[%u] slave user init failed, io is not configured", ucmi_dev->ucmi_id);
        return -EINVAL;
    }

    ucmi_iocfg_handle(ucmi_dev, UCMI_IO_SWITCH_AWAY);

    ucmi_controller_init(ucmi_dev);

    ucmi_iocfg_handle(ucmi_dev, UCMI_IO_SWITCH_BACK);

    return 0;
}

static s32 ucmi_iocfg_table_init(ucmi_bus_dev_s *ucmi_dev)
{
    s32 ret;

    ret = memcpy_s(ucmi_dev->iocfg_table, sizeof(ucmi_iocfg_table_s) * UCMI_SLAVE_IO_NUM,
        g_ucmi_iocfg_table[ucmi_dev->ucmi_id], sizeof(ucmi_iocfg_table_s) * UCMI_SLAVE_IO_NUM);
    if (ret) {
        LOG(LOG_ERROR, "ucmi [%u] iocfg table init fail", ucmi_dev->ucmi_id);
    }

    return ret;
}

static void ucmi_abnor_intr_st_collect(ucmi_bus_dev_s *ucmi_dev, ucmi_abnor_intr_raw_u *intr)
{
    ucmi_dev->dfx_info.axi_m_poison_err_cnt += intr->bits.axi_m_poison_err_raw;
    ucmi_dev->dfx_info.ucmi_pare_check_err_cnt += intr->bits.ucmi_pare_check_err_raw;
    ucmi_dev->dfx_info.mst_rx_fifo_full_cnt += intr->bits.mst_rx_fifo_full_raw;
    ucmi_dev->dfx_info.slv_fsm_err_cnt += intr->bits.slv_fsm_err_raw;
    ucmi_dev->dfx_info.slv_rx_fifo_full_cnt += intr->bits.slv_rx_fifo_full_raw;
    ucmi_dev->dfx_info.slv_pkt_err_cnt += intr->bits.slv_pkt_err_raw;
    ucmi_dev->dfx_info.slv_axi_ot_err_cnt += intr->bits.slv_axi_ot_err_raw;
    ucmi_dev->dfx_info.slv_axi_resp_err_cnt += intr->bits.slv_axi_resp_err_raw;
    ucmi_dev->dfx_info.slv_wr_crc_err_cnt += intr->bits.slv_wr_crc_err_raw;
    ucmi_dev->dfx_info.slv_rd_crc_err_cnt += intr->bits.slv_rd_crc_err_raw;
    ucmi_dev->dfx_info.slv_wr_discard_err_cnt += intr->bits.slv_wr_discard_err_raw;
    ucmi_dev->dfx_info.mst_rd_crc_err_cnt += intr->bits.mst_rd_crc_err_raw;
    ucmi_dev->dfx_info.mst_rd_ot_err_cnt += intr->bits.mst_rd_ot_err_raw;
    ucmi_dev->dfx_info.mst_invalid_wr_cnt += intr->bits.mst_invalid_wr_raw;
    ucmi_dev->dfx_info.mst_invalid_rd_cnt += intr->bits.mst_invalid_rd_raw;
    ucmi_dev->dfx_info.mst_mode_err_cnt += intr->bits.mst_mode_err_raw;
}

s32 ucmi_irq_process(ucmi_bus_dev_s *ucmi_dev, u8 *rst_flag)
{
    ucmi_abnor_intr_raw_u intr = { 0 };
    unsigned long flags = 0;
    s32 ret = 0;

    spin_lock_irqsave(&ucmi_dev->reg_lock, flags);
    intr.reg32 = readl(ucmi_dev->base + UCMI_ABNOR_INTR_STAT);
    ucmi_abnor_intr_st_collect(ucmi_dev, &intr);
    if ((intr.bits.slv_fsm_err_raw) || (intr.bits.slv_rx_fifo_full_raw)) {
        writel(UCMI_ABNOR_MASK_ALL, ucmi_dev->base + UCMI_ABNOR_IMSK);
        ret = ucmi_controller_soft_reset(ucmi_dev);
        if (ret) {
            goto exit;
        }

        ret = ucmi_slave_init_core(ucmi_dev);
        if (ret) {
            goto exit;
        }

        *rst_flag = 1; /* 外层BT需要重新初始化 */
        goto exit; /* 控制器软复位, 无论成功与否均无需再清理中断 */
    }

    writel(UCMI_UNLOCK_KEY, ucmi_dev->base + UCMI_LOCK);
    writel(intr.reg32, ucmi_dev->base + UCMI_ABNOR_INTR_RAW);
    writel(UCMI_LOCK_KEY, ucmi_dev->base + UCMI_LOCK);

exit:
    spin_unlock_irqrestore(&ucmi_dev->reg_lock, flags);
    LOG(LOG_ERROR, "ucmi[%u] irq happen! val: %u", ucmi_dev->ucmi_id, intr.reg32);

    return ret;
}

s32 ucmi_slave_rst_init(ucmi_bus_dev_s *ucmi_dev)
{
    unsigned long flags = 0;
    s32 ret = 0;

    spin_lock_irqsave(&ucmi_dev->reg_lock, flags);
    ret = ucmi_slave_init_core(ucmi_dev);
    spin_unlock_irqrestore(&ucmi_dev->reg_lock, flags);
    return ret;
}

s32 ucmi_slave_user_init(ucmi_bus_dev_s *ucmi_dev)
{
    unsigned long flags = 0;
    s32 ret = 0;

    spin_lock_irqsave(&ucmi_dev->reg_lock, flags);

    if (check_ucmi_init_flag(ucmi_dev)) {
        goto exit; /* user can only init once */
    }

    ret = ucmi_slave_init_core(ucmi_dev);
    if (ret) {
        goto exit;
    }

    set_ucmi_init_flag(ucmi_dev);

exit:
    spin_unlock_irqrestore(&ucmi_dev->reg_lock, flags);
    return ret;
}

s32 ucmi_slave_resource_init(bt_dev_s *bt_dev)
{
    ucmi_bus_dev_s *ucmi_dev = devm_kzalloc(bt_dev->dev, sizeof(ucmi_bus_dev_s), GFP_KERNEL);
    if (!ucmi_dev) {
        LOG(LOG_ERROR, "UCMI[%u] slave resource init failed, no memory", bt_dev->group_id);
        return -ENOMEM;
    }

    ucmi_dev->ucmi_id = bt_dev->group_id;
    bt_dev->bus = ucmi_dev;
    spin_lock_init(&ucmi_dev->reg_lock);

    if (ucmi_iocfg_table_init(ucmi_dev)) {
        LOG(LOG_ERROR, "UCMI[%u] iocfg table init fail", ucmi_dev->ucmi_id);
        return -ENODEV;
    }

    /* 此处未使用devm_of_iomap, 以支持ucmi测试接口 */
    ucmi_dev->base = of_iomap(bt_dev->dev->of_node, bt_dev->priv_count);
    if (!ucmi_dev->base) {
        LOG(LOG_ERROR, "UCMI[%u] base address ioremap fail", ucmi_dev->ucmi_id);
        return -ENOMEM;
    }

    return 0;
}

void ucmi_slave_resource_deinit(bt_dev_s *bt_dev)
{
    ucmi_bus_dev_s *ucmi_dev = NULL;

    if (!bt_dev || !bt_dev->bus) {
        return;
    }

    ucmi_dev = bt_dev->bus;
    if (ucmi_dev->base) {
        iounmap(ucmi_dev->base);
        ucmi_dev->base = NULL;
    }
}