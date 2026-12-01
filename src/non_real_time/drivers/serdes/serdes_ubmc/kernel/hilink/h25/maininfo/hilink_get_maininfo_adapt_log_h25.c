// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of h25 maininfo func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_log.h"
#include "hilink_comm.h"
#include "hilink_serdes.h"
#include "serdesreg_handle.h"
#include "hilink_reg_data_h25.h"
#include "hilink_fw_com_cfg_h25.h"
#include "hilink_api_comm.h"

#define CHIP_ADAPT_LOG_BASE_ADDR    0xF678
#define ADAPT_LOG_BASE_STEP  0x04
#define ADAPT_LOG_LANE_STEP  0x50

hilink_adapt_log_data hilink_adapt_log_data_s[] = {
    // data name                      data addr     data type
    {"LOOPCNT",                       0xF678,      ADAPT_LOG_TYPE_UINT8     },
    {"BOOSTINDEX",                    0xF679,      ADAPT_LOG_TYPE_INT8      },
    {"GAININDEX",                     0xF67A,      ADAPT_LOG_TYPE_INT8      },
    {"SQUELCHINDEX",                  0xF67B,      ADAPT_LOG_TYPE_INT8      },
    {"DLEV",                          0xF67C,      ADAPT_LOG_TYPE_UINT8     },
    {"EYELEFT",                       0xF67D,      ADAPT_LOG_TYPE_INT8      },
    {"EYERHT",                        0xF67E,      ADAPT_LOG_TYPE_INT8      },
    {"EYETOP",                        0xF67F,      ADAPT_LOG_TYPE_INT16     },
    {"EYEBTM",                        0xF681,      ADAPT_LOG_TYPE_INT16     },
    {"TAP1BTMPOL0",                   0xF683,      ADAPT_LOG_TYPE_INT16     },
    {"TAP1TOPPOL0",                   0xF685,      ADAPT_LOG_TYPE_INT16     },
    {"TAP1BTMPOL1",                   0xF687,      ADAPT_LOG_TYPE_INT16     },
    {"TAP1TOPPOL1",                   0xF689,      ADAPT_LOG_TYPE_INT16     },
    {"LOWPWREQTIME",                  0xF68B,      ADAPT_LOG_TYPE_UINT32    },
    {"LMSDLEV",                       0xF68F,      ADAPT_LOG_TYPE_UINT8     },
    {"LMSGAIN",                       0xF690,      ADAPT_LOG_TYPE_INT8      },
    {"LMSTAP1",                       0xF691,      ADAPT_LOG_TYPE_INT8      },
    {"LMSTAP2",                       0xF692,      ADAPT_LOG_TYPE_INT8      },
    {"EYEDLEV",                       0xF693,      ADAPT_LOG_TYPE_UINT8     },
    {"EYEGAIN",                       0xF694,      ADAPT_LOG_TYPE_INT8      },
    {"EYETAP1",                       0xF695,      ADAPT_LOG_TYPE_INT8      },
    {"EYETAP2",                       0xF696,      ADAPT_LOG_TYPE_INT8      },
    {"BEFOREBSTADJAREASUCCESS",       0xF697,      ADAPT_LOG_TYPE_INT16     },
    {"AFTERBSTADJAREASUCCESS",        0xF699,      ADAPT_LOG_TYPE_INT16     },
    {"AFTERBSTTAPADJAREASUCCESS",     0xF69B,      ADAPT_LOG_TYPE_INT16     },
    {"BEFOREBSTADJAREAFAIL",          0xF69D,      ADAPT_LOG_TYPE_INT16     },
    {"AFTERBSTADJAREAFAIL",           0xF69F,      ADAPT_LOG_TYPE_INT16     },
    {"AFTERBSTTAPADJAREAFAIL",        0xF6A1,      ADAPT_LOG_TYPE_INT16     },
    {"CPHSOFSTMIDPOL0",               0xF6A3,      ADAPT_LOG_TYPE_INT8      },
    {"CPHSOFSTMIDPOL1",               0xF6A4,      ADAPT_LOG_TYPE_INT8      },
    {"EQTIME",                        0xF6A5,      ADAPT_LOG_TYPE_UINT32    },
    {"SLEEPTIME",                     0xF6A9,      ADAPT_LOG_TYPE_UINT32    },
    {"TAP2EYEHEIGHT_00XBTM",          0xF6AD,      ADAPT_LOG_TYPE_INT16     },
    {"TAP2EYEHEIGHT_00XTOP",          0xF6AF,      ADAPT_LOG_TYPE_INT16     },
    {"TAP2EYEHEIGHT_01XBTM",          0xF6B1,      ADAPT_LOG_TYPE_INT16     },
    {"TAP2EYEHEIGHT_01XTOP",          0xF6B3,      ADAPT_LOG_TYPE_INT16     },
    {"TAP2EYEHEIGHT_10XBTM",          0xF6B5,      ADAPT_LOG_TYPE_INT16     },
    {"TAP2EYEHEIGHT_10XTOP",          0xF6B7,      ADAPT_LOG_TYPE_INT16     },
    {"TAP2EYEHEIGHT_11XBTM",          0xF6B9,      ADAPT_LOG_TYPE_INT16     },
    {"TAP2EYEHEIGHT_11XTOP",          0xF6BB,      ADAPT_LOG_TYPE_INT16     },
    {"SPARE",                         0xF6BD,      ADAPT_LOG_TYPE_INT8      },
    {"SPARE",                         0xF6BE,      ADAPT_LOG_TYPE_INT8      },
    {"SPARE",                         0xF6BF,      ADAPT_LOG_TYPE_INT8      },
    {"SPARE",                         0xF6C0,      ADAPT_LOG_TYPE_INT8      },
    {"SPARE",                         0xF6C1,      ADAPT_LOG_TYPE_INT8      },
    {"SPARE",                         0xF6C2,      ADAPT_LOG_TYPE_INT8      },
    {"SPARE",                         0xF6C3,      ADAPT_LOG_TYPE_INT8      },
    {"SPARE",                         0xF6C4,      ADAPT_LOG_TYPE_INT8      },
    {"SPARE",                         0xF6C5,      ADAPT_LOG_TYPE_INT8      },
    {"SPARE",                         0xF6C6,      ADAPT_LOG_TYPE_INT8      },
    {"SPARE",                         0xF6C7,      ADAPT_LOG_TYPE_INT8      }
};

#define BYTE_LEN 8
#define WORD_LEN 16
static u32 hisds_get_and_output_adapt_log_h25(const chip_info_s *chip_info,
    hilink_adapt_log_data one_adapt_log_data, u32 lane_id, u32 *log_data)
{
    u32 ret = 0;
    u32 reg_val = 0;
    u32 out_log_data = 0;
    u32 addr;
    u8 offset_len = 0;

    addr = CHIP_ADAPT_LOG_BASE_ADDR +
        ((one_adapt_log_data.data_addr - CHIP_ADAPT_LOG_BASE_ADDR) / ADAPT_LOG_BASE_STEP) * ADAPT_LOG_BASE_STEP;
    offset_len = one_adapt_log_data.data_addr - addr;
    ret |= hisds_read_reg_by_addr(chip_info, addr + ADAPT_LOG_LANE_STEP * lane_id, &reg_val);
    switch (one_adapt_log_data.adapt_log_data_type) {
        case ADAPT_LOG_TYPE_INT8:
        case ADAPT_LOG_TYPE_UINT8:
            out_log_data = SERDES_GET_FIELD(reg_val, offset_len * BYTE_LEN, BYTE_LEN);
            break;
        case ADAPT_LOG_TYPE_INT16:
        case ADAPT_LOG_TYPE_UINT16:
            out_log_data = SERDES_GET_FIELD(reg_val, offset_len * BYTE_LEN, WORD_LEN);
            break;
        default:
            out_log_data = reg_val;
    }
    *log_data = out_log_data;

    return ret;
}

serdes_reg_adapt_log_field_s adapt_reg_lists[] = {
    {TX_CSR21r, H25_TX_CURR_RATE_STATUSf, "TX_CURR_RATE_STATUS"},
    {CS_CSR3r, H25_LCPLL_ADPLL_LOCK_FLAGf, "LCPLL_ADPLL_LOCK_FLAG"},
    {CS_CSR19r, H25_LCPLL_PBANK_CODEf, "LCPLL_PBANK_CODE"},
    {CS_CSR19r, H25_LCPLL_ABANK_CODEf, "LCPLL_ABANK_CODE"},
    {CS_CSR58r, H25_CS_RCVLDO_VREF_SELf, "CS_RCVLDO_VREF_SEL"},
    {CS_CSR61r, H25_CS_HSCLKLDO_VREF_SELf, "CS_HSCLKLDO_VREF_SEL"},
    {CS_CSR59r, H25_LCPLL_DCOLDO_VREF_SELf, "LCPLL_DCOLDO_VREF_SEL"},
    {CS_CSR59r, H25_LCPLL_PFDLDO_VREF_SELf, "LCPLL_PFDLDO_VREF_SEL"},
    {CS_CSR59r, H25_LCPLL_DTCLDO_VREF_SELf, "LCPLL_DTCLDO_VREF_SEL"},
    {CS_CSR59r, H25_LCPLL_LDOBST_VREF_SELf, "LCPLL_LDOBST_VREF_SEL"},
    {TX_CSR56r, H25_TXDRV_POST1_SELf, "TXDRV_POST1_SEL"},
    {TX_CSR56r, H25_TXDRV_POST1X_SELf, "TXDRV_POST1X_SEL"},
    {TX_CSR57r, H25_TXDRV_AMP_CTRLf, "TXDRV_AMP_CTRL"},
    {TX_CSR56r, H25_TXDRV_PRE1_SELf, "TXDRV_PRE1_SEL"},
    {TX_CSR28r, H25_TX_DEEMPHf, "TX_DEEMPH"},
    {RX_CSR43r, H25_RX_CEN_TAP1f, "RX_CEN_TAP1"},
    {RX_CSR43r, H25_RX_CEN_TAP2f, "RX_CEN_TAP2"},
    {RX_CSR28r, H25_RX_CDR_CE_PHS_OFSTf, "RX_CDR_CE_PHS_OFST"},
    {RX_CSR92r, H25_RXCTLE_VGA1_GAIN_GRAYf, "RXCTLE_VGA1_GAIN_GRAY"},
    {RX_CSR90r, H25_RXCTLE_EQ1_LFBOOST_GRAYf, "RXCTLE_EQ1_LFBOOST_GRAY"},
    {RX_CSR91r, H25_RXCTLE_EQ2_LFBOOST_GRAYf, "RXCTLE_EQ2_LFBOOST_GRAY"},
    {RX_CSR90r, H25_RXCTLE_EQ1_HFBOOST_GRAYf, "RXCTLE_EQ1_HFBOOST_GRAY"},
    {RX_CSR91r, H25_RXCTLE_EQ2_HFBOOST_GRAYf, "RXCTLE_EQ2_HFBOOST_GRAY"},
    {RX_CSR92r, H25_RXCTLE_MIDBAND_FREQ_GRAYf, "RXCTLE_MIDBAND_FREQ_GRAY"},
    {RX_CSR92r, H25_RXCTLE_MIDBAND_MFBOOST_GRAYf, "RXCTLE_MIDBAND_MFBOOST_GRAY"},
    {RX_CSR90r, H25_RXCTLE_EQ1_SQUELCH_GRAYf, "RXCTLE_EQ1_SQUELCH_GRAY"},
    {RX_CSR91r, H25_RXCTLE_EQ2_SQUELCH_GRAYf, "RXCTLE_EQ2_SQUELCH_GRAY"},
    {RX_CSR81r, H25_RXCTLE_EQ1_NEGC_ENf, "RXCTLE_EQ1_NEGC_EN"},
    {RX_CSR81r, H25_RXCTLE_MIDBAND_PWRDNBf, "RXCTLE_MIDBAND_PWRDNB"},
    {RX_CSR90r, H25_RXCTLE_EQ1_NEGC_GRAYf, "RXCTLE_EQ1_NEGC_GRAY"},
    {RX_CSR92r, H25_RXCTLE_VGA1_NEGC_GRAYf, "RXCTLE_VGA1_NEGC_GRAY"},
    {RX_CSR81r, H25_RXCTLE_VGA1_NEGC_ENf, "RXCTLE_VGA1_NEGC_EN"},
    {RX_CSR90r, H25_RXCTLE_EQ1_OFST_GRAYf, "RXCTLE_EQ1_OFST_GRAY"},
    {RX_CSR91r, H25_RXCTLE_EQ2_OFST_GRAYf, "RXCTLE_EQ2_OFST_GRAY"},
    {RX_CSR92r, H25_RXCTLE_VGA1_OFST_GRAYf, "RXCTLE_VGA1_OFST_GRAY"},
    {RX_CSR106r, H25_RXSUMMER_I_OFST_GRAYf, "RXSUMMER_I_OFST_GRAY"},
    {RX_CSR107r, H25_RXSUMMER_Q_OFST_GRAYf, "RXSUMMER_Q_OFST_GRAY"},
    {RX_CSR61r, H25_RXDFE_CEN_I_PLUS_LAT_OFST_DACf, "RXDFE_CEN_I_PLUS_LAT_OFST_DAC"},
    {RX_CSR61r, H25_RXDFE_CEN_I_MINUS_LAT_OFST_DACf, "RXDFE_CEN_I_MINUS_LAT_OFST_DAC"},
    {RX_CSR62r, H25_RXDFE_CEN_IB_PLUS_LAT_OFST_DACf, "RXDFE_CEN_IB_PLUS_LAT_OFST_DAC"},
    {RX_CSR62r, H25_RXDFE_CEN_IB_MINUS_LAT_OFST_DACf, "RXDFE_CEN_IB_MINUS_LAT_OFST_DAC"},
    {RX_CSR62r, H25_RXDFE_CEN_Q_PLUS_LAT_OFST_DACf, "RXDFE_CEN_Q_PLUS_LAT_OFST_DAC"},
    {RX_CSR62r, H25_RXDFE_CEN_Q_MINUS_LAT_OFST_DACf, "RXDFE_CEN_Q_MINUS_LAT_OFST_DAC"},
    {RX_CSR63r, H25_RXDFE_CEN_QB_PLUS_LAT_OFST_DACf, "RXDFE_CEN_QB_PLUS_LAT_OFST_DAC"},
    {RX_CSR63r, H25_RXDFE_CEN_QB_MINUS_LAT_OFST_DACf, "RXDFE_CEN_QB_MINUS_LAT_OFST_DAC"},
    {RX_CSR63r, H25_RXDFE_EDG_I_LAT_OFST_DACf, "RXDFE_EDG_I_LAT_OFST_DAC"},
    {RX_CSR63r, H25_RXDFE_EDG_IB_LAT_OFST_DACf, "RXDFE_EDG_IB_LAT_OFST_DAC"},
    {RX_CSR64r, H25_RXDFE_EDG_Q_LAT_OFST_DACf, "RXDFE_EDG_Q_LAT_OFST_DAC"},
    {RX_CSR64r, H25_RXDFE_EDG_QB_LAT_OFST_DACf, "RXDFE_EDG_QB_LAT_OFST_DAC"},
    {RX_CSR64r, H25_RXDFE_MON_I_LAT_OFST_DACf, "RXDFE_MON_I_LAT_OFST_DAC"},
    {RX_CSR64r, H25_RXDFE_MON_IB_LAT_OFST_DACf, "RXDFE_MON_IB_LAT_OFST_DAC"},
    {DSAPI_CSR11r, H25_DS_INIT_ADAPT_SUCCESS_STATUS_APIf, "DS_INIT_ADAPT_SUCCESS_STATUS_API"},
    {DSAPI_CSR11r, H25_DS_COARSETUNE_DONE_STATUS_APIf, "DS_COARSETUNE_DONE_STATUS_API"},
    {DSAPI_CSR11r, H25_DS_FINETUNE_DONE_STATUS_APIf, "DS_FINETUNE_DONE_STATUS_API"},
    {DSAPI_CSR11r, H25_DS_LOS_DET_STATUS_APIf, "DS_LOS_DET_STATUS_API"},
    {DSAPI_CSR11r, H25_DS_HFLOS_STATUS_APIf, "DS_HFLOS_STATUS_API"},
    {DSAPI_CSR11r, H25_DS_DLOS_STATUS_APIf, "DS_DLOS_STATUS_API"},
    {DSAPI_CSR11r, H25_DS_EYELOS_STATUS_APIf, "DS_EYELOS_STATUS_API"},
    {DSAPI_CSR11r, H25_DS_PPLOS_STATUS_APIf, "DS_PPLOS_STATUS_API"},
    {DSAPI_CSR11r, H25_DS_LFLOS_STATUS_APIf, "DS_LFLOS_STATUS_API"},
    {DSAPI_CSR11r, H25_DS_PCS_SYMBOL_LOS_STATUS_APIf, "DS_PCS_SYMBOL_LOS_STATUS_API "},
    {DSAPI_CSR11r, H25_DS_PCS_EIOS_LOS_STATUS_APIf, "DS_PCS_EIOS_LOS_STATUS_API "},
    {DSAPI_CSR10r, H25_DS_TOP_FSM_APIf, "DS_TOP_FSM_API"},
    {DSAPI_CSR10r, H25_DS_SUB0_FSM_APIf, "DS_SUB0_FSM_API"},
    {DSAPI_CSR10r, H25_DS_SUB1_FSM_APIf, "DS_SUB1_FSM_API"},
    {DSAPI_CSR10r, H25_DS_SUB2_FSM_APIf, "DS_SUB2_FSM_API"},
    {DSAPI_CSR10r, H25_DS_SUB3_FSM_APIf, "DS_SUB3_FSM_API"},
};

/* get the adapt log info form reg */
static u32 hisds_get_adapt_log_h25(const chip_info_s *chip_info, u32 ds_id)
{
    u32 ret = 0;
    u32 reg_val = 0;
    u32 i;
    chip_info_s chip_info_temp = {chip_info->chip_id, chip_info->macro_id, (u8)ds_id, NULL};

    HILINK_CHK_RET(hilink_api_check_para(&chip_info_temp), HILINK_ERR_CODE_01);
    for (i = 0; i < HILINK_ARRAY_CNT(adapt_reg_lists); i++) {
        ret |= hisds_read_reg(&chip_info_temp, adapt_reg_lists[i].reg_id, adapt_reg_lists[i].field_id, &reg_val);
        HILINK_DEBUG("%s: %u,", adapt_reg_lists[i].name, reg_val);
    }

    return ret;
}

u32 hisds_get_maininfo_adapt_log_h25(const chip_info_s *chip_info, u32 sds_num, u32 grab_time)
{
    u32 ret = 0;
    u32 i;
    u32 ds_id;
    u32 chip_id = chip_info->chip_id;
    u32 lane_id = chip_info->csds_id;
    u32 log_data = 0;
    u32 len = HILINK_ARRAY_CNT(hilink_adapt_log_data_s);

    do {
        for (ds_id = lane_id; ds_id < lane_id + sds_num; ds_id++) {
            HILINK_DEBUG("CHIP_ID: %u, MACRO_ID %u: , LANE_ID : %u", chip_id, chip_info->macro_id, ds_id);
            ret |= hisds_get_adapt_log_h25(chip_info, ds_id);
            for (i = 0; i < len; i++) {
                ret |= hisds_get_and_output_adapt_log_h25(chip_info, hilink_adapt_log_data_s[i], ds_id, &log_data);
                HILINK_DEBUG("%s: %u,", hilink_adapt_log_data_s[i].adapt_log_data_name, log_data);
            }
        }
        grab_time = grab_time - 1;
    } while (grab_time > 0);

    HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);
    return ret;
}
