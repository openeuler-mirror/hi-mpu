// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: init host device
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include <linux/limits.h>
#include "usr_data.h"
#include "host_sub_csr_addr_define.h"
#include "hp_sub_c_union_define.h"
#include "host_subsys.h"
#include "gmac_c_union_define.h"
#include "mdio_csr_addr_define.h"
#include "mdio_c_union_define.h"
#include "scene_mgmt_usr_api.h"
#include "scene_mgmt_serdes.h"
#include "scene_mgmt_gmac.h"

#define HOST_GE_BAR_SIZE       0x20000
#define HOST_MDIO_REG_OFFSET    0x8000

#define HOST_GE_REG_SPEC_VALID_ADDR         0x0000
#define HOST_GE_REG_EVENT_REQ_ADDR          0x0004
#define HOST_GE_REG_MAC_ID_ADDR             0x0008
#define HOST_GE_REG_PHY_ID_ADDR             0x000C
#define HOST_GE_REG_MAC_ADDR_HIGH_ADDR      0x0010
#define HOST_GE_REG_MAC_ADDR_LOW_ADDR       0x0014
#define HOST_GE_REG_UC_MAC_NUM_ADDR         0x0018
#define HOST_GE_REG_MC_MAC_NUM_ADDR         0x001C
#define HOST_GE_REG_MC_MAC_MASK_HIGH_ADDR   0x0020
#define HOST_GE_REG_MC_MAC_MASK_LOW_ADDR    0x0024
#define HOST_GE_REG_MAX_MTU_ADDR            0x0028
#define HOST_GE_REG_MIN_MTU_ADDR            0x002C
#define HOST_GE_REG_TX_FIFO_NUM_ADDR        0x0030
#define HOST_GE_REG_RX_FIFO_NUM_ADDR        0x0034
#define HOST_GE_REG_VLAN_LAYERS_ADDR        0x0038

#define HOST_MDIO_REG_AUTO_INTR_ADDR        (HOST_MDIO_REG_OFFSET + MDIO_CSR_AUTO_INTR_OFFSET_ADDR)
#define HOST_MDIO_REG_AUTO_INTR_EN_ADDR     (HOST_MDIO_REG_OFFSET + MDIO_CSR_AUTO_INTR_EN_OFFSET_ADDR)

#define HOST_GE_REG_SGMII_BASE              0x10000
#define HOST_GE_REG_PCU_RESET               (HOST_GE_REG_SGMII_BASE + 0x0688)

#define HBG_U32_BITS_LEN            32

enum host_ge_event_type {
    HOST_GE_EVENT_INIT = 1, /* driver is loading */
    HOST_GE_EVENT_HW_RESET = 2, /* FLR */
    HOST_GE_EVENT_CORE_RESET = 3, /* change mode */
    HOST_GE_EVENT_SERDES_LOOP_ENABLE = 4,
    HOST_GE_EVENT_SERDES_LOOP_DISABLE = 5,
    HOST_GE_EVENT_MAX,
};

static void host_ge_bar_remove(struct host_gmac_priv *priv)
{
    if (priv->ge_virt_base != NULL) {
        iounmap(priv->ge_virt_base);
        priv->ge_virt_base = NULL;
    }
}

static s32 host_ge_bar_init(struct device_node *node, struct host_gmac_priv *priv)
{
    priv->ge_virt_base = of_iomap(node, 0);
    if (priv->ge_virt_base == NULL) {
        LOG(LOG_ERROR, "host ge bar ioremap failed");
        return -EIO;
    }

    return 0;
}

static inline u32 host_ge_read_bar_reg(struct host_gmac_priv *priv, u32 mac_id, u32 offset)
{
    u32 base_offset = (mac_id == HOST_GE0) ? 0 : HOST_GE_BAR_SIZE;

    return readl(priv->ge_virt_base + base_offset + offset);
}

static inline void host_ge_write_bar_reg(struct host_gmac_priv *priv, u32 mac_id, u32 offset, u32 value)
{
    u32 base_offset = (mac_id == HOST_GE0) ? 0 : HOST_GE_BAR_SIZE;

    writel(value, priv->ge_virt_base + base_offset + offset);
}

/*****************************************************************************
 功能描述  : GMAC HOST GE 时钟门控打开
*****************************************************************************/
static void host_ge_hw_clock_enable(u32 mac_num)
{
#define HOST_GE_PTP_CLOCK_BIT BIT(8)
#define HOST_GE_GE0_CLOCK_MASK GENMASK(5, 4)
#define HOST_GE_GE1_CLOCK_MASK GENMASK(7, 6)

    u32 clock_st;
    u32 clock_en = 0;

    (void)host_subsys_reg_read(HOST_SUB_CSR_HOST_CLK_ENB_OFFSET_ADDR, &clock_en);
    (void)host_subsys_reg_read(HOST_SUB_CSR_HOST_CLK_ST_OFFSET_ADDR, &clock_st);
    if (FIELD_GET(HOST_GE_PTP_CLOCK_BIT, clock_st) == 0x0) {
        clock_en = FIELD_PREP(HOST_GE_PTP_CLOCK_BIT, 0x1);
    }

    if (mac_num == HOST_GE0) {
        clock_en |= FIELD_PREP(HOST_GE_GE0_CLOCK_MASK, 0x3);
    } else {
        clock_en |= FIELD_PREP(HOST_GE_GE1_CLOCK_MASK, 0x3);
    }

    LOG(LOG_INFO, "host gmac clock enable");
    (void)host_subsys_reg_write(HOST_SUB_CSR_HOST_CLK_ENB_OFFSET_ADDR, clock_en);

    return;
}

static void host_ge_reset_as_bitmap(u32 bit_map)
{
#define HOST_GE_RESET_WAIT_TIME     20

    /* 复位 */
    (void)host_subsys_reg_write(HOST_SUB_CSR_HOST_SRST_REQ0_OFFSET_ADDR, bit_map);

    mdelay(HOST_GE_RESET_WAIT_TIME);

    /* 解复位 */
    (void)host_subsys_reg_write(HOST_SUB_CSR_HOST_SRST_DIS0_OFFSET_ADDR, bit_map);
}

static void host_ge_hw_ptp_reset(void)
{
#define HOST_GE_PTP_RESET_BIT BIT(31)

    u32 bit_map;

    bit_map = FIELD_PREP(HOST_GE_PTP_RESET_BIT, 1);

    host_ge_reset_as_bitmap(bit_map);
}

static void host_ge_hw_reset(u32 mac_num)
{
#define HOST_GE0_HW_RESET_MASK GENMASK(23, 17)
#define HOST_GE1_HW_RESET_MASK GENMASK(30, 24)
#define HOST_GE_HW_RESET_VALUE          0x7f

    u32 bit_map;

    if (mac_num == HOST_GE0) {
        bit_map = FIELD_PREP(HOST_GE0_HW_RESET_MASK, HOST_GE_HW_RESET_VALUE);
    } else {
        bit_map = FIELD_PREP(HOST_GE1_HW_RESET_MASK, HOST_GE_HW_RESET_VALUE);
    }

    host_ge_reset_as_bitmap(bit_map);
}

/* core reset, MAC 速率双工有变化时调用, 只复位相关时钟，寄存器值不会复位，不影响tx/rx队列 */
static void host_ge_core_reset(u32 mac_num)
{
#define HOST_GE_CORE_RESET_VALUE          0x65

    u32 bit_map;

    if (mac_num == HOST_GE0) {
        bit_map = FIELD_PREP(HOST_GE0_HW_RESET_MASK, HOST_GE_CORE_RESET_VALUE);
    } else {
        bit_map = FIELD_PREP(HOST_GE1_HW_RESET_MASK, HOST_GE_CORE_RESET_VALUE);
    }

    host_ge_reset_as_bitmap(bit_map);
}

/*****************************************************************************
 功能描述  : HOST GE 规格初始化
 *****************************************************************************/
static void host_ge_dev_specs_init(struct host_gmac_priv *priv, u32 mac_num)
{
#define HOST_GE_GE_PHY_ADDR         0x3
#define HOST_GE_DEFAULT_MAC_ADDR    0x080808080800
#define HOST_GE_MC_MAC_MASK         0xff0000000000
#define HOST_GE_UC_MAC_NUM          4
#define HOST_GE_MC_MAC_NUM          2
/*
 * The maximum packet length defined in the FS is 4060 bytes,
 * The 22-byte packet header(ETH_HLEN + 2 * VLAN_HLEN) and 4-byte FCS are subtracted.
 */
#define HOST_GE_MAX_MTU             4034
#define HOST_GE_MIN_MTU             256
#define HOST_GE_TX_FIFO_NUM         64
#define HOST_GE_RX_FIFO_NUM         127
#define HOST_GE_SUPPORT_VLAN_LAYERS 2

    u32 phy_addr = HOST_GE_GE_PHY_ADDR;
    u64 mac_addr = HOST_GE_DEFAULT_MAC_ADDR | mac_num;
    u64 mc_mac_mask = HOST_GE_MC_MAC_MASK;

    host_ge_write_bar_reg(priv, mac_num, HOST_GE_REG_MAC_ID_ADDR, mac_num);
    host_ge_write_bar_reg(priv, mac_num, HOST_GE_REG_PHY_ID_ADDR, phy_addr);
    host_ge_write_bar_reg(priv, mac_num, HOST_GE_REG_MAC_ADDR_HIGH_ADDR, (mac_addr >> HBG_U32_BITS_LEN) & U32_MAX);
    host_ge_write_bar_reg(priv, mac_num, HOST_GE_REG_MAC_ADDR_LOW_ADDR, mac_addr & U32_MAX);
    host_ge_write_bar_reg(priv, mac_num, HOST_GE_REG_MC_MAC_MASK_HIGH_ADDR,
                          (mc_mac_mask >> HBG_U32_BITS_LEN) & U32_MAX);
    host_ge_write_bar_reg(priv, mac_num, HOST_GE_REG_MC_MAC_MASK_LOW_ADDR, mc_mac_mask & U32_MAX);
    host_ge_write_bar_reg(priv, mac_num, HOST_GE_REG_UC_MAC_NUM_ADDR, HOST_GE_UC_MAC_NUM);
    host_ge_write_bar_reg(priv, mac_num, HOST_GE_REG_MC_MAC_NUM_ADDR, HOST_GE_MC_MAC_NUM);
    host_ge_write_bar_reg(priv, mac_num, HOST_GE_REG_MAX_MTU_ADDR, HOST_GE_MAX_MTU);
    host_ge_write_bar_reg(priv, mac_num, HOST_GE_REG_MIN_MTU_ADDR, HOST_GE_MIN_MTU);
    host_ge_write_bar_reg(priv, mac_num, HOST_GE_REG_TX_FIFO_NUM_ADDR, HOST_GE_TX_FIFO_NUM);
    host_ge_write_bar_reg(priv, mac_num, HOST_GE_REG_RX_FIFO_NUM_ADDR, HOST_GE_RX_FIFO_NUM);
    host_ge_write_bar_reg(priv, mac_num, HOST_GE_REG_VLAN_LAYERS_ADDR, HOST_GE_SUPPORT_VLAN_LAYERS);

    /* 规格寄存器valid置位 */
    host_ge_write_bar_reg(priv, mac_num, HOST_GE_REG_SPEC_VALID_ADDR, 0x1);
}

static void host_ge_serdes_loopback_enable(struct host_gmac_priv *priv, u32 mac_id, bool enable)
{
    u32 macro_type = (mac_id == HOST_GE0) ? SC_H10_MACRO_TYPE_P_GE0 : SC_H10_MACRO_TYPE_P_GE1;

    (void)scene_mgmt_serdes_loopback_enable(priv->priv, macro_type, enable);
}

static void host_ge_reset_by_id(struct host_gmac_priv *priv, u32 mac_id, enum host_ge_event_type event_type)
{
    if (event_type == HOST_GE_EVENT_INIT && mac_id == HOST_GE0) {
        /* 开时钟门控 */
        host_ge_hw_clock_enable(mac_id);

        /* ptp 复位 */
        host_ge_hw_ptp_reset();
    }

    if (event_type == HOST_GE_EVENT_SERDES_LOOP_ENABLE ||
        event_type == HOST_GE_EVENT_SERDES_LOOP_DISABLE) {
        host_ge_serdes_loopback_enable(priv, mac_id, event_type == HOST_GE_EVENT_SERDES_LOOP_ENABLE);
    } else if (event_type == HOST_GE_EVENT_CORE_RESET) {
        /* core时钟复位 */
        host_ge_core_reset(mac_id);
    } else {
        /* PCU 复位 */
        host_ge_write_bar_reg(priv, mac_id, HOST_GE_REG_PCU_RESET, 0x1);

        /* 硬件做复位操作 */
        host_ge_hw_reset(mac_id);

        /* 初始化规格 */
        host_ge_dev_specs_init(priv, mac_id);
    }

    /* 清除事件标记 */
    host_ge_write_bar_reg(priv, mac_id, HOST_GE_REG_EVENT_REQ_ADDR, 0x0);
    LOG(LOG_PRINT, "host gmac%u reset complete!", mac_id);
    return;
}

static void host_ecc_irq_enable(struct host_gmac_priv *priv, bool enabled)
{
#define HOST_GMAC_ECC_INTR_ENABLE_BIT_MAP  0xCCCCCC

    u32 enabled_bit = enabled ? HOST_GMAC_ECC_INTR_ENABLE_BIT_MAP : 0;

    if (scene_mgmt_irq_is_disabled(priv->priv, HOST_IRQ_GMAC_ECC)) {
        return;
    }

    (void)host_subsys_reg_write(HOST_SUB_CSR_HOST_ECC_INT_EN_OFFSET_ADDR, enabled_bit);
}

static void host_gmac_mdio_irq_enable(struct host_gmac_priv *priv, u32 mac_id, bool enabled)
{
#define HOST_GMAC_MDIO_INTR_ENABLE_BIT_MAP  0x1f

    enum scene_mgmt_irq_name name = (mac_id == HOST_GE0) ? HOST_IRQ_MDIO_0 : HOST_IRQ_MDIO_1;
    u32 enabled_bit = enabled ? HOST_GMAC_MDIO_INTR_ENABLE_BIT_MAP : 0;

    /* 若中断被禁用没有申请， 不允许开硬件中断 */
    if (scene_mgmt_irq_is_disabled(priv->priv, name)) {
        return;
    }

#ifdef HISI_1712_FPGA_TEST
    /* fpga阶段只有1个mdio, 暂不开启第二个mdio中断，避免挂死 */
    if (mac_id == HOST_GE1) {
        return;
    }
#endif

    host_ge_write_bar_reg(priv, mac_id, HOST_MDIO_REG_AUTO_INTR_EN_ADDR, enabled_bit);
}

s32 host_gmac_init(struct scene_mgmt_priv *priv)
{
    struct host_gmac_priv *gmac_priv = &priv->gmac_priv;
    u32 mac_id;
    s32 ret;

    gmac_priv->priv = priv;
    ret = host_ge_bar_init(priv->pdev->dev.of_node, gmac_priv);
    if (ret) {
        return ret;
    }

    for (mac_id = HOST_GE0; mac_id <= MAX_HOST_GE_ID; mac_id++) {
        host_gmac_mdio_irq_enable(gmac_priv, mac_id, true);
    }

    host_ecc_irq_enable(gmac_priv, true);
    return 0;
}

void host_gmac_exit(struct scene_mgmt_priv *priv)
{
    struct host_gmac_priv *gmac_priv = &priv->gmac_priv;
    u32 mac_id;

    for (mac_id = HOST_GE0; mac_id <= MAX_HOST_GE_ID; mac_id++) {
        host_gmac_mdio_irq_enable(gmac_priv, mac_id, false);
    }

    host_ecc_irq_enable(gmac_priv, false);
    host_ge_bar_remove(gmac_priv);
}

void host_gmac_service_task(struct scene_mgmt_priv *priv)
{
    struct host_gmac_priv *gmac_priv = &priv->gmac_priv;
    u32 event_type;
    u32 mac_id;

    for (mac_id = HOST_GE0; mac_id <= MAX_HOST_GE_ID; mac_id++) {
        event_type = host_ge_read_bar_reg(gmac_priv, mac_id, HOST_GE_REG_EVENT_REQ_ADDR);
        if (!event_type) {
            continue;
        }

        LOG(LOG_PRINT, "host gmac%d event type: %d!", mac_id, event_type);
        if (event_type >= HOST_GE_EVENT_MAX) {
            LOG(LOG_ERROR, "host gmac invalid event type(%u)!", event_type);
            continue;
        }

        host_ge_reset_by_id(gmac_priv, mac_id, event_type);
    }
}

struct host_gmac_ecc_err_map_tag {
    const char *ecc_err_name;
    u32 bit_index;
};

static const struct host_gmac_ecc_err_map_tag g_host_gmac_ecc_err_map[] = {
    { "gmac2_pcu_tx_mem_err",   2  },
    { "gmac2_pcu_rx_mem_err",   6  },
    { "gmac2_pcu_cfg_mem_err",  10 },
    { "gmac2_pcu_tx_mem_uerr",  18 },
    { "gmac2_pcu_rx_mem_uerr",  22 },
    { "gmac2_pcu_cfg_mem_uerr", 26 },
    { "gmac3_pcu_tx_mem_err",   3  },
    { "gmac3_pcu_rx_mem_err",   7  },
    { "gmac3_pcu_cfg_mem_err",  11 },
    { "gmac3_pcu_tx_mem_uerr",  19 },
    { "gmac3_pcu_rx_mem_uerr",  23 },
    { "gmac3_pcu_cfg_mem_uerr", 27 },
};

irqreturn_t host_gmac_ecc_irq_handle(s32 irq, void *data)
{
    struct scene_mgmt_priv *priv = data;
    unsigned long ecc_state;
    s32 i;

    host_ecc_irq_enable(&priv->gmac_priv, false);
    (void)host_subsys_reg_read(HOST_SUB_CSR_HOST_GMAC_MEM_ECC_OFFSET_ADDR, (u32 *)&ecc_state);
    LOG(LOG_PRINT, "ecc err state: %#x", ecc_state);
    for (i = 0; i < ARRAY_SIZE(g_host_gmac_ecc_err_map); i++) {
        if (test_bit(g_host_gmac_ecc_err_map[i].bit_index, &ecc_state) == 0) {
            continue;
        }

        LOG(LOG_PRINT, "%s", g_host_gmac_ecc_err_map[i].ecc_err_name);
    }

    /* 写1表示清空ecc错误, 否则会持续报中断 */
    host_subsys_reg_write(HOST_SUB_CSR_HOST_GMAC_MEM_ECC_OFFSET_ADDR, ecc_state);
    host_ecc_irq_enable(&priv->gmac_priv, true);
    return IRQ_HANDLED;
}

static irqreturn_t host_gmac_mdio_irq_handle(struct host_gmac_priv *priv, u32 mac_id)
{
    u_mdio_auto_intr mdio_auto_intr;

    host_gmac_mdio_irq_enable(priv, mac_id, false);

    mdio_auto_intr.val = host_ge_read_bar_reg(priv, mac_id, HOST_MDIO_REG_AUTO_INTR_ADDR);
    LOG(LOG_PRINT, "host gmac(%u) (mask:%u) link is changed!", mac_id, mdio_auto_intr.val);

     /* 写1表示清空mdio中断 */
    host_ge_write_bar_reg(priv, mac_id, HOST_MDIO_REG_AUTO_INTR_ADDR, mdio_auto_intr.val);
    host_gmac_mdio_irq_enable(priv, mac_id, true);
    return IRQ_HANDLED;
}

irqreturn_t host_gmac_mdio_0_irq_handle(s32 irq, void *data)
{
    struct scene_mgmt_priv *priv = data;

    return host_gmac_mdio_irq_handle(&priv->gmac_priv, HOST_GE0);
}

irqreturn_t host_gmac_mdio_1_irq_handle(s32 irq, void *data)
{
    struct scene_mgmt_priv *priv = data;

    return host_gmac_mdio_irq_handle(&priv->gmac_priv, HOST_GE1);
}
