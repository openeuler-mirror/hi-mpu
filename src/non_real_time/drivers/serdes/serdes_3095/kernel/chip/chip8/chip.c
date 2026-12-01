// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is define the chip basic handle functions.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "chip.h"
#include "chip_subctrl_reg_data_comm.h"
#include "reg_common_handle.h"
#include "hilink_log.h"
#include "serdes_cfg_data.h"
#include "chip_data.h"
#include "hilink_comm.h"
#include "serdes_ker.h"
#include "serdesreg_handle.h"
#include "scene_mgmt_usr_api.h"
#include "hilink_reg_data_h25.h"

static hilink_serdes_model_e chip_serdes_get_hilink_mode(chip_info_s *chip_info)
{
    return chip_info->serdes_info->macro_info[chip_info->macro_id].hilink_model;
}

u32 hilink_eth_mode_verify(u32 usemode)
{
    return ((usemode == H10_BMC_GE0) || (usemode == H10_BMC_GE1) || (usemode == H10_PCIE_GE0) ||
        (usemode == H10_PCIE_GE1));
}

u32 hilink_sata_mode_verify(u32 usemode)
{
    return ((usemode == H10_PCIE_SATA0) || (usemode == H10_PCIE_SATA1));
}

u32 hilink_usb_mode_verify(u32 usemode)
{
    return ((usemode == H10_BMC_USB3) || (usemode == H10_PCIE_USB3));
}

typedef struct {
    void *subctrl_base;
    u32 high;
    u32 low;
} subctrl_cfg_s;

static u32 chip_pma_refclk_ctrl_h10(chip_info_s *chip_info, serdes_enable_e enable)
{
    u32 macro_id = chip_info->macro_id;
    subctrl_cfg_s cfg[] = {
        {(g_host_subctrl_base + HOST_H10_M0_CTRL), BIT8, BIT8},
        {(g_host_subctrl_base + HOST_H10_M1_CTRL), BIT8, BIT8},
        {(g_host_subctrl_base + HOST_H10_M2_CTRL), BIT8, BIT8},
        {(g_hp_subctrl_base + HP_H10_M3_CTRL), BIT8, BIT8},
        {(g_hp_subctrl_base + HP_H10_M4_CTRL), BIT8, BIT8},
        {(g_hp_subctrl_base + HP_H10_M5_CTRL), BIT13, BIT13},
    };

    return chip_subctrl_write(cfg[macro_id].subctrl_base, cfg[macro_id].high, cfg[macro_id].low, (u32)enable);
}

static u32 chip_pma_global_reset_h10(chip_info_s *chip_info, serdes_reset_type_e reset_type)
{
    u32 macro_id = chip_info->macro_id;
    subctrl_cfg_s cfg[] = {
        {(g_host_subctrl_base + HOST_H10_M0_CTRL), BIT14, BIT14},
        {(g_host_subctrl_base + HOST_H10_M1_CTRL), BIT14, BIT14},
        {(g_host_subctrl_base + HOST_H10_M2_CTRL), BIT14, BIT14},
        {(g_hp_subctrl_base + HP_H10_M3_CTRL), BIT14, BIT14},
        {(g_hp_subctrl_base + HP_H10_M4_CTRL), BIT14, BIT14},
        {(g_hp_subctrl_base + HP_H10_M5_CTRL), BIT20, BIT20},
    };

    return chip_subctrl_write(cfg[macro_id].subctrl_base, cfg[macro_id].high, cfg[macro_id].low, (u32)reset_type);
}

u32 chip_apb_interface_mode_h10(const chip_info_s *chip_info, serdes_sync_e sync_type)
{
    u32 macro_id = chip_info->macro_id;
    subctrl_cfg_s cfg[] = {
        {(g_host_subctrl_base + HOST_H10_M0_CTRL), BIT12, BIT12},
        {(g_host_subctrl_base + HOST_H10_M1_CTRL), BIT12, BIT12},
        {(g_host_subctrl_base + HOST_H10_M2_CTRL), BIT12, BIT12},
        {(g_hp_subctrl_base + HP_H10_M3_CTRL), BIT12, BIT12},
        {(g_hp_subctrl_base + HP_H10_M4_CTRL), BIT12, BIT12},
        {(g_hp_subctrl_base + HP_H10_M5_CTRL), BIT17, BIT17},
    };

    return chip_subctrl_write(cfg[macro_id].subctrl_base, cfg[macro_id].high, cfg[macro_id].low, (u32)sync_type);
}

static u32 chip_pma_apb_reset_h10(chip_info_s *chip_info)
{
    u32 macro_id = chip_info->macro_id;
    subctrl_cfg_s cfg[] = {
        {(g_sysctrl_base + SC_SRST_REQ0), BIT16, BIT16},
        {(g_sysctrl_base + SC_SRST_REQ0), BIT17, BIT17},
        {(g_sysctrl_base + SC_SRST_REQ0), BIT18, BIT18},
        {(g_sysctrl_base + SC_SRST_REQ0), BIT19, BIT19},
        {(g_sysctrl_base + SC_SRST_REQ0), BIT20, BIT20},
        {(g_sysctrl_base + SC_SRST_REQ0), BIT21, BIT21},
    };

    return chip_subctrl_write(cfg[macro_id].subctrl_base, cfg[macro_id].high, cfg[macro_id].low, 0x1);
}

static u32 chip_pma_apb_dereset_h10(chip_info_s *chip_info)
{
    u32 macro_id = chip_info->macro_id;
    subctrl_cfg_s cfg[] = {
        {(g_sysctrl_base + SC_RESET_DREQ0), BIT16, BIT16},
        {(g_sysctrl_base + SC_RESET_DREQ0), BIT17, BIT17},
        {(g_sysctrl_base + SC_RESET_DREQ0), BIT18, BIT18},
        {(g_sysctrl_base + SC_RESET_DREQ0), BIT19, BIT19},
        {(g_sysctrl_base + SC_RESET_DREQ0), BIT20, BIT20},
        {(g_sysctrl_base + SC_RESET_DREQ0), BIT21, BIT21},
    };

    return chip_subctrl_write(cfg[macro_id].subctrl_base, cfg[macro_id].high, cfg[macro_id].low, 0x1);
}

static u32 chip_a2d_isolation_cfg_h10(chip_info_s *chip_info, u32 val)
{
    u32 macro_id = chip_info->macro_id;
    subctrl_cfg_s cfg[] = {
        {(g_host_subctrl_base + HOST_H10_M0_CTRL), BIT15, BIT15},
        {(g_host_subctrl_base + HOST_H10_M1_CTRL), BIT15, BIT15},
        {(g_host_subctrl_base + HOST_H10_M2_CTRL), BIT15, BIT15},
        {(g_hp_subctrl_base + HP_H10_M3_CTRL), BIT15, BIT15},
        {(g_hp_subctrl_base + HP_H10_M4_CTRL), BIT15, BIT15},
        {(g_hp_subctrl_base + HP_H10_M5_CTRL), BIT21, BIT21},
    };

    return chip_subctrl_write(cfg[macro_id].subctrl_base, cfg[macro_id].high, cfg[macro_id].low, val);
}

static u32 chip_get_usemode_cfg_val_h10(u32 usemode, u32 *val)
{
    /* 0-PCIe, 1-USB, 2-SATA/SAS, 3-DisplayPort, 8-XGE */
    switch (usemode) {
        case H10_BMC_USB3:
        case H10_PCIE_USB3:
            *val = 0x1;
            return SERDES_OK;
        case H10_PCIE_SATA0:
        case H10_PCIE_SATA1:
            *val = 0x2;
            return SERDES_OK;
        case H10_DP:
            *val = 0x3;
            return SERDES_OK;
        case H10_BMC_GE0:
        case H10_BMC_GE1:
        case H10_PCIE_GE0:
        case H10_PCIE_GE1:
            *val = 0x8;
            return SERDES_OK;
        default:
            *val = 0;
            HILINK_ERROR("error usemode!\n");
            break;
    }

    return SERDES_ERROR;
}

static u32 chip_pma_mode_cfg_h10(chip_info_s *chip_info, u32 usemode)
{
    u32 ret = 0;
    u32 macro_id = chip_info->macro_id;
    u32 cfg_val;
    subctrl_cfg_s cfg[] = {
        {(g_host_subctrl_base + HOST_H10_M0_CTRL), BIT4, BIT1}, /* M0模式配置 USB */
        {(g_host_subctrl_base + HOST_H10_M1_CTRL), BIT4, BIT1}, /* M1模式配置 SATA */
        {(g_host_subctrl_base + HOST_H10_M2_CTRL), BIT4, BIT1}, /* M2模式配置 GE */
        {(g_hp_subctrl_base + HP_H10_M3_CTRL), BIT4, BIT1}, /* M3模式配置 GE */
        {(g_hp_subctrl_base + HP_H10_M4_CTRL), BIT4, BIT1}, /* M4模式配置 USB */
        {(g_hp_subctrl_base + HP_H10_M5_CTRL), BIT9, BIT6}, /* M5 lane0模式配置 DP */
        {(g_hp_subctrl_base + HP_H10_M5_CTRL), BIT5, BIT2}, /* M5 lane1模式配置 DP */
    };

    ret |= chip_get_usemode_cfg_val_h10(usemode, &cfg_val);
    if (macro_id == 0x5) {
        ret |= chip_subctrl_write(cfg[macro_id].subctrl_base, cfg[macro_id].high, cfg[macro_id].low, cfg_val);
        ret |= chip_subctrl_write(cfg[macro_id + 1].subctrl_base, cfg[macro_id + 1].high, cfg[macro_id + 1].low,
            cfg_val);
        return ret;
    }
    return chip_subctrl_write(cfg[macro_id].subctrl_base, cfg[macro_id].high, cfg[macro_id].low, cfg_val);
}

static u32 chip_unreset_sram_h10(chip_info_s *chip_info)
{
    u32 macro_id = chip_info->macro_id;
    subctrl_cfg_s cfg[] = {
        {(g_sysctrl_base + SC_SERDES_CTRL), BIT9,  BIT9},
        {(g_sysctrl_base + SC_SERDES_CTRL), BIT10, BIT10},
        {(g_sysctrl_base + SC_SERDES_CTRL), BIT11, BIT11},
        {(g_sysctrl_base + SC_SERDES_CTRL), BIT12, BIT12},
        {(g_sysctrl_base + SC_SERDES_CTRL), BIT13, BIT13},
        {(g_sysctrl_base + SC_SERDES_CTRL), BIT14, BIT14},
    };

    return chip_subctrl_write(cfg[macro_id].subctrl_base, cfg[macro_id].high, cfg[macro_id].low, 0x1);
}

static u32 chip_unreset_lane_h10(chip_info_s *chip_info)
{
    u32 ret = 0;
    u32 macro_id = chip_info->macro_id;
    subctrl_cfg_s cfg[] = {
        {(g_host_subctrl_base + HOST_H10_M0_CTRL), BIT13, BIT13},
        {(g_host_subctrl_base + HOST_H10_M1_CTRL), BIT13, BIT13},
        {(g_host_subctrl_base + HOST_H10_M2_CTRL), BIT13, BIT13},
        {(g_hp_subctrl_base + HP_H10_M3_CTRL), BIT13, BIT13},
        {(g_hp_subctrl_base + HP_H10_M4_CTRL), BIT13, BIT13},
        {(g_hp_subctrl_base + HP_H10_M5_CTRL), BIT18, BIT18},
        {(g_hp_subctrl_base + HP_H10_M5_CTRL), BIT19, BIT19},
    };

    if (macro_id == 0x5) { /* 0x5: macro 5 needs to config 2 regs */
        ret |= chip_subctrl_write(cfg[macro_id].subctrl_base, cfg[macro_id].high, cfg[macro_id].low, 0x1);
        ret |= chip_subctrl_write(cfg[macro_id + 1].subctrl_base, cfg[macro_id + 1].high, cfg[macro_id + 1].low,
            0x1);
        return ret;
    }
    return chip_subctrl_write(cfg[macro_id].subctrl_base, cfg[macro_id].high, cfg[macro_id].low, 0x1);
}

static u32 chip_pcs_usb_cfg_h10(u32 usemode)
{
    u32 ret = 0;

    if (usemode == H10_PCIE_USB3) {
        ret |= chip_subctrl_write((g_host_usb_pcs_base + USB_CSR3), BIT10, BIT8, 0x0);
        ret |= chip_subctrl_write((g_host_usb_pcs_base + USB_CSR3), BIT5, BIT3, 0x0);
        ret |= chip_subctrl_write((g_host_usb_pcs_base + USB_CSR12), BIT22, BIT20, 0x0);
        ret |= chip_subctrl_write((g_host_usb_pcs_base + USB_CSR12), BIT19, BIT17, 0x0);
        ret |= chip_subctrl_write((g_host_usb_pcs_base + USB_CSR1), BIT11, BIT11, 0x1);
        ret |= chip_subctrl_write((g_host_usb_pcs_base + USB_CSR1), BIT9, BIT9, 0x1);
        ret |= chip_subctrl_write((g_host_usb_pcs_base + USB_CSR1), BIT7, BIT7, 0x1);
    } else if (usemode == H10_BMC_USB3) {
        ret |= chip_subctrl_write((g_hp_usb_pcs_base + USB_CSR3), BIT10, BIT8, 0x0);
        ret |= chip_subctrl_write((g_hp_usb_pcs_base + USB_CSR3), BIT5, BIT3, 0x0);
        ret |= chip_subctrl_write((g_hp_usb_pcs_base + USB_CSR12), BIT22, BIT20, 0x0);
        ret |= chip_subctrl_write((g_hp_usb_pcs_base + USB_CSR12), BIT19, BIT17, 0x0);
        ret |= chip_subctrl_write((g_hp_usb_pcs_base + USB_CSR1), BIT11, BIT11, 0x1);
        ret |= chip_subctrl_write((g_hp_usb_pcs_base + USB_CSR1), BIT9, BIT9, 0x1);
        ret |= chip_subctrl_write((g_hp_usb_pcs_base + USB_CSR1), BIT7, BIT7, 0x1);
    }

    return ret;
}

static u32 chip_usb3_release_h10(u32 usemode)
{
    u32 ret = 0;

    if (usemode == H10_PCIE_USB3) {
        ret |= chip_subctrl_write((g_host_subctrl_base + HOST_SRST_DREQ0), BIT2, BIT2, 0x1);
        ret |= chip_subctrl_write((g_host_subctrl_base + HOST_SRST_DREQ0), BIT3, BIT3, 0x1);
    } else if (usemode == H10_BMC_USB3) {
        ret |= chip_subctrl_write((g_hp_subctrl_base + HP_SRST_DIS2), BIT2, BIT2, 0x1);
        ret |= chip_subctrl_write((g_hp_subctrl_base + HP_SRST_DIS2), BIT3, BIT3, 0x1);
    }

    return ret;
}

static u32 chip_rxclk_enable_h10(chip_info_s *chip_info)
{
    u32 macro_id = chip_info->macro_id;
    subctrl_cfg_s cfg[] = {
        {(g_sysctrl_base + SC_SERDES_CLKEN_CTRL0), BIT5, BIT5},
        {(g_sysctrl_base + SC_SERDES_CLKEN_CTRL0), BIT4, BIT4},
        {(g_sysctrl_base + SC_SERDES_CLKEN_CTRL0), BIT3, BIT3},
        {(g_sysctrl_base + SC_SERDES_CLKEN_CTRL0), BIT2, BIT2},
        {(g_sysctrl_base + SC_SERDES_CLKEN_CTRL0), BIT1, BIT1},
        {(g_sysctrl_base + SC_SERDES_CLKEN_CTRL0), BIT0, BIT0},
    };

    return chip_subctrl_write(cfg[macro_id].subctrl_base, cfg[macro_id].high, cfg[macro_id].low, 0x1);
}

static u32 chip_txiclk_enable_h10(chip_info_s *chip_info)
{
    u32 ret = 0;
    u32 macro_id = chip_info->macro_id;
    subctrl_cfg_s mclka_cfg[] = {
        {(g_sysctrl_base + SC_SERDES_CLKEN_CTRL0), BIT17, BIT17},
        {(g_sysctrl_base + SC_SERDES_CLKEN_CTRL0), BIT16, BIT16},
        {(g_sysctrl_base + SC_SERDES_CLKEN_CTRL0), BIT15, BIT15},
        {(g_sysctrl_base + SC_SERDES_CLKEN_CTRL0), BIT14, BIT14},
        {(g_sysctrl_base + SC_SERDES_CLKEN_CTRL0), BIT13, BIT13},
        {(g_sysctrl_base + SC_SERDES_CLKEN_CTRL0), BIT12, BIT12},
    };
    subctrl_cfg_s mclkb_cfg[] = {
        {(g_sysctrl_base + SC_SERDES_CLKEN_CTRL0), BIT11, BIT11},
        {(g_sysctrl_base + SC_SERDES_CLKEN_CTRL0), BIT10, BIT10},
        {(g_sysctrl_base + SC_SERDES_CLKEN_CTRL0), BIT9, BIT9},
        {(g_sysctrl_base + SC_SERDES_CLKEN_CTRL0), BIT8, BIT8},
        {(g_sysctrl_base + SC_SERDES_CLKEN_CTRL0), BIT7, BIT7},
        {(g_sysctrl_base + SC_SERDES_CLKEN_CTRL0), BIT6, BIT6},
    };

    ret |= chip_subctrl_write(mclka_cfg[macro_id].subctrl_base, mclka_cfg[macro_id].high, mclka_cfg[macro_id].low, 0x1);
    ret |= chip_subctrl_write(mclkb_cfg[macro_id].subctrl_base, mclkb_cfg[macro_id].high, mclkb_cfg[macro_id].low, 0x1);

    return ret;
}

static u32 chip_clken_ctrl_h10(u32 usemode)
{
    u32 ret = 0;

    if (usemode == H10_PCIE_USB3) {
        ret |= chip_subctrl_write((g_sysctrl_base + SC_SERDES_CLKEN_CTRL1), BIT18, BIT18, 0x1);
        ret |= chip_subctrl_write((g_sysctrl_base + SC_SERDES_CLKEN_CTRL1), BIT16, BIT16, 0x1);
    } else if (usemode == H10_BMC_USB3) {
        ret |= chip_subctrl_write((g_sysctrl_base + SC_SERDES_CLKEN_CTRL1), BIT25, BIT25, 0x1);
        ret |= chip_subctrl_write((g_sysctrl_base + SC_SERDES_CLKEN_CTRL1), BIT23, BIT23, 0x1);
    }

    return ret;
}

static u32 chip_usb3_disable_h10(chip_info_s *chip_info, u32 usemode)
{
    u32 ret = 0;
    u32 macro_mode;

    macro_mode = GET_CMP_VAL(chip_info->macro_id, usemode);
    if (macro_mode == GET_CMP_VAL(MACRO0, H10_PCIE_GE0)) {
        ret = chip_subctrl_write((g_host_subctrl_base + USB3_CTRL), BIT4, BIT4, 0x1);
    } else if (macro_mode == GET_CMP_VAL(MACRO4, H10_BMC_GE0)) {
        ret = chip_subctrl_write((g_hp_subctrl_base + USB3_CTRL), BIT4, BIT4, 0x1);
    }

    return ret;
}

static u32 chip_clkdis_ctrl_h10(u32 usemode)
{
    u32 ret = 0;

    switch (usemode) {
        case H10_PCIE_USB3: /* pcie-usb3 */
            ret |= chip_subctrl_write((g_sysctrl_base + SC_SERDES_CLKDIS_CTRL1), BIT18, BIT18, 0x1);
            ret |= chip_subctrl_write((g_sysctrl_base + SC_SERDES_CLKDIS_CTRL1), BIT16, BIT16, 0x1);
            break;
        case H10_PCIE_SATA0: /* sata */
        case H10_PCIE_SATA1:
            ret |= chip_subctrl_write((g_sysctrl_base + SC_SERDES_CLKDIS_CTRL1), BIT11, BIT10, 0x3);
            ret |= chip_subctrl_write((g_sysctrl_base + SC_SERDES_CLKDIS_CTRL1), BIT9, BIT8, 0x3);
            break;
        case H10_BMC_GE1: /* bmc-GE1 */
            ret |= chip_subctrl_write((g_sysctrl_base + SC_SERDES_CLKDIS_CTRL1), BIT20, BIT20, 0x1);
            ret |= chip_subctrl_write((g_sysctrl_base + SC_SERDES_CLKDIS_CTRL1), BIT19, BIT19, 0x1);
            break;
        case H10_BMC_GE0: /* bmc-GE0 */
            ret |= chip_subctrl_write((g_sysctrl_base + SC_SERDES_CLKDIS_CTRL1), BIT22, BIT22, 0x1);
            ret |= chip_subctrl_write((g_sysctrl_base + SC_SERDES_CLKDIS_CTRL1), BIT21, BIT21, 0x1);
            break;
        case H10_PCIE_GE1: /* pcie-GE1 */
            ret |= chip_subctrl_write((g_sysctrl_base + SC_SERDES_CLKDIS_CTRL1), BIT13, BIT13, 0x1);
            ret |= chip_subctrl_write((g_sysctrl_base + SC_SERDES_CLKDIS_CTRL1), BIT12, BIT12, 0x1);
            break;
        case H10_PCIE_GE0: /* pcie-GE0 */
            ret |= chip_subctrl_write((g_sysctrl_base + SC_SERDES_CLKDIS_CTRL1), BIT15, BIT15, 0x1);
            ret |= chip_subctrl_write((g_sysctrl_base + SC_SERDES_CLKDIS_CTRL1), BIT14, BIT14, 0x1);
            break;
        case H10_BMC_USB3: /* bmc-usb3 */
            ret |= chip_subctrl_write((g_sysctrl_base + SC_SERDES_CLKDIS_CTRL1), BIT25, BIT25, 0x1);
            ret |= chip_subctrl_write((g_sysctrl_base + SC_SERDES_CLKDIS_CTRL1), BIT23, BIT23, 0x1);
            break;
        case H10_DP: /* dp */
            ret |= chip_subctrl_write((g_sysctrl_base + SC_SERDES_CLKDIS_CTRL1), BIT7, BIT7, 0x1);
            break;
        default:
            HILINK_ERROR("invalid usemode: %u\n", usemode);
            return SERDES_ERROR;
    }

    return ret;
}

u32 chip_serdes_mux_mode_check(u32 macro_id, u32 use_mode)
{
    u32 mode, i;
    u32 valid_mode_list[] = {
        GET_CMP_VAL(MACRO0, H10_PCIE_USB3), GET_CMP_VAL(MACRO0, H10_PCIE_GE0),
        GET_CMP_VAL(MACRO1, H10_PCIE_GE0), GET_CMP_VAL(MACRO1, H10_PCIE_SATA0),
        GET_CMP_VAL(MACRO2, H10_PCIE_SATA1), GET_CMP_VAL(MACRO2, H10_BMC_GE1),
        GET_CMP_VAL(MACRO3, H10_PCIE_GE1), GET_CMP_VAL(MACRO3, H10_BMC_GE0),
        GET_CMP_VAL(MACRO4, H10_BMC_USB3), GET_CMP_VAL(MACRO4, H10_BMC_GE0),
        GET_CMP_VAL(MACRO5, H10_BMC_GE1), GET_CMP_VAL(MACRO5, H10_DP),
        GET_CMP_VAL(MACRO6, H25_PCIE),
    };
    static const char *g_usemode_str[HILINK_USE_MODE_END] = {
        "normal", "bmc-ge0", "bmc-ge1", "pcie-ge0", "pcie-ge1", "dp",
        "bmc-usb3", "pcie-usb3", "pcie-sata0", "pcie-sata1", "pcie"
    };

    mode = GET_CMP_VAL(macro_id, use_mode);
    for (i = 0; i < HILINK_ARRAY_CNT(valid_mode_list); i++) {
        if (mode == valid_mode_list[i]) {
            return SERDES_OK;
        }
    }

    HILINK_ERROR("macro %u doesn't support %s mode\n", macro_id, g_usemode_str[use_mode]);
    return SERDES_ERROR;
}

static u32 chip_enable_ecc_irq_h10(void)
{
    return chip_subctrl_write((g_sysctrl_base + ECC_INT_MASK), BIT23, BIT0, 0x0);
}

static u32 chip_pma_power_up_h10(chip_info_s *chip_info, hilink_macro_init_s *macro_init_info)
{
    u32 ret = 0;
    u32 usemode = macro_init_info->cs_info[0].use_mode;

    /* step1 使能A2D方向的isolation */
    ret |= chip_a2d_isolation_cfg_h10(chip_info, 0);
    /* step2 全局复位PMA */
    ret |= chip_pma_global_reset_h10(chip_info, SERDES_RESET);
    /* step3 关闭PMA内部参考时钟通路 */
    ret |= chip_pma_refclk_ctrl_h10(chip_info, SERDES_DISABLE);
    /* step4 复位PMA的apb总线 */
    ret |= chip_pma_apb_reset_h10(chip_info);
    /* step5 关闭A2D方向的isolation，进入正常功能模式 */
    ret |= chip_a2d_isolation_cfg_h10(chip_info, 1);
    /* step6 配置APB接口模式为异步模式 */
    ret |= chip_apb_interface_mode_h10(chip_info, SERDES_ASYNC);
    /* step7 解复位PMA的apb总线 */
    ret |= chip_pma_apb_dereset_h10(chip_info);
    /* step8 等待2us */
    osal_us_delay(2ULL);
    /* step9 打开PMA内部参考时钟通路 */
    ret |= chip_pma_refclk_ctrl_h10(chip_info, SERDES_ENABLE);
    /* step10 等待2us */
    osal_us_delay(2ULL);
    /* step11 配置PMA工作模式, 0-PCIe, 1-USB, 2-SATA/SAS, 3-DisplayPort, 8-XGE */
    ret |= chip_pma_mode_cfg_h10(chip_info, usemode);
   /* step12 解复位SRAM */
    ret |= chip_unreset_sram_h10(chip_info);
   /* step13 解复位lane */
    ret |= chip_unreset_lane_h10(chip_info);
   /* step14 解复位PMA全局复位 */
    ret |= chip_pma_global_reset_h10(chip_info, SERDES_UNDO_RESET);
   /* step15 打开txiclk门控 */
    ret |= chip_txiclk_enable_h10(chip_info);
    if (hilink_usb_mode_verify(usemode)) {
        /* step16 USB SYS解复位、APB解复位、PCS解复位 */
        ret |= chip_usb3_release_h10(usemode);
        ret |= chip_clken_ctrl_h10(usemode);
        /* step17 配置USB PCS相关寄存器（仅控制器为USB3时需要配置） */
        ret |= chip_pcs_usb_cfg_h10(usemode);
    } else {
        /* 防止影响USB2 */
        ret |= chip_usb3_disable_h10(chip_info, usemode);
    }
   /* step18 关闭给SATA、GMAC、USB和DP等控制器的txclk和rxclk时钟门控 */
    ret |= chip_clkdis_ctrl_h10(usemode);
   /* step19 打开H10输出的rxclk时钟门控 */
    ret |= chip_rxclk_enable_h10(chip_info);
    /* 使能ecc中断接收 */
    ret |= chip_enable_ecc_irq_h10();

    HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);

    return SERDES_OK;
}

static u32 chip_pma_power_up_h25(void)
{
    u32 ret = 0;

    /* 步骤1 使能CS0、CS1和DS数模接口ISO */
    ret |= chip_subctrl_write((g_host_subctrl_base + HILINK_H25_CTRL), BIT4, BIT2, 0x0);

    /* 步骤2 Macro全局复位及Adaptor全局复位 */
    ret |= chip_subctrl_write((g_host_subctrl_base + HILINK_H25_CTRL), BIT12, BIT11, 0x0);

    /* 步骤3 配置H25内部TX LVCC LDO和RX LVCC LDO下电 */
    ret |= chip_subctrl_write((g_host_subctrl_base + HILINK_H25_CTRL), BIT1, BIT1, 0x0);
    ret |= chip_subctrl_write((g_host_subctrl_base + HILINK_H25_CTRL), BIT0, BIT0, 0x0);

    /* 步骤4 释放对hvcc电源域模拟电路的power down控制 */
    ret |= chip_subctrl_write((g_host_subctrl_base + HILINK_H25_CTRL), BIT5, BIT5, 0x1);

    /* 步骤5 打开sys时钟 */
    ret |= chip_subctrl_write((g_sysctrl_base + SC_SERDES_CLKEN_CTRL0), BIT31, BIT31, 0x1);

    /* 步骤6 配置H25内部TX LVCC LDO和RX LVCC LDO上电 */
    ret |= chip_subctrl_write((g_host_subctrl_base + HILINK_H25_CTRL), BIT1, BIT1, 0x1);
    ret |= chip_subctrl_write((g_host_subctrl_base + HILINK_H25_CTRL), BIT0, BIT0, 0x1);

    /* 解复位SRAM */
    ret |= chip_subctrl_write((g_sysctrl_base + SC_SERDES_CTRL), BIT8, BIT8, 0x1);

    /* 由h25的pll切换时钟频率 */
    ret |= chip_subctrl_write((g_sysctrl_base + SC_SERDES_CTRL), BIT15, BIT15, 0x1);

    /* 步骤7 Macro全局解复位及Adaptor全局解复位 */
    ret |= chip_subctrl_write((g_host_subctrl_base + HILINK_H25_CTRL), BIT12, BIT11, 0x3);

    /* 步骤8 关闭CS0、CS1和DS数模接口ISO */
    ret |= chip_subctrl_write((g_host_subctrl_base + HILINK_H25_CTRL), BIT4, BIT2, 0x7);

    /* 步骤9 BIAS配置 */
    ret |= chip_subctrl_write((g_host_subctrl_base + HILINK_H25_CTRL), BIT8, BIT7, 0x1);
    HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);

    /* 步骤10 关闭给PCIE0/1的txclk和rxclk时钟门控 */
    ret |= chip_subctrl_write((g_sysctrl_base + SC_SERDES_CLKDIS_CTRL0), BIT22, BIT18, 0x1F);

    /* 步骤11 打开H25输出的 rxclk时钟门控 */
    ret |= chip_subctrl_write((g_sysctrl_base + SC_SERDES_CLKEN_CTRL0), BIT28, BIT28, 0x1);

    /* 步骤12 打开txiclk门控 */
    ret |= chip_subctrl_write((g_sysctrl_base + SC_SERDES_CLKEN_CTRL0), BIT27, BIT26, 0x3);

    HILINK_CHK_RET(ret, HILINK_ERR_CODE_02);

    return SERDES_OK;
}

u32 chip_pma_power_up(chip_info_s *chip_info, hilink_macro_init_s *macro_init_info)
{
    hilink_serdes_model_e hilink_model = chip_serdes_get_hilink_mode(chip_info);
    if (hilink_model == HILINK_SERDES_MODEL_H10) {
        return chip_pma_power_up_h10(chip_info, macro_init_info);
    } else {
        return chip_pma_power_up_h25();
    }
}

hilink_use_mode_e chip_serdes_get_cur_mode(u32 macro_id)
{
    u32 mode_val;
    subctrl_cfg_s cfg[] = {
        {(g_host_subctrl_base + HOST_H10_M0_CTRL), BIT4, BIT1},
        {(g_host_subctrl_base + HOST_H10_M1_CTRL), BIT4, BIT1},
        {(g_host_subctrl_base + HOST_H10_M2_CTRL), BIT4, BIT1},
        {(g_hp_subctrl_base + HP_H10_M3_CTRL), BIT4, BIT1},
        {(g_hp_subctrl_base + HP_H10_M4_CTRL), BIT4, BIT1},
        {(g_hp_subctrl_base + HP_H10_M5_CTRL), BIT9, BIT6},
        {(g_hp_subctrl_base + HP_H10_M5_CTRL), BIT5, BIT2},
    };

    chip_subctrl_read(cfg[macro_id].subctrl_base, cfg[macro_id].high, cfg[macro_id].low, &mode_val);

    if (macro_id == MACRO6) {
        return H25_PCIE;
    }

    /* 1-USB, 2-SATA, 3-DP, 8-GMAC */
    if (mode_val == 0x1) {
        return H10_BMC_USB3;
    } else if (mode_val == 0x2) {
        return H10_PCIE_SATA0;
    } else if (mode_val == 0x3) {
        return H10_DP;
    } else if (mode_val == 0x8) {
        return H10_BMC_GE0;
    }

    return HILINK_USE_MODE_NORMAL;
}

hilink_api_serdes_init_s *chip_serdes_get_init_data_by_mode(u32 chip_id, u32 macro_id,
    hilink_use_mode_e use_mode, u32 *init_info_len)
{
    hilink_api_serdes_init_s *init_info = NULL;
    hilink_use_mode_e temp_use_mode = use_mode;

    *init_info_len = 1;

    if (temp_use_mode == HILINK_USE_MODE_NORMAL) {
        temp_use_mode = chip_serdes_get_cur_mode(macro_id);
    }

    if (hilink_sata_mode_verify(temp_use_mode)) {
        init_info = &g_hilink_serdes_sata_init_value;
    } else if (temp_use_mode == H25_PCIE) {
        init_info = &g_hilink_serdes_pcie_init_value;
    } else if (hilink_eth_mode_verify(temp_use_mode)) {
        init_info = &g_hilink_serdes_eth_init_value;
    } else if (temp_use_mode == H10_DP) {
        init_info = &g_hilink_serdes_dp_init_value;
    } else if (hilink_usb_mode_verify(temp_use_mode)) {
        init_info = &g_hilink_serdes_usb_init_value;
    } else {
        *init_info_len = 0;
        HILINK_ERROR("line: %d usemode[0x%x] is not supported\n", __LINE__, temp_use_mode);
        return NULL;
    }
    init_info->macro_id = (u8)macro_id;
    init_info->use_mode = (u8)use_mode;

    return init_info;
}
EXPORT_SYMBOL(chip_serdes_get_init_data_by_mode);

u32 chip_serdes_macro_init_pre_cfg(const chip_info_s *chip_info, hilink_macro_init_s *macro_init_info)
{
    u32 ret = 0;
    u32 app_mode_h10 = macro_init_info->app_mode;
    u32 app_mode_h25 = macro_init_info->rsv[0];
    u32 app_mode_cfg_h10[] = {
        0x3240, /* 零调场景 */
        0x2E0C, 0x6E0C, 0x7E0C, /* 计算场景0-2 */
        0x6CBC, 0x68B0, /* 存储场景0-1 */
        0x0DBF, 0x6CBC, /* TCE场景0-1 */
        0x2E0C, /* CJB场景 */
        0x1B43, /* 工控场景 */
        0x7240, 0x1343, 0x2240, 0x2A40, 0x3E0C, /* 自定义场景0-4 */
    };

    HILINK_CHECK_PARA(app_mode_h10 >= H10_APP_MODE_END, HILINK_ERR_CODE_01);
    HILINK_CHECK_PARA(app_mode_h25 >= H25_PCIE_MODE_END, HILINK_ERR_CODE_02);

    ret |= chip_subctrl_write((g_sysctrl_base + SERDES_REUSE), BIT31, BIT0,
        app_mode_cfg_h10[app_mode_h10]);
    ret |= chip_subctrl_write((g_sysctrl_base + SC_SERDES_CTRL), BIT6, BIT6, app_mode_h25);
    ret |= chip_subctrl_write((g_host_subctrl_base + PCIE0_MODE), BIT31, BIT0, app_mode_h25);

    HILINK_INFO("config appmode success, h10:0x%x, h25:0x%x\n", app_mode_cfg_h10[app_mode_h10], app_mode_h25);

    return ret;
}

u32 chip_serdes_clock_route_init(u32 chip_id, u32 macro_id, hilink_clock_route_e mode)
{
    u32 i, ret = 0;
    chip_info_s chip_info_tmp = {
        .chip_id = (u8)chip_id,
        .macro_id = (u8)macro_id,
        .csds_id = 0,
        .serdes_info = (chip_serdes_info_s *)chip_get_serdes_info(chip_id)
    };
    u32 cfg_val[][14] = { /* 14: per cs need to cfg 7 regs, cs0 & cs1 */
        {0x0, 0x0, 0x1, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1, 0x0, 0x0, 0x0, 0x0}, /* cs0-refclk0, cs1-refclk1 */
        {0x0, 0x0, 0x1, 0x3, 0x0, 0x0, 0x0, 0x0, 0x3, 0x1, 0x0, 0x1, 0x0, 0x3}, /* cs0&1-refclk0 */
        {0x0, 0x3, 0x1, 0x1, 0x0, 0x0, 0x3, 0x0, 0x0, 0x1, 0x0, 0x3, 0x0, 0x0}, /* cs0&1-refclk1 */
    };
    serdes_reg_field_s clock_route[] = {
        {CP_CSR34r, H25_CS0_RCVLDO_VREF_SOURCE_SEL_FROMCPf}, /* CS0 */
        {CP_CSR34r, H25_CS0_REFCLK_SEL_FROMCPf},
        {CP_CSR34r, H25_CS0_REFCLK_PWRDNB_FROMCPf},
        {CP_CSR34r, H25_CS0_RCD_X2S_FROMCPf},
        {CP_CSR34r, H25_CS0_RCD_X2N_FROMCPf},
        {CP_CSR34r, H25_CS0_RCD_CLK_SOURCE_SEL_FROMCPf},
        {CS_CSR58r, H25_CS_REFCLK2LCPLL_SELf},
        {CP_CSR34r, H25_CS1_RCVLDO_VREF_SOURCE_SEL_FROMCPf}, /* CS1 */
        {CP_CSR34r, H25_CS1_REFCLK_SEL_FROMCPf},
        {CP_CSR34r, H25_CS1_REFCLK_PWRDNB_FROMCPf},
        {CP_CSR34r, H25_CS1_RCD_X2S_FROMCPf},
        {CP_CSR34r, H25_CS1_RCD_X2N_FROMCPf},
        {CP_CSR34r, H25_CS1_RCD_CLK_SOURCE_SEL_FROMCPf},
        {CS_CSR58r, H25_CS_REFCLK2LCPLL_SELf}
    };

    HILINK_CHECK_PARA(mode >= H25_CLOCK_ROUTE_END, HILINK_ERR_CODE_01);
    if (macro_id != MACRO6) {
        return SERDES_OK;
    }

    for (i = 0; i < HILINK_ARRAY_CNT(clock_route); i++) {
        chip_info_tmp.csds_id = (i / 7 != 0) ? 1 : 0; /* 7: per cs need to cfg 7 regs, cs1 need to add offset */
        ret |= hisds_write_reg(&chip_info_tmp, clock_route[i].reg_id, clock_route[i].field_id, cfg_val[mode][i]);
    }

    return ret;
}
