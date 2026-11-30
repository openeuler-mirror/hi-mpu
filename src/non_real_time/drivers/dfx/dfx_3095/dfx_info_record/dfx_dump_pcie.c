// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * pcie dfx lastword code
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include "comm_knl_api.h"
#include "dfx_module_api.h"
#include "host_subsys.h"
#include "sysctrl_csr_addr_define.h"
#include "sysctrl_csr_c_union_define.h"
#include "sysctrl.h"
#include "dfx_dump_pcie.h"

static dfx_pcie_base_info_s g_pcie_base[MAX_PCIE_NUM] = {{PCIE0_BASE_ADDR, 0}, {PCIE1_BASE_ADDR, 0}};

static pcie_module_reg_info_s g_pcs_glb_table[] = {
    {"FS_CALC_RDY", 0x03A8},
    {"SERDES_DFX", 0x03AC},
};

static pcie_module_reg_info_s g_pcs_lane_table[] = {
    {"M_PCS_RPT_REG", 0x0014},
    {"SERDES_STATUS_RPT", 0x0018},
    {"RECV_DET_OR_PWR_CHAGE", 0x0034},
    {"LANE_INTR_STATUS", 0x004C},
    {"MSG_BUS_DFX", 0x0068},
    {"PHY2MAC_MSG_STATUS", 0x007C},
    {"PCS_LANE_ITF_STATUS", 0x0830},
};

static pcie_module_reg_info_s g_mac_table[] = {
    {"MAC_REG_MAC_INT_STATU", 0x0054},
    {"MAC_REG_TEST_COUNTER", 0x005C},
    {"MAC_REG_LINK_INFO", 0x0060},
    {"MAC_REG_DEBUG_PIPE1", 0x0064},
    {"MAC_REG_DEBUG_PIPE2", 0x0068},
    {"MAC_REG_DEBUG_PIPE3", 0x006C},
    {"MAC_REG_DEBUG_PIPE4", 0x0070},
    {"MAC_REG_LTSSM_TRACER_OUTPUT_1", 0x0084},
    {"MAC_REG_SYMBOL_UNLOCL_COUNTER", 0x008C},
    {"MAC_REG_PHY_RXDATA_TS", 0x00B4},
    {"MAC_REG_DEBUG_PIPE6", 0x0244},
    {"MAC_REG_DEBUG_PIPE8", 0x024C},
    {"MAC_REG_DEBUG_PIPE9", 0x0250},
    {"MAC_REG_DEBUG_PIPE10", 0x0254},
    {"MAC_REG_DEBUG_PIPE11", 0x0258},
    {"MAC_PCS_RX_ERR_CNT", 0x02BC},
    {"MAC_LEAVE_L0_INFO", 0x03b4},
};

static pcie_module_reg_info_s g_dl_table[] = {
    {"DFX_LCRC_ERR_NUM", 0x0050},
    {"DFX_DCRC_ERR_NUM", 0x0054},
    {"DFX_FSM_STATE", 0x0058},
    {"DFX_RETRY_STATUS", 0x0060},
    {"DL_INT_STATUS", 0x0088},
    {"DFX_DLLP_RX_COUNT_NUM", 0x00E0},
    {"DFX_DLLP_TX_COUNT_NUM", 0x00E4},
};

static pcie_module_reg_info_s g_tl_table[] = {
    {"TL_PORT_IDLE_CTRL_STATUS", 0x0028},
    {"TL_INT_STATUS0", 0x056C},
    {"TL_INT_STATUS1", 0x0570},
    {"TL_TX_UR_CNT", 0x0A0C},
    {"TL_RX_ERR_CNT", 0x0B2C},
    {"TL_RX_NULL_CNT", 0x0B30},
    {"TL_RX_UR_TLP_CNT", 0x0B34},
    {"TL_RX_TOTAL_CNT", 0x0B38},
    {"TL_RX_POST_CNT", 0x0B44},
    {"TL_RX_NONPOST_CNT", 0x0B48},
    {"TL_RX_CPL_CNT", 0x0B4C},
    {"TL_RX_LOC_TLP_CNT", 0x0B50},
    {"TL_RX_ERR_STATUS", 0x0B9C},
    {"TL_RX_TRACE_CMP_EN", 0x0C10},
};

static pcie_module_reg_info_s g_tl_core_dfx_table[] = {
    {"TL_TX_INGRESS_CNT", 0x0008},
    {"TL_TX_CTRL_EGRESS_CNT", 0x000C},
    {"TL_TX_CFG_CNT", 0x0098},
    {"TL_TX_MEM_RD_CNT", 0x009C},
    {"TL_TX_MEM_WR_CNT", 0x00A0},
    {"TL_TX_IO_RD_CNT", 0x00A4},
    {"TL_TX_IO_WR_CNT", 0x00A8},
    {"TL_TX_MSG_CNT", 0x00AC},
    {"TL_TX_CPL_CNT", 0x00B0},
    {"TL_TX_CFG_TX_CNT", 0x00B4},
    {"TL_TX_GEN_CPL_CNT", 0x00C0},
};

static pcie_module_reg_info_s g_ap_iob_tx_table[] = {
    {"IOB_TX_INT_STATUS0", 0x820},
    {"IOB_TX_INT_STATUS1", 0x824},
    {"IOB_TX_INT_STATUS2", 0x828},
    {"IOB_TX_INT_STATUS3", 0x82C},
    {"DFX_IOB_TX_AXIS_WR_CNT0", 0x2400},
    {"DFX_IOB_TX_AXIS_WR_CNT1", 0x2404},
    {"DFX_IOB_TX_AXIS_WR_CNT2", 0x2408},
    {"DFX_IOB_TX_AXIS_WR_CNT3", 0x240C},
    {"DFX_IOB_TX_AXIS_RD_CNT0", 0x2440},
    {"DFX_IOB_TX_AXIS_RD_CNT1", 0x2444},
    {"DFX_IOB_TX_AXIS_STATUS2", 0x2488},
    {"DFX_IOB_TX_AXIS_ABNORMAL_CNT0", 0x2500},
    {"DFX_IOB_TX_AXIS_ABNORMAL_CNT1", 0x2504},
    {"DFX_IOB_TX_P_CNT0", 0x2800},
    {"DFX_IOB_TX_P_CNT1", 0x2804},
    {"DFX_IOB_TX_P_CNT2", 0x2808},
    {"DFX_IOB_TX_P_CNT3", 0x280C},
    {"DFX_IOB_TX_P_CNT4", 0x2810},
    {"DFX_IOB_TX_NP_CNT0", 0x2880},
    {"DFX_IOB_TX_NP_CNT1", 0x2884},
    {"DFX_IOB_TX_NP_CNT2", 0x2888},
    {"DFX_IOB_TX_CPL_CNT0", 0x2900},
    {"DFX_IOB_TX_CPL_CNT1", 0x2904},
    {"DFX_IOB_TX_CPL_CNT2", 0x2908},
    {"DFX_IOB_TX_STATUS0", 0x2A00},
};

static pcie_module_reg_info_s g_ap_iob_rx_table[] = {
    {"IOB_RX_IDLE_STS", 0x10F4},
    {"DFX_IOB_RX_CNT_RX_REQ", 0x1500},
    {"DFX_IOB_RX_CNT_LOC_REQ", 0x1504},
    {"DFX_IOB_RX_CNT_SEND_AM", 0x1510},
    {"DFX_IOB_RX_CNT_SEND_LOC", 0x1514},
    {"DFX_IOB_RX_CNT_RESP_RX", 0x1540},
    {"DFX_IOB_RX_CNT_RESP_LOC", 0x1544},
    {"IOB_RX_INT_STATUS", 0x1704},
    {"DFX_IOB_RX_AML_IDLE_STATE", 0x1A00},
    {"DFX_IOB_RX_AML_WR_CNT_0", 0x1A20},
    {"DFX_IOB_RX_AML_WR_CNT_1", 0x1A24},
    {"DFX_IOB_RX_AML_RD_CNT", 0x1A28},
    {"DFX_IOB_RX_AML_ERR_STS", 0x1A60},
    {"DFX_IOB_RX_AML_LAST_ADDR_LOW", 0x1A64},
    {"DFX_IOB_RX_AML_LAST_ADDR_HIGH", 0x1A68},
    {"DFX_IOB_RX_AML_WR_ID_STS_0", 0x1A80},
    {"DFX_IOB_RX_AML_WR_ID_STS_1", 0x1A84},
    {"DFX_IOB_RX_AML_RD_ID_STS_0", 0x1A90},
    {"DFX_IOB_RX_AML_RD_ID_STS_1", 0x1A94},
};

static pcie_module_reg_info_s g_ap_global_table[] = {
    {"PCIE_CE_STATUS", 0x0020},
    {"PCIE_UNF_STATUS", 0x0028},
    {"PCIE_UF_STATUS", 0x0030},
    {"PCIE_AP_CE_STATUS", 0x0124},
    {"PCIE_AP_UNF_STATUS", 0x0128},
    {"PCIE_AP_UF_STATUS", 0x012C},
    {"PCIE_CORE_CE_STATUS", 0x0184},
    {"PCIE_CORE_UNF_STATUS", 0x0188},
    {"PCIE_CORE_UF_STATUS", 0x018C},
    {"AP_PORT_IDLE", 0x0C00},
    {"AP_IDLE", 0x0C08},
};

static void pcie_reg_dump(u32 pcie_id, pcie_module_reg_info_s *module_offset_arr, u32 module_offset, u32 len)
{
    void __iomem *base_addr;
    u32 i, reg_val;

    for (i = 0; i < len; i++) {
        base_addr = g_pcie_base[pcie_id].virt_base + module_offset_arr[i].offset + module_offset;
        reg_val = readl(base_addr);
        KBOX_MSG(KBOX_DUMP, "%-29s: offset(0x%04x) reg_val = 0x%08x\n",
                 module_offset_arr[i].name, module_offset_arr[i].offset, reg_val);
    }
}

void pcie_register_dump(void *arg)
{
    u_boot_define_reg boot_reg = {0};
    u32 reg_val = 0;
    u32 pcie_id;

    host_subsys_reg_read(HOST_SRST_ST1, &reg_val);
    sysctrl_reg_read(SYSCTRL_CSR_BOOT_DEFINE_REG_OFFSET_ADDR, &boot_reg.val);
    for (pcie_id = 0; pcie_id < MAX_PCIE_NUM; pcie_id++) {
        /* 0-14b'为0表示pcie0解复位，15-31b'为0表示pcie1解复位 */
        if (((reg_val >> (SHIFT_WIDTH_15 * pcie_id)) & 0x7fff) != 0x0) {
            continue;
        }

        pcie_reg_dump(pcie_id, g_pcs_glb_table, PCIE_PCS_BASE, ARRAY_SIZE(g_pcs_glb_table));
        pcie_reg_dump(pcie_id, g_mac_table, PCIE_MAC_REG_BASE, ARRAY_SIZE(g_mac_table));
        pcie_reg_dump(pcie_id, g_dl_table, PCIE_DL_REG_BASE, ARRAY_SIZE(g_dl_table));
        pcie_reg_dump(pcie_id, g_tl_table, PCIE_TL_REG_BASE, ARRAY_SIZE(g_tl_table));
        pcie_reg_dump(pcie_id, g_tl_core_dfx_table, PCIE_TL_CORE_REG_BASE, ARRAY_SIZE(g_tl_core_dfx_table));
        pcie_reg_dump(pcie_id, g_ap_iob_tx_table, PCIE_AP_IOB_TX_REG_BASE, ARRAY_SIZE(g_ap_iob_tx_table));
        pcie_reg_dump(pcie_id, g_ap_iob_rx_table, PCIE_AP_IOB_RX_REG_BASE, ARRAY_SIZE(g_ap_iob_rx_table));
        pcie_reg_dump(pcie_id, g_ap_global_table, PCIE_AP_GLOBAL_REG_BASE, ARRAY_SIZE(g_ap_global_table));
        pcie_reg_dump(pcie_id, g_pcs_lane_table, PCIE_PCS_LANE0_REG_BASE, ARRAY_SIZE(g_pcs_lane_table));
        if (boot_reg.bits.host_mode == 0 && pcie_id == 0) {
            pcie_reg_dump(pcie_id, g_pcs_lane_table, PCIE_PCS_LANE1_REG_BASE, ARRAY_SIZE(g_pcs_lane_table));
        }
    }
    (void)arg; /* for code check */
}

static void dfx_pcie_unmap(void)
{
    u32 pcie_id;

    for (pcie_id = 0; pcie_id < MAX_PCIE_NUM; pcie_id++) {
        if (g_pcie_base[pcie_id].virt_base) {
            iounmap(g_pcie_base[pcie_id].virt_base);
            g_pcie_base[pcie_id].virt_base = NULL;
        }
    }
}

s32 dfx_pcie_dump_init(void)
{
    u32 pcie_id;
    s32 ret;

    for (pcie_id = 0; pcie_id < MAX_PCIE_NUM; pcie_id++) {
        g_pcie_base[pcie_id].virt_base = ioremap(g_pcie_base[pcie_id].phy_base, PCIE_REG_SIZE);
        if (!g_pcie_base[pcie_id].virt_base) {
            LOG(LOG_ERROR, "ioremap pcie%u addr failed!", pcie_id);
            dfx_pcie_unmap();
            return -ENOMEM;
        }
    }

    ret = dfx_dump_register("pcie", DFX_DUMP_IDX_PCIE, pcie_register_dump, NULL);
    if (ret) {
        dfx_pcie_unmap();
        LOG(LOG_ERROR, "dfx dump register pcie failed!");
    }

    return ret;
}

void dfx_pcie_dump_exit(void)
{
    dfx_dump_unregister(DFX_DUMP_IDX_PCIE);

    dfx_pcie_unmap();
}