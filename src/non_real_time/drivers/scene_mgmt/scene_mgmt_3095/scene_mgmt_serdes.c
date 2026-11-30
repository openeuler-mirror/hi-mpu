// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: init serdes
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include "hilink_api.h"
#include "hilink_software_init.h"
#include "scene_mgmt_usr_api.h"
#include "scene_mgmt_serdes.h"

#define SERDES_ICG_EN_HP_USBPCS_MCLKA       BIT(25)
#define SERDES_ICG_EN_HP_USBPCS_RXCLK       BIT(23)
#define SERDES_ICG_EN_HP_GMAC2_PCSTX        BIT(22)
#define SERDES_ICG_EN_HP_GMAC2_PCSRX        BIT(21)
#define SERDES_ICG_EN_HP_GMAC3_PCSTX        BIT(20)
#define SERDES_ICG_EN_HP_GMAC3_PCSRX        BIT(19)
#define SERDES_ICG_EN_HOST_USBPCS_MCLKA     BIT(18)
#define SERDES_ICG_EN_HOST_USBPCS_RXCLK     BIT(16)
#define SERDES_ICG_EN_HOST_GMAC0_PCSTX      BIT(15)
#define SERDES_ICG_EN_HOST_GMAC0_PCSRX      BIT(14)
#define SERDES_ICG_EN_HOST_GMAC1_PCSTX      BIT(13)
#define SERDES_ICG_EN_HOST_GMAC1_PCSRX      BIT(12)
#define SERDES_ICG_EN_HOST_SATA_TX          GENMASK(11, 10)
#define SERDES_ICG_EN_HOST_SATA_RX          GENMASK(9, 8)
#define SERDES_ICG_EN_DISP_EDP_PHY          BIT(7)
#define SERDES_ICG_EN_H10_5_PMA_TXCLK       GENMASK(6, 5)
#define SERDES_ICG_EN_H10_4_PMA_TXCLK       BIT(4)
#define SERDES_ICG_EN_H10_3_PMA_TXCLK       BIT(3)
#define SERDES_ICG_EN_H10_2_PMA_TXCLK       BIT(2)
#define SERDES_ICG_EN_H10_1_PMA_TXCLK       BIT(1)
#define SERDES_ICG_EN_H10_0_PMA_TXCLK       BIT(0)

static const u32 g_macro_configs[][7] = {
    [H10_COMPUTING_SCENE_00]     = {SC_H10_MACRO_TYPE_P_U3, SC_H10_MACRO_TYPE_P_SATA0, SC_H10_MACRO_TYPE_P_SATA1,
                                    SC_H10_MACRO_TYPE_P_GE1, SC_H10_MACRO_TYPE_BMC_GE0, SC_H10_MACRO_TYPE_DP,
                                    SC_H10_MACRO_TYPE_PCIE},
    [H10_COMPUTING_SCENE_01]     = {SC_H10_MACRO_TYPE_P_GE0, SC_H10_MACRO_TYPE_P_SATA0, SC_H10_MACRO_TYPE_P_SATA1,
                                    SC_H10_MACRO_TYPE_P_GE1, SC_H10_MACRO_TYPE_BMC_GE0, SC_H10_MACRO_TYPE_DP,
                                    SC_H10_MACRO_TYPE_PCIE},
    [H10_COMPUTING_SCENE_02]     = {SC_H10_MACRO_TYPE_P_GE0, SC_H10_MACRO_TYPE_P_SATA0, SC_H10_MACRO_TYPE_BMC_GE1,
                                    SC_H10_MACRO_TYPE_P_GE1, SC_H10_MACRO_TYPE_BMC_GE0, SC_H10_MACRO_TYPE_DP,
                                    SC_H10_MACRO_TYPE_PCIE},
    [H10_STORAGE_SCENE_00]       = {SC_H10_MACRO_TYPE_P_GE0, SC_H10_MACRO_TYPE_P_SATA0, SC_H10_MACRO_TYPE_P_SATA1,
                                    SC_H10_MACRO_TYPE_P_GE1, SC_H10_MACRO_TYPE_BMC_GE0, SC_H10_MACRO_TYPE_BMC_GE1,
                                    SC_H10_MACRO_TYPE_PCIE},
    [H10_STORAGE_SCENE_01]       = {SC_H10_MACRO_TYPE_P_GE0, SC_H10_MACRO_TYPE_P_SATA0, SC_H10_MACRO_TYPE_P_SATA1,
                                    SC_H10_MACRO_TYPE_P_GE1, SC_H10_MACRO_TYPE_BMC_U3, SC_H10_MACRO_TYPE_BMC_GE1,
                                    SC_H10_MACRO_TYPE_PCIE},
    [H10_TCE_SCENE_00]           = {SC_H10_MACRO_TYPE_P_U3, SC_H10_MACRO_TYPE_P_GE0, SC_H10_MACRO_TYPE_P_SATA1,
                                    SC_H10_MACRO_TYPE_P_GE1, SC_H10_MACRO_TYPE_BMC_GE0, SC_H10_MACRO_TYPE_BMC_GE1,
                                    SC_H10_MACRO_TYPE_PCIE},
    [H10_TCE_SCENE_01]           = {SC_H10_MACRO_TYPE_P_GE0, SC_H10_MACRO_TYPE_P_SATA0, SC_H10_MACRO_TYPE_P_SATA1,
                                    SC_H10_MACRO_TYPE_P_GE1, SC_H10_MACRO_TYPE_BMC_GE0, SC_H10_MACRO_TYPE_BMC_GE1,
                                    SC_H10_MACRO_TYPE_PCIE},
    [H10_CJB_SCENE_00]           = {SC_H10_MACRO_TYPE_P_U3, SC_H10_MACRO_TYPE_P_SATA0, SC_H10_MACRO_TYPE_P_SATA1,
                                    SC_H10_MACRO_TYPE_P_GE1, SC_H10_MACRO_TYPE_BMC_GE0, SC_H10_MACRO_TYPE_DP,
                                    SC_H10_MACRO_TYPE_PCIE},
    [H10_INDUSTRY_CTRL_SCENE_00] = {SC_H10_MACRO_TYPE_P_U3, SC_H10_MACRO_TYPE_P_GE0, SC_H10_MACRO_TYPE_BMC_GE1,
                                    SC_H10_MACRO_TYPE_P_GE1, SC_H10_MACRO_TYPE_BMC_U3, SC_H10_MACRO_TYPE_DP,
                                    SC_H10_MACRO_TYPE_PCIE},
};

static void serdes_hilink_init_dump(struct scene_mgmt_priv *priv)
{
    u32 serdes_init_num = ARRAY_SIZE(g_macro_configs[priv->params.h10_usage]);
    u32 i;

    const char *type_name[] = {
        [SC_H10_MACRO_TYPE_INVALID] = "invalid",
        [SC_H10_MACRO_TYPE_BMC_GE0] = "BMC_GE0",
        [SC_H10_MACRO_TYPE_BMC_GE1] = "BMC_GE1",
        [SC_H10_MACRO_TYPE_P_GE0]   = "PCIE_GE0",
        [SC_H10_MACRO_TYPE_P_GE1]   = "PCIE_GE1",
        [SC_H10_MACRO_TYPE_DP]      = "DP",
        [SC_H10_MACRO_TYPE_BMC_U3]  = "BMC_USB3",
        [SC_H10_MACRO_TYPE_P_U3]    = "PCIE_USB3",
        [SC_H10_MACRO_TYPE_P_SATA0] = "PCIE_SATA0",
        [SC_H10_MACRO_TYPE_P_SATA1] = "PCIE_SATA1",
        [SC_H10_MACRO_TYPE_PCIE]    = "PCIE",
        [SC_H10_MACRO_TYPE_END]     = "END",
    };

    LOG(LOG_PRINT, "H10 usage: %u", priv->params.h10_usage);

    if (priv->params.h25_usage != SCENE_MGMT_H25_USAGE_6) {
        LOG(LOG_PRINT, "H25 usage: %u", priv->params.h25_usage);
    } else {
        serdes_init_num--;
    }

    for (i = 0; i < serdes_init_num; i++) {
        LOG(LOG_PRINT, "serdes M%d init as %s.", i, type_name[g_macro_configs[priv->params.h10_usage][i]]);
    }
}

static s32 serdes_macro_init(struct scene_mgmt_priv *priv,
                             u32 macro_id, hilink_use_mode_e use_mode,
                             hilink_clock_route_e clock_route_mode, hilink_init_type_e init_type)
{
    hilink_api_serdes_init_s *p_init_info;
    u32 init_info_len = 0;
    u32 i;

    p_init_info = chip_serdes_get_init_data_by_mode(0, macro_id, use_mode, &init_info_len);
    if (p_init_info == NULL) {
        LOG(LOG_ERROR, "cannot get init data, macro_id(%u), use_mode(%u)", macro_id, use_mode);
        return -EINVAL;
    }

    for (i = 0; i < init_info_len; i++) {
        p_init_info[i].init_type = init_type;
        p_init_info[i].use_mode = use_mode;
        p_init_info[i].rsv = priv->scene_map[priv->params.h25_usage].h25_link_mode;
        p_init_info[i].clock_route_mode = clock_route_mode;
        p_init_info[i].app_mode = (u8)priv->params.h10_usage;
    }

    return chip_serdes_macro_init(0, p_init_info, init_info_len);
}

static s32 serdes_hilink_macro_init(struct scene_mgmt_priv *priv)
{
    u32 clock_route_mode = H25_SINGLE_HOST_REFCLK1;
    u32 serdes_init_num = ARRAY_SIZE(g_macro_configs[priv->params.h10_usage]);
    int ret;
    u32 i;

    if (priv->params.h25_usage == SCENE_MGMT_H25_USAGE_0) {
        clock_route_mode = H25_SINGLE_HOST_REFCLK0;
    } else if (priv->params.h25_usage == SCENE_MGMT_H25_USAGE_1) {
        clock_route_mode = H25_DUAL_HOST;
    } else if (priv->params.h25_usage == SCENE_MGMT_H25_USAGE_6) {
        serdes_init_num--;    /* Do not initialize hilink25 */
    }

    chip_serdes_software_init(1);
    for (i = 0; i < ARRAY_SIZE(g_macro_configs[priv->params.h10_usage]); i++) {
        ret = serdes_macro_init(priv, i, g_macro_configs[priv->params.h10_usage][i],
                                clock_route_mode, HILINK_INIT_NORMAL);
        if (ret) {
            LOG(LOG_ERROR, "failed to init serdes macro(%u)\n", i);
        }
    }

    serdes_hilink_init_dump(priv);
    return 0;
}

static s32 serdes_clock_enable(void)
{
    u32 val;

    val = SERDES_ICG_EN_HP_USBPCS_MCLKA | SERDES_ICG_EN_HP_USBPCS_RXCLK;
    val |= SERDES_ICG_EN_HOST_USBPCS_MCLKA | SERDES_ICG_EN_HOST_USBPCS_RXCLK;

    val |= SERDES_ICG_EN_HP_GMAC2_PCSTX | SERDES_ICG_EN_HP_GMAC2_PCSRX |
           SERDES_ICG_EN_HP_GMAC3_PCSTX | SERDES_ICG_EN_HP_GMAC3_PCSRX;
    val |= SERDES_ICG_EN_HOST_GMAC0_PCSTX | SERDES_ICG_EN_HOST_GMAC0_PCSRX |
           SERDES_ICG_EN_HOST_GMAC1_PCSTX | SERDES_ICG_EN_HOST_GMAC1_PCSRX;

    val |= SERDES_ICG_EN_H10_5_PMA_TXCLK | SERDES_ICG_EN_H10_4_PMA_TXCLK | SERDES_ICG_EN_H10_3_PMA_TXCLK |
           SERDES_ICG_EN_H10_2_PMA_TXCLK | SERDES_ICG_EN_H10_1_PMA_TXCLK | SERDES_ICG_EN_H10_0_PMA_TXCLK;

    val |= SERDES_ICG_EN_HOST_SATA_TX | SERDES_ICG_EN_HOST_SATA_RX;
    val |= SERDES_ICG_EN_DISP_EDP_PHY;

    return sysctrl_reg_write(SYSCTRL_CSR_SERDES_CLKEN_CTRL1, val);
}

static u32 serdes_get_h10_reuse_cfg_val(const u32 *reuse_mode)
{
    hilink_reuse_cfg_u reuse_val = {0};
    u8 host_gmac0_val;
    u8 hp_gmac2_val;
    u8 hp_gmac3_val;

    reuse_val.bits.sc_serdes_sel_h10_tx_m0 = (reuse_mode[SERDES_0] == SC_H10_MACRO_TYPE_P_GE0);
    reuse_val.bits.sc_serdes_sel_h10_tx_m1 = (reuse_mode[SERDES_1] == SC_H10_MACRO_TYPE_P_SATA0);
    reuse_val.bits.sc_serdes_sel_h10_tx_m2 = (reuse_mode[SERDES_2] == SC_H10_MACRO_TYPE_BMC_GE1);
    reuse_val.bits.sc_serdes_sel_h10_tx_m3 = (reuse_mode[SERDES_3] == SC_H10_MACRO_TYPE_P_GE1);
    reuse_val.bits.sc_serdes_sel_h10_tx_m4 = (reuse_mode[SERDES_4] == SC_H10_MACRO_TYPE_BMC_GE0);
    reuse_val.bits.sc_serdes_sel_h10_tx_m5 = (reuse_mode[SERDES_5] == SC_H10_MACRO_TYPE_DP);

    host_gmac0_val = (reuse_mode[SERDES_1] == SC_H10_MACRO_TYPE_P_GE0);
    reuse_val.bits.sc_serdes_sel_h10_rx_m0_m1 = host_gmac0_val;
    reuse_val.bits.sc_clk_host_gmac0_pcsrx_sel = host_gmac0_val;
    reuse_val.bits.sc_clk_host_gmac0_pcstx_sel = host_gmac0_val;

    hp_gmac3_val = (reuse_mode[SERDES_5] == SC_H10_MACRO_TYPE_BMC_GE1);
    reuse_val.bits.sc_serdes_sel_h10_rx_m2_m5 = hp_gmac3_val;
    reuse_val.bits.sc_clk_hp_gmac3_pcsrx_sel = hp_gmac3_val;
    reuse_val.bits.sc_clk_hp_gmac3_pcstx_sel = hp_gmac3_val;

    hp_gmac2_val = (reuse_mode[SERDES_4] == SC_H10_MACRO_TYPE_BMC_GE0);
    reuse_val.bits.sc_clk_hp_gmac2_pcsrx_sel = hp_gmac2_val;
    reuse_val.bits.sc_clk_hp_gmac2_pcstx_sel = hp_gmac2_val;
    reuse_val.bits.sc_serdes_sel_h10_rx_m3_m4 = !hp_gmac2_val;

    return reuse_val.val;
}

static void serdes_reuse_cfg(struct scene_mgmt_priv *priv)
{
    struct scene_mgmt_params *serdes_priv = &priv->params;
    u32 h10_usage_val = serdes_get_h10_reuse_cfg_val(g_macro_configs[serdes_priv->h10_usage]);
    u32 h25_usage_val = priv->scene_map[serdes_priv->h25_usage].h25_link_mode;

    sysctrl_reg_write(SYSCTRL_CSR_SERDES_REUSE, h10_usage_val);
    sysctrl_reg_read_write(SYSCTRL_CSR_SERDES_CTRL, BIT(6), (h25_usage_val << 6)); /* 6: bit6 sc_h25_link_mode */
    host_subsys_reg_write(HOST_SUB_CSR_PCIE0_MODE, h25_usage_val);
    LOG(LOG_INFO, "h10_usage_val: 0x%x, h25_usage_val: 0x%x\n", h10_usage_val, h25_usage_val);
}

s32 host_serdes_init(struct scene_mgmt_priv *priv)
{
    int ret;

    serdes_clock_enable();
    serdes_reuse_cfg(priv);
    ret = serdes_hilink_macro_init(priv);
    if (ret) {
        LOG(LOG_ERROR, "failed to init hilink macro");
        return ret;
    }

    return serdes_clock_enable();
}

void host_serdes_exit(struct scene_mgmt_priv *priv)
{
    return;
}

s32 scene_mgmt_serdes_loopback_enable(struct scene_mgmt_priv *priv, u32 macro_type, bool enable)
{
    u32 macro_id = ARRAY_SIZE(g_macro_configs[priv->params.h10_usage]);
    u32 loopback_type = SERDES_LOOPBACK_ALL_DISABLE;
    u32 max_lane_num = 1; // Single lane by default
    u32 ret = 0;
    u32 i;

    for (i = 0; i < ARRAY_SIZE(g_macro_configs[priv->params.h10_usage]); i++) {
        if (macro_type == g_macro_configs[priv->params.h10_usage][i]) {
            macro_id = i;
            break;
        }
    }

    if (macro_id == ARRAY_SIZE(g_macro_configs[priv->params.h10_usage])) {
        LOG(LOG_ERROR, "macro_type(%u) not match", macro_type);
        return -ENOTSUPP;
    }

    if (enable) {
        loopback_type = SERDES_LOOPBACK_SERIAL_PREDRV_TX_TO_RX;
    }

    if (macro_id == 5) { // M0 to M4 are single lane, but M5 is dual lanes.
        max_lane_num = 2; // So, set max_lane_num to 2 to ensure that both lanes are set
    }

    for (i = 0; i < max_lane_num; i++) {
        ret += chip_serdes_set_loopback(0, macro_id, i, loopback_type);
        if (ret) {
            LOG(LOG_ERROR, "failed to set M%u looopback to %u", macro_id, loopback_type);
        }
    }

    return ret;
}

#define HILINK10_ECC_INTR_MASK_BIT_MAP  0xFFFFFF
static void serdes_hilink10_ecc_irq_enable(bool enabled)
{
    u32 enabled_bit = enabled ? 0 : HILINK10_ECC_INTR_MASK_BIT_MAP;
    (void)sysctrl_reg_write(SYSCTRL_CSR_ECC_INT_MASK_REG, enabled_bit);
}

irqreturn_t serdes_hilink10_ecc_irq_handle(s32 irq, void *data)
{
    u32 ecc_state;

    (void)sysctrl_reg_read(SYSCTRL_CSR_ECC_INT_STAUTS_REG, &ecc_state);
    serdes_hilink10_ecc_irq_enable(false);
    LOG(LOG_PRINT, "hilink10_ecc err status: %#x", ecc_state);

    /* 写1表示清空ecc错误, 否则会持续报中断 */
    (void)sysctrl_reg_write(SYSCTRL_CSR_ECC_INT_STAUTS_REG, ecc_state);
    serdes_hilink10_ecc_irq_enable(true);

    return IRQ_HANDLED;
}

void host_serdes_dump(struct scene_mgmt_priv *priv)
{
    struct scene_mgmt_params *serdes_priv = &priv->params;
    u32 i;

    LOG(LOG_INFO, "H10 usage: %u, H25 usage: %u\n", serdes_priv->h10_usage, serdes_priv->h25_usage);

    for (i = 0; i < ARRAY_SIZE(g_macro_configs[serdes_priv->h10_usage]); i++) {
        LOG(LOG_INFO, "serdes M%u init as %u.\n", i, g_macro_configs[serdes_priv->h10_usage][i]);
    }
}