// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * dfx interface header files
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef _DFX_USR_API_H_
#define _DFX_USR_API_H_

#include "comm/dfx_usr_common_api.h"

/* 新版本特有定义 */
#define DEV_DFX_NAME  "/dev/dfx_core"

/* 新版本特有命令 */
#define DFX_CMD_GET_PCIE0_STATUS            _IOR(DFX_IOC_MAGIC, 5, int)
#define DFX_CMD_GET_PCIE1_STATUS            _IOR(DFX_IOC_MAGIC, 6, int)
#define DFX_CMD_GET_PCIE0_TRACE             _IOR(DFX_IOC_MAGIC, 7, int)
#define DFX_CMD_GET_PCIE1_TRACE             _IOR(DFX_IOC_MAGIC, 8, int)
#define DFX_CMD_GET_GMAC_DFX_INFO           _IOR(DFX_IOC_MAGIC, 16, int)
#define DFX_CMD_DUMP                        _IOR(DFX_IOC_MAGIC, 28, int)
#define DFX_CMD_GET_PCIE0_RAS               _IOR(DFX_IOC_MAGIC, 29, int)
#define DFX_CMD_GET_PCIE1_RAS               _IOR(DFX_IOC_MAGIC, 30, int)

#define MAX_PCIE_PF_NUM      12

typedef struct {
    u32 pcie0_rst_cnt       : 16;
    u32 pcie1_rst_cnt       : 16;
    u32 bmc_unsec_rst_cnt   : 16;
    u32 bmc_rst_cnt         : 16;
    u32 host0_rst_cnt       : 16;
    u32 host1_rst_cnt       : 16;
    u32 chip_rst_cnt        : 16;
    u32 pcie0_rst_sts       : 1;
    u32 pcie1_rst_sts       : 1;
    u32 bmc_unsec_rst_sts   : 1;
    u32 bmc_rst_sts         : 1;
    u32 host0_rst_sts       : 1;
    u32 host1_rst_sts       : 1;
    u32 chip_rst_sts        : 1;
    u32 rsv                 : 9;
} dfx_rst_info_s;

typedef struct {
    unsigned int gsds_id;
    union {
        unsigned int value;
        struct {
            unsigned int tx0_state              : 1;
            unsigned int tx0_detect_rx_result   : 1;
            unsigned int tx0_detect_rx_ack      : 1;
            unsigned int tx0_cm_state           : 1;
            unsigned int rx0_pll_state          : 1;
            unsigned int mpll_state             : 1;
            unsigned int rx_valid               : 1;
            unsigned int rx_los                 : 1;
            unsigned int reserved               : 24;
        } reg;
    } serdes;
} DFX_GMAC_SERDES_LOCK_U;

typedef struct {
    unsigned int id;
    unsigned int rx_fcs_errors;
    unsigned int rx_data_err;
    unsigned int rx_short_err_cnt;
    unsigned int tx_excessive_length_drop;
    unsigned int tx_underrun;
    unsigned int tx_crc_error;
} dfx_gmac_err_count_s;

typedef struct {
    unsigned int id;
    union {
        unsigned int value;
        struct {
            unsigned int short_runts_thr    : 5;
            unsigned int reserved           : 27;
        } reg;
    } short_runts_thr;
} dfx_gmac_short_runts_thr_s;

typedef struct  {
    unsigned int id;
    union {
        unsigned int value;
        struct {
            unsigned int max_frm_size   : 16;
            unsigned int reserved       : 16;
        } reg;
    } max_frm_size_u;
} dfx_gmac_max_frm_size_s;

typedef struct  { /* GMAC DFX信息 */
    unsigned int id;
    union {
        unsigned int value;
        struct {
            unsigned int an_neg_state   : 22;
            unsigned int reserved       : 10;
        } reg;
    } an_neg_state_u;
    unsigned int rx_fw_ctrl_frame_cnt;
    unsigned int tx_fw_ctrl_frame_cnt;
    union {
        unsigned int value;
        struct {
            unsigned int cf_tx_cfg_num  : 9;
            unsigned int reserved       : 7;
            unsigned int cf_rx_cfg_num  : 9;
            unsigned int reserved1      : 7;
        } reg;
    } cf_cff_data_num_u;
} dfx_gmac_dfx_info_s;

typedef union  { /* DDR ECC功能检测 */
    struct {
        unsigned int reserved0               : 1;
        unsigned int reserved1               : 1;
        unsigned int icfg_iecc_clkon         : 1;
        unsigned int icfg_pclkon             : 1;
        unsigned int ds_en                   : 1;
        unsigned int iecc_bypass_en          : 1;
        unsigned int poison_en               : 1;
        unsigned int iecc_buf_init           : 1;
        unsigned int iecc_buf_init_done      : 1;
        unsigned int icfg_clk_switch         : 1;
        unsigned int icfg_flush_req          : 1;
        unsigned int flush_done              : 1;
        unsigned int iecc_pri                : 3;
        unsigned int iecc_mid                : 16;
        unsigned int reserved2               : 1;
    } bits;

    unsigned int val;
} dfx_ddr_ecc_enable_u;

typedef struct {
    unsigned int single_ecc_count;
    unsigned int multi_ecc_count;
} dfx_ddr_ecc_err_count_s;

typedef struct {
    unsigned int usb_id;
    union {
        unsigned int value;
        struct {
            unsigned int connectedspd   : 3;
            unsigned int soffn          : 14;
            unsigned int rxfifoempty    : 1;
            unsigned int usblnkst       : 4;
            unsigned int devctrlhlt     : 1;
            unsigned int coreidle       : 1;
            unsigned int sss            : 1;
            unsigned int rss            : 1;
            unsigned int reserved0      : 2;
            unsigned int sre            : 1;
            unsigned int dcnrd          : 1;
            unsigned int reserved1      : 2;
        } reg;
    } dsts;
} DFX_USB_DSTS_S;

typedef struct {
    unsigned int usb_id;
    unsigned int port_id;
    union {
        unsigned int value;
        struct {
            unsigned int ccs        : 1;
            unsigned int ped        : 1;
            unsigned int reserved0  : 1;
            unsigned int oca        : 1;
            unsigned int pr         : 1;
            unsigned int pls        : 4;
            unsigned int pp         : 1;
            unsigned int port_speed : 4;
            unsigned int pic        : 2;
            unsigned int lws        : 1;
            unsigned int csc        : 1;
            unsigned int pec        : 1;
            unsigned int wrc        : 1;
            unsigned int occ        : 1;
            unsigned int prc        : 1;
            unsigned int plc        : 1;
            unsigned int cec        : 1;
            unsigned int cas        : 1;
            unsigned int wce        : 1;
            unsigned int wde        : 1;
            unsigned int woe        : 1;
            unsigned int reserved1  : 2;
            unsigned int dr         : 1;
            unsigned int wpr        : 1;
        } reg;
    } portsc;
} DFX_USB_XHCI_PORTSC_S, DFX_USB_HOST_PORTSC_S;

typedef union { /* Video signal loss detection */
    u32 value;
    struct {
#ifdef CONFIG_CPU_BIG_ENDIAN
        unsigned int unused1            : 30;
        unsigned int envc_vsync_lost    : 1;
        unsigned int unused0            : 1;
#else
        unsigned int unused0            : 1;
        unsigned int envc_vsync_lost    : 1;
        unsigned int unused1            : 30;
#endif
    } reg;
} DFX_VCE_ENVC_FRM_ERR_TYPE;

typedef union { /* PCIe status detection */
    u32 value;
    struct {
#ifdef CONFIG_CPU_BIG_ENDIAN
        unsigned int reserved           : 26;
        unsigned int xmlh_ltssm_state   : 6;
#else
        unsigned int xmlh_ltssm_state   : 6;
        unsigned int reserved           : 26;
#endif
    } reg;
} DFX_PCIE_LINK_STAT;

typedef union { /* PCIe serdes status detection */
    u32 value;
    struct {
#ifdef CONFIG_CPU_BIG_ENDIAN
        unsigned int phy_mac_rxdata     : 16;
        unsigned int phy_mac_rxdatak    : 2;
        unsigned int phy_mac_rxvalid    : 1;
        unsigned int phy_mac_phystatus  : 1;
        unsigned int phy_mac_rxelecidle : 1;
        unsigned int phy_mac_rxstatus   : 3;
        unsigned int reserved           : 8;
#else
        unsigned int reserved           : 8;
        unsigned int phy_mac_rxstatus   : 3;
        unsigned int phy_mac_rxelecidle : 1;
        unsigned int phy_mac_phystatus  : 1;
        unsigned int phy_mac_rxvalid    : 1;
        unsigned int phy_mac_rxdatak    : 2;
        unsigned int phy_mac_rxdata     : 16;
#endif
    } reg;
} DFX_PCIE_SERDES_STAT;

typedef union {
    struct {
        u32 mac_cur_link_width          : 6;
        u32 reserved                    : 2;
        u32 mac_cur_link_speed          : 4;
        u32 rxl0s_st                    : 2;
        u32 rx_eval_st                  : 2;
        u32 mac_link_up                 : 1;
        u32 is_upstream_port_ltssm      : 1;
        u32 mac_descramble_disable      : 1;
        u32 lane_reverse                : 1;
        u32 req_ending_txdata_en        : 1;
        u32 mac_descramble_disable_os   : 1;
        u32 cxl_linkup_abnormal         : 1;
        u32 reserved1                   : 1;
        u32 mac_ltssm_st                : 6;
        u32 rx_deskew_st                : 2;
    } reg;

    u32 value;
} dfx_pcie_mac_link_status_u;

typedef struct {
    u32 pcihdr_cmdsts;
    u32 device_ctrl_status;
} dfx_pcie_ras_reg_s;

#endif
