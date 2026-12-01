// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description   : this file is the common external head of API functions.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef HILINK_API_EXT_H
#define HILINK_API_EXT_H

#define SDK_ENABLE_HILINK_INIT 1
#define SDK_ENABLE_REG_READ_BY_ADDR 1
#define SDK_ENABLE_REG_WRITE_BY_ADDR 1
#define SDK_ENABLE_REG_READ_BY_NAME 1
#define SDK_ENABLE_REG_WRITE_BY_NAME 1
#define SDK_ENABLE_GET_DS_POWER_STATE 1
#define SDK_ENABLE_SET_DS_POWER_DOWN 1
#define SDK_ENABLE_SET_MACRO_POWER_DOWN 1
#define SDK_ENABLE_SET_PLL_POWER_DOWN 1
#define SDK_ENABLE_DATA_RATE_SWITCH 1
#define SDK_ENABLE_ADAPT_NORMAL 1
#define SDK_ENABLE_ADAPT_BY_STEP 1
#define SDK_ENABLE_ADAPT_TUNE 1
#define SDK_ENABLE_DUMP_REG 1
#define SDK_ENABLE_GET_MAIN_INFO_CFG 1
#define SDK_ENABLE_GET_VOLTAGE 1
#define SDK_ENABLE_CDR_CFG 1
#define SDK_ENABLE_PRBS 1
#define SDK_ENABLE_SSC 1
#define SDK_ENABLE_SET_SSC_PPM 1
#define SDK_ENABLE_LANE_RESET 1
#define SDK_ENABLE_MCU_RESET 1
#define SDK_ENABLE_LOOPBACK 1
#define SDK_ENABLE_GET_IMPEDANCE 1
#define SDK_ENABLE_GET_TX_CFG 1
#define SDK_ENABLE_SET_TX_CFG 1
#define SDK_ENABLE_SET_TX_SWING 1
#define SDK_ENABLE_GET_RX_CFG 1
#define SDK_ENABLE_SET_RX_CFG 1
#define SDK_ENABLE_FOUR_POINT_EYE_SCAN 1
#define SDK_ENABLE_FULL_EYE_SCAN 1
#define SDK_ENABLE_DPM_INFO 1
#define SDK_ENABLE_GET_PN 1
#define SDK_ENABLE_SET_PN 1
#define SDK_ENABLE_GET_BITORDER 1
#define SDK_ENABLE_SET_BITORDER 1
#define SDK_ENABLE_GET_ALOS_STATUS 1
#define SDK_ENABLE_GET_DS_SPINE_SEL 1
#define SDK_ENABLE_GET_ADAPT_LOG 1
#define SDK_ENABLE_GET_PCIE_LINK_LOG 1
#define SDK_ENABLE_RXTERM_FLOATING 1
#define SDK_ENABLE_GET_FW_VERSION 1
#define SDK_ENABLE_GET_DATA_RATE 1
#define SDK_ENABLE_CLOCK_ROUTE 1
#define SDK_ENABLE_IMPEDANCE 1
#define HILINK_FUNC_DEBUG_EN 1

/* @reserve: maximum number of macro used in a chip is defined in chip file */
/* @brief: Maximum number of cs or pll used in a macro */
#define HILINK_SERDES_MAX_CS_NUM       2
/* @brief: Maximum number of ds used in a macro */
#define HILINK_SERDES_MAX_DS_NUM       8
/* @brief: Maximum number of refclk used in a macro */
#define HILINK_SERDES_MAX_REFCLK_NUM   2

#define SERDES_MODULE_DEVNAME  "/dev/serdes"

#define SERDES_IOC_MAGIC 's'
#define SERDES_OUT_HEADER_SIZE 16
#define SERDES_OUT_BUF_SIZE 10240

/*
 * Hilink models supported by this SDK
 */
typedef enum {
    HILINK_SERDES_MODEL_H10 = 0,
    HILINK_SERDES_MODEL_H25,
    HILINK_SERDES_MODEL_END
} hilink_serdes_model_e;

typedef enum {
    PCIE_L0 = 0,
    PCIE_L0S = 1,
    PCIE_L1 = 2,
    PCIE_L2 = 3,
    PCIE_L1_CPM = 4,
    PCIE_L1_1 = 5,
    PCIE_L1_2 = 12,
} pcie_power_state_e;

typedef enum {
    USB_U0 = 0,
    USB_U1 = 1,
    USB_U2 = 2,
    USB_U3 = 3,
} usb_power_state_e;

typedef enum {
    DP_MISSION_MODE = 0,
    DP_USER_MODE_1,
    DP_USER_MODE_2,
    DP_USER_MODE_3,
} dp_power_state_e;

typedef enum {
    SERDES_DISABLE = 0,
    SERDES_ENABLE,
    SERDES_ENABLE_END
} serdes_enable_e;

typedef enum {
    SERDES_ASYNC = 0,
    SERDES_SYNC,
    SERDES_SYNC_END
} serdes_sync_e;

/*
 * Hilink used mode
 */
typedef enum {
    HILINK_USE_MODE_NORMAL = 0,
    H10_BMC_GE0,
    H10_BMC_GE1,
    H10_PCIE_GE0,
    H10_PCIE_GE1,
    H10_DP = 5,
    H10_BMC_USB3,
    H10_PCIE_USB3,
    H10_PCIE_SATA0,
    H10_PCIE_SATA1,
    H25_PCIE = 10,
    HILINK_USE_MODE_END
} hilink_use_mode_e;

/*
 * Hilink SSC Type
 */
typedef enum {
    HILINK_NO_SSC = 0,
    HILINK_SINGLE_SSC,
    HILINK_SSC_PPM_1000 = 9,
    HILINK_SSC_PPM_2000 = 10,
    HILINK_SSC_PPM_2300 = 11,
    HILINK_SSC_PPM_3000 = 12,
    HILINK_SSC_PPM_5000 = 13,
    HILINK_SSC_PPM_300 = 14,
    HILINK_SSC_PPM2_1000 = 17,
    HILINK_SSC_PPM2_2300 = 19,
    HILINK_SSC_TYPE_END
} hilink_ssc_type_e;

/*
 * Hilink PAM mode
 */
typedef enum {
    HILINK_PAM_MODE_NRZ = 0,
    HILINK_PAM_MODE_PAM2 = HILINK_PAM_MODE_NRZ,
    HILINK_PAM_MODE_PAM4 = 1,
    HILINK_PAM_MODE_PAM8,
    HILINK_PAM_MODE_END
} hilink_pam_mode_e;

/*
 * Hilink init type
 */
typedef enum {
    HILINK_INIT_MUX_STATIC_CFG = 0x1, /* 复用模式静态配置 */
    HILINK_INIT_POWER_PIN_CFG = 0x2,  /* PowerOn和PinInitial */
    HILINK_INIT_CLOCK_ROUTE_CFG = 0x4, /* 时钟路由配置, 当前仅H25 */
    HILINK_INIT_WITHOUT_POWER = 0x8, /* 除PMA上电和时钟路由配置外的其他初始化流程 */
    HILINK_INIT_NORMAL =
        HILINK_INIT_POWER_PIN_CFG | HILINK_INIT_CLOCK_ROUTE_CFG | HILINK_INIT_WITHOUT_POWER,
} hilink_init_type_e;


/*
┌─────────┬───────────┬───────────┬───────────┬───────────┐───────────┐───────────┐───────────┐───────────┐───────────┐
│         │     0     │     1     │     2     │     3     │     4     │     5     │     6     │     7     │     8     │
├─────────┼───────────┼───────────┼───────────┼───────────┤───────────┤───────────┤───────────┤───────────┤───────────┤
│ HILINK0 │    USB    │    GE     │    GE     │    GE     │    GE     │    USB    │    GE     │    USB    │    USB    │
├─────────┼───────────┼───────────┼───────────┼───────────┤───────────┤───────────┤───────────┤───────────┤───────────┤
│ HILINK1 │    SATA   │    SATA   │    SATA   │    SATA   │    SATA   │    GE     │    SATA   │    SATA   │    GE     │
├─────────┼───────────┼───────────┼───────────┼───────────┤───────────┤───────────┤───────────┤───────────┤───────────┤
│ HILINK2 │    SATA   │    SATA   │    GE     │    SATA   │    SATA   │    SATA   │    SATA   │    SATA   │    GE     │
├─────────┼───────────┼───────────┼───────────┼───────────┤───────────┤───────────┤───────────┤───────────┤───────────┤
│ HILINK3 │    GE     │    GE     │    GE     │    GE     │    GE     │    GE     │    GE     │    GE     │    GE     │
├─────────┼───────────┼───────────┼───────────┼───────────┤───────────┤───────────┤───────────┤───────────┤───────────┤
│ HILINK4 │    GE     │    GE     │    GE     │    GE     │    USB    │    GE     │    GE     │    GE     │    USB    │
├─────────┼───────────┼───────────┼───────────┼───────────┤───────────┤───────────┤───────────┤───────────┤───────────┤
│ HILINK5 │    DP     │    DP     │    DP     │    GE     │    GE     │    GE     │    GE     │    DP     │    DP     │
└─────────┴───────────┴───────────┴───────────┴───────────┘───────────┘───────────┘───────────┘───────────┘───────────┘
*/
typedef enum {
    H10_SAMPLE_TEST_00 = 0,
    H10_COMPUTING_SCENE_00,
    H10_COMPUTING_SCENE_01,
    H10_COMPUTING_SCENE_02,
    H10_STORAGE_SCENE_00,
    H10_STORAGE_SCENE_01,
    H10_TCE_SCENE_00,
    H10_TCE_SCENE_01,
    H10_CJB_SCENE_00,
    H10_INDUSTRY_CTRL_SCENE_00,
    H10_CUSTOM_SCENE_00,
    H10_CUSTOM_SCENE_01,
    H10_CUSTOM_SCENE_02,
    H10_CUSTOM_SCENE_03,
    H10_CUSTOM_SCENE_04,
    H10_APP_MODE_END
} hilink_app_mode_h10_e;

typedef enum {
    H25_PCIE_MODE_1X2 = 0,
    H25_PCIE_MODE_2X1,
    H25_PCIE_MODE_END,
} hilink_app_mode_h25_e;

/*
 * TX parameters
 * If the HiLink does not support a parameter, set this parameter to 0.
 */
typedef struct {
    s8 fir_pre3;      /* -16~15 */
    s8 fir_pre2;      /* -16~15 */
    s8 fir_pre1;      /* -30~30 */
    u8 fir_main;    /*   0~63 */
    s8 fir_post1;     /* -30~30 */
    s8 fir_post2;     /* -16~15 */
    u8 swing;       /* tx_drv_ampctrl */
    s8 hswing;
} hilink_tx_para_s;

/*
 * RX DFE(TAP) parameters
 * TAP1cen/TAP1EDG/TAP2~9/FTAP1~6
 */
#define HILINK_SERDES_RX_TAP_COUNT 24
typedef struct {
    s16 tap_value[HILINK_SERDES_RX_TAP_COUNT];
    u8 hilink_ip;
    u8 rsvd_0;
    u16 rsvd_1;
} hilink_serdes_rx_tap_s;

/*
 * RX CTLE parameters
 * The parameter type and length can be flexibly specified for different hilinks.
 */
#define HILINK_SERDES_RX_PARA_COUNT 18
typedef struct {
    u8 data[HILINK_SERDES_RX_PARA_COUNT];
    u8 hilink_ip;
    u8 rsvd;
} hilink_rx_para_s;

/*
 * Hilink Init Cfg
 * Masks can be used to compress init data.
 */
typedef struct {
    u8 init_type;                              /* init_type: value is specified by hilink_init_type_e */
    u8 use_mode;                               /* USE Mode: value is specified by hilink_use_mode_e. */
    u8 macro_id;                               /* macro id */
    u8 lane_mask;                              /* lane mask: e.g. 0x3 means lane0 and lane1 */
    u8 cs_rate_type[HILINK_SERDES_MAX_CS_NUM]; /* rate */
    u8 tx_use_cs_id;                           /* mask by lane, pll_id used by ds_TX: 0-PLL0 or 1-Pll1 */
    u8 rx_use_cs_id;                           /* mask by lane, pll_id used by ds_RX: 0-PLL0 or 1-Pll1 */
    u8 refclk_sel;                             /* refclk_id used by cs: 0-refclk0 or 1-refclk1 */
    u8 ssc_type;                               /* SSC Type: value is specified by hilink_ssc_type_e. */
    u8 slave_en;                               /* mask by lane, master/slave mode select:
                                                                0-master or 1-slave */
    u8 pam_mode;                               /* pam mode: value is specified by hilink_pam_mode_e */
    u8 tx_pn_en;                               /* mask by lane, pn of tx: 0-disable or 1-enable */
    u8 rx_pn_en;                               /* mask by lane, pn of rx: 0-disable or 1-enable */
    u8 tx_bitorder;                            /* mask by lane, bitorder of tx: 0-sequence or 1-reversed */
    u8 rx_bitorder;                            /* mask by lane, bitorder of rx: 0-sequence or 1-reversed */
    u8 rxtermfloating;                         /* mask by lane, coupling capacitor:
                                                                0-with or 1-without capacitor */
    u8 app_mode;                               /* chip application scenario:
                                                                value is specified by HILINK_SERDES_APPLICATION_E */
    u8 rsv;                                    /* reserved parameter: flexibly specified based on the
                                                                application scenario of the chip. */
    u8 clock_route_mode;
    hilink_tx_para_s tx_cfg;                   /* TX parameters: FFE/SWING etc. */
    hilink_rx_para_s rx_cfg;                   /* RX parameters: CTLE/DEF etc. */
} hilink_api_serdes_init_s;

/*
 * Reset type define
 */
typedef enum {
    SERDES_RESET = 0,
    SERDES_UNDO_RESET,
    SERDES_RESET_END
} serdes_reset_type_e;

/*
 * Serdes DS direction define
 */
typedef enum {
    SERDES_DIRECTION_TX = 0,   /* TX */
    SERDES_DIRECTION_RX,       /* RX */
    SERDES_DIRECTION_TX_RX,    /* TX&RX */
    SERDES_DIRECTION_END
} serdes_direction_e;

/*
 * Serdes power type define
 */
typedef enum {
    SERDES_POWER_DOWN = 0,           /* power down */
    SERDES_POWER_UP,                 /* power up */
    SERDES_POWER_DOWN_WITH_DSCLK,    /* power down wiclk */
    SERDES_POWER_UP_WITH_DSCLK,      /* power up wiclk */
    SERDES_POWER_DOWN_WITHOUT_DSCLK, /* power down woclk */
    SERDES_POWER_UP_WITHOUT_DSCLK,   /* power up woclk */
    SERDES_POWER_END
} serdes_power_type_e;

typedef enum {
    SERDES_ADC_SS = 0,
    SERDES_ADC_CS,
    SERDES_ADC_DS,
    SERDES_ADC_CS_HVCC,
    SERDES_ADC_CS_LVCC,
    SERDES_ADC_DS_HVCC,
    SERDES_ADC_DS_LVCC,
    SERDES_ADC_END
} serdes_adc_type_e;

typedef struct {
    u8 adc_type;   /* 0:ss voltage, 1:cs voltage, 2:ds voltage */
    u8 adc_freq;
    u8 use_vbg_as_ref; /* Use bandgap or HVCC as reference of ADC, 0: use HVCC, 1: use bandgap. */
    u8 decm_factor;
    u16 ref_vol;
    u8 avg_time;
    u8 return_type;
} hilink_adc_para_s;

typedef enum {
    SERDES_TX = 0,
    SERDES_RX,
    SERDES_DS,
    SERDES_MODULE_END
} serdes_module_e;

typedef struct  {
    u32 str_len;                     /* out_str lenth */
    u32 result_offset;
    u32 type;                        /* 0:data; 1:string */
    s32 ret_val;
    char out_str[SERDES_OUT_BUF_SIZE];    /* 10240: 预留10K */
} hilink_out_s;

#define CMD_ARRAY_BUF_SIZE   64
typedef struct {
    u32 chip_id      : 16;
    u32 macro_id     : 16;
    u32 start_sds_id : 16;
    u32 sds_num      : 16;
} hilink_cmd_general_s;

typedef struct {
    char *fw_data;
    u32 fw_len;
} hilink_fw_load_s;

typedef struct {
    hilink_cmd_general_s cmd_para;

    u32 cmd_type : 8;
    u32 sub_cmd  : 8;
    u32 rw       : 1;         /* 0: read, 1: write */
    u32 rsvd     : 15;

    u32 val;
    union {
        char field[CMD_ARRAY_BUF_SIZE];
        u32 addr;
        void *ex_param; /* Extended parameters */
    };
    hilink_fw_load_s fw_load;
} __attribute__((packed)) hilink_cmd_in_s;

typedef struct {
    u8 cmd;
    u8 sub_cmd;
    u8 param1;
    u8 param2;
} sec_msg_head_s;

typedef struct {
    sec_msg_head_s sec_cmd_head;
    hilink_cmd_in_s hilink_cmd;
} __attribute__((packed)) hilink_sec_cmd_in_s;

typedef struct {
    union {
        u8 cphsofst;
        u8 cdrphasegain;
    };
    union {
        u8 ephsofst;
        u8 cdrvcogain;
    };
    union {
        u8 cdrfreqgain;
        u8 phsgn;
    };
    union {
        u8 freqgn;       /* used by H30 & H32 */
        u8 cdrmode;      /* only used by H16 */
    };
    u32 hilink_ip;
} hilink_cdr_param_s;

typedef enum {
    SERDES_RXTERM_FLOATING_AC_MODE = 0,
    SERDES_RXTERM_FLOATING_DC_MODE,
    SERDES_RXTERM_FLOATING_END
} serdes_rxterm_floating_type_e;

typedef enum {
    SERDES_LOOPBACK_ALL_DISABLE = 0,        /* disable all loopback */
    SERDES_LOOPBACK_PARALLEL_TX_TO_RX,
    SERDES_LOOPBACK_PARALLEL_RX_TO_TX,
    SERDES_LOOPBACK_SERIAL_TX_TO_RX,        /* Compared with SERIAL_PREDRV_TX_TO_RX, this is performed after the DRV. */
    SERDES_LOOPBACK_SERIAL_RX_TO_TX,        /* not supported */
    SERDES_LOOPBACK_SERIAL_PREDRV_TX_TO_RX, /* Compared with SERIAL_TX_TO_RX, this is performed before the DRV. */
    SERDES_LOOPBACK_END
} serdes_loopback_type_e;

/* serdes PRBS type */
typedef enum {
    SERDES_PRBS_DISABLE = 0,
    SERDES_PRBS_PRBS7   = 1,         /* X^7+X^6+1 */
    SERDES_PRBS_PRBS9   = 2,         /* X^9+X^5+1 */
    SERDES_PRBS_PRBS10  = 3,         /* X^10+X^7+1 */
    SERDES_PRBS_PRBS11  = 4,         /* X^11+X^9+1 */
    SERDES_PRBS_PRBS15  = 5,         /* X^15+X^14+1 */
    SERDES_PRBS_PRBS20  = 6,         /* X^20+X^17+1 */
    SERDES_PRBS_PRBS23  = 7,         /* X^23+X^18+1 */
    SERDES_PRBS_PRBS31  = 8,         /* X^31+X^28+1 */
    SERDES_PRBS_PRBS58  = 9,         /* 仅H25 */
    SERDES_PRBS_PRBS63  = 10,        /* 仅H25 */
    SERDES_PRBS_SELF_DEFINE = 11,    /* RX SELF_DEFINE */
    SERDES_PRBS_END
} serdes_prbs_type_e;

/* serdes PRBS results */
typedef struct {
    u32 check_en;
    u32 check_type;
    u32 error_status;
    u32 error_cnt;
    u32 error_rate;    /* used by PAM4 only */
    u32 alos_status;         /* 0:not los, 1:los */
} serdes_prbs_status_s;

/* serdes prbs self-define data module */
#define PRBS_SELF_DEFINE_DATA_LENGTH 10
typedef struct {
    u16 data[PRBS_SELF_DEFINE_DATA_LENGTH]; /* H10: 80bits, H25: 128bits */
} hilink_prbs_self_define_data_s;

typedef struct {
    serdes_direction_e direction;
    serdes_prbs_type_e prbs_type;
    hilink_prbs_self_define_data_s *self_define_data; /* only used when set TX_PRBS as SELF_DEFINE */
                                                      /* otherwise should be set as NULL */
} serdes_prbs_set_s;

#define HILINK_SERDES_SSC_PARA_COUNT 6
typedef struct {
    u32 data[HILINK_SERDES_SSC_PARA_COUNT];
} hilink_ssc_para_s;

/**
 * serdes bitorder
 */
typedef enum {
    SERDES_BITORDER_LSB = 0,
    SERDES_BITORDER_MSB,
    SERDES_BITORDER_END
} serdes_bitorder_e;

typedef enum {
    HILINK_SERDES_REG_CS = 0,
    HILINK_SERDES_REG_DS,
    HILINK_SERDES_REG_CSDS,
    HILINK_SERDES_REG_RAM,
    HILINK_SUBCTRL_REG,
    HILINK_DUMP_TYPE_END
} hilink_dump_type_e;

typedef enum {
    HILINK_CTRL_MODE_REG = 0,
    HILINK_CTRL_MODE_PIN,
    HILINK_CTRL_MODE_END
} hilink_ctrl_mode_e;

typedef enum {
    SERDES_ADAPT_STEP_DS_SOFT_RESET = 0,
    SERDES_ADAPT_STEP_INIT,
    SERDES_ADAPT_STEP_CONT,
    SERDES_ADAPT_STEP_CTLE,
    SERDES_ADAPT_STEP_DFE,
    SERDES_ADAPT_FAST_SEARCH,
    SERDES_ADAPT_FAST_REFINE,
    SERDES_ADAPT_STEP_END
} serdes_adapt_step_e;

typedef enum {
    SERDES_COARSE_TUNE,
    SERDES_FINE_TUNE,
    SERDES_TUNE_END
} serdes_tune_type_e;

typedef struct {
    u32 tx_cs_sel        : 1;   /* [0] */
    u32 rx_cs_sel        : 1;   /* [1] */
    u32 tx_pn            : 1;   /* [2] */
    u32 rx_pn            : 1;   /* [3] */
    u32 tx_power         : 1;   /* [4] */
    u32 rx_power         : 1;   /* [5] */
    u32 refclk_sel       : 1;   /* [6] */
    u32 rsvd_0           : 9;   /* [7:15]  */
    u32 usemode          : 8;   /* [16:23] */
    u32 ssc_type         : 8;   /* [24:31] */
    u32 tx_data_rate_mhz;
    u32 rx_data_rate_mhz;
    u32 rsvd_1;
} hilink_brief_info_s;

typedef enum {
    EYE_SCAN_MODE_FIXED_POINT = 0,
    EYE_SCAN_MODE_ISI,
    EYE_SCAN_MODE_WIDTH,
    EYE_SCAN_MODE_HEIGHT
} hilink_eye_scan_mode_e;

typedef enum {
    EYE_PATH_Q_QB = 0x5,
    EYE_PATH_I_IB = 0xA,
    EYE_PATH_Q = 0x1,
    EYE_PATH_I = 0x2,
    EYE_PATH_QB = 0x4,
    EYE_PATH_IB = 0x8,
    EYE_PATH_COMPOSITE = 0xF
} hilink_eye_path_e;

typedef enum {
    EYE_BASIC = 0,
    EYE_TAP1,
    EYE_TAP2,
    EYE_TAP_END
} hilink_eye_type_e;

typedef enum {
    EYE_PATTERN_BIT0 = 0,
    EYE_PATTERN_BIT1,
    EYE_PATTERN_END
} hilink_eye_pattern_type_e;

typedef enum {
    EYE_PRE_TAP_INVALID = 0,
    EYE_PRE_TAP_BIT0,  /* 前 1bit 为 0 的眼图码型，且只做这一次眼图扫描 */
    EYE_PRE_TAP_BIT1,  /* 前 1bit 为 1 的眼图码型，且只做这一次眼图扫描 */
    EYE_PRE_TAP_BIT01, /* 分别做一次前 1bit 为 0 和前 1bit 为 1 的码型眼图扫描，获取两个眼图的重叠部分 */
    EYE_PRE_TAP_END
} hilink_eye_pre_tap_e;

typedef struct {
    hilink_eye_type_e eye_type;
    hilink_eye_pattern_type_e pattern_type;
    u8 path_update_en;
    hilink_eye_path_e path_type;
    hilink_eye_scan_mode_e scan_mode;
    s32 mphs_ofst;
    s32 mvol_ofst;
    u32 eye_win;
    s32 eye_thr;
    u32 eye_avg_num;
    hilink_eye_pre_tap_e pre_tap;
} hilink_eye_scan_cfg_s;

/*
 * four point eye
 */
typedef struct {
    s32 bottom;
    s32 top;
    s32 left;
    s32 right;
} hilink_4p_eye_result_s;

typedef enum {
    H25_DUAL_HOST,
    H25_SINGLE_HOST_REFCLK0,
    H25_SINGLE_HOST_REFCLK1,
    H25_CLOCK_ROUTE_END
} hilink_clock_route_e;

#endif