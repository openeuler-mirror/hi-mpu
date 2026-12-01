// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#include "sfc_osadp.h"
#include "lp_subsys_csr_addr_define.h"
#include "lp_subsys_c_union_define.h"
#include "io_config_t_addr_define.h"
#include "lp_subsys.h"
#include "sfc_diff.h"
#include "bdinfo.h"
#include "board_info.h"
#include "sfc_sys_func.h"

void sfc_sys_init_extend_addr_mode(void)
{
    lp_subsys_reg_read_write(LP_SUBSYS_CSR_LPSC_ADDR_EXTEND0_OFFSET_ADDR, 0xc30, 0x410);
    
    return;
}

s32 sfc_sys_clock_operator(u32 bus_id, u32 opr)
{
    u32 clk_en_ctl0 = 0;
    u32 clk_mask;

    if (opr > 1) {
        LOG(LOG_ERROR, "Input operator param is wrong!");
        return -EINVAL;
    }

    if (bus_id >= SFC_CTRL_CNT) {
        LOG(LOG_ERROR, "clk sfc bus(%u) out of range[0,1]", bus_id);
        return -EINVAL;
    }

    /* acoord bus off 5 set bit 1 */
    clk_mask = (1UL << (bus_id + 5));
    lp_subsys_reg_read(LP_SUBSYS_CSR_LPSC_CLKSTA_CTRL0_OFFSET_ADDR, &clk_en_ctl0);

    if (opr == 0) {
        if (clk_en_ctl0 & clk_mask) {
            /* Turn off the clock */
            lp_subsys_reg_set_bits(LP_SUBSYS_CSR_LPSC_CLKDIS_CTRL0_OFFSET_ADDR, clk_mask, !opr);
        }
        LOG(LOG_ERROR, "CLOSE Hisi SFC Clock Success!");
    } else if (opr == 1) {
        if ((clk_en_ctl0 & clk_mask) == 0) {
            /* Need to open */
            lp_subsys_reg_set_bits(LP_SUBSYS_CSR_LPSC_CLKEN_CTRL0_OFFSET_ADDR, clk_mask, opr);
        }
        LOG(LOG_ERROR, "Open Hisi SFC Clock Success!");
    }

    return 0;
}

s32 sfc_sys_set_controller_clk(u32 bus_id, u32 clk_mhz)
{
    s32 ret;
    u32 clk_div_cnt; /* 1-31 */

    if (clk_mhz == 0 || clk_mhz > MAX_SFC_CLK_MHZ) {
        LOG(LOG_ERROR, "clk_mhz(%u) is invalid", clk_mhz);
        return -EINVAL;
    }

    /* Divided by 2 */
    clk_div_cnt = (SFC_INPUT_CLK / 2) / clk_mhz;
    if (clk_div_cnt > SFC_CLK_DIV_MAX) {
        LOG(LOG_ERROR, "clk %u is out of range!", clk_mhz);
        return -EINVAL;
    }

    LOG(LOG_PRINT, "bus %u clock frequency of is all set!", bus_id);
    ret = sfc_sys_clock_operator(bus_id, 0);
    if (ret) {
        return ret;
    }
    lp_subsys_reg_read_write(LP_SUBSYS_CSR_LPSC_CRG_DIV_CTRL_OFFSET_ADDR,
                             SFC_CLK_DIV_MASK(bus_id), (clk_div_cnt << SFC_CLK_DIV_SHIFT(bus_id)));
    ret = sfc_sys_clock_operator(bus_id, 1);

    return ret;
}

static s32 sfc_sys_board_clock_adapter(u32 bus, u32 clk_mhz)
{
    return sfc_sys_set_controller_clk(bus, clk_mhz);
}

s32 sfc_sys_set_clk(u32 bus_id, u32 clk_mhz)
{
    return sfc_sys_board_clock_adapter(bus_id, clk_mhz);
}

s32 sfc_sys_reset(u32 bus)
{
    s32 ret;
    u_lpsc_srst_req0 sc_per8;

    if (bus >= SFC_CTRL_CNT) {
        LOG(LOG_ERROR, "bus err %u!", bus);
        return -EFAULT;
    }

    sc_per8.val = 0;
    if (bus == 0) {
        sc_per8.bits.sfc0_srst_req = 1;
    } else if (bus == 1) {
        sc_per8.bits.sfc1_srst_req = 1;
    }
    ret = m_reset_handle(LP_SUBSYS_CSR_LPSC_SRST_REQ0_OFFSET_ADDR, sc_per8.val);
    if (ret) {
        LOG(LOG_ERROR, "sfc resset err bus %u ret %d", bus, ret);
        return -EFAULT;
    }

    LOG(LOG_PRINT, "sfc %u reset!", bus);

    return 0;
}

sfc_chip_operations g_sfc_chip_ops = {
    .sfc_clock_switch_ctrl = sfc_sys_clock_operator,
    .sfc_set_clock = sfc_sys_set_clk,
    .sfc_reset_handle = sfc_sys_reset,
    .sfc_init_extend_addr_mode = sfc_sys_init_extend_addr_mode,
    .sfc_check_permission = NULL,
};
