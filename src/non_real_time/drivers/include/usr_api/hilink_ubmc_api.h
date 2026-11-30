// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description   : this file is define the software init function of this SDK.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef HILINK_API_H
#define HILINK_API_H

#define SDK_ENABLE_HILINK_INIT 1
#define SDK_ENABLE_REG_READ_BY_ADDR 1
#define SDK_ENABLE_REG_WRITE_BY_ADDR 1
#define SDK_ENABLE_REG_READ_BY_NAME 1
#define SDK_ENABLE_REG_WRITE_BY_NAME 1
#define SDK_ENABLE_SET_DS_POWER_DOWN 1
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
#define SDK_ENABLE_IMPEDANCE 1
#define HILINK_FUNC_DEBUG_EN 1

/* @reserve: maximum number of macro used in a chip is defined in chip file */
/* @brief: Maximum number of cs or pll used in a macro */
#define HILINK_SERDES_MAX_CS_NUM       2
/* @brief: Maximum number of ds used in a macro */
#define HILINK_SERDES_MAX_DS_NUM       8
/* @brief: Maximum number of refclk used in a macro */
#define HILINK_SERDES_MAX_REFCLK_NUM   2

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
    HILINK_USE_MODE_PCIE = 1,
    HILINK_USE_MODE_SATA = 2,
    HILINK_USE_MODE_ETH = 3,
    HILINK_USE_MODE_DP = 4,
    HILINK_USE_MODE_USB = 5,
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
│ HILINK4 │    GE     │    GE     │    GE     │    GE     │    USB    │    GE     │    GE     │    GE     │    GE     │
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
    signed char fir_pre3;      /* -16~15 */
    signed char fir_pre2;      /* -16~15 */
    signed char fir_pre1;      /* -30~30 */
    unsigned char fir_main;    /*   0~63 */
    signed char fir_post1;     /* -30~30 */
    signed char fir_post2;     /* -16~15 */
    unsigned char swing;       /* tx_drv_ampctrl */
    signed char hswing;
} hilink_tx_para_s;

/*
 * RX DFE(TAP) parameters
 * TAP1cen/TAP1EDG/TAP2~9/FTAP1~6
 */
#define HILINK_SERDES_RX_TAP_COUNT 24
typedef struct {
    signed short tap_value[HILINK_SERDES_RX_TAP_COUNT];
    unsigned char hilink_ip;
    unsigned char rsvd_0;
    unsigned short rsvd_1;
} hilink_serdes_rx_tap_s;

/*
 * RX CTLE parameters
 * The parameter type and length can be flexibly specified for different hilinks.
 */
#define HILINK_SERDES_RX_PARA_COUNT 18
typedef struct {
    unsigned char data[HILINK_SERDES_RX_PARA_COUNT];
    unsigned char hilink_ip;
    unsigned char rsvd;
} hilink_rx_para_s;

/*
 * Hilink Init Cfg
 * Masks can be used to compress init data.
 */
typedef struct {
    unsigned char init_type;                              /* init_type: value is specified by hilink_init_type_e */
    unsigned char use_mode;                               /* USE Mode: value is specified by hilink_use_mode_e. */
    unsigned char macro_id;                               /* macro id */
    unsigned char lane_mask;                              /* lane mask: e.g. 0x3 means lane0 and lane1 */
    unsigned char cs_rate_type[HILINK_SERDES_MAX_CS_NUM]; /* rate */
    unsigned char tx_use_cs_id;                           /* mask by lane, pll_id used by ds_TX: 0-PLL0 or 1-Pll1 */
    unsigned char rx_use_cs_id;                           /* mask by lane, pll_id used by ds_RX: 0-PLL0 or 1-Pll1 */
    unsigned char refclk_sel;                             /* refclk_id used by cs: 0-refclk0 or 1-refclk1 */
    unsigned char ssc_type;                               /* SSC Type: value is specified by hilink_ssc_type_e. */
    unsigned char slave_en;                               /* mask by lane, master/slave mode select:
                                                                0-master or 1-slave */
    unsigned char pam_mode;                               /* pam mode: value is specified by hilink_pam_mode_e */
    unsigned char tx_pn_en;                               /* mask by lane, pn of tx: 0-disable or 1-enable */
    unsigned char rx_pn_en;                               /* mask by lane, pn of rx: 0-disable or 1-enable */
    unsigned char tx_bitorder;                            /* mask by lane, bitorder of tx: 0-sequence or 1-reversed */
    unsigned char rx_bitorder;                            /* mask by lane, bitorder of rx: 0-sequence or 1-reversed */
    unsigned char rxtermfloating;                         /* mask by lane, coupling capacitor:
                                                                0-with or 1-without capacitor */
    unsigned char app_mode;                               /* chip application scenario:
                                                                value is specified by hilink_app_mode_e */
    unsigned short rsv;                                   /* reserved parameter: flexibly specified based on the
                                                                application scenario of the chip. */
    hilink_tx_para_s tx_cfg;                              /* TX parameters: FFE/SWING etc. */
    hilink_rx_para_s rx_cfg;                              /* RX parameters: CTLE/DEF etc. */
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
    unsigned char adc_type;   /* 0:ss voltage, 1:cs voltage, 2:ds voltage */
    unsigned char adc_freq;
    unsigned char use_vbg_as_ref; /* Use bandgap or HVCC as reference of ADC, 0: use HVCC, 1: use bandgap. */
    unsigned char decm_factor;
    unsigned short ref_vol;
    unsigned char avg_time;
    unsigned char return_type;
} hilink_adc_para_s;

typedef enum {
    SERDES_TX = 0,
    SERDES_RX,
    SERDES_DS,
    SERDES_MODULE_END
} serdes_module_e;

typedef struct  {
    unsigned int str_len;                     /* out_str lenth */
    unsigned int result_offset;
    unsigned int type;                        /* 0:data; 1:string */
    unsigned int ret_val;
    char out_str[10240]; /* 10240: 预留10K */
} hilink_out_s;

#ifdef SDK_ENABLE_HILINK_INIT
/* Initialize hilink macro by macro, init_info_len can be specified as one or more
 *  macro. Clock routing must be configred before calling this function
 */
unsigned int chip_serdes_macro_init(unsigned int chip_id,
    const hilink_api_serdes_init_s *serdes_info, unsigned int serdes_info_len);

/* Initialize hilink by mode. Only supports the initialization of one macro. */
unsigned int chip_serdes_macro_init_by_mode(unsigned int chip_id, unsigned int macro_id,
    hilink_use_mode_e usemode);
#endif


#ifdef SDK_ENABLE_DATA_RATE_SWITCH
/*
* 1.Parameter speed is the enum of supported rates.
* 2.Support multi-lane parallel speed switching.
* 3.dstx_mask and dsrx_mask Indicates the lanes to be switched.
*   For example, to switch lane 0 and 1, set dstx_mask and dsrx_mask to 0x3.
* Note: if tx rx are not distinguished, the values of dstx_mask and dsrx_mask must be the same.
*/
unsigned int chip_serdes_datarate_switch(unsigned int chip_id, unsigned int macro_id,
    unsigned int dstx_mask, unsigned int dsrx_mask, unsigned int speed);
#endif

#ifdef SDK_ENABLE_GET_DS_POWER_STATE
/* get lane/lane TX/lane RX power state */
unsigned int chip_serdes_get_ds_power(unsigned int chip_id, unsigned int macro_id,
    unsigned int lane_id, serdes_module_e module, serdes_power_type_e *power_type);
#endif

#ifdef SDK_ENABLE_SET_DS_POWER_DOWN
/* set lane/lane TX/lane RX power down */
unsigned int chip_serdes_set_ds_powerdown(unsigned int chip_id, unsigned int macro_id,
    unsigned int lane_mask, serdes_module_e module);
#endif

#ifdef SDK_ENABLE_SET_MACRO_POWER_DOWN
unsigned int chip_serdes_set_macro_powerdown(unsigned int chip_id, unsigned int macro_id);
#endif

#ifdef SDK_ENABLE_LANE_RESET
unsigned int chip_serdes_lane_reset(unsigned int chip_id, unsigned int macro_id, unsigned int lane_mask);
#endif

#ifdef SDK_ENABLE_MCU_RESET
unsigned int chip_serdes_set_mcu_reset(unsigned int chip_id, unsigned int macro_id, serdes_reset_type_e reset_type);
#endif

#ifdef SDK_ENABLE_GET_TX_CFG
/* This interface provides the function of getting tx fir and swing. */
unsigned int chip_serdes_get_tx_cfg(unsigned int chip_id, unsigned int macro_id,
    unsigned int lane_id, hilink_tx_para_s *tx_cfg);
#endif

#ifdef SDK_ENABLE_SET_TX_CFG
/*
 * This interface only provides the function of setting tx fir,
 * to set tx swing, please use the chip_serdes_set_tx_swing API.
 */
unsigned int chip_serdes_set_tx_cfg(unsigned int chip_id, unsigned int macro_id,\
    unsigned int lane_id, hilink_tx_para_s *tx_cfg);
#endif

#ifdef SDK_ENABLE_SET_TX_SWING
unsigned int chip_serdes_set_tx_swing(unsigned int chip_id, unsigned int macro_id,
    unsigned int lane_id, unsigned int swing);
#endif

#ifdef SDK_ENABLE_GET_RX_CFG
/*
 * hilink_rx_para_s : RX CTLE parameters
 * The parameter type and length can be flexibly specified for different hilinks.
 */
unsigned int chip_serdes_get_rx_ctle(unsigned int chip_id, unsigned int macro_id,
    unsigned int lane_id, hilink_rx_para_s *rx_cfg);
unsigned int chip_serdes_get_rx_dfe(unsigned int chip_id, unsigned int macro_id,
    unsigned int lane_id, hilink_serdes_rx_tap_s *rx_cfg);
#endif

#ifdef SDK_ENABLE_SET_RX_CFG
/*
 * hilink_rx_para_s : RX CTLE parameters
 * The parameter type and length can be flexibly specified for different hilinks.
 */
unsigned int chip_serdes_set_rx_ctle(unsigned int chip_id, unsigned int macro_id,
    unsigned int lane_id, hilink_rx_para_s *rx_cfg);
unsigned int chip_serdes_set_rx_dfe(unsigned int chip_id, unsigned int macro_id,
    unsigned int lane_id, hilink_serdes_rx_tap_s *rx_cfg);
#endif

typedef struct {
    union {
        unsigned char cphsofst;
        unsigned char cdrphasegain;
    };
    union {
        unsigned char ephsofst;
        unsigned char cdrvcogain;
    };
    union {
        unsigned char cdrfreqgain;
        unsigned char phsgn;
    };
    union {
        unsigned char freqgn;       /* used by H30 & H32 */
        unsigned char cdrmode;      /* only used by H16 */
    };
    unsigned int hilink_ip;
} hilink_cdr_param_s;

#ifdef SDK_ENABLE_CDR_CFG

unsigned int chip_serdes_set_cdr_cfg(unsigned int chip_id, unsigned int macro_id,
    unsigned int lane_id, hilink_cdr_param_s *cdr_cfg);
unsigned int chip_serdes_get_cdr_cfg(unsigned int chip_id, unsigned int macro_id,
    unsigned int lane_id, hilink_cdr_param_s *cdr_cfg);
#endif

#ifdef SDK_ENABLE_GET_VOLTAGE
/*
 * pst_adc_para->adc_type : H32 doesn't support SERDES_ADC_DS_LVCC, adc_value will be returned as 0 when get it.
 */
unsigned int chip_serdes_get_adc(unsigned int chip_id, unsigned int macro_id,
    unsigned int lane_id, hilink_adc_para_s *pst_adc_para, unsigned int *adc_value);
#endif

typedef enum {
    SERDES_RXTERM_FLOATING_AC_MODE = 0,
    SERDES_RXTERM_FLOATING_DC_MODE,
    SERDES_RXTERM_FLOATING_END
} serdes_rxterm_floating_type_e;

#ifdef SDK_ENABLE_RXTERM_FLOATING
/*
 * coupled_mode : only can be set as SERDES_RXTERM_FLOATING_AC_MODE or SERDES_RXTERM_FLOATING_DC_MODE,
 * other values will return fail.
 */
unsigned int chip_serdes_set_rxterm_floating(unsigned int chip_id, unsigned int macro_id, unsigned int lane_id,
    serdes_rxterm_floating_type_e coupled_mode);
unsigned int chip_serdes_get_rxterm_floating(unsigned int chip_id, unsigned int macro_id, unsigned int lane_id,
    serdes_rxterm_floating_type_e *coupled_mode);
#endif

#ifdef SDK_ENABLE_IMPEDANCE
unsigned int chip_serdes_get_impedance(unsigned int chip_id, unsigned int macro_id,
    unsigned int lane_id, serdes_direction_e direction, hilink_out_s *result);
unsigned int chip_serdes_set_impedance(unsigned int chip_id, unsigned int macro_id,
    unsigned int lane_id, unsigned int impedance_val, hilink_out_s *result);
#endif

typedef enum {
    SERDES_LOOPBACK_ALL_DISABLE = 0,        /* disable all loopback */
    SERDES_LOOPBACK_PARALLEL_TX_TO_RX,
    SERDES_LOOPBACK_PARALLEL_RX_TO_TX,
    SERDES_LOOPBACK_SERIAL_TX_TO_RX,        /* Compared with SERIAL_PREDRV_TX_TO_RX, this is performed after the DRV. */
    SERDES_LOOPBACK_SERIAL_RX_TO_TX,        /* not supported */
    SERDES_LOOPBACK_SERIAL_PREDRV_TX_TO_RX, /* Compared with SERIAL_TX_TO_RX, this is performed before the DRV. */
    SERDES_LOOPBACK_END
} serdes_loopback_type_e;

#ifdef SDK_ENABLE_LOOPBACK
/*
 * 1. Only one type of loopback can exist.
 * 2. To perform a self-loop on the PRBS, configure serial inloop and then configure the TX PRBS.
 * 3. In addition, the PN reverse configuration is automatically canceled during serial inloop configuration.
 *    In other modes, the PN reverse configuration is configured based on the buffered information.
 */
unsigned int chip_serdes_set_loopback(unsigned int chip_id, unsigned int macro_id, unsigned int ds_id,
    serdes_loopback_type_e loopback_type);
unsigned int chip_serdes_get_loopback(unsigned int chip_id, unsigned int macro_id, unsigned int ds_id,
    serdes_loopback_type_e *loopback_type);
#endif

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
    unsigned int check_en;
    unsigned int check_type;
    unsigned int error_status;
    unsigned int error_cnt;
    unsigned int error_rate;    /* used by PAM4 only */
    unsigned int alos_status;   /* 0:not los, 1:los */
} serdes_prbs_status_s;

/* serdes prbs self-define data module */
#define PRBS_SELF_DEFINE_DATA_LENGTH 10
typedef struct {
    unsigned short data[PRBS_SELF_DEFINE_DATA_LENGTH]; /* H10: 80bits, H25: 128bits */
} hilink_prbs_self_define_data_s;

typedef struct {
    serdes_direction_e direction;
    serdes_prbs_type_e prbs_type;
    hilink_prbs_self_define_data_s *self_define_data; /* only used when set TX_PRBS as SELF_DEFINE */
                                                      /* otherwise should be set as NULL */
} serdes_prbs_set_s;

#ifdef SDK_ENABLE_PRBS

/*
 * direction : only can be set as SERDES_DIRECTION_TX or SERDES_DIRECTION_RX, other values will return fail
 */
unsigned int chip_serdes_get_prbs(unsigned int chip_id, unsigned int macro_id, unsigned int lane_id,
    serdes_direction_e direction, serdes_prbs_type_e *prbs_type);

/*
 * prbs_set_info->direction : can be set as SERDES_DIRECTION_TX/SERDES_DIRECTION_RX/SERDES_DIRECTION_TX_RX
 * prbs_set_info->self_define_data : only used when set TX_PRBS as SELF_DEFINE, otherwise should be set as NULL
 */
unsigned int chip_serdes_set_prbs(unsigned int chip_id, unsigned int macro_id, unsigned int lane_id,
    serdes_prbs_set_s *prbs_set_info);

/*
 * prbs_status : PAM4 mode need to get both error_cnt and error_rate to judge the prbs status,
 *               otherwise error_rate is unused and will be returned as 0
 */
unsigned int chip_serdes_get_prbs_status(unsigned int chip_id, unsigned int macro_id, unsigned int lane_id,
    serdes_prbs_status_s *prbs_status);
#endif

#ifdef SDK_ENABLE_SSC
unsigned int chip_serdes_set_ssc_enable(unsigned int chip_id, unsigned int macro_mask);
#endif

#define HILINK_SERDES_SSC_PARA_COUNT 6
typedef struct {
    unsigned int data[HILINK_SERDES_SSC_PARA_COUNT];
} hilink_ssc_para_s;

#ifdef SDK_ENABLE_SET_SSC_PPM
unsigned int chip_serdes_set_ssc_ppm(unsigned int chip_id, unsigned int macro_id,
    unsigned int pll_id, hilink_ssc_para_s *ssc);
#endif

#ifdef SDK_ENABLE_SET_PN
unsigned int chip_serdes_set_pn(unsigned int chip_id, unsigned int macro_id, unsigned int ds_id,
    serdes_direction_e direction, unsigned int pn_en);
#endif

#ifdef SDK_ENABLE_GET_PN
unsigned int chip_serdes_get_pn(unsigned int chip_id, unsigned int macro_id, unsigned int ds_id,
    serdes_direction_e direction, unsigned int *pn_en);
#endif

/**
 * serdes bitorder
 */
typedef enum {
    SERDES_BITORDER_LSB = 0,
    SERDES_BITORDER_MSB,
    SERDES_BITORDER_END
} serdes_bitorder_e;

#ifdef SDK_ENABLE_GET_BITORDER
unsigned int chip_serdes_get_bitorder(unsigned int chip_id, unsigned int macro_id, unsigned int ds_id,
    serdes_direction_e direction, serdes_bitorder_e *bitordes);
#endif

#ifdef SDK_ENABLE_SET_BITORDER
unsigned int chip_serdes_set_bitorder(unsigned int chip_id, unsigned int macro_id, unsigned int ds_id,
    serdes_direction_e direction, serdes_bitorder_e bitordes);
#endif

#ifdef SDK_ENABLE_REG_READ_BY_ADDR
unsigned int chip_serdes_read_reg_by_addr(unsigned int chip_id, unsigned int macro_id,
    unsigned int reg_addr, unsigned int *reg_value);
#endif

#ifdef SDK_ENABLE_REG_READ_BY_NAME
unsigned int chip_serdes_read_reg_by_name(unsigned int chip_id, unsigned int macro_id, unsigned int csds_id,
    const char *field_name, unsigned int *reg_value);
#endif

#ifdef SDK_ENABLE_REG_WRITE_BY_ADDR
unsigned int chip_serdes_write_reg_by_addr(unsigned int chip_id, unsigned int macro_id,
    unsigned int reg_addr, unsigned int reg_value);
#endif

#ifdef SDK_ENABLE_REG_WRITE_BY_NAME
unsigned int chip_serdes_write_reg_by_name(unsigned int chip_id, unsigned int macro_id, unsigned int csds_id,
    const char *field_name, unsigned int reg_value);
#endif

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

#ifdef SDK_ENABLE_DUMP_REG

/* dump reg information, including cs\ds\ram\subctrl */
unsigned int chip_serdes_dump_reg(unsigned int chip_id, unsigned int macro_id, unsigned int csds_id,
    hilink_dump_type_e type, hilink_out_s *result);
#endif

#ifdef SDK_ENABLE_CTRL_MODE_SWITCH
unsigned int chip_serdes_ctrl_mode_switch(unsigned int chip_id, unsigned int macro_id, unsigned int ds_mask,
    unsigned int ctrl_mode);
#endif

#ifdef SDK_ENABLE_ADAPT_NORMAL
unsigned int chip_serdes_adapt_normal(unsigned int chip_id, unsigned int macro_id, unsigned int ds_mask);
#endif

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
#ifdef SDK_ENABLE_ADAPT_BY_STEP
unsigned int chip_serdes_adapt_by_step(unsigned int chip_id, unsigned int macro_id, unsigned int ds_mask,
    serdes_adapt_step_e step, serdes_enable_e en);
/* status_mask : bit x set 1 means lane x adapt has done, 0 for no done */
unsigned int chip_serdes_adapt_done_check(unsigned int chip_id, unsigned int macro_id, unsigned int ds_mask,
    serdes_adapt_step_e step, unsigned int *status_mask);
#endif

typedef enum {
    SERDES_COARSE_TUNE,
    SERDES_FINE_TUNE,
    SERDES_TUNE_END
} serdes_tune_type_e;

#ifdef SDK_ENABLE_ADAPT_TUNE
unsigned int chip_serdes_tune(unsigned int chip_id, unsigned int macro_id,
    unsigned int ds_mask, serdes_tune_type_e tune_type);
#endif

#ifdef SDK_ENABLE_GET_ALOS_STATUS
unsigned int chip_serdes_get_alos_status(unsigned int chip_id, unsigned int macro_id,
    unsigned int lane_id, unsigned int *alos_status);
#endif

typedef enum {
    HILINK_SNR_METRIC = 0,
    HILINK_SNR_METRIC_HIS_MIN,
    HILINK_SNR_CYCLES,
    HILINK_SNR_HEH,
    HILINK_SNR_METRIC_SW,
    HILINK_SNR_END
} hilink_snr_val_e;

#ifdef SDK_ENABLE_SNR
unsigned int chip_serdes_get_snr(unsigned int chip_id, unsigned int macro_id,
    unsigned int lane_id, int *snr_para, unsigned int snr_para_len);
#endif

#ifdef SDK_ENABLE_GET_DS_SPINE_SEL
unsigned int chip_serdes_get_spine_sel(unsigned int chip_id, unsigned int macro_id, unsigned int lane_id,
    serdes_module_e module, unsigned int *spine_sel);
#endif

typedef struct {
    unsigned int power            : 4;
    unsigned int usemode          : 4;
    unsigned int rate             : 6;
    unsigned int pll_lock         : 1;
    unsigned int cs_sel           : 1;
    unsigned int ssc_type         : 5;
    unsigned int los              : 1;
    unsigned int rsvd             : 2;
} hilink_brief_info_s;

#ifdef SDK_ENABLE_GET_MAIN_INFO_CFG

unsigned int chip_serdes_get_maininfo(unsigned int chip_id, unsigned int macro_id,
    unsigned int lane_id, hilink_brief_info_s *brief_info);
unsigned int chip_serdes_get_maininfo_ultra(unsigned int chip_id, unsigned int macro_id,
    unsigned int csds_id, hilink_out_s *result);
unsigned int chip_serdes_health_detect(unsigned int chip_id, unsigned int macro_id,
    unsigned int csds_id, hilink_out_s *result);
unsigned int chip_serdes_get_maininfo_adapt_log(unsigned int chip_id, unsigned int macro_id,
    unsigned int lane_id, unsigned int sds_num, unsigned int grab_time);

typedef enum {
    ADAPT_LOG_TYPE_INT8 = 0, /* Apapt log data tpye signed char /int8 */
    ADAPT_LOG_TYPE_UINT8,    /* Apapt log data tpye unsigned char /uint8 */
    ADAPT_LOG_TYPE_INT16,    /* Apapt log data tpye signed short /int16 */
    ADAPT_LOG_TYPE_UINT16,   /* Apapt log data tpye unsigned short /uint18 */
    ADAPT_LOG_TYPE_INT32,    /* Apapt log data tpye signed int /int32 */
    ADAPT_LOG_TYPE_UINT32,   /* Apapt log data tpye usigned int /uint32 */
} hilink_adapt_log_data_type_enum;

typedef struct {
    const char *adapt_log_data_name;
    unsigned int data_addr;
    hilink_adapt_log_data_type_enum adapt_log_data_type;
} hilink_adapt_log_data;

typedef struct {
    unsigned int reg_id;
    unsigned int field_id;
    const char name[50];
} serdes_reg_adapt_log_field_s;

#endif

typedef struct {
    unsigned int macro     : 7;
    unsigned int lane      : 7;
    unsigned int txdeemph  : 18;

    unsigned int bst1     : 4;
    unsigned int bst2     : 4;
    unsigned int bst3     : 3;
    unsigned int gain1    : 3;
    unsigned int gain2    : 3;
    unsigned int gain3    : 3;
    unsigned int top_fsm  : 4;
    unsigned int sub0_fsm : 8;

    signed int pre2    : 5;
    signed int pre1    : 5;
    unsigned int main  : 6;
    signed int post1   : 5;
    signed int post2   : 5;
    unsigned int alos             : 1;
    unsigned int rxtx_status      : 1;
    unsigned int coarse_tune_done : 2;
    unsigned int fine_tune_done   : 2;

    unsigned char tap1_ctr;
    unsigned char tap1_edge;
    unsigned char cphsofst;
    unsigned int dsdig41;
    unsigned int dsdig12;
    unsigned int dstxd9;
} hilink_serdes_link_log_s;

#ifdef SDK_ENABLE_GET_PCIE_LINK_LOG

/* dump logs during PCIe link, use for debugging PCIe link setup */
unsigned int chip_serdes_get_pcie_link_log(unsigned int chip_id, unsigned int macro_id,
    unsigned int lane_id, hilink_out_s *result);
#endif

#ifdef SDK_ENABLE_DPM_INFO
/* Get the corner value(including voltage and temperature) of the macro by dpm */
unsigned int chip_serdes_get_dpm_info(unsigned int chip_id, unsigned int macro_id, hilink_out_s *result);
#endif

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
    unsigned char path_update_en;
    hilink_eye_path_e path_type;
    hilink_eye_scan_mode_e scan_mode;
    int mphs_ofst;
    int mvol_ofst;
    unsigned int eye_win;
    int eye_thr;
    unsigned int eye_avg_num;
    hilink_eye_pre_tap_e pre_tap;
} hilink_eye_scan_cfg_s;

/*
 * four point eye
 */
typedef struct {
    int bottom;
    int top;
    int left;
    int right;
} hilink_4p_eye_result_s;

#ifdef SDK_ENABLE_FOUR_POINT_EYE_SCAN

/* eye_scan_cfg.mode can only be set HILINK_INNER_EYE_SCAN or HILINK_OUTER_EYE_SCAN */
unsigned int chip_serdes_eye_scan_four_point(unsigned int chip_id, unsigned int macro_id, unsigned int lane_id,
    hilink_eye_scan_cfg_s *eye_scan_cfg, hilink_4p_eye_result_s *eye_diagram);

#endif

#ifdef SDK_ENABLE_FULL_EYE_SCAN
/*
 * Obtains the full-eye pattern data, which is returned as a character string.
 * The size of each point is 2 bytes (sizeof(short)).
 * The lenth of data is 2056 Bytes (257 * 4 * sizeof(short)).
 */
unsigned int chip_serdes_eye_scan_full(unsigned int chip_id, unsigned int macro_id, unsigned int lane_id,
    hilink_eye_scan_cfg_s *eye_scan_cfg, hilink_out_s *eye_diagram);

#endif

#ifdef SDK_ENABLE_GET_FW_VERSION

unsigned int chip_serdes_get_fw_version(unsigned int chip_id, unsigned int macro_id, hilink_out_s *result);

#endif

#ifdef SDK_ENABLE_GET_DATA_RATE

unsigned int chip_serdes_get_data_rate(unsigned int chip_id, unsigned int macro_id, unsigned int ds_id,
    serdes_module_e module, unsigned int *data_rate_mhz);

#endif

#ifdef SDK_ENABLE_CLOCK_ROUTE
unsigned int chip_serdes_clock_route_init(unsigned int chip_id, unsigned int die_id, unsigned int mode);
#endif

hilink_api_serdes_init_s *chip_serdes_get_init_data_by_mode(unsigned int chip_id, unsigned int macro_id,
    hilink_use_mode_e use_mode, unsigned int *init_info_len);

#endif
