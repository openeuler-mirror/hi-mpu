// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: init serdes
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef _SCENE_MGMT_SERDES_H_
#define _SCENE_MGMT_SERDES_H_

#include "scene_mgmt_comm.h"

typedef enum {
    SERDES_0 = 0,
    SERDES_1,
    SERDES_2,
    SERDES_3,
    SERDES_4,
    SERDES_5,
    SERDES_6,
    SERDES_ID_END
} serdes_macro_id_e;

typedef union {
    struct {
        u32 sc_clk_host_gmac0_pcstx_sel : 1;
        u32 sc_clk_host_gmac0_pcsrx_sel : 1;
        u32 sc_clk_hp_gmac2_pcstx_sel : 1;
        u32 sc_clk_hp_gmac2_pcsrx_sel : 1;
        u32 sc_clk_hp_gmac3_pcstx_sel : 1;
        u32 sc_clk_hp_gmac3_pcsrx_sel : 1;
        u32 sc_serdes_sel_h10_rx_m3_m4 : 1;
        u32 sc_serdes_sel_h10_rx_m2_m5 : 1;
        u32 sc_serdes_sel_h10_rx_m0_m1 : 1;
        u32 sc_serdes_sel_h10_tx_m5 : 1;
        u32 sc_serdes_sel_h10_tx_m4 : 1;
        u32 sc_serdes_sel_h10_tx_m3 : 1;
        u32 sc_serdes_sel_h10_tx_m2 : 1;
        u32 sc_serdes_sel_h10_tx_m1 : 1;
        u32 sc_serdes_sel_h10_tx_m0 : 1;
        u32 rsvd : 17;
    } bits;
    u32 val;
} hilink_reuse_cfg_u;

s32 host_serdes_init(struct scene_mgmt_priv *priv);
void host_serdes_exit(struct scene_mgmt_priv *priv);
s32 scene_mgmt_serdes_loopback_enable(struct scene_mgmt_priv *priv, u32 macro_type, bool enable);
irqreturn_t serdes_hilink10_ecc_irq_handle(s32 irq, void *data);

#endif
