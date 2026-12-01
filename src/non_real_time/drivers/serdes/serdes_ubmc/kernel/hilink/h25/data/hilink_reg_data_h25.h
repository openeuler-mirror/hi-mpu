// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: This file contain all reg param.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#ifndef HILINK_REG_DATA_H25_H
#define HILINK_REG_DATA_H25_H

#ifdef HILINK_REG_DEBUG
#include "reg_common_handle.h"
#include "hilink_reg_data_enum_h25.h"

extern serdes_reg_s g_hilink_h25_reg[HILINK_H25_REG_FIELD_END];

#define DSAPI_REG_START     H25_DSAPI_CSR0_ALLf
#define DSAPI_REG_END       H25_DS_CSR13_SPARE10TO0f

#define TOPAPI_REG_START    H25_TOPAPI_CSR0_ALLf
#define TOPAPI_REG_END      H25_DS_SLICE_COUNT_APIf

#define CSAPI_REG_START     H25_CSAPI_CSR0_ALLf
#define CSAPI_REG_END       H25_CS_DEAD_LOOP_COUNTER_APIf

#define ABISTAPI_REG_START  H25_ABISTAPI_CSR0_ALLf
#define ABISTAPI_REG_END    H25_ABIST_CSR6_SPARE31TO0f

#define ROMAPI_REG_START    H25_ROMAPI_CSR0_ALLf
#define ROMAPI_REG_END      H25_ROM_CSR7_SPARE31TO0f

#define MACROAPI_REG_START  H25_MACROAPI_CSR0_ALLf
#define MACROAPI_REG_END    H25_MACRO_FW_HEART_CNT_APIf

#define CS_REG_START        H25_CS_CSR0_ALLf
#define CS_REG_END          H25_CS_DFX_OUTf

#define CP_REG_START        H25_CP_CSR0_ALLf
#define CP_REG_END          H25_RV_WDOG_INTf

#define TX_REG_START        H25_TX_CSR0_ALLf
#define TX_REG_END          H25_DDS_ADC_ATB_SELf

#define RX_REG_START        H25_RX_CSR0_ALLf
#define RX_REG_END          H25_DFX_OUTf

#define ADAP_REG_START      H25_ADAP_CSR0_ALLf
#define ADAP_REG_END        H25_RX_SDPI_CURR_REQf

#else
#include "hilink_reg_data_macro_h25.h"

#define DSAPI_REG_START     DSAPI_CSR0r
#define DSAPI_REG_END       DSAPI_CSR13r

#define TOPAPI_REG_START    TOPAPI_CSR0r
#define TOPAPI_REG_END      TOPAPI_CSR1r

#define CSAPI_REG_START     CSAPI_CSR0r
#define CSAPI_REG_END       CSAPI_CSR6r

#define ABISTAPI_REG_START  ABISTAPI_CSR0r
#define ABISTAPI_REG_END    ABISTAPI_CSR6r

#define ROMAPI_REG_START    ROMAPI_CSR0r
#define ROMAPI_REG_END      ROMAPI_CSR7r

#define MACROAPI_REG_START  MACROAPI_CSR0r
#define MACROAPI_REG_END    MACROAPI_CSR7r

#define CS_REG_START        CS_CSR0r
#define CS_REG_END          CS_CSR66r

#define CP_REG_START        CP_CSR0r
#define CP_REG_END          CP_CSR40r

#define TX_REG_START        TX_CSR0r
#define TX_REG_END          TX_CSR63r

#define RX_REG_START        RX_CSR0r
#define RX_REG_END          RX_CSR107r

#define ADAP_REG_START      ADAP_CSR0r
#define ADAP_REG_END        ADAP_CSR15r

#endif

#endif
