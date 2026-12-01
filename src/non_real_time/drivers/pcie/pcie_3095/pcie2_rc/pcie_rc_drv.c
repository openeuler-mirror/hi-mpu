// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * pcie_rc pcie rc driver source file
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#include <linux/module.h>
#include <linux/of_address.h>
#include <linux/of_pci.h>
#include <linux/pci-ecam.h>
#include <linux/delay.h>
#include <linux/mutex.h>
#include <linux/platform_device.h>
#include <linux/ioport.h>
#include <linux/types.h>
#include "host_sub_csr_addr_define.h"
#include "host_subsys.h"
#include "sysctrl_csr_addr_define.h"
#include "sysctrl.h"
#include "log_api.h"
#include "comm_knl_api.h"
#include "pcie_rc_drv.h"
#include "pcie_rc_reg.h"
#include "pcie_rc_msi.h"

static struct ltssm_cfg ltssm_rc_cfg_def = {
    .max_sup_width = CFG_WX1,
    .max_lk_spd = GEN4,
    .target_speed = GEN4,
};

static void pcie_rc_gen_pci_unmap_cfg(void *ptr)
{
    pci_ecam_free((struct pci_config_window *)ptr);
}

static struct pci_config_window *pcie_rc_gen_pci_init(struct device *dev,
        struct pci_host_bridge *bridge, const struct pci_ecam_ops *ops)
{
    struct pci_config_window *cfg;
    struct resource_entry *bus;
    struct resource cfgres;
    s32 ret;

    ret = of_address_to_resource(dev->of_node, 0, &cfgres);
    if (ret) {
        LOG(LOG_ERROR, "of address failed");
        return ERR_PTR(ret);
    }

    bus = resource_list_first_type(&bridge->windows, IORESOURCE_BUS);
    if (!bus) {
        LOG(LOG_ERROR, "resource list first type failed");
        return ERR_PTR(-ENODEV);
    }

    cfg = pci_ecam_create(dev, &cfgres, bus->res, ops);
    if (IS_ERR(cfg)) {
        LOG(LOG_ERROR, "pci ecam create failed");
        return cfg;
    }

    /* 异常退出时会自动调用pcie_rc_gen_pci_unmap_cfg释放资源 */
    ret = devm_add_action_or_reset(dev, pcie_rc_gen_pci_unmap_cfg, cfg);
    if (ret) {
        LOG(LOG_ERROR, "devm add action or reset failed");
        return ERR_PTR(ret);
    }

    return cfg;
}

static s32 pcie_rc_pci_host_probe(struct platform_device *pdev, pcie_hibmc_rc_s *rc,
                                  const struct pci_ecam_ops *ops)
{
    struct device *dev = &pdev->dev;
    struct pci_host_bridge *bridge;
    struct pci_config_window *cfg;
    s32 ret;

    bridge = devm_pci_alloc_host_bridge(dev, 0);
    if (!bridge) {
        LOG(LOG_ERROR, "devm pci alloc host bridge failed");
        return -ENOMEM;
    }

    of_pci_check_probe_only();

    /* Parse and map our Configuration Space windows */
    cfg = pcie_rc_gen_pci_init(dev, bridge, ops);
    if (IS_ERR(cfg)) {
        LOG(LOG_ERROR, "pcie_rc gen pci init failed");
        return PTR_ERR(cfg);
    }

    /* Do not reassign resources if probe only */
    if (!pci_has_flag(PCI_PROBE_ONLY)) {
        pci_add_flags(PCI_REASSIGN_ALL_BUS);
    }

    bridge->sysdata = cfg;
    bridge->ops = (struct pci_ops *)&ops->pci_ops;

    rc->bridge = bridge;

    ret = pci_host_probe(bridge);
    if (ret) {
        LOG(LOG_ERROR, "pci host probe bridge failed");
    }

    return ret;
}

static void pcie_rc_pci_host_remove(pcie_hibmc_rc_s *rc)
{
    pci_lock_rescan_remove();
    pci_stop_root_bus(rc->bridge->bus);
    pci_remove_root_bus(rc->bridge->bus);
    pci_unlock_rescan_remove();
}

void pcie_rc_ap_io_rx_write(pcie_hibmc_rc_s *rc, u32 reg, u32 value)
{
    void __iomem *addr = rc->apb_base + AP_IOB_RX_REG_BASE + reg;

    writel(value, addr);
}

u32 pcie_rc_ap_io_rx_read(pcie_hibmc_rc_s *rc, u32 reg)
{
    void __iomem *addr = rc->apb_base + AP_IOB_RX_REG_BASE + reg;

    return readl(addr);
}

static void pcie_rc_ap_io_tx_write(pcie_hibmc_rc_s *rc, u32 reg, u32 value)
{
    void __iomem *addr = rc->apb_base + AP_IOB_TX_REG_BASE + reg;

    writel(value, addr);
}

static u32 pcie_rc_ap_io_tx_read(pcie_hibmc_rc_s *rc, u32 reg)
{
    void __iomem *addr = rc->apb_base + AP_IOB_TX_REG_BASE + reg;

    return readl(addr);
}

void pcie_rc_ap_global_write(pcie_hibmc_rc_s *rc, u32 reg, u32 value)
{
    void __iomem *addr = rc->apb_base + PCIE_AP_GLOBAL_REG_BASE + reg;

    writel(value, addr);
}

u32 pcie_rc_ap_global_read(pcie_hibmc_rc_s *rc, u32 reg)
{
    void __iomem *addr = rc->apb_base + PCIE_AP_GLOBAL_REG_BASE + reg;

    return readl(addr);
}

static void pcie_rc_core_write(pcie_hibmc_rc_s *rc, u32 reg, u32 value)
{
    void __iomem *addr = rc->apb_base + PCIE_CORE_REG_BASE + reg;

    writel(value, addr);
}

static u32 pcie_rc_core_read(pcie_hibmc_rc_s *rc, u32 reg)
{
    void __iomem *addr = rc->apb_base + PCIE_CORE_REG_BASE + reg;

    return readl(addr);
}

static void pcie_rc_dl_write(pcie_hibmc_rc_s *rc, u32 reg, u32 value)
{
    void __iomem *addr = rc->apb_base + PCIE_DL_REG_BASE + reg;

    writel(value, addr);
}

static u32 pcie_rc_dl_read(pcie_hibmc_rc_s *rc, u32 reg)
{
    void __iomem *addr = rc->apb_base + PCIE_DL_REG_BASE + reg;

    return readl(addr);
}

static void pcie_rc_tl_write(pcie_hibmc_rc_s *rc, u32 reg, u32 value)
{
    void __iomem *addr = rc->apb_base + PCIE_TL_REG_BASE + reg;

    writel(value, addr);
}

static u32 pcie_rc_tl_read(pcie_hibmc_rc_s *rc, u32 reg)
{
    void __iomem *addr = rc->apb_base + PCIE_TL_REG_BASE + reg;

    return readl(addr);
}

static void pcie_rc_tl_core_pf_write(pcie_hibmc_rc_s *rc, u32 pf_num, u32 reg, u32 value)
{
    void __iomem *addr = rc->apb_base + PCIE_TL_CORE_REG_BASE + 0x1000 + 0x200 * pf_num + reg;

    writel(value, addr);
}

static u32 pcie_rc_tl_core_pf_read(pcie_hibmc_rc_s *rc, u32 pf_num, u32 reg)
{
    void __iomem *addr = rc->apb_base + PCIE_TL_CORE_REG_BASE + 0x1000 + 0x200 * pf_num + reg;

    return readl(addr);
}

static void pcie_rc_cfg_write(pcie_hibmc_rc_s *rc, u32 reg, u32 value)
{
    void __iomem *addr = rc->apb_base + PCIE_EPF_CFGSPACE_BASE + reg;

    writel(value, addr);
}

static u32 pcie_rc_cfg_read(pcie_hibmc_rc_s *rc, u32 reg)
{
    void __iomem *addr = rc->apb_base + PCIE_EPF_CFGSPACE_BASE + reg;

    return readl(addr);
}

static void pcie_rc_mac_write(pcie_hibmc_rc_s *rc, u32 reg, u32 value)
{
    void __iomem *addr = rc->apb_base + PCIE_MAC_REG_BASE + reg;

    writel(value, addr);
}

static u32 pcie_rc_mac_read(pcie_hibmc_rc_s *rc, u32 reg)
{
    void __iomem *addr = rc->apb_base + PCIE_MAC_REG_BASE + reg;

    return readl(addr);
}

static void pcie_rc_pcs_write(pcie_hibmc_rc_s *rc, u32 reg, u32 value)
{
    void __iomem *addr = rc->apb_base + PCIE_PCS_REG_BASE + reg;

    writel(value, addr);
}

static u32 pcie_rc_pcs_read(pcie_hibmc_rc_s *rc, u32 reg)
{
    void __iomem *addr = rc->apb_base + PCIE_PCS_REG_BASE + reg;

    return readl(addr);
}

static void pcie_rc_interrupt_cfg(pcie_hibmc_rc_s *rc)
{
    u32 val;

    pcie_rc_ap_global_write(rc, PCIE_CE_ENA, 0x0);
    pcie_rc_ap_global_write(rc, PCIE_UNF_ENA, 0x0);
    pcie_rc_ap_global_write(rc, PCIE_UF_ENA, 0x0);

    /* AP NI/CE/UNF/UF中断disable */
    pcie_rc_ap_global_write(rc, PCIE_AP_NI_ENA, 0x0);
    pcie_rc_ap_global_write(rc, PCIE_AP_CE_ENA, 0x0);
    pcie_rc_ap_global_write(rc, PCIE_AP_UNF_ENA, 0x0);
    pcie_rc_ap_global_write(rc, PCIE_AP_UF_ENA, 0x0);

    /* Core NI/CE/UNF/UF中断disable */
    pcie_rc_ap_global_write(rc, PCIE_CORE_NI_ENA, 0x0);
    pcie_rc_ap_global_write(rc, PCIE_CORE_CE_ENA, 0x0);
    pcie_rc_ap_global_write(rc, PCIE_CORE_UNF_ENA, 0x0);
    pcie_rc_ap_global_write(rc, PCIE_CORE_UF_ENA, 0x0);

    pcie_rc_ap_global_write(rc, PCIE_MSI_MASK, 0xFFFFFFFF);
    pcie_rc_ap_global_write(rc, PORT_INTX_ASSERT_MASK, 0xFFFF);
    pcie_rc_ap_global_write(rc, PORT_INTX_DEASSERT_MASK, 0xFFFF);

    /* 中断清理 */
    val = pcie_rc_mac_read(rc, PCIE_MAC_REG_MAC_INT_STATUS);
    pcie_rc_mac_write(rc, PCIE_MAC_REG_MAC_INT_STATUS, val);
    val = pcie_rc_dl_read(rc, PCIE_DL_REG_G3X4_DL_INT_STATUS_REG);
    pcie_rc_dl_write(rc, PCIE_DL_REG_G3X4_DL_INT_STATUS_REG, val);
    val = pcie_rc_pcs_read(rc, PCS_LANE_REG_BASE + LANE_INTR_STATUS(0));
    pcie_rc_pcs_write(rc, PCS_LANE_REG_BASE + LANE_INTR_STATUS(0), val);
    val = pcie_rc_tl_read(rc, PCIE_TL_INT_STATUS0);
    pcie_rc_tl_write(rc, PCIE_TL_INT_STATUS0, val);

    val = pcie_rc_core_read(rc, CORE_INT_NI_STATUS0);
    pcie_rc_core_write(rc, CORE_INT_NI_STATUS0, val);
    val = pcie_rc_core_read(rc, CORE_INT_CE_STATUS0);
    pcie_rc_core_write(rc, CORE_INT_CE_STATUS0, val);
    val = pcie_rc_core_read(rc, CORE_INT_NFE_STATUS0);
    pcie_rc_core_write(rc, CORE_INT_NFE_STATUS0, val);
    val = pcie_rc_core_read(rc, CORE_INT_FE_STATUS0);
    pcie_rc_core_write(rc, CORE_INT_FE_STATUS0, val);
}

static void pcie_core_rc_port_reset(pcie_hibmc_rc_s *rc)
{
    pcie_rc_interrupt_cfg(rc);

    if (rc->core_id == 0) {
        host_subsys_reg_write(HOST_SUB_CSR_HOST_SRST_REQ1_OFFSET_ADDR, 0x7fff);
    } else {
        host_subsys_reg_write(HOST_SUB_CSR_HOST_SRST_REQ1_OFFSET_ADDR, 0x3FFF8000);
    }
}

static void pcie_core_rc_port_dereset(pcie_hibmc_rc_s *rc)
{
    /* pcie ip模块解复位 */
    if (rc->core_id == 0) {
        host_subsys_reg_write(HOST_SUB_CSR_HOST_SRST_DIS1_OFFSET_ADDR, 0x7fff);
    } else {
        host_subsys_reg_write(HOST_SUB_CSR_HOST_SRST_DIS1_OFFSET_ADDR, 0x3FFF8000);
    }

    /* pcs com sft un-rst and lane sft un-rst */
    pcie_rc_core_write(rc, PCS_SOFT_REST_REG, 0);

    /* port dereset */
    pcie_rc_core_write(rc, PORT_RESET_REG, 0);

    /* port sticky sft dereset */
    pcie_rc_core_write(rc, PHY_REST_REG, 0);
}

static void pcie_rc_port_global_cfg(pcie_hibmc_rc_s *rc)
{
    /* config pcie rc mode, 0:EP; 1:RC */
    pcie_rc_core_write(rc, GLB_PCIEC_MODE_SEL, 0x1);
}

static void pcie_rc_ep_cfg_def_cfg(pcie_hibmc_rc_s *rc)
{
    u_gen4_phy_cap_reg20 phy_cap20;
    u_link_ctr3_reg01 ctr3_reg01;
    u_link_capbility capbility;
    u_link_ctrl_status2 status2;

    capbility.val = pcie_rc_cfg_read(rc, PCIE_EPF_CFGSPACE_LINK_CAPBILITY_REG);
    capbility.bits.max_link_speed = ltssm_rc_cfg_def.max_lk_spd;
    capbility.bits.max_link_width = ltssm_rc_cfg_def.max_sup_width;
    pcie_rc_cfg_write(rc, PCIE_EPF_CFGSPACE_LINK_CAPBILITY_REG, capbility.val);

    status2.val = pcie_rc_cfg_read(rc, PCIE_EPF_CFGSPACE_LINK_CTRL_STATUS2_REG);
    status2.bits.target_link_speed = ltssm_rc_cfg_def.target_speed;
    pcie_rc_cfg_write(rc, PCIE_EPF_CFGSPACE_LINK_CTRL_STATUS2_REG, status2.val);

    phy_cap20.val = pcie_rc_cfg_read(rc, PCIE_GEN4_PHY_CAP_REG20);
    phy_cap20.bits.gen4_lane0_dp_tx_preset = 0x9;
    phy_cap20.bits.gen4_lane0_up_tx_preset = 0x9;
    phy_cap20.bits.gen4_lane1_dp_tx_preset = 0x9;
    phy_cap20.bits.gen4_lane1_up_tx_preset = 0x9;
    pcie_rc_cfg_write(rc, PCIE_GEN4_PHY_CAP_REG20, phy_cap20.val);

    ctr3_reg01.val = pcie_rc_cfg_read(rc, LINK_CONTROL3_REG01);
    ctr3_reg01.bits.sec_pcie_8g_ln0_dp_tx_preset = 0x9;
    ctr3_reg01.bits.sec_pcie_8g_ln0_dp_rx_preset = 0x0;
    ctr3_reg01.bits.sec_pcie_8g_ln0_up_tx_preset = 0x9;
    ctr3_reg01.bits.sec_pcie_8g_ln0_up_rx_preset = 0x0;
    ctr3_reg01.bits.sec_pcie_8g_ln1_dp_tx_preset = 0x9;
    ctr3_reg01.bits.sec_pcie_8g_ln1_dp_rx_preset = 0x0;
    ctr3_reg01.bits.sec_pcie_8g_ln1_up_tx_preset = 0x9;
    ctr3_reg01.bits.sec_pcie_8g_ln1_up_rx_preset = 0x0;
    pcie_rc_cfg_write(rc, LINK_CONTROL3_REG01, ctr3_reg01.val);
}

static void pcie_rc_mac_err_retrain_enable(pcie_hibmc_rc_s *rc)
{
    u_mac_framing_err_ctrl err_ctrl;
    u32 i, val;

    err_ctrl.val = pcie_rc_mac_read(rc, PCIE_MAC_REG_MAC_FRAMING_ERR_CTRL_REG);
    err_ctrl.bits.reg_framing_err_retrain_en = 1;
    pcie_rc_mac_write(rc, PCIE_MAC_REG_MAC_FRAMING_ERR_CTRL_REG, err_ctrl.val);

    val = pcie_rc_mac_read(rc, PCIE_MAC_REG_MAC_RX_ERR_CHECK_EN_REG);
    for (i = 0; i < ltssm_rc_cfg_def.max_sup_width; i++) {
        val |= BIT(i);
    }
    pcie_rc_mac_write(rc, PCIE_MAC_REG_MAC_RX_ERR_CHECK_EN_REG, val);
}

static void pcie_rc_equalization_cfg(pcie_hibmc_rc_s *rc)
{
    u_mac_reg_adj_hilink_mode_en hilink_mode;
    u_mac_reg_eq_fix_lp_tx_preset tx_preset;

    hilink_mode.val = pcie_rc_mac_read(rc, PCIE_MAC_REG_MAC_REG_ADJ_HILINK_MODE_EN_REG);
    hilink_mode.bits.reg_8g_hilink_mode_en = 0xd;
    hilink_mode.bits.gen3_eq_rcv_lock_af_phase13_ctle_apt_en = 0x0;
    hilink_mode.bits.rcv_speed_pull_up_rx_preset_en = 0x0;
    hilink_mode.bits.gen3_eq_phase23_ctle_apt_en = 0x1;
    hilink_mode.bits.rcv_lock_hold_rate = 0x0;
    hilink_mode.bits.reg_switch_eq_mode_mask = 0x1;
    hilink_mode.bits.gen4_eq_rcv_lock_af_phase13_ctle_apt_en = 0x0;
    hilink_mode.bits.gen4_eq_phase23_ctle_apt_en = 0x1;
    hilink_mode.bits.gen3_eq_phase01_ctle_apt_en = 0x1;
    hilink_mode.bits.gen4_eq_phase01_ctle_apt_en = 0x1;
    hilink_mode.bits.gen3_eq_phase23_ffe_ctle_adj_en = 0x0;
    hilink_mode.bits.gen4_eq_phase23_ffe_ctle_adj_en = 0x0;
    hilink_mode.bits.reg_16g_hilink_mode_en = 0xd;
    hilink_mode.bits.reg_16g_ds_use_rx_preset_en = 0x1;
    pcie_rc_mac_write(rc, PCIE_MAC_REG_MAC_REG_ADJ_HILINK_MODE_EN_REG, hilink_mode.val);

    tx_preset.val = pcie_rc_mac_read(rc, PCIE_MAC_REG_MAC_REG_EQ_FIX_LP_TX_PRESET_REG);
    tx_preset.bits.reg_8g_eq_fix_lp_tx_preset = 0x4;
    tx_preset.bits.reg_16g_eq_fix_lp_tx_preset = 0x4;
    pcie_rc_mac_write(rc, PCIE_MAC_REG_MAC_REG_EQ_FIX_LP_TX_PRESET_REG, tx_preset.val);
}

static void pcie_rc_port_pcs_config(pcie_hibmc_rc_s *rc)
{
    u32 lane, value;

    /* 配置message bus, 需和MAC MAC_REG.MAC_REG_PIPE_MODE_SEL及Serdes配置一致 */
    for (lane = 0; lane < ltssm_rc_cfg_def.max_sup_width; lane++) {
        pcie_rc_pcs_write(rc, PCS_LANE_REG_BASE + PCS_MSG_PIN_EN(lane), 0x0);
    }

    /* power change time config */
    value = pcie_rc_pcs_read(rc, PCS_POWER_CHANGE_1US);
    value |= CFG_TXELECIDLE_DLY_NUM(1);
    pcie_rc_pcs_write(rc, PCS_POWER_CHANGE_1US, value);

    /* config txidle will delay */
    for (lane = 0; lane < ltssm_rc_cfg_def.max_sup_width; lane++) {
        value = pcie_rc_pcs_read(rc, PCS_LANE_REG_BASE + PCS_MISC_CTRL_PARA_0(lane));
        value |= CFG_G3_HIGH_TXIDLE_DELAY_EN;
        pcie_rc_pcs_write(rc, PCS_LANE_REG_BASE + PCS_MISC_CTRL_PARA_0(lane), value);
    }
}

static void pcie_port_mac_lpbk_disable(pcie_hibmc_rc_s *rc)
{
    u_mac_enter_lpbk_disable rnter_lpbk;

    rnter_lpbk.val = pcie_rc_mac_read(rc, PCIE_MAC_REG_MAC_ENTER_LPBK_DISABLE_REG);
    rnter_lpbk.bits.auto_speed_change_en = 0x1;
    rnter_lpbk.bits.first_auto_speed_change_en = 0x1;
    rnter_lpbk.bits.auto_speed_disable_mask = 0x0;
    pcie_rc_mac_write(rc, PCIE_MAC_REG_MAC_ENTER_LPBK_DISABLE_REG, rnter_lpbk.val);
}

static void pcie_rc_port_mac_cfg(pcie_hibmc_rc_s *rc)
{
    u_mac_eq_phase23_timeout_val eq_phase23 = {0};
    u32 val;

    pcie_port_mac_lpbk_disable(rc);
    eq_phase23.val = pcie_rc_mac_read(rc, PCIE_MAC_REG_MAC_REG_EQ_PHASE23_TIMEOUT_VAL);
    eq_phase23.bits.reg_eq_phase2_timeout_val = 0x32;
    eq_phase23.bits.reg_eq_phase3_timeout_val = 0x24;
    pcie_rc_mac_write(rc, PCIE_MAC_REG_MAC_REG_EQ_PHASE23_TIMEOUT_VAL, eq_phase23.val);

    /* set framing err retrain enable */
    pcie_rc_mac_err_retrain_enable(rc);

    val = pcie_rc_mac_read(rc, PCIE_MAC_WAIT_LINK_NUM_TIMER_ADDR);
    val &= ~PCIE_WAIT_LINK_NUM_TIMER_DP_MASK;
    val |= 0x1F4;
    pcie_rc_mac_write(rc, PCIE_MAC_WAIT_LINK_NUM_TIMER_ADDR, val);

    val = pcie_rc_mac_read(rc, PCIE_MAC_WAIT_LANE_NUM_TIMER_ADDR);
    val &= ~PCIE_CFG_WAIT_LANE_NUM_TIMER_DP_MASK;
    val |= 0x190;
    pcie_rc_mac_write(rc, PCIE_MAC_WAIT_LANE_NUM_TIMER_ADDR, val);

    val = pcie_rc_mac_read(rc, PCIE_MAC_REG_MAC_TARGET_LINK_WIDTH);
    val |= ltssm_rc_cfg_def.max_sup_width;
    pcie_rc_mac_write(rc, PCIE_MAC_REG_MAC_TARGET_LINK_WIDTH, val);
}

static void pcie_rc_port_dl_cfg(pcie_hibmc_rc_s *rc)
{
    pcie_rc_dl_write(rc, PCIE_DL_REG_INIT_FC_SEND_EN_REG, 0x0);
}

static void pcie_rc_port_tl_cfg(pcie_hibmc_rc_s *rc)
{
    u32 pf_num = 0;
    u32 val;

    val = pcie_rc_tl_core_pf_read(rc, pf_num, PCIE_TL_CFGSPACE_SEL_ADDR);
    val &= ~PCIE_TL_CFGSPACE_SEL_MASK;
    val |= 0x500D4000;
    pcie_rc_tl_core_pf_write(rc, pf_num, PCIE_TL_CFGSPACE_SEL_ADDR, val);

    val = pcie_rc_tl_core_pf_read(rc, pf_num, PCIE_TL_PF_VF_CFGSPACE_SEL_ADDR);
    val &= ~PCIE_TL_PF_VF_CFGSPACE_SEL_MASK;
    val |= 0x10060000;
    pcie_rc_tl_core_pf_write(rc, pf_num, PCIE_TL_PF_VF_CFGSPACE_SEL_ADDR, val);

    val = pcie_rc_cfg_read(rc, PCIE_SLOT_CTRL_STATUS_ADDR);
    val |= PCIE_PWR_INDICATOR_CTRL_MASK | PCIE_ATT_INDICATOR_CTRL_MASK;
    pcie_rc_cfg_write(rc, PCIE_SLOT_CTRL_STATUS_ADDR, val);

    val = pcie_rc_cfg_read(rc, PCIE_ROOT_CTRL_STATUS_ADDR);
    val |= PCIE_CRS_SW_VISIBILITY_MASK;
    pcie_rc_cfg_write(rc, PCIE_ROOT_CTRL_STATUS_ADDR, val);

    val = pcie_rc_tl_core_pf_read(rc, pf_num, PCIE_PFN_TLRX_ERR_FILT_ADDR);
    val &= ~PCIE_TL_RX_ATS_EN_MASK;
    pcie_rc_tl_core_pf_write(rc, pf_num, PCIE_PFN_TLRX_ERR_FILT_ADDR, val);

    val = pcie_rc_cfg_read(rc, PCIE_TL_REG_TL_TX_CTRL_REG);
    val |= BIT(0);
    pcie_rc_cfg_write(rc, PCIE_TL_REG_TL_TX_CTRL_REG, val);

    /* TL_REG.TL_TX_DFX_CTRL.tl_tx_range_order to 0x0(bit17) */
    val = pcie_rc_tl_read(rc, PCIE_TL_REG_TL_TX_DFX_CTRL_REG);
    val &= ~BIT(17);
    pcie_rc_tl_write(rc, PCIE_TL_REG_TL_TX_DFX_CTRL_REG, val);

    /* 根据AER配置要求需配置syster err int和override syster err使能 */
    val = pcie_rc_tl_read(rc, PCIE_TL_SYSTEM_ERR_OVERRID_CTRL_REG);
    val |= 0xf;
    pcie_rc_tl_write(rc, PCIE_TL_SYSTEM_ERR_OVERRID_CTRL_REG, val);
}

static void pcie_rc_port_ap_cfg(pcie_hibmc_rc_s *rc)
{
    u32 val;

    /* ECAM space config */
    pcie_rc_ap_io_tx_write(rc, IOB_ECAM_BASE_ADDR_L, rc->ecam_space.base_addr_l);
    pcie_rc_ap_io_tx_write(rc, IOB_ECAM_BASE_ADDR_H, rc->ecam_space.base_addr_h);
    pcie_rc_ap_io_tx_write(rc, IOB_TX_ECAM_CONTROL0, rc->ecam_space.start_bus);

    val = pcie_rc_ap_io_tx_read(rc, IOB_TX_ECAM_CONTROL1);
    val |= ECAM_ENABLE;
    pcie_rc_ap_io_tx_write(rc, IOB_TX_ECAM_CONTROL1, val);

    val = pcie_rc_ap_io_tx_read(rc, IOB_TX_AXIS_CONTROL1);
    val &= 0xFFFF3FFF;
    val |= BIT(15);
    pcie_rc_ap_io_tx_write(rc, IOB_TX_AXIS_CONTROL1, val);
}

static void pcie_rc_port_init(pcie_hibmc_rc_s *rc)
{
    u32 value;

    pcie_core_rc_port_reset(rc);
    pcie_core_rc_port_dereset(rc);
    pcie_rc_port_global_cfg(rc);
    pcie_rc_equalization_cfg(rc);
    pcie_rc_port_pcs_config(rc);
    pcie_rc_port_mac_cfg(rc);
    pcie_rc_port_dl_cfg(rc);
    pcie_rc_port_tl_cfg(rc);
    pcie_rc_ep_cfg_def_cfg(rc);
    pcie_rc_port_ap_cfg(rc);

    pcie_rc_mac_write(rc, PCIE_MAC_REG_MAC_REG_LTSSM_TRACER_INPUT_REG, 0x1);

    pcie_rc_core_write(rc, LINK_DOWN_CLR_PORT_EN, 0);

    value = pcie_rc_core_read(rc, LINK_DOWN_CLR_PORT_EN);
    LOG(LOG_PRINT, "Get pcie linkdown clear port en.(en=0x%x).", value);

    value = pcie_rc_core_read(rc, LINK_DOWN_RST_EN);
    value |= BIT(0);
    pcie_rc_core_write(rc, LINK_DOWN_RST_EN, value);
}

static void pcie_rc_tx_atu_cfg(pcie_hibmc_rc_s *rc, u32 atu_id, u64 size, u64 src_addr, u32 mode)
{
    u32 h_addr = (u32)(src_addr >> BIT_OPERATE_MOVE_32BIT);
    u32 l_addr = (u32)(src_addr & 0xFFFFFFFF);
    u32 h_size = (u32)(size >> BIT_OPERATE_MOVE_32BIT);
    u32 l_size = (u32)(size & 0xFFFFFFFF);

    pcie_rc_ap_io_tx_write(rc, IOB_TXATU_CONTROL_0(atu_id), 0x0);
    pcie_rc_ap_io_tx_write(rc, IOB_TXATU_CONTROL_2(atu_id), h_size);
    pcie_rc_ap_io_tx_write(rc, IOB_TXATU_REGION_SIZE(atu_id), l_size);
    pcie_rc_ap_io_tx_write(rc, IOB_TXATU_BASE_ADDR_H(atu_id), h_addr);
    pcie_rc_ap_io_tx_write(rc, IOB_TXATU_BASE_ADDR_L(atu_id), l_addr);
    pcie_rc_ap_io_tx_write(rc, IOB_TXATU_TAR_ADDR_H(atu_id), h_addr);
    pcie_rc_ap_io_tx_write(rc, IOB_TXATU_TAR_ADDR_L(atu_id), l_addr);
    pcie_rc_ap_io_tx_write(rc, IOB_TXATU_CONTROL_0(atu_id), mode);
}

static void pcie_rc_atu_cfg_for_pf(pcie_hibmc_rc_s *rc, u32 mode)
{
    u32 value, idx;
    u32 pf_num = 0;

    /* config bar0~bar5 mask to 0x0 aviod wasting space */
    pcie_rc_tl_core_pf_write(rc, pf_num, PFN_BAR0_MASK, 0x0);
    pcie_rc_tl_core_pf_write(rc, pf_num, PFN_BAR1_MASK, 0x0);
    pcie_rc_tl_core_pf_write(rc, pf_num, PFN_BAR2_MASK, 0x0);
    pcie_rc_tl_core_pf_write(rc, pf_num, PFN_BAR3_MASK, 0x0);
    pcie_rc_tl_core_pf_write(rc, pf_num, PFN_BAR4_MASK, 0x0);
    pcie_rc_tl_core_pf_write(rc, pf_num, PFN_BAR5_MASK, 0x0);

    for (idx = 0; idx < ATU_NUM_FOR_PF; idx++) {
        pcie_rc_tx_atu_cfg(rc, idx, rc->atu_cfg[idx].size, rc->atu_cfg[idx].offset, mode);
    }

    value = pcie_rc_cfg_read(rc, PCIE_EPF_CFGSPACE_PCIHDR_ID_REG);
    value &= ~0xFFFF0000;
    value |= 0xd1070000;
    pcie_rc_cfg_write(rc, PCIE_EPF_CFGSPACE_PCIHDR_ID_REG, value);
}

static void pcie_rc_msi_int_cfg(pcie_hibmc_rc_s *rc)
{
    u32 val;

    val = pcie_rc_ap_io_rx_read(rc, IOB_RX_MSI_INT_CTRL);
    val |= IOB_RX_MSI_INT_PATH | IOB_RX_MSI_INT_ENABLE;
    pcie_rc_ap_io_rx_write(rc, IOB_RX_MSI_INT_CTRL, val);
}

static void pcie_rc_pf_init(pcie_hibmc_rc_s *rc)
{
    LOG(LOG_PRINT, "PCIE BAR CONFIG......START");
    pcie_rc_atu_cfg_for_pf(rc, ENABLE);

    pcie_rc_msi_int_cfg(rc);
}

static s32 pcie_rc_apb_init(struct platform_device *pdev, pcie_hibmc_rc_s *rc)
{
    struct resource *res = NULL;

    res = platform_get_resource(pdev, IORESOURCE_MEM, 1);
    if (!res) {
        LOG(LOG_ERROR, "platform get resource failed");
        return -ENODEV;
    }

    rc->apb_base = devm_ioremap(&pdev->dev, res->start, resource_size(res));
    if (rc->apb_base == NULL) {
        LOG(LOG_ERROR, "devm ioremap failed");
        return -ENOMEM;
    }

    rc->dev = &pdev->dev;

    return 0;
}

static void pcie_rc_enable_port_en(pcie_hibmc_rc_s *rc)
{
    u32 value;

    /* config TLP report s32 order */
    value = pcie_rc_ap_io_rx_read(rc, IOB_RX_AML_AXUSER_CTRL2);
    value |= IOB_RX_AML_SO_WR_EN;
    pcie_rc_ap_io_rx_write(rc, IOB_RX_AML_AXUSER_CTRL2, value);

    value = pcie_rc_core_read(rc, PORT_EN_REG);
    value |= CORE_PORT_ENABLE;
    pcie_rc_core_write(rc, PORT_EN_REG, value);

    value = pcie_rc_ap_global_read(rc, AP_PORT_EN_REG);
    value |= AP_PROT0_EN;
    pcie_rc_ap_global_write(rc, AP_PORT_EN_REG, value);
}

static inline u32 pcie_rc_get_dlinit_linkup_status(pcie_hibmc_rc_s *rc)
{
    return (pcie_rc_dl_read(rc, PCIE_DL_REG_G3X4_DL_INT_STATUS_REG) >>
        PCIE_DL_UP_INT_STATUS_OFFSET) & 0x1;
}

static void pcie_rc_check_dlinit_linkup_status(pcie_hibmc_rc_s *rc)
{
    u32 status;
    u32 cnt = 0;

    do {
        cnt++;
        msleep(PCIE_DL_LINK_UP_WAIT_TIME);
        status = pcie_rc_get_dlinit_linkup_status(rc);
    } while ((status != 0x1) && (cnt < PCIE_DL_LINK_UP_WAIT_LIMIT));

    LOG(LOG_PRINT, "PCIe DL s32 link up status is 0x%x.(wait_cnt=%u)", status, cnt);
}

static void pcie_core_icg_enable(pcie_hibmc_rc_s *rc)
{
    if (rc->core_id == 0) {
        /* pcie0 serdes时钟使能 */
        sysctrl_reg_write(SYSCTRL_CSR_SERDES_CLKEN_CTRL0, PCIE0_TXRX_ICG_EN);

        /* host pcie0 时钟门控使能 */
        host_subsys_reg_write(HOST_SUB_CSR_HOST_ICG_EN1, 0xFFFFFFFF);
        host_subsys_reg_write(HOST_SUB_CSR_HOST_ICG_EN2, 0x80000000);
    } else {
        /* pcie1 serdes时钟使能 */
        sysctrl_reg_write(SYSCTRL_CSR_SERDES_CLKEN_CTRL0, PCIE1_TXRX_ICG_EN);

        /* host pcie1 时钟门控使能 */
        host_subsys_reg_write(HOST_SUB_CSR_HOST_ICG_EN2, 0x7D6BFFFF);
    }
}

static void pcie_rc_ctrl_hw_init(pcie_hibmc_rc_s *rc)
{
    pcie_core_icg_enable(rc);

    pcie_rc_port_init(rc);
    pcie_rc_pf_init(rc);

    pcie_rc_enable_port_en(rc);

    pcie_rc_check_dlinit_linkup_status(rc);

    LOG(LOG_PRINT, "PCIe RC ctrl hw init end.");
}

static void pcie_rc_ctrl_hw_uninit(pcie_hibmc_rc_s *rc)
{
    if (rc->apb_base == NULL) {
        return;
    }

    /* disable tx atu */
    pcie_rc_atu_cfg_for_pf(rc, DISABLE);

    pcie_rc_interrupt_cfg(rc);

    LOG(LOG_PRINT, "PCIE RC ctrl hw uninit end.");
}

/* ECAM ops */
struct pci_ecam_ops pcie_rc_ecam_ops = {
    .bus_shift  = BUS_SHIFT,
    .pci_ops    = {
        .map_bus    = pci_ecam_map_bus,
        .read       = pci_generic_config_read,
        .write      = pci_generic_config_write,
    }
};

static const struct of_device_id gen_pci_of_match[] = {
    {
        .compatible = "hisilicon,pcie2-rc",
        .data = &pcie_rc_ecam_ops
    },
    { },
};

static void pcie_rc_config_rst_domain(void)
{
    /* PCIE配置复位域为BMC非安全域 */
    sysctrl_reg_set_bits(SYSCTRL_CSR_MISC_CTRL_OFFSET_ADDR, PCIE1_RST_DOMAIN_MASK, 1);
}

static void pcie_rc_uninit_msi_irq(pcie_hibmc_rc_s *rc)
{
    if (rc->msi_irq) {
        irq_set_chained_handler_and_data(rc->msi_irq, NULL, NULL);
    }

    if (rc->msi_domain) {
        irq_domain_remove(rc->msi_domain);
    }

    if (rc->irq_domain) {
        irq_domain_remove(rc->irq_domain);
    }

    pcie_rc_free_msi_data(rc);
}

static void pcie_rc_atu_ecam_init(pcie_hibmc_rc_s *rc, u32 core_id)
{
    rc->atu_cfg[0].offset = core_id == 0 ? 0x280000000 : 0x300000000;
    rc->atu_cfg[0].size = core_id == 0 ? 0x80000000 : 0x100000000;
    rc->atu_cfg[1].offset = core_id == 0 ? 0x28000000 : 0x50000000;
    rc->atu_cfg[1].size = core_id == 0 ?  0x8000000 : 0x10000000;

    rc->ecam_space.base_addr_h = 0x0;
    rc->ecam_space.base_addr_l = core_id == 0 ? 0x30000000 : 0x40000000;
    rc->ecam_space.start_bus = 0x0;

    rc->core_id = core_id;
};

static s32 pcie_rc_probe(struct platform_device *pdev)
{
    pcie_hibmc_rc_s *rc = NULL;
    u32 core_id;
    s32 ret;

    ret = device_property_read_u32(&pdev->dev, "core-id", &core_id);
    if (ret) {
        LOG(LOG_ERROR, "pcie rc probe read core_id err %d", ret);
        return ret;
    }

    if (core_id >= PCIE_CORE_NUM) {
        LOG(LOG_ERROR, "pcie rc probe core_id(%u) error", core_id);
        return -EINVAL;
    }

    rc = devm_kzalloc(&pdev->dev, sizeof(pcie_hibmc_rc_s), GFP_KERNEL);
    if (!rc) {
        LOG(LOG_ERROR, "Failed to alloc pcie rc ctrl.");
        return -ENOMEM;
    }
    pcie_rc_atu_ecam_init(rc, core_id);

    ret = pcie_rc_apb_init(pdev, rc);
    if (ret) {
        LOG(LOG_ERROR, "Function ioremap pcie base reg failed.");
        return ret;
    }

    pcie_rc_ctrl_hw_init(rc);

    ret = pcie_rc_init_msi_irq(rc);
    if (ret) {
        LOG(LOG_ERROR, "pcie_rc_init_msi_irq init failed. (ret = %d)", ret);
        pcie_rc_ctrl_hw_uninit(rc);
        return ret;
    }

    ret = pcie_rc_pci_host_probe(pdev, rc, &pcie_rc_ecam_ops);
    if (ret) {
        LOG(LOG_ERROR, "Failed to enum pcie device.");
        goto exit;
    }

    pcie_rc_config_rst_domain();

    dev_set_drvdata(&pdev->dev, rc);

    LOG(LOG_PRINT, "PCIe rc probe end.");

    return 0;

exit:
    pcie_rc_uninit_msi_irq(rc);
    pcie_rc_ctrl_hw_uninit(rc);

    return ret;
}

static s32 pcie_rc_remove(struct platform_device *pdev)
{
    pcie_hibmc_rc_s *rc = dev_get_drvdata(&pdev->dev);

    if (IS_ERR_OR_NULL(rc)) {
        LOG(LOG_PRINT, "rc is error or null.");
        return 0;
    }

    pcie_rc_pci_host_remove(rc);

    pcie_rc_uninit_msi_irq(rc);

    pcie_rc_ctrl_hw_uninit(rc);

    return 0;
}

static s32 pcie_rc_pm_suspend(struct device *dev)
{
    struct platform_device *pdev = container_of(dev, struct platform_device, dev);
    pcie_hibmc_rc_s *rc = dev_get_drvdata(&pdev->dev);

    LOG(LOG_PRINT, "PCIe RC suspend start.");

    if (IS_ERR_OR_NULL(rc)) {
        LOG(LOG_ERROR, "pcie rc invalid.");
        return -EFAULT;
    }

    pcie_rc_ctrl_hw_uninit(rc);

    LOG(LOG_PRINT, "PCIe RC suspend succ.");

    return 0;
}

static s32 pcie_rc_pm_resume(struct device *dev)
{
    struct platform_device *pdev = container_of(dev, struct platform_device, dev);
    pcie_hibmc_rc_s *rc = dev_get_drvdata(&pdev->dev);

    LOG(LOG_PRINT, "PCIe RC resume start.");

    if (IS_ERR_OR_NULL(rc)) {
        LOG(LOG_ERROR, "pcie rc invalid.");
        return -EFAULT;
    }

    pcie_rc_ctrl_hw_init(rc);

    LOG(LOG_PRINT, "PCIe RC resume success.");

    return 0;
}

static const struct dev_pm_ops pcie_rc_pm_ops = {
    SET_NOIRQ_SYSTEM_SLEEP_PM_OPS(pcie_rc_pm_suspend, pcie_rc_pm_resume)
};

static struct platform_driver g_pcie_rc_driver = {
    .driver = {
        .name = "hisilicon,pcie2-rc",
        .of_match_table = gen_pci_of_match,
        .suppress_bind_attrs = true,
        .pm = &pcie_rc_pm_ops,
    },
    .probe = pcie_rc_probe,
    .remove = pcie_rc_remove,
};

module_platform_driver(g_pcie_rc_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_DESCRIPTION("Hisilicon pcie rc driver");
MODULE_LICENSE("GPL v2");
