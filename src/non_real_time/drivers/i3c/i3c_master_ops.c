// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Hisilicon I3C master header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/i3c/master.h>
#include <linux/miscdevice.h>
#include <linux/securec.h>
#include "comm_knl_api.h"
#include "i3c_master_dev.h"
#include "i3c_master_api.h"
#include "lp_subsys_csr_addr_define.h"
#include "lp_subsys.h"
#include "i3c_master_ops.h"

static u32 g_debug_flag = 0;
module_param(g_debug_flag, uint, 0600);
MODULE_PARM_DESC(g_debug_flag, "i3c debug falg");

static int hs_i3c_clk_cfg(hibmc_i3c_master *master, enum i3c_bus_mode mode)
{
    u32 i3c_pp_lcnt, i3c_pp_hcnt;
    u32 i3c_od_lcnt, i3c_od_hcnt;
    u32 i3c_scl_cnt;

    if ((!master) || (!master->core_clk)) {
        LOG(LOG_ERROR, "i3c: i3c master doesn't be init");
        return -EINVAL;
    }

    LOG(LOG_PRINT, "i3c od is %u od_hcnt is %u, pp is  %u pp_hcnt is %u",
        master->i3c_scl_od_hz, master->i3c_scl_od_hcnt, master->i3c_scl_pp_hz, master->i3c_scl_pp_hcnt);

    /* OD阶段，hcnt最大值为41ns 200M*41ns=8 */
    i3c_od_hcnt = ((master->i3c_scl_od_hcnt == 0) ? I3C_OD_HCNT_MIN : master->i3c_scl_od_hcnt);
    i3c_scl_cnt = DIV_ROUND_UP(master->core_clk, master->i3c_scl_od_hz);
    if (i3c_scl_cnt < i3c_od_hcnt) {
        LOG(LOG_PRINT, "i3c od hcnt[%u] should less than od scl cnt[%u]", i3c_od_hcnt, i3c_scl_cnt);
        return -EINVAL;
    }

    i3c_od_lcnt = i3c_scl_cnt - i3c_od_hcnt;

    /* pp 阶段，hcnt最大值为45ns  200M*45ns=9 */
    i3c_pp_hcnt = ((master->i3c_scl_pp_hcnt == 0) ? I3C_PP_HCNT_MAX : master->i3c_scl_pp_hcnt);
    i3c_scl_cnt = DIV_ROUND_UP(master->core_clk, master->i3c_scl_pp_hz);
    if (i3c_scl_cnt < i3c_pp_hcnt) {
        LOG(LOG_PRINT, "i3c pp hcnt[%u] should less than pp scl cnt[%u]", i3c_pp_hcnt, i3c_scl_cnt);
        return -EINVAL;
    }

    i3c_pp_lcnt = i3c_scl_cnt - i3c_pp_hcnt;

    writel((i3c_od_lcnt << I3C_OD_LCNT_START) | (i3c_od_hcnt << I3C_OD_HCNT_POS),
           master->regbase + I3C_COUNTER_REG3_OFFSET);

    writel((i3c_pp_hcnt << I3C_PP_HCNT_POS), master->regbase + I3C_COUNTER_REG7_OFFSET);
    writel(i3c_pp_lcnt, master->regbase + I3C_COUNTER_REG6_OFFSET);

    return 0;
}

static s32 hs_i2c_clk_cfg(hibmc_i3c_master *master, enum i3c_bus_mode mode)
{
    u32 i2c_scl_cnt, i2c_scl_lcnt, i2c_scl_hcnt;

    if ((!master) || (!master->core_clk)) {
        LOG(LOG_ERROR, "i3c: i3c master doesn't be init");
        return -EINVAL;
    }

    if (mode != I3C_BUS_MODE_MIXED_FAST) {
        LOG(LOG_INFO, "bus no have i2c, dont't need init i2c scl");
        return 0;
    }

    if (master->i2c_scl_hz == I3C_BUS_I2C_FM_PLUS_SCL_RATE) {
        i2c_scl_cnt = DIV_ROUND_UP(master->core_clk, I3C_BUS_I2C_FM_PLUS_SCL_RATE);
        i2c_scl_hcnt = DIV_ROUND_UP((i2c_scl_cnt * I3C_BUS_I2C_FMP_THIGH_MIN_NS),
                                    (I3C_BUS_I2C_FMP_THIGH_MIN_NS + I3C_BUS_I2C_FMP_TLOW_MIN_NS));
    } else {
        i2c_scl_cnt = DIV_ROUND_UP(master->core_clk, I3C_BUS_I2C_FM_SCL_RATE);
        i2c_scl_hcnt = DIV_ROUND_UP((i2c_scl_cnt * I3C_BUS_I2C_FM_HIGH_MIN_NS),
                                    (I3C_BUS_I2C_FM_LOW_MIN_NS + I3C_BUS_I2C_FM_HIGH_MIN_NS));
    }

    if (i2c_scl_hcnt > I3C_I2C_SCL_LOW_MAX_CNT) {
        i2c_scl_hcnt = I3C_I2C_SCL_LOW_MAX_CNT;
    }

    i2c_scl_lcnt = i2c_scl_cnt - i2c_scl_hcnt;
    if (i2c_scl_lcnt > I3C_I2C_SCL_HIGH_MAX_CNT) {
        i2c_scl_lcnt = I3C_I2C_SCL_HIGH_MAX_CNT;
    }

    writel((i2c_scl_lcnt << I3C_I2C_SCL_HIGH_CNT_OFFSET) | i2c_scl_hcnt, master->regbase + I3C_COUNTER_REG1_OFFSET);

    return 0;
}

static void hs_i3c_master_wr_tx_fifo(hibmc_i3c_master *master, u8 *bytes, u32 nbytes)
{
    u32 tmp = 0;

    writesl(master->regbase + I3C_TX_DATA_PORT_OFFSET, bytes, nbytes / I3C_BYTES_OF_WORD);
    if (nbytes & I3C_TX_REMAIN) {
        (void)memcpy_s(&tmp, I3C_TX_REMAIN, bytes + (nbytes & ~I3C_TX_REMAIN), nbytes & I3C_TX_REMAIN);
        writesl(master->regbase + I3C_TX_DATA_PORT_OFFSET, &tmp, I3C_TRANSFER_ONE_WORLD);
    }

    return;
}

static void hs_i3c_master_read_rx_fifo(hibmc_i3c_master *master, u8 *bytes, u32 nbytes)
{
    u32 tmp = 0;

    readsl(master->regbase + I3C_RX_DATA_PORT_OFFSET, bytes, nbytes / I3C_BYTES_OF_WORD);
    if (nbytes & I3C_TX_REMAIN) {
        readsl(master->regbase + I3C_RX_DATA_PORT_OFFSET, &tmp, 1);
        (void)memcpy_s(bytes + (nbytes & ~I3C_TX_REMAIN), I3C_TX_REMAIN, &tmp, nbytes & I3C_TX_REMAIN);
    }

    return;
}

static void hw_i3c_master_start_xfer_locked(hibmc_i3c_master *master)
{
    struct hs_i3c_xfer *xfer = master->xferqueue.cur;
    struct hs_i3c_cmd *cmd = NULL;
    u32 i;

    if (!xfer) {
        return;
    }

    for (i = 0; i < xfer->ncmds; i++) {
        cmd = &xfer->cmds[i];
        switch (cmd->cmd_mode) {
            case I3C_SHORT_DATA_TX_MODE:
                writel(cmd->cmd_hi, master->regbase + I3C_TRANSFER_CMD3_OFFSET);
                writel(cmd->cmd_lo, master->regbase + I3C_TRANSFER_CMD1_OFFSET);
                break;
            case I3C_SPCICAL_TX_MODE:
                writel(cmd->cmd_hi, master->regbase + I3C_TRANSFER_CMD4_OFFSET);
                break;
            case I3C_LONG_DATA_TX_MODE:
                hs_i3c_master_wr_tx_fifo(master, cmd->tx_buf, cmd->tx_len);
                writel(cmd->cmd_hi, master->regbase + I3C_TRANSFER_CMD2_OFFSET);
                writel(cmd->cmd_lo, master->regbase + I3C_TRANSFER_CMD1_OFFSET);
                break;
            case I3C_DATA_RX_MODE:
                writel(cmd->cmd_hi, master->regbase + I3C_TRANSFER_CMD2_OFFSET);
                writel(cmd->cmd_lo, master->regbase + I3C_TRANSFER_CMD1_OFFSET);
            default:
                break;
        }
    }

    return;
}

static void hs_i3c_master_disable(hibmc_i3c_master *master)
{
    u32 val;

    val = readl(master->regbase + I3C_FRAME_CTRL1_OFFSET);
    val |= DEV_CTRL_SW_INIT_EN;
    writel(val, master->regbase + I3C_FRAME_CTRL1_OFFSET);

    return;
}

static void hs_i3c_master_enable(hibmc_i3c_master *master)
{
    u32 val;

    val = readl(master->regbase + I3C_FRAME_CTRL1_OFFSET);
    if (val & DEV_CTRL_SW_INIT_EN) {
        val &= ~DEV_CTRL_SW_INIT_EN;
        writel(val, master->regbase + I3C_FRAME_CTRL1_OFFSET);
    }

    return;
}

static hibmc_i3c_master *to_hs_i3c_master(struct i3c_master_controller *controller)
{
    return container_of(controller, hibmc_i3c_master, base);
}

void hs_i3c_master_bus_cleanup(struct i3c_master_controller *controller)
{
    hibmc_i3c_master *master = to_hs_i3c_master(controller);
    hs_i3c_master_disable(master);
    return;
}

static u8 even_parity(u8 p)
{
    p ^= p >> I3C_EVEN_SHIFT; /* 向右偏移4bit */
    p &= I3C_EVEN_MASK;

    return (I3C_EVEN_PARITY >> p) & 1;
}

bool hs_i3c_master_supports_ccc_cmd(struct i3c_master_controller *controller, const struct i3c_ccc_cmd *cmd)
{
    const u8 support_id[] = {
        I3C_CCC_ENEC(true),     I3C_CCC_ENEC(false),     I3C_CCC_DISEC(true),   I3C_CCC_DISEC(false),
        I3C_CCC_ENTAS(0, true), I3C_CCC_ENTAS(0, false), I3C_CCC_RSTDAA(true),  I3C_CCC_RSTDAA(false),
        I3C_CCC_ENTDAA,         I3C_CCC_SETMWL(true),    I3C_CCC_SETMWL(false), I3C_CCC_SETMRL(true),
        I3C_CCC_SETMRL(false),  I3C_CCC_SETDASA,         I3C_CCC_SETNEWDA,      I3C_CCC_GETMWL,
        I3C_CCC_GETMRL,         I3C_CCC_GETPID,          I3C_CCC_GETBCR,        I3C_CCC_GETDCR,
        I3C_CCC_GETSTATUS,      I3C_CCC_GETMXDS,         I3C_CCC_GETHDRCAP,     I3C_CCC_ENTHDR(0x9),
        I3C_CCC_ENTHDR(0),      I3C_CMD_CCC_CPLD_WRITE,
    };
    u32 i;

    if (cmd->ndests > 1) {
        LOG(LOG_ERROR, "ndests(%u) is error.", cmd->ndests);
        return false;
    }

    for (i = 0; i < ARRAY_SIZE(support_id); i++) {
        if (cmd->id == support_id[i]) {
            return true;
        }
    }

    return false;
}

static struct hs_i3c_xfer *hs_i3c_master_alloc_xfer(hibmc_i3c_master *master, u32 ncmds)
{
    struct hs_i3c_xfer *xfer;

    xfer = kzalloc(struct_size(xfer, cmds, ncmds), GFP_KERNEL);
    if (!xfer) {
        LOG(LOG_ERROR, "xfer kzalloc failed");
        return NULL;
    }

    INIT_LIST_HEAD(&xfer->node);
    xfer->ncmds = ncmds;
    xfer->ret = -ETIMEDOUT;

    return xfer;
}

static void hs_i3c_master_free_xfer(struct hs_i3c_xfer *xfer)
{
    kfree(xfer);
}

static void hw_i3c_master_clr_fifo(hibmc_i3c_master *master)
{
    u32 val = readl(master->regbase + I3C_FIFO_CTRL_OFFSET);

    /* FIFO清空需先配置1再配置0 */
    val |= I3C_TX_FIFO_CLR | I3C_RX_FIFO_CLR | I3C_CMD_FFIO_CLR;
    writel(val, master->regbase + I3C_FIFO_CTRL_OFFSET);

    val &= ~(I3C_TX_FIFO_CLR | I3C_RX_FIFO_CLR | I3C_CMD_FFIO_CLR);
    writel(val, master->regbase + I3C_FIFO_CTRL_OFFSET);

    return;
}

static void hs_i3c_master_enqueue_xfer(hibmc_i3c_master *master, struct hs_i3c_xfer *i3c_xfer)
{
    unsigned long flags;

    hw_i3c_master_clr_fifo(master);

    init_completion(&i3c_xfer->comp);
    spin_lock_irqsave(&master->xferqueue.lock, flags);
    if (master->xferqueue.cur) {
        list_add_tail(&i3c_xfer->node, &master->xferqueue.list);
    } else {
        master->xferqueue.cur = i3c_xfer;
        hw_i3c_master_start_xfer_locked(master);
    }
    spin_unlock_irqrestore(&master->xferqueue.lock, flags);
}

static void hs_i3c_master_dequeue_xfer_locked(hibmc_i3c_master *master, struct hs_i3c_xfer *xfer)
{
    if (master->xferqueue.cur == xfer) {
        master->xferqueue.cur = NULL;
    } else {
        list_del_init(&xfer->node);
    }

    return;
}

static void hs_i3c_master_dequeue_xfer(hibmc_i3c_master *master, struct hs_i3c_xfer *xfer)
{
    unsigned long flags;

    spin_lock_irqsave(&master->xferqueue.lock, flags);
    hs_i3c_master_dequeue_xfer_locked(master, xfer);
    spin_unlock_irqrestore(&master->xferqueue.lock, flags);
}

static void printk_block(u8 *buf, u32 len)
{
    u32 i;

    if (!buf || len == 0) {
        LOG(LOG_ERROR, "buff is NULL or len[%u] is zero", len);
        return;
    }

    I3C_DEBUG_LOG("dump len = %u", len);

    for (i = 0; i < len; i++) {
        I3C_DEBUG_LOG("[%u]: 0x%x", i, buf[i]);
    }

    return;
}

static s32 i3c_master_end_xfer_err_handle(hibmc_i3c_master *master, struct hs_i3c_cmd *cmd, u32 status)
{
    u32 resp = readl(master->regbase + I3C_RESP_STATE_OFFSET);
    s32 ret = 0;

    cmd->error = RESPONSE_PORT_ERR_STATUS(resp);

    if (cmd->rx_len && !cmd->error) {
        hs_i3c_master_read_rx_fifo(master, cmd->rx_buf, cmd->rx_len);
    }

    switch (cmd->error) {
        case RESPONSE_NO_ERROR:
            break;
        case RESPONSE_ADDR_HEAD_NACK:
            ret = -EIO;
            break;
        case RESPONSE_ENTDAA_ASSIGN_NACK:
            ret = -ENOSPC;
            break;
        case RESPONSE_I2C_W_DATA_NACK:
        case RESPONSE_DEV_ADDR_NACK:
        default:
            ret = -EINVAL;
            break;
    }

    if (cmd->error) {
        LOG(LOG_ERROR, "I3C irq status 0x%x rsp = 0x%x fifo_sta = 0x%x trans_sta = 0x%x", status, resp,
            readl(master->regbase + I3C_FIFO_STATE_OFFSET), readl(master->regbase + I3C_TRANS_STATE_OFFSET));
        /* 清除rsp 错误状态，避免下次传输仍有错误状态 */
        hs_i3c_master_disable(master);
        hs_i3c_master_enable(master);
    }

    return ret;
}

static void hs_i3c_master_end_xfer_locked(hibmc_i3c_master *master, u32 status)
{
    struct hs_i3c_xfer *xfer = master->xferqueue.cur;
    struct hs_i3c_cmd *cmd;

    if (!xfer) {
        LOG(LOG_ERROR, "cur xfer is NULL");
        return;
    }

    if (xfer->ncmds == 0) {
        LOG(LOG_ERROR, "ncmds is zero");
        return;
    }

    cmd = &xfer->cmds[xfer->ncmds - 1];

    xfer->ret = i3c_master_end_xfer_err_handle(master, cmd, status);
    complete(&xfer->comp);

    if (xfer->ret < 0) {
        hs_i3c_master_dequeue_xfer_locked(master, xfer);
    }

    xfer = list_first_entry_or_null(&master->xferqueue.list, struct hs_i3c_xfer, node);
    if (xfer) {
        list_del_init(&xfer->node);
    }

    master->xferqueue.cur = xfer;
    hw_i3c_master_start_xfer_locked(master);
}

static void hs_i3c_core_rst(hibmc_i3c_master *master)
{
    lp_subsys_reg_write(LP_SUBSYS_CSR_LPSC_SRST_REQ2_OFFSET_ADDR, I3C_RESET_MASK);

    /* 延时20us */
    udelay(20);

    lp_subsys_reg_write(LP_SUBSYS_CSR_LPSC_RESET_DREQ2_OFFSET_ADDR, I3C_RESET_MASK);

    return;
}

int hs_i3c_master_bus_init(struct i3c_master_controller *controller)
{
    hibmc_i3c_master *master = to_hs_i3c_master(controller);
    struct i3c_bus *bus = i3c_master_get_bus(controller);
    u32 val;
    s32 ret;

    hs_i3c_core_rst(master);

    ret = hs_i2c_clk_cfg(master, bus->mode);
    if (ret) {
        return ret;
    }

    ret = hs_i3c_clk_cfg(master, bus->mode);
    if (ret) {
        return ret;
    }

    if (bus->mode == I3C_BUS_MODE_PURE) {
        writel(0, master->regbase + I3C_FRAME_CTRL1_OFFSET);
    } else {
        writel(DEV_CTRL_I2C_SLAVE_PRESENT, master->regbase + I3C_FRAME_CTRL1_OFFSET);
    }

    /* For now don't support Hot-Join */
    val = readl(master->regbase + I3C_FRAME_CTRL1_OFFSET);
    writel(val | DEV_CTRL_HOT_JOIN_NACK, master->regbase + I3C_FRAME_CTRL1_OFFSET);

    /* 开启中断 */
    writel(I3C_INT_ALL, master->regbase + I3C_INT_STATE_OFFSET);
    val = readl(master->regbase + I3C_INT_MASK_OFFSET);
    val |= I3C_INT_ALL;
    writel(val, master->regbase + I3C_INT_MASK_OFFSET);

    hs_i3c_master_enable(master);

    /* 配置DMA水线 */
    val = I3C_TX_FIFO_AE_THLD(I3C_TX_FIFO_THREAD) | I3C_RX_FIFO_AE_THLD(I3C_RX_FIFO_THREAD);
    writel(val, master->regbase + I3C_FIFO_CTRL_OFFSET);

    return 0;
}

static void hs_i3c_master_prepare_txrx_cmd(hibmc_i3c_master *master, struct hs_i3c_cmd *cmd, u32 index, u32 dir)
{
    if (dir == I3C_RX_DIR) {
        cmd->cmd_mode = I3C_DATA_RX_MODE;
        cmd->cmd_hi = CMD_DEV_ARG_DATA_LEN(cmd->rx_len) | CMD_DEV_TRANSFER_ARG;
        cmd->cmd_lo = CMD_DEV_INDEX(index);
        return;
    }

    if (cmd->tx_len <= I3C_SHORT_DATA_MAX_LEN) {
        cmd->cmd_mode = I3C_SHORT_DATA_TX_MODE;
        switch (cmd->tx_len) {
            case DATA_LEN_3:
                cmd->cmd_hi |= CMD_PORT_SDA_DATA_BYTE_3(cmd->tx_buf[DATA_LEN_2]) | CMD_PORT_SDA_BYTE_STRB(DATA_LEN_2);
                cmd->cmd_hi |= CMD_PORT_SDA_DATA_BYTE_2(cmd->tx_buf[DATA_LEN_1]) | CMD_PORT_SDA_BYTE_STRB(DATA_LEN_1);
                cmd->cmd_hi |= CMD_PORT_SDA_DATA_BYTE_1(cmd->tx_buf[0]) | CMD_PORT_SDA_BYTE_STRB(0);
                break;
            case DATA_LEN_2:
                cmd->cmd_hi |= CMD_PORT_SDA_DATA_BYTE_2(cmd->tx_buf[DATA_LEN_1]) | CMD_PORT_SDA_BYTE_STRB(DATA_LEN_1);
                cmd->cmd_hi |= CMD_PORT_SDA_DATA_BYTE_1(cmd->tx_buf[0]) | CMD_PORT_SDA_BYTE_STRB(0);
                break;
            case DATA_LEN_1:
                cmd->cmd_hi |= CMD_PORT_SDA_DATA_BYTE_1(cmd->tx_buf[0]) | CMD_PORT_SDA_BYTE_STRB(0);
                break;
            default:
                break;
        }

        cmd->cmd_hi |= CMD_PORT_SHORT_DATA_ARG;
        cmd->cmd_lo = CMD_DEV_SDAP | CMD_DEV_INDEX(index);
    } else {
        cmd->cmd_mode = I3C_LONG_DATA_TX_MODE;
        cmd->cmd_hi = CMD_DEV_ARG_DATA_LEN(cmd->tx_len) | CMD_DEV_TRANSFER_ARG;
        cmd->cmd_lo = CMD_DEV_INDEX(index);
    }

    return;
}

static void hs_i3c_wait_complete(hibmc_i3c_master *master, struct hs_i3c_xfer *xfer)
{
    if (!wait_for_completion_timeout(&xfer->comp, XFER_TIMEOUT)) {
        LOG(LOG_ERROR, "wait complet timeout");
        xfer->ret = -ETIMEDOUT;
        hs_i3c_master_dequeue_xfer(master, xfer);
    }
}

static void hs_hs_i3c_master_fill_slave_info(hibmc_i3c_master *master, u16 addr, u8 is_i3c)
{
    u32 dyn_addr = 0;
    u32 val = 0;
    u8 p;

    if (is_i3c) {
        p = even_parity(addr);
        dyn_addr = (addr | (p << I3C_PARITY_BIT));
    } else {
        val = DEV_ADDR_TABLE_LEGACY_I2C_DEV; /* i2c设备bit31为1 */
    }

    val |= DEV_ADDR_TABLE_DYNAMIC_ADDR(dyn_addr) | DEV_ADDR_TABLE_STATIC_ADDR(addr);
    writel(val, master->regbase + DEV_ADDR_TABLE_LOC(I3C_DEVICE_TABLE1_OFFSET, 0));
}

static int hs_i3c_ccc_set(hibmc_i3c_master *master, struct i3c_ccc_cmd *ccc)
{
    struct hs_i3c_xfer *xfer;
    struct hs_i3c_cmd *cmd;
    s32 ret;
    u8 addr = 0;

    if (ccc->id & I3C_CCC_DIRECT) {
        addr = ccc->dests[0].addr;
    }

    xfer = hs_i3c_master_alloc_xfer(master, 1);
    if (!xfer) {
        LOG(LOG_ERROR, "alloc xfer failed.");
        return -ENOMEM;
    }

    cmd = xfer->cmds;
    cmd->tx_buf = ccc->dests[0].payload.data;
    cmd->tx_len = ccc->dests[0].payload.len;

    if (ccc->id == I3C_CCC_SETDASA || ccc->id == I3C_CCC_ENTDAA) {
        cmd->cmd_mode = I3C_SPCICAL_TX_MODE;
        cmd->cmd_hi = CMD_DEV_SEL(I3C_CMD_SEL_3) | CMD_DEV_ACC_INDEX(addr) | CMD_DEV_ACC_CNT(1) | CMD_DEV_AAC_TOC |
                      CMD_DEV_ACC_OPCODE(ccc->id);
    } else {
        hs_i3c_master_prepare_txrx_cmd(master, cmd, 0, I3C_TX_DIR);  /* 固定使用0号发送命令 */
        cmd->cmd_lo |= CMD_DEV_CP | CMD_DEV_OPCODE(ccc->id) | CMD_DEV_TOC;
    }

    /* direct命令需要填地址， 广播填0, CCC命令0x29需要以i2c模式发送，其他命令以i3c模式发送 */
    hs_hs_i3c_master_fill_slave_info(master, addr, ccc->id == I3C_CMD_CCC_SETAASA ? 0 : 1);

    hs_i3c_master_enqueue_xfer(master, xfer);
    hs_i3c_wait_complete(master, xfer);
    ret = xfer->ret;
    if (xfer->cmds[0].error & (RESPONSE_ADDR_HEAD_NACK | RESPONSE_DEV_ADDR_NACK)) {
        ccc->err = I3C_ERROR_M2;
    }

    hs_i3c_master_free_xfer(xfer);

    return ret;
}

static int hs_i3c_ccc_get(hibmc_i3c_master *master, struct i3c_ccc_cmd *ccc)
{
    struct hs_i3c_xfer *xfer;
    struct hs_i3c_cmd *cmd;
    u8 addr = 0;
    int ret;

    if (ccc->id & I3C_CCC_DIRECT) {
        addr = ccc->dests[0].addr;
    }

    xfer = hs_i3c_master_alloc_xfer(master, 1);
    if (!xfer) {
        LOG(LOG_ERROR, "i3c alloc xfer failed");
        return -ENOMEM;
    }

    cmd = xfer->cmds;
    cmd->rx_buf = ccc->dests[0].payload.data;
    cmd->rx_len = ccc->dests[0].payload.len;
    cmd->cmd_mode = I3C_DATA_RX_MODE;

    cmd->cmd_hi = CMD_DEV_ARG_DATA_LEN(ccc->dests[0].payload.len) | CMD_DEV_TRANSFER_ARG;

     /* 固定使用从设备0发送命令 */
    cmd->cmd_lo = CMD_DEV_TOC | CMD_DEV_RNW | CMD_DEV_INDEX(0) | CMD_DEV_CP | CMD_DEV_OPCODE(ccc->id);

    hs_hs_i3c_master_fill_slave_info(master, addr, 1); /* direct命令需要填地址， 广播填0 */

    hs_i3c_master_enqueue_xfer(master, xfer);
    hs_i3c_wait_complete(master, xfer);

    if (cmd->rx_len && !cmd->error) {
        printk_block(cmd->rx_buf, cmd->rx_len);
    }

    ret = xfer->ret;
    if (xfer->cmds[0].error & (RESPONSE_ADDR_HEAD_NACK | RESPONSE_DEV_ADDR_NACK)) {
        ccc->err = I3C_ERROR_M2;
    }
    hs_i3c_master_free_xfer(xfer);

    return ret;
}

int hs_i3c_master_send_ccc_cmd(struct i3c_master_controller *controller, struct i3c_ccc_cmd *ccc)
{
    hibmc_i3c_master *master = to_hs_i3c_master(controller);
    s32 ret = 0;

    if (ccc->id == I3C_CCC_ENTDAA) {
        LOG(LOG_ERROR, "id is invalid");
        return -EINVAL;
    }

    if (ccc->rnw) {
        ret = hs_i3c_ccc_get(master, ccc);
    } else {
        ret = hs_i3c_ccc_set(master, ccc);
    }

    return ret;
}

s32 hs_i3c_ccc_setdaa_lock(struct i3c_master_controller *controller, s32 dyn_addr)
{
    hibmc_i3c_master *master = to_hs_i3c_master(controller);
    struct hs_i3c_xfer *xfer;
    struct hs_i3c_cmd *cmd;
    s32 ret = 0;

    xfer = hs_i3c_master_alloc_xfer(master, 1);
    if (!xfer) {
        LOG(LOG_ERROR, "alloc xfer failed.");
        return -ENOMEM;
    }

    cmd = &xfer->cmds[0];
    cmd->cmd_mode = I3C_SPCICAL_TX_MODE;
    cmd->cmd_hi = CMD_DEV_SEL(I3C_CMD_SEL_3) | CMD_DEV_ACC_INDEX(0) | CMD_DEV_ACC_CNT(1) | CMD_DEV_AAC_TOC |
                  CMD_DEV_ACC_OPCODE(I3C_CCC_ENTDAA);

    hs_hs_i3c_master_fill_slave_info(master, dyn_addr, 1);

    hs_i3c_master_enqueue_xfer(master, xfer);
    hs_i3c_wait_complete(master, xfer);

    ret = xfer->ret;
    hs_i3c_master_free_xfer(xfer);

    return ret;
}

int hs_i3c_master_priv_xfers(hibmc_i3c_master *master, struct i3c_priv_xfer *i3c_xfers, int i3c_nxfers, u16 addr)
{
    struct hs_i3c_cmd *cmd;
    struct hs_i3c_xfer *xfer;
    s32 i;
    s32 ret = 0;

    if (!i3c_nxfers) {
        return 0;
    }

    xfer = hs_i3c_master_alloc_xfer(master, i3c_nxfers);
    if (!xfer) {
        LOG(LOG_ERROR, "i3c alloc xfer failed");
        return -ENOMEM;
    }

    for (i = 0; i < i3c_nxfers; i++) {
        cmd = &xfer->cmds[i];
        if (i3c_xfers[i].rnw) {
            cmd->rx_buf = i3c_xfers[i].data.in;
            cmd->rx_len = i3c_xfers[i].len;
            hs_i3c_master_prepare_txrx_cmd(master, cmd, 0, I3C_RX_DIR);   /* 固定使用0号发送命令 */
            cmd->cmd_lo |= CMD_DEV_RNW | CMD_DEV_TID((u32)i);
        } else {
            cmd->tx_buf = (u8 *)i3c_xfers[i].data.out;
            cmd->tx_len = i3c_xfers[i].len;
            hs_i3c_master_prepare_txrx_cmd(master, cmd, 0, I3C_TX_DIR);
        }

        if (i == (i3c_nxfers - 1)) {
            cmd->cmd_lo |= CMD_DEV_TOC;
        }
    }

    hs_hs_i3c_master_fill_slave_info(master, addr, 1);

    hs_i3c_master_enqueue_xfer(master, xfer);

    hs_i3c_wait_complete(master, xfer);

    ret = xfer->ret;
    hs_i3c_master_free_xfer(xfer);

    return ret;
}

int hs_i3c_master_i2c_xfers(hibmc_i3c_master *master, const struct i2c_msg *i2c_xfers, int i2c_nxfers, u16 addr)
{
    struct hs_i3c_cmd *cmd = NULL;
    struct hs_i3c_xfer *xfer = NULL;
    s32 i, ret = 0;

    if (!i2c_nxfers) {
        return 0;
    }

    xfer = hs_i3c_master_alloc_xfer(master, i2c_nxfers);
    if (!xfer) {
        LOG(LOG_ERROR, "alloc xfer failed");
        return -ENOMEM;
    }

    for (i = 0; i < i2c_nxfers; i++) {
        cmd = &xfer->cmds[i];
        if (i2c_xfers[i].flags & I2C_M_RD) {
            cmd->rx_buf = i2c_xfers[i].buf;
            cmd->rx_len = i2c_xfers[i].len;
            hs_i3c_master_prepare_txrx_cmd(master, cmd, 0, I3C_RX_DIR); /* 固定使用slave寄存器0发送命令 */
            cmd->cmd_lo |= CMD_DEV_RNW | CMD_DEV_TID((u32)i);
        } else {
            cmd->tx_buf = i2c_xfers[i].buf;
            cmd->tx_len = i2c_xfers[i].len;
            hs_i3c_master_prepare_txrx_cmd(master, cmd, 0, I3C_TX_DIR);
        }

        if (i == (i2c_nxfers - 1)) {
            cmd->cmd_lo |= CMD_DEV_TOC;
        }

        LOG(LOG_PRINT, "[%d]hi = 0x%x , lo = 0x%x", i, cmd->cmd_hi, cmd->cmd_lo);
    }

    hs_hs_i3c_master_fill_slave_info(master, addr, 0);

    hs_i3c_master_enqueue_xfer(master, xfer);
    hs_i3c_wait_complete(master, xfer);

    ret = xfer->ret;
    hs_i3c_master_free_xfer(xfer);

    return ret;
}

static void hs_i3c_master_ibis(hibmc_i3c_master *master)
{
    u32 ibi_psm;

    ibi_psm = I3C_IBI_PSM(readl(master->regbase + I3C_IBI_MASK_OFFSET));
    if (ibi_psm == 0) {
        queue_work(master->base.wq, &master->hj_work);
    }
}

irqreturn_t hs_i3c_master_irq_handler(hibmc_i3c_master *master)
{
    u32 status, mask_sts;

    status = readl(master->regbase + I3C_INT_MASK_STATE_OFFSET);
    mask_sts = readl(master->regbase + I3C_INT_MASK_OFFSET);

    /* 屏蔽所有中断 */
    writel(0x0, master->regbase + I3C_INT_MASK_OFFSET);
    I3C_DEBUG_LOG("I3C irq status 0x%x mask_sts = 0x%x, rsp = 0x%x fifo_sta = 0x%x trans_sta = 0x%x",
        status, mask_sts, readl(master->regbase + I3C_RESP_STATE_OFFSET),
        readl(master->regbase + I3C_FIFO_STATE_OFFSET), readl(master->regbase + I3C_TRANS_STATE_OFFSET));
    if (!(status & mask_sts)) {
        writel(I3C_INT_ALL, master->regbase + I3C_INT_STATE_OFFSET);
        writel(mask_sts, master->regbase + I3C_INT_MASK_OFFSET);
        return IRQ_NONE;
    } else {
        writel(status, master->regbase + I3C_INT_STATE_OFFSET);
    }

    if (status & IBI_INT_STATE) {
        LOG(LOG_PRINT, "I3C irq get ibi interrupt, ibi_status = 0x%x", readl(master->regbase + I3C_IBI_MASK_OFFSET));
        hs_i3c_master_ibis(master);
    }

    spin_lock(&master->xferqueue.lock);
    hs_i3c_master_end_xfer_locked(master, status);
    if (status & INTR_TRANSFER_ERR_STAT) {
        writel(INTR_TRANSFER_ERR_STAT, master->regbase + INTR_STATUS);
    }
    spin_unlock(&master->xferqueue.lock);

    /* 打开中断 */
    writel(mask_sts, master->regbase + I3C_INT_MASK_OFFSET);

    return IRQ_HANDLED;
}
