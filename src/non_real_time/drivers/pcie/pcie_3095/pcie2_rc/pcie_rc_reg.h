// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * hibmc pcie rc driver header file
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#ifndef __PCIE_RC_REG_H__
#define __PCIE_RC_REG_H__

/********************************************************************************************/
/*                  PCIE reg base                                                           */
/********************************************************************************************/
#define PCIE_BASE_ADDR                       0x1E100000
#define AP_IOB_TX_REG_BASE                   0x0
#define AP_IOB_RX_REG_BASE                   0x4000
#define PCIE_AP_GLOBAL_REG_BASE              0x8000
#define PCIE_TL_REG_BASE                     0x20000
#define PCIE_TL_CORE_REG_BASE                0x30000
#define PCIE_EPF_CFGSPACE_BASE               0x40000
#define PCIE_PCS_REG_BASE                    0x5A000
#define PCIE_CORE_REG_BASE                   0x5E000
#define PCIE_DL_REG_BASE                     0x60000  /* DL_REG_G3X4 */
#define PCIE_MAC_REG_BASE                    0x70000

/********************************************************************************************/
/*                   PCIE CORE GLB CLKRST                                                   */
/********************************************************************************************/
#define PORT_RESET_REG               0x0
#define PHY_REST_REG                 0x4
#define PCS_SOFT_REST_REG            0xC
#define PCIE_CORE_TL_COM_SFT_RST     0x14
#define PCIE_CORE_PHY_COM_SFT_RST    0x18

/********************************************************************************************/
/*                   PCIE CORE GLB CTRL REG                                                 */
/********************************************************************************************/
#define PORT_EN_REG             0x400 /* port exist */
#define GLB_PCIEC_MODE_SEL      0x434 /* port mode */
#define PORT07_LINK_MODE        0x510 /* port 0~7 link mode */
#define PORT815_LINK_MODE       0x514 /* port8~15 link mode */
#define CORE_INT_NI_MSK_0       0x534 /* CORE interrupt mask ni */
#define CORE_INT_NI_STATUS0     0x538 /* CORE ni interrupt status */
#define CORE_INT_CE_STATUS0     0x558 /* CORE ce interrupt status */
#define CORE_INT_NFE_STATUS0    0x578 /* CORE nfe interrupt status */
#define CORE_INT_FE_STATUS0     0x598 /* CORE fe interrupt status */

#define LINK_DOWN_RST_EN        0x75C /* reset en */
#define LINK_DOWN_CLR_PORT_EN   0x760 /* clear port en */

#define CORE_PORT_ENABLE  BIT(0)

/********************************************************************************************/
/*                   PCIE RC Config space                                                   */
/********************************************************************************************/
#define PCIE_EPF_CFGSPACE_PCIHDR_ID_REG          0x0   /* This register specify the register of config space. */
#define PCIE_EPF_CFGSPACE_PCIHDR_CMDSTS_REG      0x4   /* This register specify the register of config space. */
#define PCIHDR_CLSREV                                    0x08
#define PCIHDR_BAR0                                      0x10
#define PCIHDR_BAR2                                      0x18
#define PCIHDR_BAR4                                      0x20
#define PCIE_EPF_CFGSPACE_PCIHDR_SUBSYS          0x2C
#define PCIE_CAP_HEADER                                  0x40
#define DEVICE_CAPBILITY                                 0x44
#define DEVICE_CTRL_STATUS                               0x48
#define PCIE_EPF_CFGSPACE_LINK_CAPBILITY_REG     0x4C   /* Link capability register */
#define PCIE_EPF_CFGSPACE_LINK_CTRL_STATUS_REG   0x50   /* Link control register */
#define DEVICE_CAPABILITY2                               0x64
#define PCIE_EPF_CFGSPACE_LINK_CTRL_STATUS2_REG  0x70   /* Link control and status 2 */
#define MSI_DATA                                         0x8C
#define MSIX_CAP_HEADER                                  0xA0   /* MSIX control register */
#define MSIX_TABLE_CTRL                                  0xA4
#define MSIX_PBA_CTRL                                    0xA8
#define UNCR_ERR_MASK                                    0x108
#define UNCR_ERR_SEVERITY                                0x10C
#define COR_ERR_MASK                                     0x114
#define ADVACD_CAP_CTRL                                  0x118
#define ARI_CTRL                                         0x154
#define PCIE_EPF_CFGSPACE_SRIOV_CAP_REG          0x204  /* SRROIOV capability */
#define SRIOV_CTRL                                       0x208  /* Virtual function enable */
#define INIT_VF_NUMBER                                   0x20C  /* Initial VF and Totla VF */
#define FUNC_DEP_VF_NUM                                  0x210
#define VF_RID_SETTING                                   0x214
#define VF_DEVICE_ID                                     0x218
#define LINK_CONTROL3_REG01                              0x31C
 
#define PCIE_GEN4_PHY_CAP_REG20                          0x8A0
/********************************************************************************************/
/*                   PCIE MAC Reg                                                           */
/********************************************************************************************/
#define PCIE_MAC_REG_MAC_REG_DC_BALANCE_DISABLE_REG  0x18  /* DC balance funciton disanle */
#define PCIE_MAC_REG_MAC_REG_EQ_DISABLE_REG          0x1C  /* TX EQ function disable */
#define PCIE_MAC_REG_MAC_REG_EQ_PHASE23_TIMEOUT_VAL  0x30  /* MAC_REG_EQ_PHASE23_TIMEOUT_VAL */

#define PCIE_MAC_REG_MAC_REG_LTSSM_TRACER_INPUT_REG  0x50  /* LTSSM tracer input */
#define PCIE_MAC_REG_MAC_INT_STATUS                  0x54
#define PCIE_LTSSM_STATUS_OFFSET                     24

#define PCIE_MAC_REG_MAC_REG_EQ_FIX_LP_TX_PRESET_REG 0x9C  /* Tx EQ pahse fix link partner preset */
#define PCIE_MAC_REG_MAC_REG_ADJ_HILINK_MODE_EN_REG  0xA0  /* adjust hilink SERDES function mode enable */
#define PCIE_MAC_REG_MAC_WAIT_LANE_NUM_TIMER_REG     0x2C4 /* mac_wait_lane_num_timer */
#define PCIE_MAC_REG_MAC_LANE_NUM_WAIT_TIMER_REG     0x2C8 /* mac_lane_num_wait_timer */

#define PCIE_MAC_REG_MAC_LANE_NUM_ACC_TIMER_REG      0x2CC /* mac_lane_num_acc_timer */
#define PCIE_MAC_REG_MAC_ENTER_LPBK_DISABLE_REG      0x2EC /* mac_enter_lpbk_disable */
#define PCIE_MAC_REG_MAC_RX_ERR_CHECK_EN_REG         0x304 /* mac_rx_error_check_en */
#define PCIE_MAC_REG_MAC_CFG_RCV_HOLD_EN_REG         0x310 /* MAC_CFG_RCV_HOLD_EN */

#define PCIE_MAC_REG_MAC_FRAMING_ERR_CTRL_REG        0x3A0 /* MAC_FRAMING_ERR_CTRL */

#define PCIE_MAC_REG_MAC_REG_USE_FIX_CORE_CLK_EN     0x4EC /* MAC_REG_USE_FIX_CORE_CLK_EN */
#define PCIE_MAC_REG_MAC_REG_PIPE_MODE_SEL           0x508
#define PCIE_MAC_REG_MAC_TXELEIDLE_TM                0x530 /* MAC_TXELEIDLE_TM */
#define PCIE_MAC_REG_MAC_TARGET_LINK_WIDTH           0x534

#define PCIE_MAC_REG_MAC_REG_PRESET2                 0x208
#define PCIE_MAC_PRESET2_FFE_CONFIG                  0x51700 /* FFE config (0,23,5) */

/********************************************************************************************/
/*                   PCIE DL Reg                                                            */
/********************************************************************************************/
#define PCIE_DL_REG_ACK_LATENCY_CYCLE_G1_REG 0x0C  /* ACK_LATENCY_CYCLE_G1 */
#define PCIE_DL_REG_ACK_LATENCY_CYCLE_G2_REG 0x10  /* ACK_LATENCY_CYCLE_G2 */
#define TX_FC_UPDATE_P_CYCLE_G1                      0x30
#define TX_FC_UPDATE_P_CYCLE_G2                      0x34
#define TX_FC_UPDATE_P_CYCLE_G3                      0x38
#define TX_FC_UPDATE_P_CYCLE_G4                      0x3C
#define PCIE_DL_REG_G3X4_DL_INT_STATUS_REG           0x88  /* DL_INT_STATUS */
#define PCIE_DL_REG_INIT_FC_SEND_EN_REG      0xDC  /* init fc send enable */
#define PCIE_DL_REG_DFX_SEND_EN_REG          0xE8  /* tx send enable */
#define TX_FC_UPDATE_NP_CYCLE_G1                     0x128
#define TX_FC_UPDATE_NP_CYCLE_G2                     0x12C
#define TX_FC_UPDATE_NP_CYCLE_G3                     0x130
#define TX_FC_UPDATE_NP_CYCLE_G4                     0x134
#define TX_FC_UPDATE_CPL_CYCLE_G1                    0x138
#define TX_FC_UPDATE_CPL_CYCLE_G2                    0x13C
#define TX_FC_UPDATE_CPL_CYCLE_G3                    0x140
#define TX_FC_UPDATE_CPL_CYCLE_G4                    0x144

#define PCIE_DL_UP_INT_STATUS_OFFSET                 18U   /* DL_INT_STATUS.dl_up_int_status bit[18] */
#define PCIE_DL_LINK_UP_WAIT_TIME                    10    /* 10ms */
#define PCIE_DL_LINK_UP_WAIT_LIMIT                   10    /* total 100ms */
#define PCIE_DL_LINK_UP_WAIT_MAX                     50    /* total 500ms */

/********************************************************************************************/
/*                   PCIE TL Reg                                                            */
/********************************************************************************************/
#define PCIE_TL_REG_TL_TX_CTRL_REG                 0x0    /* Transaction Layer source arbiter control */
#define PCIE_TL_INT_STATUS0                        0x056c
#define PCIE_TL_SYSTEM_ERR_OVERRID_CTRL_REG        0x4e4
#define PCIE_TL_REG_TL_TX_DFX_CTRL_REG             0xA00  /* TL_TX_DFX_CTRL */
#define PCIE_TL_REG_TL_RX_POSTED_CREDIT_REG        0xB1C  /* TL RX CREDIT POSTED TLP INITIAL SIZE */
#define PCIE_TL_REG_TL_RX_NON_POSTED_CREDIT_REG    0xB20  /* TL RX CREDIT NON_POSTED TLP INITIAL SIZE */
#define PCIE_TL_REG_TL_RX_CPL_CREDIT_REG           0xB24  /* TL RX CREDIT CPL TLP INITIAL SIZE */
#define PCIE_TL_REG_TL_RX_CDT_INI_UP_REG           0xB28  /* TL RX CREDIT reconfigure enable */
#define PCIE_TL_REG_TL_RX_POSTED_CREDIT_DF_REG     0xB88  /* TL RX CREDIT POSTED TLP INITIAL SIZE */
#define PCIE_TL_REG_TL_RX_NON_POSTED_CREDIT_DF_REG 0xB8C  /* TL RX CREDIT NON_POSTED TLP INITIAL SIZE */
#define PCIE_TL_REG_TL_RX_CPL_CREDIT_DF_REG        0xB90  /* TL RX CREDIT CPL TLP INITIAL SIZE */
#define PCIE_TL_REG_TL_RX_CDT_INI_UP_DF_REG        0xB94  /* TL RX CREDIT reconfigure enable */

// ************ TL_CORE_PF_REG****************//
#define TL_CFG_PF_FUNC_SEL        0x00
#define PFN_BAR0_MASK             0x10
#define PFN_BAR1_MASK             0x14
#define PFN_BAR2_MASK             0x18
#define PFN_BAR3_MASK             0x1C
#define PFN_BAR4_MASK             0x20
#define PFN_BAR5_MASK             0x24
#define PFn_BAR_ENABLE            0x2C

/********************************************************************************************/
/*                   PCIE AP_GLOBAL_REG                                                     */
/********************************************************************************************/
#define PCIE_CE_ENA               0x0008
#define PCIE_UNF_ENA              0x0010
#define PCIE_UF_ENA               0x0018

#define PCIE_MSI_MASK             0x00F4
#define PCIE_MSI_STATUS           0x00F8
#define PORT_INTX_ASSERT_MASK     0x01B0
#define PORT_INTX_DEASSERT_MASK   0x01B4

#define PCIE_AP_NI_ENA            0x0100
#define PCIE_AP_CE_ENA            0x0104
#define PCIE_AP_UNF_ENA           0x0108
#define PCIE_AP_UF_ENA            0x010c
#define PCIE_CORE_NI_ENA          0x0160
#define PCIE_CORE_CE_ENA          0x0164
#define PCIE_CORE_UNF_ENA         0x0168
#define PCIE_CORE_UF_ENA          0x016c

#define AP_PORT_EN_REG            0x0800
#define AP_APB_SYN_RST            0x0810
#define AP_AXI_SYN_RST            0x0814
#define AP_CFGSPACE_RST           0x0820
#define AP_CAP_TL_REG_RST         0x0828
#define AP_IDLE                   0x0C08
#define AP_PROT0_EN               BIT(0)
#define AP_IDLE_STATE             BIT(0)
/********************************************************************************************/
/*                   PCIE AP_IOB_RX_COM_REG Reg                                             */
/********************************************************************************************/
#define IOB_RX_AML_AXUSER_CTRL2   0x1AA4
#define IOB_RX_AML_SNOOP          0x1AAC
#define IOB_RX_MSI_INT_CTRL       0x1040
#define IOB_RX_MSI_INT_ADDR_HIGH  0x1044
#define IOB_RX_MSI_INT_ADDR_LOW   0x1048

#define IOB_RX_MSI_INT_PATH       BIT(1)
#define IOB_RX_MSI_INT_ENABLE     BIT(0)
#define IOB_RX_AML_SO_WR_EN       BIT(31)          

/********************************************************************************************/
/*                   PCIE AP_IOB_TX_REG Reg                                                 */
/********************************************************************************************/
#define IOB_TX_ECAM_CONTROL0      0x600
#define IOB_TX_ECAM_CONTROL1      0x604
#define IOB_ECAM_BASE_ADDR_L      0x608
#define IOB_ECAM_BASE_ADDR_H      0x60C
#define IOB_TX_AXIS_CONTROL1      0xC04

#define IOB_TXATU_CONTROL_0(idx)    ((idx * 0x20) + 0x0)
#define IOB_TXATU_CONTROL_2(idx)    ((idx * 0x20) + 0x8)
#define IOB_TXATU_REGION_SIZE(idx)  ((idx * 0x20) + 0xc)
#define IOB_TXATU_BASE_ADDR_L(idx)  ((idx * 0x20) + 0x10)
#define IOB_TXATU_BASE_ADDR_H(idx)  ((idx * 0x20) + 0x14)
#define IOB_TXATU_TAR_ADDR_L(idx)   ((idx * 0x20) + 0x18)
#define IOB_TXATU_TAR_ADDR_H(idx)   ((idx * 0x20) + 0x1C)

#define ECAM_ENABLE     BIT(4)

/********************************************************************************************/
/*                          PCIE PCS Reg                                                    */
/********************************************************************************************/
#define PCS_LANE_REG_BASE               0x1000
#define PCS_POWER_CHANGE_1US            0x004
#define PCS_TXE_DLY_NUM_MASK            0xF0FFFFFF
#define PCS_LANE_OFFSET                 0x80
#define LANE_INTR_STATUS(n)             (0x4c + (0x80 * n))
#define LANE_EBUF_PARA(n)               (0x50 + (0x80 * n))
#define PCS_MSG_PIN_EN(n)               (0x800 + (0x80 * n))
#define PCS_MISC_CTRL_PARA_0(n)         (0x80C + (0x80 * n))

#define CFG_TXELECIDLE_DLY_NUM(x)       (((x) & 0xf) << 24)
/* PCS_MISC_CTRL_PARA_0寄存器的BIT11字段定义 */
#define CFG_G3_HIGH_TXIDLE_DELAY_EN     BIT(11)

#define PCIE_MAC_WAIT_LINK_NUM_TIMER_ADDR         0xCC
#define PCIE_WAIT_LINK_NUM_TIMER_DP_MASK          0x3FF
#define PCIE_MAC_WAIT_LANE_NUM_TIMER_ADDR         0x2C4
#define PCIE_CFG_WAIT_LANE_NUM_TIMER_DP_MASK      0x3FF
#define PCIE_MAC_CDC_DPTX_FIFO_THRES_ADDR         0x0704
#define PCIE_MAC_CDC_DPTX_FIFO_THRES_MASK         0x1F000000
#define PCIE_MAC_REG_USE_FIX_CORE_CLK_EN_ADDR     0x04EC
#define PCIE_REG_CORE_CLK_FREQUENCY_BOUND_MASK    0x1F00
#define PCIE_REG_USE_FIX_CORE_CLK_EN_MASK         0x1
#define PCIE_MAC_ENTER_LPBK_DISABLE_ADDR          0x02EC
#define PCIE_MAC_LTSSM_CRTL_INFER_ELECIDLE_ADDR   (0x02D8)
#define PCIE_REG_STAND_BY_DISABLE_MASK            0xF00
#define PCIE_MAC_RCV_EIOS_TO_ELEIDLE_DLY_ADDR     (0x57C)
#define PCIE_MAC_RCV_EIOS_TO_ELEIDLE_VALUE_MASK   0xFF
#define PCIE_MAC_REG_PIPE_MODE_SEL_MASK           0xFF
#define PCIE_MAC_REQ_EIOS_TO_ELEIDLE_DELAY_ADDR   (0x00)
#define PCIE_REG_SYMBOL_UNLOCK_COUNTER_VALUE_MASK 0xFF00
#define PCIE_MAC_POWERDOWN_VALUE_ADDR             (0x528)
#define PCIE_REG_MAC_POWERDOWN_VALUE_P2_MASK      0xF00000
#define PCIE_TL_CFGSPACE_SEL_ADDR                 (0x0004)
#define PCIE_TL_CFGSPACE_SEL_MASK                 0xFFFFFFFF
#define PCIE_TL_PF_VF_CFGSPACE_SEL_ADDR           (0x0008)
#define PCIE_TL_PF_VF_CFGSPACE_SEL_MASK           0xFFFFFFFF
#define PCIE_LINK_CAPBILITY_ADDR                  0x004C
#define PCIE_MAX_LINK_SPEED_MASK                  0xF
#define PCIE_SLOT_CTRL_STATUS_ADDR                (0x0058)
#define PCIE_PWR_INDICATOR_CTRL_MASK              0x300
#define PCIE_ATT_INDICATOR_CTRL_MASK              0xC0
#define PCIE_ROOT_CTRL_STATUS_ADDR                (0x005C)
#define PCIE_CRS_SW_VISIBILITY_MASK               0x10000
#define PCIE_PFN_TLRX_ERR_FILT_ADDR               (0x0070)
#define PCIE_TL_RX_ATS_EN_MASK                    0x1

/* Define the union U_LINK_CAPBILITY */
typedef union {
    /* Define the struct bits */
    struct {
        u32 max_link_speed : 4;          /* [3..0]  */
        u32 max_link_width : 6;          /* [9..4]  */
        u32 aspm_sup : 2;                /* [11..10]  */
        u32 l0_exit_lat : 3;             /* [14..12]  */
        u32 l1_exit_lat : 3;             /* [17..15]  */
        u32 clock_pm : 1;                /* [18]  */
        u32 surprise_dn_err_rpt_cap : 1; /* [19]  */
        u32 dl_link_act_rpt_cap : 1;     /* [20]  */
        u32 link_band_notice_cap : 1;    /* [21]  */
        u32 aspm_opt_compliance : 1;     /* [22]  */
        u32 reserved_0 : 1;              /* [23]  */
        u32 port_num : 8;                /* [31..24]  */
    } bits;

    /* Define an unsigned member */
    u32 val;
} u_link_capbility;

typedef union {
    /* Define the struct bits */
    struct {
        u32 target_link_speed : 4;             /* [3..0]  */
        u32 enter_compliance : 1;              /* [4]  */
        u32 hw_auto_speed_dis : 1;             /* [5]  */
        u32 selectable_de_emphasis : 1;        /* [6]  */
        u32 transmit_margin : 3;               /* [9..7]  */
        u32 enter_mod_compliance : 1;          /* [10]  */
        u32 compliance_sos : 1;                /* [11]  */
        u32 compliance_preset_deemp : 4;       /* [15..12]  */
        u32 cur_deemp_level : 1;               /* [16]  */
        u32 eq_8g_complete : 1;                /* [17]  */
        u32 eq_8g_phase1_success : 1;          /* [18]  */
        u32 eq_8g_phase2_success : 1;          /* [19]  */
        u32 eq_8g_phase3_success : 1;          /* [20]  */
        u32 link_8g_eq_req : 1;                /* [21]  */
        u32 retimer_presence_detect : 1;       /* [22]  */
        u32 retimer2_presence_detect : 1;      /* [23]  */
        u32 crosslink_resolution : 2;          /* [25..24]  */
        u32 reserved_0 : 2;                    /* [27..26]  */
        u32 downstream_component_presence : 3; /* [30..28]  */
        u32 drs_msg_recved : 1;                /* [31]  */
    } bits;
    /* Define an unsigned member */
    u32 val;
} u_link_ctrl_status2;

/* Define the union U_MAC_REG_ADJ_HILINK_MODE_EN */
typedef union {
    /* Define the struct bits */
    struct {
        u32 reg_8g_hilink_mode_en : 6;                   /* [5..0]  */
        u32 gen3_eq_rcv_lock_af_phase13_ctle_apt_en : 1; /* [6]  */
        u32 rcv_speed_pull_up_rx_preset_en : 4;          /* [10..7]  */
        u32 gen3_eq_phase23_ctle_apt_en : 1;             /* [11]  */
        u32 rcv_lock_hold_rate : 4;                      /* [15..12]  */
        u32 reg_switch_eq_mode_mask : 1;                 /* [16]  */
        u32 gen4_eq_rcv_lock_af_phase13_ctle_apt_en : 1; /* [17]  */
        u32 gen4_eq_phase23_ctle_apt_en : 1;             /* [18]  */
        u32 gen3_eq_phase01_ctle_apt_en : 1;             /* [19]  */
        u32 gen4_eq_phase01_ctle_apt_en : 1;             /* [20]  */
        u32 gen3_eq_phase23_ffe_ctle_adj_en : 1;         /* [21]  */
        u32 gen4_eq_phase23_ffe_ctle_adj_en : 1;         /* [22]  */
        u32 reserved_0 : 1;                              /* [23]  */
        u32 reg_16g_hilink_mode_en : 6;                  /* [29..24]  */
        u32 reg_16g_ds_use_rx_preset_en : 1;             /* [30]  */
        u32 reserved_1 : 1;                              /* [31]  */
    } bits;
    /* Define an unsigned member */
    u32 val;
} u_mac_reg_adj_hilink_mode_en;

/* Define the union U_MAC_REG_EQ_FIX_LP_TX_PRESET */
typedef union {
    /* Define the struct bits */
    struct {
        u32 reg_8g_eq_fix_lp_tx_preset : 4;  /* [3..0]  */
        u32 reg_16g_eq_fix_lp_tx_preset : 4; /* [7..4]  */
        u32 reserved_0 : 24;                 /* [31..8] */
    } bits;

    /* Define an unsigned member */
    u32 val;
} u_mac_reg_eq_fix_lp_tx_preset;

typedef union {
    struct {
        u32 gen4_lane0_dp_tx_preset : 4;        /* [3..0] */
        u32 gen4_lane0_up_tx_preset : 4;        /* [7..4] */
        u32 gen4_lane1_dp_tx_preset : 4;        /* [11..8] */
        u32 gen4_lane1_up_tx_preset : 4;        /* [15..12] */
        u32 gen4_lane2_dp_tx_preset : 4;        /* [19..16 */
        u32 gen4_lane2_up_tx_preset : 4;        /* [23..20] */
        u32 gen4_lane3_dp_tx_preset : 4;        /* [27..24] */
        u32 gen4_lane3_up_tx_preset : 4;        /* [31..28] */
    } bits;
    u32 val;
} u_gen4_phy_cap_reg20;
 
typedef union {
    struct {
        u32 sec_pcie_8g_ln0_dp_tx_preset : 4;    /* [3..0] */
        u32 sec_pcie_8g_ln0_dp_rx_preset : 3;    /* [6..4] */
        u32 reserved0 : 1;                       /* [7] */
        u32 sec_pcie_8g_ln0_up_tx_preset : 4;    /* [11..8] */
        u32 sec_pcie_8g_ln0_up_rx_preset : 3;    /* [14..12] */
        u32 reserved1 : 1;                       /* [15] */
        u32 sec_pcie_8g_ln1_dp_tx_preset : 4;    /* [19..16 */
        u32 sec_pcie_8g_ln1_dp_rx_preset : 3;    /* [22..20] */
        u32 reserved2 : 1;                       /* [23] */
        u32 sec_pcie_8g_ln1_up_tx_preset : 4;    /* [27..24] */
        u32 sec_pcie_8g_ln1_up_rx_preset : 3;    /* [30..28] */
        u32 reserved3 : 1;                       /* [31] */
    } bits;
    u32 val;
} u_link_ctr3_reg01;

/* Define the union U_MAC_FRAMING_ERR_CTRL */
typedef union {
    /* Define the struct bits */
    struct {
        u32 reg_framing_err_retrain_en : 1; /* [0]  */
        u32 reg_framing_err_rpt_en : 1;     /* [1]  */
        u32 reserved_0 : 6;                 /* [7..2]   */
        u32 reg_framing_mask : 8;           /* [15..8]  */
        u32 resvered : 16;                  /* [31..16] */
    } bits;
    /* Define an unsigned member */
    u32 val;
} u_mac_framing_err_ctrl;

typedef union {
    /* Define the struct bits */
    struct {
        u32 disable_enter_loopback : 3;     /* [2..0]  */
        u32 disable_enter_disable : 3;      /* [5..3]  */
        u32 disable_enter_hotreset : 1;     /* [6]  */
        u32 auto_speed_disable_mask : 1;    /* [7]  */
        u32 first_auto_speed_change_en : 1; /* [8]  */
        u32 auto_speed_change_en : 1;       /* [9]  */
        u32 disable_enter_compliance : 1;   /* [10]  */
        u32 gen3_low_latency_mode : 1;      /* [11]  */
        u32 reg_disable_ctrl_skp : 1;       /* [12]  */
        u32 reg_new_gen4_eieos_en : 1;      /* [13]  */
        u32 disable_scramber_disable : 1;   /* [14]  */

        u32 reg_new_esm_20g_25g_eieos_en : 1;           /* [15]  */
        u32 reg_pipe_data_width_sel : 8;                /* [23..16]  */
        u32 reg_core_clk_frequency : 4;                 /* [27..24]  */
        u32 reg_txdata_valid_mode : 1;                  /* [ 28]  */
        u32 reg_new_gen5_eieos_en : 1;                  /* [ 29]  */
        u32 reg_modify_ts_disable : 1;                  /* [ 30]  */
        u32 reg_req_bypass_disable_assert : 1;          /* [ 31]  */
    } bits;
    /* Define an unsigned member */
    u32 val;
} u_mac_enter_lpbk_disable;

typedef union {
    /* Define the struct bits */
    struct {
        u32 reg_eq_phase2_timeout_val : 8;     /* [7..0]  */
        u32 reg_eq_phase3_timeout_val : 8;      /* [15..8]  */
        u32 reserved : 16;     /* [31..16]  */
    } bits;
    /* Define an unsigned member */
    u32 val;
} u_mac_eq_phase23_timeout_val;

#endif
