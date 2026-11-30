// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file contain all reg param
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#ifdef HILINK_REG_DEBUG

#include "hilink_comm.h"
#include "reg_common_handle.h"
#include "hilink_reg_data_h25.h"

serdes_reg_s g_hilink_h25_reg[] = {
    HILINK_REG_DEF(H25_CP_CSR0_ALLf,                                  CP_CSR0r,   CP_BASE + 0x0, 1, 0, 0,  32, 0,    0x00210101, HILINK_REG_VER_25BP,  "CP_CSR0"),
    HILINK_REG_DEF(H25_CS_NUMf,                                       CP_CSR0r,   CP_BASE + 0x0, 0, 0, 25, 2,  0,    0x0,        HILINK_REG_VER_25BP,  "CS_NUM"),
    HILINK_REG_DEF(H25_DDS_NUMf,                                      CP_CSR0r,   CP_BASE + 0x0, 0, 0, 22, 3,  0,    0x0,        HILINK_REG_VER_25BP,  "DDS_NUM"),
    HILINK_REG_DEF(H25_SERDES_TYPEf,                                  CP_CSR0r,   CP_BASE + 0x0, 0, 0, 19, 3,  0,    0x4,        HILINK_REG_VER_25BP,  "SERDES_TYPE"),
    HILINK_REG_DEF(H25_MACRO_RATEf,                                   CP_CSR0r,   CP_BASE + 0x0, 0, 0, 16, 3,  0,    0x1,        HILINK_REG_VER_25BP,  "MACRO_RATE"),
    HILINK_REG_DEF(H25_MACRO_TYPEf,                                   CP_CSR0r,   CP_BASE + 0x0, 0, 0, 10, 6,  0,    0x00,       HILINK_REG_VER_25BP,  "MACRO_TYPE"),
    HILINK_REG_DEF(H25_MACRO_FOUNDRYf,                                CP_CSR0r,   CP_BASE + 0x0, 0, 0, 8,  2,  0,    0x1,        HILINK_REG_VER_25BP,  "MACRO_FOUNDRY"),
    HILINK_REG_DEF(H25_MACRO_TECHNODEf,                               CP_CSR0r,   CP_BASE + 0x0, 0, 0, 5,  3,  0,    0x0,        HILINK_REG_VER_25BP,  "MACRO_TECHNODE"),
    HILINK_REG_DEF(H25_MACRO_CPDIGREVf,                               CP_CSR0r,   CP_BASE + 0x0, 0, 0, 0,  5,  0,    0x01,       HILINK_REG_VER_25BP,  "MACRO_CPDIGREV"),
    HILINK_REG_DEF(H25_CP_CSR1_ALLf,                                  CP_CSR1r,   CP_BASE + 0x4, 1, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "CP_CSR1"),
    HILINK_REG_DEF(H25_TOP_FSM_OPERAND_Lf,                            CP_CSR1r,   CP_BASE + 0x4, 0, 0, 16, 16, 0,    0x0000,     HILINK_REG_VER_25BP,  "TOP_FSM_OPERAND_L"),
    HILINK_REG_DEF(H25_TOP_FSM_OPERAND_Rf,                            CP_CSR1r,   CP_BASE + 0x4, 0, 0, 0,  16, 0,    0x0000,     HILINK_REG_VER_25BP,  "TOP_FSM_OPERAND_R"),
    HILINK_REG_DEF(H25_CP_CSR2_ALLf,                                  CP_CSR2r,   CP_BASE + 0x8, 1, 0, 0,  32, 0,    0x40000000, HILINK_REG_VER_25BP,  "CP_CSR2"),
    HILINK_REG_DEF(H25_TOP_FSM_PAGE_SELf,                             CP_CSR2r,   CP_BASE + 0x8, 0, 0, 28, 3,  0,    0x4,        HILINK_REG_VER_25BP,  "TOP_FSM_PAGE_SEL"),
    HILINK_REG_DEF(H25_TOP_FSM_SRAM_OFST_ADDRf,                       CP_CSR2r,   CP_BASE + 0x8, 0, 0, 14, 14, 0,    0x0000,     HILINK_REG_VER_25BP,  "TOP_FSM_SRAM_OFST_ADDR"),
    HILINK_REG_DEF(H25_TOP_FSM_CSR_OFST_ADDRf,                        CP_CSR2r,   CP_BASE + 0x8, 0, 0, 0,  14, 0,    0x0000,     HILINK_REG_VER_25BP,  "TOP_FSM_CSR_OFST_ADDR"),
    HILINK_REG_DEF(H25_CP_CSR3_ALLf,                                  CP_CSR3r,   CP_BASE + 0xc, 1, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "CP_CSR3"),
    HILINK_REG_DEF(H25_TOP_FSM_STARTf,                                CP_CSR3r,   CP_BASE + 0xc, 0, 0, 14, 1,  0,    0x0,        HILINK_REG_VER_25BP,  "TOP_FSM_START"),
    HILINK_REG_DEF(H25_TOP_FSM_START_ADDRf,                           CP_CSR3r,   CP_BASE + 0xc, 0, 0, 0,  14, 0,    0x0000,     HILINK_REG_VER_25BP,  "TOP_FSM_START_ADDR"),
    HILINK_REG_DEF(H25_CP_CSR4_ALLf,                                  CP_CSR4r,   CP_BASE + 0x10, 1, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "CP_CSR4"),
    HILINK_REG_DEF(H25_TOP_FSM_CALC_RESULTf,                          CP_CSR4r,   CP_BASE + 0x10, 0, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "TOP_FSM_CALC_RESULT"),
    HILINK_REG_DEF(H25_CP_CSR5_ALLf,                                  CP_CSR5r,   CP_BASE + 0x14, 1, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "CP_CSR5"),
    HILINK_REG_DEF(H25_TOP_FSM_OPERATE_DATAf,                         CP_CSR5r,   CP_BASE + 0x14, 0, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "TOP_FSM_OPERATE_DATA"),
    HILINK_REG_DEF(H25_CP_CSR6_ALLf,                                  CP_CSR6r,   CP_BASE + 0x18, 1, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "CP_CSR6"),
    HILINK_REG_DEF(H25_TOP_FSM_OPERATE_ADDRf,                         CP_CSR6r,   CP_BASE + 0x18, 0, 0, 15, 17, 0,    0x00000,    HILINK_REG_VER_25BP,  "TOP_FSM_OPERATE_ADDR"),
    HILINK_REG_DEF(H25_TOP_FSM_CMD_POINTERf,                          CP_CSR6r,   CP_BASE + 0x18, 0, 0, 0,  14, 0,    0x0000,     HILINK_REG_VER_25BP,  "TOP_FSM_CMD_POINTER"),
    HILINK_REG_DEF(H25_CP_CSR7_ALLf,                                  CP_CSR7r,   CP_BASE + 0x1c, 1, 0, 0,  32, 0,    0x00010000, HILINK_REG_VER_25BP,  "CP_CSR7"),
    HILINK_REG_DEF(H25_TOP_FSM_OPERATE_MASKf,                         CP_CSR7r,   CP_BASE + 0x1c, 0, 0, 22, 10, 0,    0x000,      HILINK_REG_VER_25BP,  "TOP_FSM_OPERATE_MASK"),
    HILINK_REG_DEF(H25_TOP_FSM_OPERATORf,                             CP_CSR7r,   CP_BASE + 0x1c, 0, 0, 17, 4,  0,    0x0,        HILINK_REG_VER_25BP,  "TOP_FSM_OPERATOR"),
    HILINK_REG_DEF(H25_TOP_FSM_DONEf,                                 CP_CSR7r,   CP_BASE + 0x1c, 0, 0, 16, 1,  0,    0x1,        HILINK_REG_VER_25BP,  "TOP_FSM_DONE"),
    HILINK_REG_DEF(H25_TOP_FSM_CMDf,                                  CP_CSR7r,   CP_BASE + 0x1c, 0, 0, 8,  8,  0,    0x00,       HILINK_REG_VER_25BP,  "TOP_FSM_CMD"),
    HILINK_REG_DEF(H25_TOP_FSM_STATUSf,                               CP_CSR7r,   CP_BASE + 0x1c, 0, 0, 0,  2,  0,    0x0,        HILINK_REG_VER_25BP,  "TOP_FSM_STATUS"),
    HILINK_REG_DEF(H25_CP_CSR8_ALLf,                                  CP_CSR8r,   CP_BASE + 0x20, 1, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "CP_CSR8"),
    HILINK_REG_DEF(H25_TOP_FSM_STACK_ADDR1f,                          CP_CSR8r,   CP_BASE + 0x20, 0, 0, 14, 14, 0,    0x0000,     HILINK_REG_VER_25BP,  "TOP_FSM_STACK_ADDR1"),
    HILINK_REG_DEF(H25_TOP_FSM_STACK_ADDR0f,                          CP_CSR8r,   CP_BASE + 0x20, 0, 0, 0,  14, 0,    0x0000,     HILINK_REG_VER_25BP,  "TOP_FSM_STACK_ADDR0"),
    HILINK_REG_DEF(H25_CP_CSR9_ALLf,                                  CP_CSR9r,   CP_BASE + 0x24, 1, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "CP_CSR9"),
    HILINK_REG_DEF(H25_TOP_FSM_STACK_ADDR3f,                          CP_CSR9r,   CP_BASE + 0x24, 0, 0, 14, 14, 0,    0x0000,     HILINK_REG_VER_25BP,  "TOP_FSM_STACK_ADDR3"),
    HILINK_REG_DEF(H25_TOP_FSM_STACK_ADDR2f,                          CP_CSR9r,   CP_BASE + 0x24, 0, 0, 0,  14, 0,    0x0000,     HILINK_REG_VER_25BP,  "TOP_FSM_STACK_ADDR2"),
    HILINK_REG_DEF(H25_CP_CSR10_ALLf,                                 CP_CSR10r,  CP_BASE + 0x28, 1, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "CP_CSR10"),
    HILINK_REG_DEF(H25_TOP_FSM_VARIABLE_Af,                           CP_CSR10r,  CP_BASE + 0x28, 0, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "TOP_FSM_VARIABLE_A"),
    HILINK_REG_DEF(H25_CP_CSR11_ALLf,                                 CP_CSR11r,  CP_BASE + 0x2c, 1, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "CP_CSR11"),
    HILINK_REG_DEF(H25_TOP_FSM_VARIABLE_Bf,                           CP_CSR11r,  CP_BASE + 0x2c, 0, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "TOP_FSM_VARIABLE_B"),
    HILINK_REG_DEF(H25_CP_CSR12_ALLf,                                 CP_CSR12r,  CP_BASE + 0x30, 1, 0, 0,  32, 0,    0x00100000, HILINK_REG_VER_25BP,  "CP_CSR12"),
    HILINK_REG_DEF(H25_TOP_FSM_HOLD_ENf,                              CP_CSR12r,  CP_BASE + 0x30, 0, 0, 20, 1,  0,    0x1,        HILINK_REG_VER_25BP,  "TOP_FSM_HOLD_EN"),
    HILINK_REG_DEF(H25_TOP_FSM_STEP_DEBUGf,                           CP_CSR12r,  CP_BASE + 0x30, 0, 0, 19, 1,  0,    0x0,        HILINK_REG_VER_25BP,  "TOP_FSM_STEP_DEBUG"),
    HILINK_REG_DEF(H25_TOP_FSM_CLRf,                                  CP_CSR12r,  CP_BASE + 0x30, 0, 0, 18, 1,  0,    0x0,        HILINK_REG_VER_25BP,  "TOP_FSM_CLR"),
    HILINK_REG_DEF(H25_TOP_FSM_TIMER_EXPf,                            CP_CSR12r,  CP_BASE + 0x30, 0, 0, 14, 4,  0,    0x0,        HILINK_REG_VER_25BP,  "TOP_FSM_TIMER_EXP"),
    HILINK_REG_DEF(H25_TOP_FSM_TIMER_BASEf,                           CP_CSR12r,  CP_BASE + 0x30, 0, 0, 0,  14, 0,    0x0000,     HILINK_REG_VER_25BP,  "TOP_FSM_TIMER_BASE"),
    HILINK_REG_DEF(H25_CP_CSR13_ALLf,                                 CP_CSR13r,  CP_BASE + 0x34, 1, 0, 0,  32, 0,    0x0003FFF0, HILINK_REG_VER_25BP,  "CP_CSR13"),
    HILINK_REG_DEF(H25_SRAM_MAX_ADDRf,                                CP_CSR13r,  CP_BASE + 0x34, 0, 0, 4,  14, 0,    0x3FFF,     HILINK_REG_VER_25BP,  "SRAM_MAX_ADDR"),
    HILINK_REG_DEF(H25_CORE_FREQf,                                    CP_CSR13r,  CP_BASE + 0x34, 0, 0, 0,  4,  0,    0x0,        HILINK_REG_VER_25BP,  "CORE_FREQ"),
    HILINK_REG_DEF(H25_CP_CSR14_ALLf,                                 CP_CSR14r,  CP_BASE + 0x38, 1, 0, 0,  32, 0,    0x00000016, HILINK_REG_VER_25BP,  "CP_CSR14"),
    HILINK_REG_DEF(H25_TOP_FSM_CLR_ENf,                               CP_CSR14r,  CP_BASE + 0x38, 0, 0, 23, 1,  0,    0x0,        HILINK_REG_VER_25BP,  "TOP_FSM_CLR_EN"),
    HILINK_REG_DEF(H25_TOP_FSM_WAIT_FLAG_CTRLf,                       CP_CSR14r,  CP_BASE + 0x38, 0, 0, 20, 3,  0,    0x0,        HILINK_REG_VER_25BP,  "TOP_FSM_WAIT_FLAG_CTRL"),
    HILINK_REG_DEF(H25_INIT_REQ_ENf,                                  CP_CSR14r,  CP_BASE + 0x38, 0, 0, 18, 2,  0,    0x0,        HILINK_REG_VER_25BP,  "INIT_REQ_EN"),
    HILINK_REG_DEF(H25_PLL1_REQ_ENf,                                  CP_CSR14r,  CP_BASE + 0x38, 0, 0, 16, 2,  0,    0x0,        HILINK_REG_VER_25BP,  "PLL1_REQ_EN"),
    HILINK_REG_DEF(H25_PLL0_REQ_ENf,                                  CP_CSR14r,  CP_BASE + 0x38, 0, 0, 14, 2,  0,    0x0,        HILINK_REG_VER_25BP,  "PLL0_REQ_EN"),
    HILINK_REG_DEF(H25_TOP_FSM_REQ_START_ADDRf,                       CP_CSR14r,  CP_BASE + 0x38, 0, 0, 0,  14, 0,    0x0016,     HILINK_REG_VER_25BP,  "TOP_FSM_REQ_START_ADDR"),
    HILINK_REG_DEF(H25_CP_CSR15_ALLf,                                 CP_CSR15r,  CP_BASE + 0x3c, 1, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "CP_CSR15"),
    HILINK_REG_DEF(H25_RV_INIT_REQ_INTf,                              CP_CSR15r,  CP_BASE + 0x3c, 0, 0, 19, 1,  0,    0x0,        HILINK_REG_VER_25BP,  "RV_INIT_REQ_INT"),
    HILINK_REG_DEF(H25_RV_PLL1_REQ_INTf,                              CP_CSR15r,  CP_BASE + 0x3c, 0, 0, 18, 1,  0,    0x0,        HILINK_REG_VER_25BP,  "RV_PLL1_REQ_INT"),
    HILINK_REG_DEF(H25_RV_PLL0_REQ_INTf,                              CP_CSR15r,  CP_BASE + 0x3c, 0, 0, 17, 1,  0,    0x0,        HILINK_REG_VER_25BP,  "RV_PLL0_REQ_INT"),
    HILINK_REG_DEF(H25_ALL_SLICE_INIT_REQf,                           CP_CSR15r,  CP_BASE + 0x3c, 0, 0, 16, 1,  0,    0x0,        HILINK_REG_VER_25BP,  "ALL_SLICE_INIT_REQ"),
    HILINK_REG_DEF(H25_ALL_SLICE_PLL1_REQf,                           CP_CSR15r,  CP_BASE + 0x3c, 0, 0, 15, 1,  0,    0x0,        HILINK_REG_VER_25BP,  "ALL_SLICE_PLL1_REQ"),
    HILINK_REG_DEF(H25_ALL_SLICE_PLL0_REQf,                           CP_CSR15r,  CP_BASE + 0x3c, 0, 0, 14, 1,  0,    0x0,        HILINK_REG_VER_25BP,  "ALL_SLICE_PLL0_REQ"),
    HILINK_REG_DEF(H25_TOP_CURR_RXX_FSM_INT1f,                        CP_CSR15r,  CP_BASE + 0x3c, 0, 0, 10, 4,  0,    0x0,        HILINK_REG_VER_25BP,  "TOP_CURR_RXX_FSM_INT1"),
    HILINK_REG_DEF(H25_TOP_CURR_TXX_FSM_INT0f,                        CP_CSR15r,  CP_BASE + 0x3c, 0, 0, 6,  4,  0,    0x0,        HILINK_REG_VER_25BP,  "TOP_CURR_TXX_FSM_INT0"),
    HILINK_REG_DEF(H25_TOP_FSM_CURR_FWf,                              CP_CSR15r,  CP_BASE + 0x3c, 0, 0, 0,  6,  0,    0x00,       HILINK_REG_VER_25BP,  "TOP_FSM_CURR_FW"),
    HILINK_REG_DEF(H25_CP_CSR16_ALLf,                                 CP_CSR16r,  CP_BASE + 0x40, 1, 0, 0,  32, 0,    0x00108B80, HILINK_REG_VER_25BP,  "CP_CSR16"),
    HILINK_REG_DEF(H25_CP_DTB_SELf,                                   CP_CSR16r,  CP_BASE + 0x40, 0, 0, 22, 4,  0,    0x0,        HILINK_REG_VER_25BP,  "CP_DTB_SEL"),
    HILINK_REG_DEF(H25_CP_CS_CALIB_SELf,                              CP_CSR16r,  CP_BASE + 0x40, 0, 0, 21, 1,  0,    0x0,        HILINK_REG_VER_25BP,  "CP_CS_CALIB_SEL"),
    HILINK_REG_DEF(H25_CPDFX_CLK_SOFT_RSTNf,                          CP_CSR16r,  CP_BASE + 0x40, 0, 0, 20, 1,  0,    0x1,        HILINK_REG_VER_25BP,  "CPDFX_CLK_SOFT_RSTN"),
    HILINK_REG_DEF(H25_CPDFX_CLK_ENf,                                 CP_CSR16r,  CP_BASE + 0x40, 0, 0, 19, 1,  0,    0x0,        HILINK_REG_VER_25BP,  "CPDFX_CLK_EN"),
    HILINK_REG_DEF(H25_CPDFX_LFDATA_TEST_ENf,                         CP_CSR16r,  CP_BASE + 0x40, 0, 0, 18, 1,  0,    0x0,        HILINK_REG_VER_25BP,  "CPDFX_LFDATA_TEST_EN"),
    HILINK_REG_DEF(H25_CPDFX_HIGH_LENGTHf,                            CP_CSR16r,  CP_BASE + 0x40, 0, 0, 14, 4,  0,    0x2,        HILINK_REG_VER_25BP,  "CPDFX_HIGH_LENGTH"),
    HILINK_REG_DEF(H25_CPDFX_LOW_LENGTHf,                             CP_CSR16r,  CP_BASE + 0x40, 0, 0, 10, 4,  0,    0x2,        HILINK_REG_VER_25BP,  "CPDFX_LOW_LENGTH"),
    HILINK_REG_DEF(H25_PCS_WAIT_TIME_THf,                             CP_CSR16r,  CP_BASE + 0x40, 0, 0, 7,  3,  0,    0x7,        HILINK_REG_VER_25BP,  "PCS_WAIT_TIME_TH"),
    HILINK_REG_DEF(H25_WSRAM_BYTE_MASK_ENABLEf,                       CP_CSR16r,  CP_BASE + 0x40, 0, 0, 6,  1,  0,    0x0,        HILINK_REG_VER_25BP,  "WSRAM_BYTE_MASK_ENABLE"),
    HILINK_REG_DEF(H25_CP_SRAM1_RETURN_CNTf,                          CP_CSR16r,  CP_BASE + 0x40, 0, 0, 3,  3,  0,    0x0,        HILINK_REG_VER_25BP,  "CP_SRAM1_RETURN_CNT"),
    HILINK_REG_DEF(H25_CP_SRAM0_RETURN_CNTf,                          CP_CSR16r,  CP_BASE + 0x40, 0, 0, 0,  3,  0,    0x0,        HILINK_REG_VER_25BP,  "CP_SRAM0_RETURN_CNT"),
    HILINK_REG_DEF(H25_CP_CSR17_ALLf,                                 CP_CSR17r,  CP_BASE + 0x44, 1, 0, 0,  32, 0,    0x00000098, HILINK_REG_VER_25BP,  "CP_CSR17"),
    HILINK_REG_DEF(H25_RV_CP_FSM_INTf,                                CP_CSR17r,  CP_BASE + 0x44, 0, 0, 9,  4,  0,    0x0,        HILINK_REG_VER_25BP,  "RV_CP_FSM_INT"),
    HILINK_REG_DEF(H25_RV_TIMER_INT_REQf,                             CP_CSR17r,  CP_BASE + 0x44, 0, 0, 8,  1,  0,    0x0,        HILINK_REG_VER_25BP,  "RV_TIMER_INT_REQ"),
    HILINK_REG_DEF(H25_RV_TIMER_INT_REQ_MASKf,                        CP_CSR17r,  CP_BASE + 0x44, 0, 0, 7,  1,  0,    0x1,        HILINK_REG_VER_25BP,  "RV_TIMER_INT_REQ_MASK"),
    HILINK_REG_DEF(H25_RV_WDOG_RST_BYPASSf,                           CP_CSR17r,  CP_BASE + 0x44, 0, 0, 4,  1,  0,    0x1,        HILINK_REG_VER_25BP,  "RV_WDOG_RST_BYPASS"),
    HILINK_REG_DEF(H25_RV_INT_MODEf,                                  CP_CSR17r,  CP_BASE + 0x44, 0, 0, 3,  1,  0,    0x1,        HILINK_REG_VER_25BP,  "RV_INT_MODE"),
    HILINK_REG_DEF(H25_CP_CSR18_ALLf,                                 CP_CSR18r,  CP_BASE + 0x48, 1, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "CP_CSR18"),
    HILINK_REG_DEF(H25_CP_SPARE0f,                                    CP_CSR18r,  CP_BASE + 0x48, 0, 0, 0,  1,  0,    0x00000000, HILINK_REG_VER_25BP,  "CP_SPARE0"),
    HILINK_REG_DEF(H25_CP_CSR19_ALLf,                                 CP_CSR19r,  CP_BASE + 0x4c, 1, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "CP_CSR19"),
    HILINK_REG_DEF(H25_CP_SPARE1f,                                    CP_CSR19r,  CP_BASE + 0x4c, 0, 0, 28, 4,  0,    0x00000000, HILINK_REG_VER_25BP,  "CP_SPARE1"),
    HILINK_REG_DEF(H25_CP_CSR20_ALLf,                                 CP_CSR20r,  CP_BASE + 0x50, 1, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "CP_CSR20"),
    HILINK_REG_DEF(H25_CP_SPARE2f,                                    CP_CSR20r,  CP_BASE + 0x50, 0, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "CP_SPARE2"),
    HILINK_REG_DEF(H25_CP_CSR21_ALLf,                                 CP_CSR21r,  CP_BASE + 0x54, 1, 0, 0,  32, 0,    0x0EF00008, HILINK_REG_VER_25BP,  "CP_CSR21"),
    HILINK_REG_DEF(H25_RV_CLK_ENf,                                    CP_CSR21r,  CP_BASE + 0x54, 0, 0, 31, 1,  0,    0x0,        HILINK_REG_VER_25BP,  "RV_CLK_EN"),
    HILINK_REG_DEF(H25_RV_TIMER_CLK_ENf,                              CP_CSR21r,  CP_BASE + 0x54, 0, 0, 30, 1,  0,    0x0,        HILINK_REG_VER_25BP,  "RV_TIMER_CLK_EN"),
    HILINK_REG_DEF(H25_RV_WDOG_CLK_ENf,                               CP_CSR21r,  CP_BASE + 0x54, 0, 0, 29, 1,  0,    0x0,        HILINK_REG_VER_25BP,  "RV_WDOG_CLK_EN"),
    HILINK_REG_DEF(H25_RV_CLK_SOFT_RSTNf,                             CP_CSR21r,  CP_BASE + 0x54, 0, 0, 28, 1,  0,    0x0,        HILINK_REG_VER_25BP,  "RV_CLK_SOFT_RSTN"),
    HILINK_REG_DEF(H25_RV_TIMER_CLK_SOFT_RSTNf,                       CP_CSR21r,  CP_BASE + 0x54, 0, 0, 27, 1,  0,    0x1,        HILINK_REG_VER_25BP,  "RV_TIMER_CLK_SOFT_RSTN"),
    HILINK_REG_DEF(H25_RV_WDOG_CLK_SOFT_RSTNf,                        CP_CSR21r,  CP_BASE + 0x54, 0, 0, 26, 1,  0,    0x1,        HILINK_REG_VER_25BP,  "RV_WDOG_CLK_SOFT_RSTN"),
    HILINK_REG_DEF(H25_TOP_FSM_SOFT_RSTNf,                            CP_CSR21r,  CP_BASE + 0x54, 0, 0, 25, 1,  0,    0x1,        HILINK_REG_VER_25BP,  "TOP_FSM_SOFT_RSTN"),
    HILINK_REG_DEF(H25_TOP_FSM_CLK_ENf,                               CP_CSR21r,  CP_BASE + 0x54, 0, 0, 24, 1,  0,    0x0,        HILINK_REG_VER_25BP,  "TOP_FSM_CLK_EN"),
    HILINK_REG_DEF(H25_PHY_MCLK_ENf,                                  CP_CSR21r,  CP_BASE + 0x54, 0, 0, 22, 2,  0,    0x3,        HILINK_REG_VER_25BP,  "PHY_MCLK_EN"),
    HILINK_REG_DEF(H25_PHY_SYS_CLK_ENf,                               CP_CSR21r,  CP_BASE + 0x54, 0, 0, 20, 2,  0,    0x3,        HILINK_REG_VER_25BP,  "PHY_SYS_CLK_EN"),
    HILINK_REG_DEF(H25_CORE_CLK_DIVf,                                 CP_CSR21r,  CP_BASE + 0x54, 0, 0, 19, 1,  0,    0x0,        HILINK_REG_VER_25BP,  "CORE_CLK_DIV"),
    HILINK_REG_DEF(H25_PHY_MCLK_DIVf,                                 CP_CSR21r,  CP_BASE + 0x54, 0, 0, 15, 4,  0,    0x0,        HILINK_REG_VER_25BP,  "PHY_MCLK_DIV"),
    HILINK_REG_DEF(H25_RV_TIMER_CLK_DIVf,                             CP_CSR21r,  CP_BASE + 0x54, 0, 0, 6,  4,  0,    0x0,        HILINK_REG_VER_25BP,  "RV_TIMER_CLK_DIV"),
    HILINK_REG_DEF(H25_MCLK_CLK_SELf,                                 CP_CSR21r,  CP_BASE + 0x54, 0, 0, 4,  2,  0,    0x0,        HILINK_REG_VER_25BP,  "MCLK_CLK_SEL"),
    HILINK_REG_DEF(H25_MCLK_SOURCE_SELf,                              CP_CSR21r,  CP_BASE + 0x54, 0, 0, 2,  2,  0,    0x2,        HILINK_REG_VER_25BP,  "MCLK_SOURCE_SEL"),
    HILINK_REG_DEF(H25_CORE_CLK_SELf,                                 CP_CSR21r,  CP_BASE + 0x54, 0, 0, 0,  2,  0,    0x0,        HILINK_REG_VER_25BP,  "CORE_CLK_SEL"),
    HILINK_REG_DEF(H25_CP_CSR22_ALLf,                                 CP_CSR22r,  CP_BASE + 0x58, 1, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "CP_CSR22"),
    HILINK_REG_DEF(H25_ITCM_RGN_START_ADDRf,                          CP_CSR22r,  CP_BASE + 0x58, 0, 0, 0,  20, 0,    0x00000,    HILINK_REG_VER_25BP,  "ITCM_RGN_START_ADDR"),
    HILINK_REG_DEF(H25_CP_CSR23_ALLf,                                 CP_CSR23r,  CP_BASE + 0x5c, 1, 0, 0,  32, 0,    0x0000001F, HILINK_REG_VER_25BP,  "CP_CSR23"),
    HILINK_REG_DEF(H25_ITCM_RGN_END_ADDRf,                            CP_CSR23r,  CP_BASE + 0x5c, 0, 0, 0,  20, 0,    0x0001F,    HILINK_REG_VER_25BP,  "ITCM_RGN_END_ADDR"),
    HILINK_REG_DEF(H25_CP_CSR24_ALLf,                                 CP_CSR24r,  CP_BASE + 0x60, 1, 0, 0,  32, 0,    0x00000020, HILINK_REG_VER_25BP,  "CP_CSR24"),
    HILINK_REG_DEF(H25_DTCM_RGN_START_ADDRf,                          CP_CSR24r,  CP_BASE + 0x60, 0, 0, 0,  20, 0,    0x00020,    HILINK_REG_VER_25BP,  "DTCM_RGN_START_ADDR"),
    HILINK_REG_DEF(H25_CP_CSR25_ALLf,                                 CP_CSR25r,  CP_BASE + 0x64, 1, 0, 0,  32, 0,    0x0000003F, HILINK_REG_VER_25BP,  "CP_CSR25"),
    HILINK_REG_DEF(H25_DTCM_RGN_END_ADDRf,                            CP_CSR25r,  CP_BASE + 0x64, 0, 0, 0,  20, 0,    0x0003F,    HILINK_REG_VER_25BP,  "DTCM_RGN_END_ADDR"),
    HILINK_REG_DEF(H25_CP_CSR26_ALLf,                                 CP_CSR26r,  CP_BASE + 0x68, 1, 0, 0,  32, 0,    0x00010000, HILINK_REG_VER_25BP,  "CP_CSR26"),
    HILINK_REG_DEF(H25_AHB_RGN_START_ADDRf,                           CP_CSR26r,  CP_BASE + 0x68, 0, 0, 0,  20, 0,    0x10000,    HILINK_REG_VER_25BP,  "AHB_RGN_START_ADDR"),
    HILINK_REG_DEF(H25_CP_CSR27_ALLf,                                 CP_CSR27r,  CP_BASE + 0x6c, 1, 0, 0,  32, 0,    0x00013FFF, HILINK_REG_VER_25BP,  "CP_CSR27"),
    HILINK_REG_DEF(H25_AHB_RGN_END_ADDRf,                             CP_CSR27r,  CP_BASE + 0x6c, 0, 0, 0,  20, 0,    0x13FFF,    HILINK_REG_VER_25BP,  "AHB_RGN_END_ADDR"),
    HILINK_REG_DEF(H25_CP_CSR28_ALLf,                                 CP_CSR28r,  CP_BASE + 0x70, 1, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "CP_CSR28"),
    HILINK_REG_DEF(H25_POR_RST_PCf,                                   CP_CSR28r,  CP_BASE + 0x70, 0, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "POR_RST_PC"),
    HILINK_REG_DEF(H25_CP_CSR29_ALLf,                                 CP_CSR29r,  CP_BASE + 0x74, 1, 0, 0,  32, 0,    0xFFFFFFFF, HILINK_REG_VER_25BP,  "CP_CSR29"),
    HILINK_REG_DEF(H25_TIMER_THRf,                                    CP_CSR29r,  CP_BASE + 0x74, 0, 0, 0,  32, 0,    0xFFFFFFFF, HILINK_REG_VER_25BP,  "TIMER_THR"),
    HILINK_REG_DEF(H25_CP_CSR30_ALLf,                                 CP_CSR30r,  CP_BASE + 0x78, 1, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "CP_CSR30"),
    HILINK_REG_DEF(H25_TIMER_CNTf,                                    CP_CSR30r,  CP_BASE + 0x78, 0, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "TIMER_CNT"),
    HILINK_REG_DEF(H25_CP_CSR31_ALLf,                                 CP_CSR31r,  CP_BASE + 0x7c, 1, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "CP_CSR31"),
    HILINK_REG_DEF(H25_CORE_IRF_STACK_POINTERf,                       CP_CSR31r,  CP_BASE + 0x7c, 0, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "CORE_IRF_STACK_POINTER"),
    HILINK_REG_DEF(H25_CP_CSR32_ALLf,                                 CP_CSR32r,  CP_BASE + 0x80, 1, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "CP_CSR32"),
    HILINK_REG_DEF(H25_CORE_PCf,                                      CP_CSR32r,  CP_BASE + 0x80, 0, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "CORE_PC"),
    HILINK_REG_DEF(H25_CP_CSR33_ALLf,                                 CP_CSR33r,  CP_BASE + 0x84, 1, 0, 0,  32, 0,    0x407FFFFF, HILINK_REG_VER_25BP,  "CP_CSR33"),
    HILINK_REG_DEF(H25_CORE_WAITf,                                    CP_CSR33r,  CP_BASE + 0x84, 0, 0, 30, 1,  0,    0x1,        HILINK_REG_VER_25BP,  "CORE_WAIT"),
    HILINK_REG_DEF(H25_TIMER_STARTf,                                  CP_CSR33r,  CP_BASE + 0x84, 0, 0, 29, 1,  0,    0x0,        HILINK_REG_VER_25BP,  "TIMER_START"),
    HILINK_REG_DEF(H25_TIMER_STOPf,                                   CP_CSR33r,  CP_BASE + 0x84, 0, 0, 28, 1,  0,    0x0,        HILINK_REG_VER_25BP,  "TIMER_STOP"),
    HILINK_REG_DEF(H25_WDOG_ENAf,                                     CP_CSR33r,  CP_BASE + 0x84, 0, 0, 27, 1,  0,    0x0,        HILINK_REG_VER_25BP,  "WDOG_ENA"),
    HILINK_REG_DEF(H25_WDOG_LOADf,                                    CP_CSR33r,  CP_BASE + 0x84, 0, 0, 26, 1,  0,    0x0,        HILINK_REG_VER_25BP,  "WDOG_LOAD"),
    HILINK_REG_DEF(H25_CORE_SLEEP_MODEf,                              CP_CSR33r,  CP_BASE + 0x84, 0, 0, 25, 1,  0,    0x0,        HILINK_REG_VER_25BP,  "CORE_SLEEP_MODE"),
    HILINK_REG_DEF(H25_CORE_DEBUG_MODEf,                              CP_CSR33r,  CP_BASE + 0x84, 0, 0, 24, 1,  0,    0x0,        HILINK_REG_VER_25BP,  "CORE_DEBUG_MODE"),
    HILINK_REG_DEF(H25_CODE_HARD_FAULT_MODEf,                         CP_CSR33r,  CP_BASE + 0x84, 0, 0, 23, 1,  0,    0x0,        HILINK_REG_VER_25BP,  "CODE_HARD_FAULT_MODE"),
    HILINK_REG_DEF(H25_WDOG_LOAD_DATAf,                               CP_CSR33r,  CP_BASE + 0x84, 0, 0, 0,  23, 0,    0x7FFFFF,   HILINK_REG_VER_25BP,  "WDOG_LOAD_DATA"),
    HILINK_REG_DEF(H25_CP_CSR34_ALLf,                                 CP_CSR34r,  CP_BASE + 0x88, 1, 0, 0,  32, 0,    0x00002008, HILINK_REG_VER_25BP,  "CP_CSR34"),
    HILINK_REG_DEF(H25_HVCC_VOLTAGE_SEL_FROMCPf,                      CP_CSR34r,  CP_BASE + 0x88, 0, 0, 20, 1,  0,    0x0,        HILINK_REG_VER_25BP,  "HVCC_VOLTAGE_SEL_FROMCP"),
    HILINK_REG_DEF(H25_CS1_RCD_CLK_SOURCE_SEL_FROMCPf,                CP_CSR34r,  CP_BASE + 0x88, 0, 0, 19, 1,  0,    0x0,        HILINK_REG_VER_25BP,  "CS1_RCD_CLK_SOURCE_SEL_FROMCP"),
    HILINK_REG_DEF(H25_CS1_RCVLDO_VREF_SOURCE_SEL_FROMCPf,            CP_CSR34r,  CP_BASE + 0x88, 0, 0, 18, 1,  0,    0x0,        HILINK_REG_VER_25BP,  "CS1_RCVLDO_VREF_SOURCE_SEL_FROMCP"),
    HILINK_REG_DEF(H25_CS1_RCD_X2N_FROMCPf,                           CP_CSR34r,  CP_BASE + 0x88, 0, 0, 16, 2,  0,    0x0,        HILINK_REG_VER_25BP,  "CS1_RCD_X2N_FROMCP"),
    HILINK_REG_DEF(H25_CS1_RCD_X2S_FROMCPf,                           CP_CSR34r,  CP_BASE + 0x88, 0, 0, 14, 2,  0,    0x0,        HILINK_REG_VER_25BP,  "CS1_RCD_X2S_FROMCP"),
    HILINK_REG_DEF(H25_CS1_REFCLK_PWRDNB_FROMCPf,                     CP_CSR34r,  CP_BASE + 0x88, 0, 0, 13, 1,  0,    0x1,        HILINK_REG_VER_25BP,  "CS1_REFCLK_PWRDNB_FROMCP"),
    HILINK_REG_DEF(H25_CS1_REFCLK_SEL_FROMCPf,                        CP_CSR34r,  CP_BASE + 0x88, 0, 0, 10, 3,  0,    0x0,        HILINK_REG_VER_25BP,  "CS1_REFCLK_SEL_FROMCP"),
    HILINK_REG_DEF(H25_CS0_RCD_CLK_SOURCE_SEL_FROMCPf,                CP_CSR34r,  CP_BASE + 0x88, 0, 0, 9,  1,  0,    0x0,        HILINK_REG_VER_25BP,  "CS0_RCD_CLK_SOURCE_SEL_FROMCP"),
    HILINK_REG_DEF(H25_CS0_RCVLDO_VREF_SOURCE_SEL_FROMCPf,            CP_CSR34r,  CP_BASE + 0x88, 0, 0, 8,  1,  0,    0x0,        HILINK_REG_VER_25BP,  "CS0_RCVLDO_VREF_SOURCE_SEL_FROMCP"),
    HILINK_REG_DEF(H25_CS0_RCD_X2N_FROMCPf,                           CP_CSR34r,  CP_BASE + 0x88, 0, 0, 6,  2,  0,    0x0,        HILINK_REG_VER_25BP,  "CS0_RCD_X2N_FROMCP"),
    HILINK_REG_DEF(H25_CS0_RCD_X2S_FROMCPf,                           CP_CSR34r,  CP_BASE + 0x88, 0, 0, 4,  2,  0,    0x0,        HILINK_REG_VER_25BP,  "CS0_RCD_X2S_FROMCP"),
    HILINK_REG_DEF(H25_CS0_REFCLK_PWRDNB_FROMCPf,                     CP_CSR34r,  CP_BASE + 0x88, 0, 0, 3,  1,  0,    0x1,        HILINK_REG_VER_25BP,  "CS0_REFCLK_PWRDNB_FROMCP"),
    HILINK_REG_DEF(H25_CS0_REFCLK_SEL_FROMCPf,                        CP_CSR34r,  CP_BASE + 0x88, 0, 0, 0,  3,  0,    0x0,        HILINK_REG_VER_25BP,  "CS0_REFCLK_SEL_FROMCP"),
    HILINK_REG_DEF(H25_CP_CSR35_ALLf,                                 CP_CSR35r,  CP_BASE + 0x8c, 1, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "CP_CSR35"),
    HILINK_REG_DEF(H25_RX5_SPARE_IN_FROMCPf,                          CP_CSR35r,  CP_BASE + 0x8c, 0, 0, 30, 2,  0,    0x0,        HILINK_REG_VER_25BP,  "RX5_SPARE_IN_FROMCP"),
    HILINK_REG_DEF(H25_RX4_SPARE_IN_FROMCPf,                          CP_CSR35r,  CP_BASE + 0x8c, 0, 0, 28, 2,  0,    0x0,        HILINK_REG_VER_25BP,  "RX4_SPARE_IN_FROMCP"),
    HILINK_REG_DEF(H25_RX3_SPARE_IN_FROMCPf,                          CP_CSR35r,  CP_BASE + 0x8c, 0, 0, 26, 2,  0,    0x0,        HILINK_REG_VER_25BP,  "RX3_SPARE_IN_FROMCP"),
    HILINK_REG_DEF(H25_RX2_SPARE_IN_FROMCPf,                          CP_CSR35r,  CP_BASE + 0x8c, 0, 0, 24, 2,  0,    0x0,        HILINK_REG_VER_25BP,  "RX2_SPARE_IN_FROMCP"),
    HILINK_REG_DEF(H25_RX1_SPARE_IN_FROMCPf,                          CP_CSR35r,  CP_BASE + 0x8c, 0, 0, 22, 2,  0,    0x0,        HILINK_REG_VER_25BP,  "RX1_SPARE_IN_FROMCP"),
    HILINK_REG_DEF(H25_RX0_SPARE_IN_FROMCPf,                          CP_CSR35r,  CP_BASE + 0x8c, 0, 0, 20, 2,  0,    0x0,        HILINK_REG_VER_25BP,  "RX0_SPARE_IN_FROMCP"),
    HILINK_REG_DEF(H25_TX7_SPARE_IN_FROMCPf,                          CP_CSR35r,  CP_BASE + 0x8c, 0, 0, 18, 2,  0,    0x0,        HILINK_REG_VER_25BP,  "TX7_SPARE_IN_FROMCP"),
    HILINK_REG_DEF(H25_TX6_SPARE_IN_FROMCPf,                          CP_CSR35r,  CP_BASE + 0x8c, 0, 0, 16, 2,  0,    0x0,        HILINK_REG_VER_25BP,  "TX6_SPARE_IN_FROMCP"),
    HILINK_REG_DEF(H25_TX5_SPARE_IN_FROMCPf,                          CP_CSR35r,  CP_BASE + 0x8c, 0, 0, 14, 2,  0,    0x0,        HILINK_REG_VER_25BP,  "TX5_SPARE_IN_FROMCP"),
    HILINK_REG_DEF(H25_TX4_SPARE_IN_FROMCPf,                          CP_CSR35r,  CP_BASE + 0x8c, 0, 0, 12, 2,  0,    0x0,        HILINK_REG_VER_25BP,  "TX4_SPARE_IN_FROMCP"),
    HILINK_REG_DEF(H25_TX3_SPARE_IN_FROMCPf,                          CP_CSR35r,  CP_BASE + 0x8c, 0, 0, 10, 2,  0,    0x0,        HILINK_REG_VER_25BP,  "TX3_SPARE_IN_FROMCP"),
    HILINK_REG_DEF(H25_TX2_SPARE_IN_FROMCPf,                          CP_CSR35r,  CP_BASE + 0x8c, 0, 0, 8,  2,  0,    0x0,        HILINK_REG_VER_25BP,  "TX2_SPARE_IN_FROMCP"),
    HILINK_REG_DEF(H25_TX1_SPARE_IN_FROMCPf,                          CP_CSR35r,  CP_BASE + 0x8c, 0, 0, 6,  2,  0,    0x0,        HILINK_REG_VER_25BP,  "TX1_SPARE_IN_FROMCP"),
    HILINK_REG_DEF(H25_TX0_SPARE_IN_FROMCPf,                          CP_CSR35r,  CP_BASE + 0x8c, 0, 0, 4,  2,  0,    0x0,        HILINK_REG_VER_25BP,  "TX0_SPARE_IN_FROMCP"),
    HILINK_REG_DEF(H25_CS1_SPARE_IN_FROMCPf,                          CP_CSR35r,  CP_BASE + 0x8c, 0, 0, 2,  2,  0,    0x0,        HILINK_REG_VER_25BP,  "CS1_SPARE_IN_FROMCP"),
    HILINK_REG_DEF(H25_CS0_SPARE_IN_FROMCPf,                          CP_CSR35r,  CP_BASE + 0x8c, 0, 0, 0,  2,  0,    0x0,        HILINK_REG_VER_25BP,  "CS0_SPARE_IN_FROMCP"),
    HILINK_REG_DEF(H25_CP_CSR36_ALLf,                                 CP_CSR36r,  CP_BASE + 0x90, 1, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "CP_CSR36"),
    HILINK_REG_DEF(H25_RX3_SPARE_OUT_FROMCPf,                         CP_CSR36r,  CP_BASE + 0x90, 0, 0, 30, 2,  0,    0x0,        HILINK_REG_VER_25BP,  "RX3_SPARE_OUT_FROMCP"),
    HILINK_REG_DEF(H25_RX2_SPARE_OUT_FROMCPf,                         CP_CSR36r,  CP_BASE + 0x90, 0, 0, 28, 2,  0,    0x0,        HILINK_REG_VER_25BP,  "RX2_SPARE_OUT_FROMCP"),
    HILINK_REG_DEF(H25_RX1_SPARE_OUT_FROMCPf,                         CP_CSR36r,  CP_BASE + 0x90, 0, 0, 26, 2,  0,    0x0,        HILINK_REG_VER_25BP,  "RX1_SPARE_OUT_FROMCP"),
    HILINK_REG_DEF(H25_RX0_SPARE_OUT_FROMCPf,                         CP_CSR36r,  CP_BASE + 0x90, 0, 0, 24, 2,  0,    0x0,        HILINK_REG_VER_25BP,  "RX0_SPARE_OUT_FROMCP"),
    HILINK_REG_DEF(H25_TX7_SPARE_OUT_FROMCPf,                         CP_CSR36r,  CP_BASE + 0x90, 0, 0, 22, 2,  0,    0x0,        HILINK_REG_VER_25BP,  "TX7_SPARE_OUT_FROMCP"),
    HILINK_REG_DEF(H25_TX6_SPARE_OUT_FROMCPf,                         CP_CSR36r,  CP_BASE + 0x90, 0, 0, 20, 2,  0,    0x0,        HILINK_REG_VER_25BP,  "TX6_SPARE_OUT_FROMCP"),
    HILINK_REG_DEF(H25_TX5_SPARE_OUT_FROMCPf,                         CP_CSR36r,  CP_BASE + 0x90, 0, 0, 18, 2,  0,    0x0,        HILINK_REG_VER_25BP,  "TX5_SPARE_OUT_FROMCP"),
    HILINK_REG_DEF(H25_TX4_SPARE_OUT_FROMCPf,                         CP_CSR36r,  CP_BASE + 0x90, 0, 0, 16, 2,  0,    0x0,        HILINK_REG_VER_25BP,  "TX4_SPARE_OUT_FROMCP"),
    HILINK_REG_DEF(H25_TX3_SPARE_OUT_FROMCPf,                         CP_CSR36r,  CP_BASE + 0x90, 0, 0, 14, 2,  0,    0x0,        HILINK_REG_VER_25BP,  "TX3_SPARE_OUT_FROMCP"),
    HILINK_REG_DEF(H25_TX2_SPARE_OUT_FROMCPf,                         CP_CSR36r,  CP_BASE + 0x90, 0, 0, 12, 2,  0,    0x0,        HILINK_REG_VER_25BP,  "TX2_SPARE_OUT_FROMCP"),
    HILINK_REG_DEF(H25_TX1_SPARE_OUT_FROMCPf,                         CP_CSR36r,  CP_BASE + 0x90, 0, 0, 10, 2,  0,    0x0,        HILINK_REG_VER_25BP,  "TX1_SPARE_OUT_FROMCP"),
    HILINK_REG_DEF(H25_TX0_SPARE_OUT_FROMCPf,                         CP_CSR36r,  CP_BASE + 0x90, 0, 0, 8,  2,  0,    0x0,        HILINK_REG_VER_25BP,  "TX0_SPARE_OUT_FROMCP"),
    HILINK_REG_DEF(H25_CS1_SPARE_OUT_FROMCPf,                         CP_CSR36r,  CP_BASE + 0x90, 0, 0, 6,  2,  0,    0x0,        HILINK_REG_VER_25BP,  "CS1_SPARE_OUT_FROMCP"),
    HILINK_REG_DEF(H25_CS0_SPARE_OUT_FROMCPf,                         CP_CSR36r,  CP_BASE + 0x90, 0, 0, 4,  2,  0,    0x0,        HILINK_REG_VER_25BP,  "CS0_SPARE_OUT_FROMCP"),
    HILINK_REG_DEF(H25_RX7_SPARE_IN_FROMCPf,                          CP_CSR36r,  CP_BASE + 0x90, 0, 0, 2,  2,  0,    0x0,        HILINK_REG_VER_25BP,  "RX7_SPARE_IN_FROMCP"),
    HILINK_REG_DEF(H25_RX6_SPARE_IN_FROMCPf,                          CP_CSR36r,  CP_BASE + 0x90, 0, 0, 0,  2,  0,    0x0,        HILINK_REG_VER_25BP,  "RX6_SPARE_IN_FROMCP"),
    HILINK_REG_DEF(H25_CP_CSR37_ALLf,                                 CP_CSR37r,  CP_BASE + 0x94, 1, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "CP_CSR37"),
    HILINK_REG_DEF(H25_RX7_SPARE_OUT_FROMCPf,                         CP_CSR37r,  CP_BASE + 0x94, 0, 0, 6,  2,  0,    0x0,        HILINK_REG_VER_25BP,  "RX7_SPARE_OUT_FROMCP"),
    HILINK_REG_DEF(H25_RX6_SPARE_OUT_FROMCPf,                         CP_CSR37r,  CP_BASE + 0x94, 0, 0, 4,  2,  0,    0x0,        HILINK_REG_VER_25BP,  "RX6_SPARE_OUT_FROMCP"),
    HILINK_REG_DEF(H25_RX5_SPARE_OUT_FROMCPf,                         CP_CSR37r,  CP_BASE + 0x94, 0, 0, 2,  2,  0,    0x0,        HILINK_REG_VER_25BP,  "RX5_SPARE_OUT_FROMCP"),
    HILINK_REG_DEF(H25_RX4_SPARE_OUT_FROMCPf,                         CP_CSR37r,  CP_BASE + 0x94, 0, 0, 0,  2,  0,    0x0,        HILINK_REG_VER_25BP,  "RX4_SPARE_OUT_FROMCP"),
    HILINK_REG_DEF(H25_CP_CSR38_ALLf,                                 CP_CSR38r,  CP_BASE + 0x98, 1, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "CP_CSR38"),
    HILINK_REG_DEF(H25_CP_CS_INT_SOURCEf,                             CP_CSR38r,  CP_BASE + 0x98, 0, 0, 11, 2,  0,    0x0,        HILINK_REG_VER_25BP,  "CP_CS_INT_SOURCE"),
    HILINK_REG_DEF(H25_CP_DDS_INT_SOURCEf,                            CP_CSR38r,  CP_BASE + 0x98, 0, 0, 7,  4,  0,    0x0,        HILINK_REG_VER_25BP,  "CP_DDS_INT_SOURCE"),
    HILINK_REG_DEF(H25_CP_SOFT_INT_SOURCEf,                           CP_CSR38r,  CP_BASE + 0x98, 0, 0, 6,  1,  0,    0x0,        HILINK_REG_VER_25BP,  "CP_SOFT_INT_SOURCE"),
    HILINK_REG_DEF(H25_TOP_FSM_POINTER_ERROR_INT_SOURCEf,             CP_CSR38r,  CP_BASE + 0x98, 0, 0, 5,  1,  0,    0x0,        HILINK_REG_VER_25BP,  "TOP_FSM_POINTER_ERROR_INT_SOURCE"),
    HILINK_REG_DEF(H25_TOP_FSM_CMD_ERROR_INT_SOURCEf,                 CP_CSR38r,  CP_BASE + 0x98, 0, 0, 4,  1,  0,    0x0,        HILINK_REG_VER_25BP,  "TOP_FSM_CMD_ERROR_INT_SOURCE"),
    HILINK_REG_DEF(H25_TOP_FSM_WAIT_OUT_FLAG_INT_SOURCEf,             CP_CSR38r,  CP_BASE + 0x98, 0, 0, 3,  1,  0,    0x0,        HILINK_REG_VER_25BP,  "TOP_FSM_WAIT_OUT_FLAG_INT_SOURCE"),
    HILINK_REG_DEF(H25_TOP_FSM_APB_SLVERR_INT_SOURCEf,                CP_CSR38r,  CP_BASE + 0x98, 0, 0, 2,  1,  0,    0x0,        HILINK_REG_VER_25BP,  "TOP_FSM_APB_SLVERR_INT_SOURCE"),
    HILINK_REG_DEF(H25_RV_APB_SLVERR_INT_SOURCEf,                     CP_CSR38r,  CP_BASE + 0x98, 0, 0, 1,  1,  0,    0x0,        HILINK_REG_VER_25BP,  "RV_APB_SLVERR_INT_SOURCE"),
    HILINK_REG_DEF(H25_RV_WDOG_INT_SOURCEf,                           CP_CSR38r,  CP_BASE + 0x98, 0, 0, 0,  1,  0,    0x0,        HILINK_REG_VER_25BP,  "RV_WDOG_INT_SOURCE"),
    HILINK_REG_DEF(H25_CP_CSR39_ALLf,                                 CP_CSR39r,  CP_BASE + 0x9c, 1, 0, 0,  32, 0,    0x00001FFF, HILINK_REG_VER_25BP,  "CP_CSR39"),
    HILINK_REG_DEF(H25_CP_CS_INT_MASKf,                               CP_CSR39r,  CP_BASE + 0x9c, 0, 0, 11, 2,  0,    0x3,        HILINK_REG_VER_25BP,  "CP_CS_INT_MASK"),
    HILINK_REG_DEF(H25_CP_DDS_INT_MASKf,                              CP_CSR39r,  CP_BASE + 0x9c, 0, 0, 7,  4,  0,    0xF,        HILINK_REG_VER_25BP,  "CP_DDS_INT_MASK"),
    HILINK_REG_DEF(H25_CP_SOFT_INT_MASKf,                             CP_CSR39r,  CP_BASE + 0x9c, 0, 0, 6,  1,  0,    0x1,        HILINK_REG_VER_25BP,  "CP_SOFT_INT_MASK"),
    HILINK_REG_DEF(H25_TOP_FSM_POINTER_ERROR_INT_MASKf,               CP_CSR39r,  CP_BASE + 0x9c, 0, 0, 5,  1,  0,    0x1,        HILINK_REG_VER_25BP,  "TOP_FSM_POINTER_ERROR_INT_MASK"),
    HILINK_REG_DEF(H25_TOP_FSM_CMD_ERROR_INT_MASKf,                   CP_CSR39r,  CP_BASE + 0x9c, 0, 0, 4,  1,  0,    0x1,        HILINK_REG_VER_25BP,  "TOP_FSM_CMD_ERROR_INT_MASK"),
    HILINK_REG_DEF(H25_TOP_FSM_WAIT_OUT_FLAG_INT_MASKf,               CP_CSR39r,  CP_BASE + 0x9c, 0, 0, 3,  1,  0,    0x1,        HILINK_REG_VER_25BP,  "TOP_FSM_WAIT_OUT_FLAG_INT_MASK"),
    HILINK_REG_DEF(H25_TOP_FSM_APB_SLVERR_INT_MASKf,                  CP_CSR39r,  CP_BASE + 0x9c, 0, 0, 2,  1,  0,    0x1,        HILINK_REG_VER_25BP,  "TOP_FSM_APB_SLVERR_INT_MASK"),
    HILINK_REG_DEF(H25_RV_APB_SLVERR_INT_MASKf,                       CP_CSR39r,  CP_BASE + 0x9c, 0, 0, 1,  1,  0,    0x1,        HILINK_REG_VER_25BP,  "RV_APB_SLVERR_INT_MASK"),
    HILINK_REG_DEF(H25_RV_WDOG_INT_MASKf,                             CP_CSR39r,  CP_BASE + 0x9c, 0, 0, 0,  1,  0,    0x1,        HILINK_REG_VER_25BP,  "RV_WDOG_INT_MASK"),
    HILINK_REG_DEF(H25_CP_CSR40_ALLf,                                 CP_CSR40r,  CP_BASE + 0xa0, 1, 0, 0,  32, 0,    0x00000000, HILINK_REG_VER_25BP,  "CP_CSR40"),
    HILINK_REG_DEF(H25_SDS_INTf,                                      CP_CSR40r,  CP_BASE + 0xa0, 0, 0, 13, 1,  0,    0x0,        HILINK_REG_VER_25BP,  "SDS_INT"),
    HILINK_REG_DEF(H25_CP_CS_INTf,                                    CP_CSR40r,  CP_BASE + 0xa0, 0, 0, 11, 2,  0,    0x0,        HILINK_REG_VER_25BP,  "CP_CS_INT"),
    HILINK_REG_DEF(H25_CP_DDS_INTf,                                   CP_CSR40r,  CP_BASE + 0xa0, 0, 0, 7,  4,  0,    0x0,        HILINK_REG_VER_25BP,  "CP_DDS_INT"),
    HILINK_REG_DEF(H25_CP_SOFT_INTf,                                  CP_CSR40r,  CP_BASE + 0xa0, 0, 0, 6,  1,  0,    0x0,        HILINK_REG_VER_25BP,  "CP_SOFT_INT"),
    HILINK_REG_DEF(H25_TOP_FSM_POINTER_ERROR_INTf,                    CP_CSR40r,  CP_BASE + 0xa0, 0, 0, 5,  1,  0,    0x0,        HILINK_REG_VER_25BP,  "TOP_FSM_POINTER_ERROR_INT"),
    HILINK_REG_DEF(H25_TOP_FSM_CMD_ERROR_INTf,                        CP_CSR40r,  CP_BASE + 0xa0, 0, 0, 4,  1,  0,    0x0,        HILINK_REG_VER_25BP,  "TOP_FSM_CMD_ERROR_INT"),
    HILINK_REG_DEF(H25_TOP_FSM_WAIT_OUT_FLAG_INTf,                    CP_CSR40r,  CP_BASE + 0xa0, 0, 0, 3,  1,  0,    0x0,        HILINK_REG_VER_25BP,  "TOP_FSM_WAIT_OUT_FLAG_INT"),
    HILINK_REG_DEF(H25_TOP_FSM_APB_SLVERR_INTf,                       CP_CSR40r,  CP_BASE + 0xa0, 0, 0, 2,  1,  0,    0x0,        HILINK_REG_VER_25BP,  "TOP_FSM_APB_SLVERR_INT"),
    HILINK_REG_DEF(H25_RV_APB_SLVERR_INTf,                            CP_CSR40r,  CP_BASE + 0xa0, 0, 0, 1,  1,  0,    0x0,        HILINK_REG_VER_25BP,  "RV_APB_SLVERR_INT"),
    HILINK_REG_DEF(H25_RV_WDOG_INTf,                                  CP_CSR40r,  CP_BASE + 0xa0, 0, 0, 0,  1,  0,    0x0,        HILINK_REG_VER_25BP,  "RV_WDOG_INT"),
    HILINK_REG_DEF(H25_CS_CSR0_ALLf,                                  CS_CSR0r,   CS_BASE + 0x0, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "CS_CSR0"),
    HILINK_REG_DEF(H25_CS_ANA_IDf,                                    CS_CSR0r,   CS_BASE + 0x0, 0, 0, 0,  6,  0x400,    0x00,       HILINK_REG_VER_25BP,  "CS_ANA_ID"),
    HILINK_REG_DEF(H25_CS_CSR1_ALLf,                                  CS_CSR1r,   CS_BASE + 0x4, 1, 0, 0,  32, 0x400,    0x0000001F, HILINK_REG_VER_25BP,  "CS_CSR1"),
    HILINK_REG_DEF(H25_CS_RWREG_CLK_ONLINE_ENf,                       CS_CSR1r,   CS_BASE + 0x4, 0, 0, 20, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_RWREG_CLK_ONLINE_EN"),
    HILINK_REG_DEF(H25_LCPLL_REFCLK_REQ_Nf,                           CS_CSR1r,   CS_BASE + 0x4, 0, 0, 19, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_REFCLK_REQ_N"),
    HILINK_REG_DEF(H25_LCPLL_REFCLKD_ENf,                             CS_CSR1r,   CS_BASE + 0x4, 0, 0, 18, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_REFCLKD_EN"),
    HILINK_REG_DEF(H25_LCPLL_REFCLKD_GATEf,                           CS_CSR1r,   CS_BASE + 0x4, 0, 0, 17, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_REFCLKD_GATE"),
    HILINK_REG_DEF(H25_LCPLL_MCLK_ENf,                                CS_CSR1r,   CS_BASE + 0x4, 0, 0, 16, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_MCLK_EN"),
    HILINK_REG_DEF(H25_LCPLL_MCLK_GATEf,                              CS_CSR1r,   CS_BASE + 0x4, 0, 0, 15, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_MCLK_GATE"),
    HILINK_REG_DEF(H25_LCPLL_LIFECLK_ENf,                             CS_CSR1r,   CS_BASE + 0x4, 0, 0, 14, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_LIFECLK_EN"),
    HILINK_REG_DEF(H25_LCPLL_LIFECLK_GATEf,                           CS_CSR1r,   CS_BASE + 0x4, 0, 0, 13, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_LIFECLK_GATE"),
    HILINK_REG_DEF(H25_LCPLL_SSC_CLK_ENf,                             CS_CSR1r,   CS_BASE + 0x4, 0, 0, 12, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_SSC_CLK_EN"),
    HILINK_REG_DEF(H25_LCPLL_OLT_CLK_ENf,                             CS_CSR1r,   CS_BASE + 0x4, 0, 0, 11, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_OLT_CLK_EN"),
    HILINK_REG_DEF(H25_LCPLL_AFC_CLK_ENf,                             CS_CSR1r,   CS_BASE + 0x4, 0, 0, 10, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_AFC_CLK_EN"),
    HILINK_REG_DEF(H25_LCPLL_CKV_ENf,                                 CS_CSR1r,   CS_BASE + 0x4, 0, 0, 9,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_CKV_EN"),
    HILINK_REG_DEF(H25_LCPLL_CKV_GATEf,                               CS_CSR1r,   CS_BASE + 0x4, 0, 0, 8,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_CKV_GATE"),
    HILINK_REG_DEF(H25_LCPLL_KCKD_HS_PRE_DIVf,                        CS_CSR1r,   CS_BASE + 0x4, 0, 0, 7,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_KCKD_HS_PRE_DIV"),
    HILINK_REG_DEF(H25_LCPLL_KCKD_HS_DIVf,                            CS_CSR1r,   CS_BASE + 0x4, 0, 0, 6,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_KCKD_HS_DIV"),
    HILINK_REG_DEF(H25_LCPLL_KREF_DIVf,                               CS_CSR1r,   CS_BASE + 0x4, 0, 0, 4,  2,  0x400,    0x1,        HILINK_REG_VER_25BP,  "LCPLL_KREF_DIV"),
    HILINK_REG_DEF(H25_LCPLL_SOFT_RSTNf,                              CS_CSR1r,   CS_BASE + 0x4, 0, 0, 3,  1,  0x400,    0x1,        HILINK_REG_VER_25BP,  "LCPLL_SOFT_RSTN"),
    HILINK_REG_DEF(H25_CS_SOFT_RSTNf,                                 CS_CSR1r,   CS_BASE + 0x4, 0, 0, 2,  1,  0x400,    0x1,        HILINK_REG_VER_25BP,  "CS_SOFT_RSTN"),
    HILINK_REG_DEF(H25_CS_LLD_SOFT_RSTNf,                             CS_CSR1r,   CS_BASE + 0x4, 0, 0, 1,  1,  0x400,    0x1,        HILINK_REG_VER_25BP,  "CS_LLD_SOFT_RSTN"),
    HILINK_REG_DEF(H25_CS_CALIB_SOFT_RSTNf,                           CS_CSR1r,   CS_BASE + 0x4, 0, 0, 0,  1,  0x400,    0x1,        HILINK_REG_VER_25BP,  "CS_CALIB_SOFT_RSTN"),
    HILINK_REG_DEF(H25_CS_CSR2_ALLf,                                  CS_CSR2r,   CS_BASE + 0x8, 1, 0, 0,  32, 0x400,    0x0001069E, HILINK_REG_VER_25BP,  "CS_CSR2"),
    HILINK_REG_DEF(H25_CS_ADC_CLK_ENf,                                CS_CSR2r,   CS_BASE + 0x8, 0, 0, 16, 1,  0x400,    0x1,        HILINK_REG_VER_25BP,  "CS_ADC_CLK_EN"),
    HILINK_REG_DEF(H25_CS_LLD_CLK_SELf,                               CS_CSR2r,   CS_BASE + 0x8, 0, 0, 15, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_LLD_CLK_SEL"),
    HILINK_REG_DEF(H25_CS_LLD_CLK_ENf,                                CS_CSR2r,   CS_BASE + 0x8, 0, 0, 14, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_LLD_CLK_EN"),
    HILINK_REG_DEF(H25_CS_BOOSTOSC_DIVOUT_CLK_ENf,                    CS_CSR2r,   CS_BASE + 0x8, 0, 0, 13, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BOOSTOSC_DIVOUT_CLK_EN"),
    HILINK_REG_DEF(H25_CS_BOOSTOSC_DIVOUT_CLK_GATEf,                  CS_CSR2r,   CS_BASE + 0x8, 0, 0, 12, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BOOSTOSC_DIVOUT_CLK_GATE"),
    HILINK_REG_DEF(H25_CS_BOOSTOSC_CAL_AFC_SELf,                      CS_CSR2r,   CS_BASE + 0x8, 0, 0, 11, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BOOSTOSC_CAL_AFC_SEL"),
    HILINK_REG_DEF(H25_CS_BOOSTOSC_CAL_AFC_DIVf,                      CS_CSR2r,   CS_BASE + 0x8, 0, 0, 9,  2,  0x400,    0x3,        HILINK_REG_VER_25BP,  "CS_BOOSTOSC_CAL_AFC_DIV"),
    HILINK_REG_DEF(H25_CS_LIFE_CLK_DIVf,                              CS_CSR2r,   CS_BASE + 0x8, 0, 0, 8,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_LIFE_CLK_DIV"),
    HILINK_REG_DEF(H25_CS_ADC_CLK_DIV_RATIOf,                         CS_CSR2r,   CS_BASE + 0x8, 0, 0, 1,  7,  0x400,    0x4F,       HILINK_REG_VER_25BP,  "CS_ADC_CLK_DIV_RATIO"),
    HILINK_REG_DEF(H25_CS_CALIB_CLK_ENf,                              CS_CSR2r,   CS_BASE + 0x8, 0, 0, 0,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_CALIB_CLK_EN"),
    HILINK_REG_DEF(H25_CS_CSR3_ALLf,                                  CS_CSR3r,   CS_BASE + 0xc, 1, 0, 0,  32, 0x400,    0x0002C000, HILINK_REG_VER_25BP,  "CS_CSR3"),
    HILINK_REG_DEF(H25_LCPLL_ADPLL_LOCK_FLAGf,                        CS_CSR3r,   CS_BASE + 0xc, 0, 0, 20, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_ADPLL_LOCK_FLAG"),
    HILINK_REG_DEF(H25_LCPLL_ADPLL_ENf,                               CS_CSR3r,   CS_BASE + 0xc, 0, 0, 19, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_ADPLL_EN"),
    HILINK_REG_DEF(H25_LCPLL_FAST_LOCK_MODEf,                         CS_CSR3r,   CS_BASE + 0xc, 0, 0, 18, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_FAST_LOCK_MODE"),
    HILINK_REG_DEF(H25_LCPLL_PHS_ERR_FLAG_GEN_MODEf,                  CS_CSR3r,   CS_BASE + 0xc, 0, 0, 17, 1,  0x400,    0x1,        HILINK_REG_VER_25BP,  "LCPLL_PHS_ERR_FLAG_GEN_MODE"),
    HILINK_REG_DEF(H25_LCPLL_UNLOCK2INIT_FLAG_GEN_SRCf,               CS_CSR3r,   CS_BASE + 0xc, 0, 0, 16, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_UNLOCK2INIT_FLAG_GEN_SRC"),
    HILINK_REG_DEF(H25_LCPLL_PACQ_ENf,                                CS_CSR3r,   CS_BASE + 0xc, 0, 0, 15, 1,  0x400,    0x1,        HILINK_REG_VER_25BP,  "LCPLL_PACQ_EN"),
    HILINK_REG_DEF(H25_LCPLL_SSC4KCAL_ENf,                            CS_CSR3r,   CS_BASE + 0xc, 0, 0, 14, 1,  0x400,    0x1,        HILINK_REG_VER_25BP,  "LCPLL_SSC4KCAL_EN"),
    HILINK_REG_DEF(H25_LCPLL_ACQ2INIT_ENf,                            CS_CSR3r,   CS_BASE + 0xc, 0, 0, 13, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_ACQ2INIT_EN"),
    HILINK_REG_DEF(H25_LCPLL_UNLOCK2ACQ_ENf,                          CS_CSR3r,   CS_BASE + 0xc, 0, 0, 12, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_UNLOCK2ACQ_EN"),
    HILINK_REG_DEF(H25_LCPLL_UNLOCK2INIT_ENf,                         CS_CSR3r,   CS_BASE + 0xc, 0, 0, 11, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_UNLOCK2INIT_EN"),
    HILINK_REG_DEF(H25_LCPLL_LOCK2UNLOCK_CNT_ENf,                     CS_CSR3r,   CS_BASE + 0xc, 0, 0, 10, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_LOCK2UNLOCK_CNT_EN"),
    HILINK_REG_DEF(H25_LCPLL_UNLOCK2INIT_CNT_ENf,                     CS_CSR3r,   CS_BASE + 0xc, 0, 0, 9,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_UNLOCK2INIT_CNT_EN"),
    HILINK_REG_DEF(H25_LCPLL_UNLOCK2ACQ_CNT_ENf,                      CS_CSR3r,   CS_BASE + 0xc, 0, 0, 8,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_UNLOCK2ACQ_CNT_EN"),
    HILINK_REG_DEF(H25_LCPLL_ACQ2INIT_CNT_ENf,                        CS_CSR3r,   CS_BASE + 0xc, 0, 0, 7,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_ACQ2INIT_CNT_EN"),
    HILINK_REG_DEF(H25_LCPLL_LOCK2UNLOCK_CNT_CLRf,                    CS_CSR3r,   CS_BASE + 0xc, 0, 0, 6,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_LOCK2UNLOCK_CNT_CLR"),
    HILINK_REG_DEF(H25_LCPLL_UNLOCK2INIT_CNT_CLRf,                    CS_CSR3r,   CS_BASE + 0xc, 0, 0, 5,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_UNLOCK2INIT_CNT_CLR"),
    HILINK_REG_DEF(H25_LCPLL_UNLOCK2ACQ_CNT_CLRf,                     CS_CSR3r,   CS_BASE + 0xc, 0, 0, 4,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_UNLOCK2ACQ_CNT_CLR"),
    HILINK_REG_DEF(H25_LCPLL_ACQ2INIT_CNT_CLRf,                       CS_CSR3r,   CS_BASE + 0xc, 0, 0, 3,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_ACQ2INIT_CNT_CLR"),
    HILINK_REG_DEF(H25_LCPLL_ADPLL_LOCK_SOURCE_SELf,                  CS_CSR3r,   CS_BASE + 0xc, 0, 0, 2,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_ADPLL_LOCK_SOURCE_SEL"),
    HILINK_REG_DEF(H25_LCPLL_ADPLL_RO_REFRESHf,                       CS_CSR3r,   CS_BASE + 0xc, 0, 0, 0,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_ADPLL_RO_REFRESH"),
    HILINK_REG_DEF(H25_CS_CSR4_ALLf,                                  CS_CSR4r,   CS_BASE + 0x10, 1, 0, 0,  32, 0x400,    0x0FF10204, HILINK_REG_VER_25BP,  "CS_CSR4"),
    HILINK_REG_DEF(H25_LCPLL_LOCK_PHE_THf,                            CS_CSR4r,   CS_BASE + 0x10, 0, 0, 20, 8,  0x400,    0xFF,       HILINK_REG_VER_25BP,  "LCPLL_LOCK_PHE_TH"),
    HILINK_REG_DEF(H25_LCPLL_PACQ_CNT_THf,                            CS_CSR4r,   CS_BASE + 0x10, 0, 0, 13, 7,  0x400,    0x08,       HILINK_REG_VER_25BP,  "LCPLL_PACQ_CNT_TH"),
    HILINK_REG_DEF(H25_LCPLL_KCAL_CNT_THf,                            CS_CSR4r,   CS_BASE + 0x10, 0, 0, 6,  7,  0x400,    0x08,       HILINK_REG_VER_25BP,  "LCPLL_KCAL_CNT_TH"),
    HILINK_REG_DEF(H25_LCPLL_ACQ_LOCK_CNT_THf,                        CS_CSR4r,   CS_BASE + 0x10, 0, 0, 0,  6,  0x400,    0x04,       HILINK_REG_VER_25BP,  "LCPLL_ACQ_LOCK_CNT_TH"),
    HILINK_REG_DEF(H25_CS_CSR5_ALLf,                                  CS_CSR5r,   CS_BASE + 0x14, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "CS_CSR5"),
    HILINK_REG_DEF(H25_LCPLL_LOCK2UNLOCK_CNTf,                        CS_CSR5r,   CS_BASE + 0x14, 0, 0, 27, 5,  0x400,    0x00,       HILINK_REG_VER_25BP,  "LCPLL_LOCK2UNLOCK_CNT"),
    HILINK_REG_DEF(H25_LCPLL_UNLOCK2INIT_CNTf,                        CS_CSR5r,   CS_BASE + 0x14, 0, 0, 22, 5,  0x400,    0x00,       HILINK_REG_VER_25BP,  "LCPLL_UNLOCK2INIT_CNT"),
    HILINK_REG_DEF(H25_LCPLL_UNLOCK2ACQ_CNTf,                         CS_CSR5r,   CS_BASE + 0x14, 0, 0, 17, 5,  0x400,    0x00,       HILINK_REG_VER_25BP,  "LCPLL_UNLOCK2ACQ_CNT"),
    HILINK_REG_DEF(H25_LCPLL_ACQ2INIT_CNTf,                           CS_CSR5r,   CS_BASE + 0x14, 0, 0, 12, 5,  0x400,    0x00,       HILINK_REG_VER_25BP,  "LCPLL_ACQ2INIT_CNT"),
    HILINK_REG_DEF(H25_LCPLL_CURR_STATEf,                             CS_CSR5r,   CS_BASE + 0x14, 0, 0, 8,  4,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_CURR_STATE"),
    HILINK_REG_DEF(H25_LCPLL_UNLOCK_FLAGf,                            CS_CSR5r,   CS_BASE + 0x14, 0, 0, 7,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_UNLOCK_FLAG"),
    HILINK_REG_DEF(H25_LCPLL_UNLOCK2INIT_FLAGf,                       CS_CSR5r,   CS_BASE + 0x14, 0, 0, 6,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_UNLOCK2INIT_FLAG"),
    HILINK_REG_DEF(H25_LCPLL_START_LOCKf,                             CS_CSR5r,   CS_BASE + 0x14, 0, 0, 5,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_START_LOCK"),
    HILINK_REG_DEF(H25_LCPLL_ACQ_LOCKf,                               CS_CSR5r,   CS_BASE + 0x14, 0, 0, 4,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_ACQ_LOCK"),
    HILINK_REG_DEF(H25_LCPLL_SSC_GEN_STATEf,                          CS_CSR5r,   CS_BASE + 0x14, 0, 0, 3,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_SSC_GEN_STATE"),
    HILINK_REG_DEF(H25_LCPLL_AFC_FAILf,                               CS_CSR5r,   CS_BASE + 0x14, 0, 0, 2,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_AFC_FAIL"),
    HILINK_REG_DEF(H25_LCPLL_AFC_DONEf,                               CS_CSR5r,   CS_BASE + 0x14, 0, 0, 1,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_AFC_DONE"),
    HILINK_REG_DEF(H25_LCPLL_ADPLL_FSM_LOCK_FLAGf,                    CS_CSR5r,   CS_BASE + 0x14, 0, 0, 0,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_ADPLL_FSM_LOCK_FLAG"),
    HILINK_REG_DEF(H25_CS_CSR6_ALLf,                                  CS_CSR6r,   CS_BASE + 0x18, 1, 0, 0,  32, 0x400,    0x0003FA80, HILINK_REG_VER_25BP,  "CS_CSR6"),
    HILINK_REG_DEF(H25_LCPLL_DTC_TEST_MODEf,                          CS_CSR6r,   CS_BASE + 0x18, 0, 0, 26, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_DTC_TEST_MODE"),
    HILINK_REG_DEF(H25_LCPLL_DTC_TEST_CODEf,                          CS_CSR6r,   CS_BASE + 0x18, 0, 0, 18, 8,  0x400,    0x00,       HILINK_REG_VER_25BP,  "LCPLL_DTC_TEST_CODE"),
    HILINK_REG_DEF(H25_LCPLL_KDTC_UPDATE_SRC_FINEf,                   CS_CSR6r,   CS_BASE + 0x18, 0, 0, 17, 1,  0x400,    0x1,        HILINK_REG_VER_25BP,  "LCPLL_KDTC_UPDATE_SRC_FINE"),
    HILINK_REG_DEF(H25_LCPLL_KDTC_UPDATE_SRC_KCALf,                   CS_CSR6r,   CS_BASE + 0x18, 0, 0, 16, 1,  0x400,    0x1,        HILINK_REG_VER_25BP,  "LCPLL_KDTC_UPDATE_SRC_KCAL"),
    HILINK_REG_DEF(H25_LCPLL_KDTC_UPDATE_MU_KCALf,                    CS_CSR6r,   CS_BASE + 0x18, 0, 0, 8,  8,  0x400,    0xFA,       HILINK_REG_VER_25BP,  "LCPLL_KDTC_UPDATE_MU_KCAL"),
    HILINK_REG_DEF(H25_LCPLL_KDTC_UPDATE_MU_FINEf,                    CS_CSR6r,   CS_BASE + 0x18, 0, 0, 0,  8,  0x400,    0x80,       HILINK_REG_VER_25BP,  "LCPLL_KDTC_UPDATE_MU_FINE"),
    HILINK_REG_DEF(H25_CS_CSR7_ALLf,                                  CS_CSR7r,   CS_BASE + 0x1c, 1, 0, 0,  32, 0x400,    0x01C00410, HILINK_REG_VER_25BP,  "CS_CSR7"),
    HILINK_REG_DEF(H25_LCPLL_TDEV_COMPENSATE_ENf,                     CS_CSR7r,   CS_BASE + 0x1c, 0, 0, 24, 1,  0x400,    0x1,        HILINK_REG_VER_25BP,  "LCPLL_TDEV_COMPENSATE_EN"),
    HILINK_REG_DEF(H25_LCPLL_TDEV_COMPENSATE_K_UPDATE_SRCf,           CS_CSR7r,   CS_BASE + 0x1c, 0, 0, 23, 1,  0x400,    0x1,        HILINK_REG_VER_25BP,  "LCPLL_TDEV_COMPENSATE_K_UPDATE_SRC"),
    HILINK_REG_DEF(H25_LCPLL_TDEV_COMPENSATE_K_UPDATE_MU_COARSEf,     CS_CSR7r,   CS_BASE + 0x1c, 0, 0, 15, 8,  0x400,    0x80,       HILINK_REG_VER_25BP,  "LCPLL_TDEV_COMPENSATE_K_UPDATE_MU_COARSE"),
    HILINK_REG_DEF(H25_LCPLL_TDEV_COMPENSATE_K_UPDATE_MU_FINEf,       CS_CSR7r,   CS_BASE + 0x1c, 0, 0, 7,  8,  0x400,    0x08,       HILINK_REG_VER_25BP,  "LCPLL_TDEV_COMPENSATE_K_UPDATE_MU_FINE"),
    HILINK_REG_DEF(H25_LCPLL_TDEV_COMPENSATE_K_UPDATE_COARSE_CNT_THf, CS_CSR7r,   CS_BASE + 0x1c, 0, 0, 0,  7,  0x400,    0x10,       HILINK_REG_VER_25BP,  "LCPLL_TDEV_COMPENSATE_K_UPDATE_COARSE_CNT_TH"),
    HILINK_REG_DEF(H25_CS_CSR8_ALLf,                                  CS_CSR8r,   CS_BASE + 0x20, 1, 0, 0,  32, 0x400,    0x00C00410, HILINK_REG_VER_25BP,  "CS_CSR8"),
    HILINK_REG_DEF(H25_LCPLL_VCOK_LMS_ENf,                            CS_CSR8r,   CS_BASE + 0x20, 0, 0, 23, 1,  0x400,    0x1,        HILINK_REG_VER_25BP,  "LCPLL_VCOK_LMS_EN"),
    HILINK_REG_DEF(H25_LCPLL_VCO_K_UPDATE_MU_COARSEf,                 CS_CSR8r,   CS_BASE + 0x20, 0, 0, 15, 8,  0x400,    0x80,       HILINK_REG_VER_25BP,  "LCPLL_VCO_K_UPDATE_MU_COARSE"),
    HILINK_REG_DEF(H25_LCPLL_VCO_K_UPDATE_MU_FINEf,                   CS_CSR8r,   CS_BASE + 0x20, 0, 0, 7,  8,  0x400,    0x08,       HILINK_REG_VER_25BP,  "LCPLL_VCO_K_UPDATE_MU_FINE"),
    HILINK_REG_DEF(H25_LCPLL_VCO_K_UPDATE_COARSE_CNT_THf,             CS_CSR8r,   CS_BASE + 0x20, 0, 0, 0,  7,  0x400,    0x10,       HILINK_REG_VER_25BP,  "LCPLL_VCO_K_UPDATE_COARSE_CNT_TH"),
    HILINK_REG_DEF(H25_CS_CSR9_ALLf,                                  CS_CSR9r,   CS_BASE + 0x24, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "CS_CSR9"),
    HILINK_REG_DEF(H25_LCPLL_DTC_K_UPDATE_ENf,                        CS_CSR9r,   CS_BASE + 0x24, 0, 0, 19, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_DTC_K_UPDATE_EN"),
    HILINK_REG_DEF(H25_LCPLL_DTC_DECODER_ENf,                         CS_CSR9r,   CS_BASE + 0x24, 0, 0, 18, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_DTC_DECODER_EN"),
    HILINK_REG_DEF(H25_LCPLL_TDEV_COMPENSATE_K_UPDATE_ENf,            CS_CSR9r,   CS_BASE + 0x24, 0, 0, 17, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_TDEV_COMPENSATE_K_UPDATE_EN"),
    HILINK_REG_DEF(H25_LCPLL_VCO_K_UPDATE_ENf,                        CS_CSR9r,   CS_BASE + 0x24, 0, 0, 16, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_VCO_K_UPDATE_EN"),
    HILINK_REG_DEF(H25_LCPLL_TDEV_COMPENSATEf,                        CS_CSR9r,   CS_BASE + 0x24, 0, 0, 0,  15, 0x400,    0x0000,     HILINK_REG_VER_25BP,  "LCPLL_TDEV_COMPENSATE"),
    HILINK_REG_DEF(H25_CS_CSR10_ALLf,                                 CS_CSR10r,  CS_BASE + 0x28, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "CS_CSR10"),
    HILINK_REG_DEF(H25_LCPLL_TDEV_COMPENSATE_K_2PFDf,                 CS_CSR10r,  CS_BASE + 0x28, 0, 0, 16, 12, 0x400,    0x000,      HILINK_REG_VER_25BP,  "LCPLL_TDEV_COMPENSATE_K_2PFD"),
    HILINK_REG_DEF(H25_LCPLL_DTC_K_2DECODERf,                         CS_CSR10r,  CS_BASE + 0x28, 0, 0, 0,  16, 0x400,    0x0000,     HILINK_REG_VER_25BP,  "LCPLL_DTC_K_2DECODER"),
    HILINK_REG_DEF(H25_CS_CSR11_ALLf,                                 CS_CSR11r,  CS_BASE + 0x2c, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "CS_CSR11"),
    HILINK_REG_DEF(H25_LCPLL_DTC_CODE_INTf,                           CS_CSR11r,  CS_BASE + 0x2c, 0, 0, 10, 8,  0x400,    0x00,       HILINK_REG_VER_25BP,  "LCPLL_DTC_CODE_INT"),
    HILINK_REG_DEF(H25_LCPLL_DTC_CODE_Ff,                             CS_CSR11r,  CS_BASE + 0x2c, 0, 0, 0,  10, 0x400,    0x000,      HILINK_REG_VER_25BP,  "LCPLL_DTC_CODE_F"),
    HILINK_REG_DEF(H25_CS_CSR12_ALLf,                                 CS_CSR12r,  CS_BASE + 0x30, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "CS_CSR12"),
    HILINK_REG_DEF(H25_LCPLL_TDC_Kf,                                  CS_CSR12r,  CS_BASE + 0x30, 0, 0, 10, 16, 0x400,    0x0000,     HILINK_REG_VER_25BP,  "LCPLL_TDC_K"),
    HILINK_REG_DEF(H25_LCPLL_VCO_Kf,                                  CS_CSR12r,  CS_BASE + 0x30, 0, 0, 0,  10, 0x400,    0x000,      HILINK_REG_VER_25BP,  "LCPLL_VCO_K"),
    HILINK_REG_DEF(H25_CS_CSR13_ALLf,                                 CS_CSR13r,  CS_BASE + 0x34, 1, 0, 0,  32, 0x400,    0x001F43E8, HILINK_REG_VER_25BP,  "CS_CSR13"),
    HILINK_REG_DEF(H25_LCPLL_KTDCf,                                   CS_CSR13r,  CS_BASE + 0x34, 0, 0, 11, 11, 0x400,    0x3E8,      HILINK_REG_VER_25BP,  "LCPLL_KTDC"),
    HILINK_REG_DEF(H25_LCPLL_KTDC_SSCf,                               CS_CSR13r,  CS_BASE + 0x34, 0, 0, 0,  11, 0x400,    0x3E8,      HILINK_REG_VER_25BP,  "LCPLL_KTDC_SSC"),
    HILINK_REG_DEF(H25_CS_CSR14_ALLf,                                 CS_CSR14r,  CS_BASE + 0x38, 1, 0, 0,  32, 0x400,    0x0FF0F081, HILINK_REG_VER_25BP,  "CS_CSR14"),
    HILINK_REG_DEF(H25_LCPLL_LARGE_TDEV_THf,                          CS_CSR14r,  CS_BASE + 0x38, 0, 0, 20, 8,  0x400,    0xFF,       HILINK_REG_VER_25BP,  "LCPLL_LARGE_TDEV_TH"),
    HILINK_REG_DEF(H25_LCPLL_LARGE_FERR_THf,                          CS_CSR14r,  CS_BASE + 0x38, 0, 0, 14, 6,  0x400,    0x03,       HILINK_REG_VER_25BP,  "LCPLL_LARGE_FERR_TH"),
    HILINK_REG_DEF(H25_LCPLL_PHE_OVERBOUND_CNT_ENf,                   CS_CSR14r,  CS_BASE + 0x38, 0, 0, 13, 1,  0x400,    0x1,        HILINK_REG_VER_25BP,  "LCPLL_PHE_OVERBOUND_CNT_EN"),
    HILINK_REG_DEF(H25_LCPLL_PHE_UNDERBOUND_CNT_ENf,                  CS_CSR14r,  CS_BASE + 0x38, 0, 0, 12, 1,  0x400,    0x1,        HILINK_REG_VER_25BP,  "LCPLL_PHE_UNDERBOUND_CNT_EN"),
    HILINK_REG_DEF(H25_LCPLL_PHE_OVERBOUND_CNT_CLRf,                  CS_CSR14r,  CS_BASE + 0x38, 0, 0, 11, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_PHE_OVERBOUND_CNT_CLR"),
    HILINK_REG_DEF(H25_LCPLL_PHE_UNDERBOUND_CNT_CLRf,                 CS_CSR14r,  CS_BASE + 0x38, 0, 0, 10, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_PHE_UNDERBOUND_CNT_CLR"),
    HILINK_REG_DEF(H25_LCPLL_PHE_OVERBOUND_THf,                       CS_CSR14r,  CS_BASE + 0x38, 0, 0, 5,  5,  0x400,    0x04,       HILINK_REG_VER_25BP,  "LCPLL_PHE_OVERBOUND_TH"),
    HILINK_REG_DEF(H25_LCPLL_PHE_UNDERBOUND_THf,                      CS_CSR14r,  CS_BASE + 0x38, 0, 0, 0,  5,  0x400,    0x01,       HILINK_REG_VER_25BP,  "LCPLL_PHE_UNDERBOUND_TH"),
    HILINK_REG_DEF(H25_CS_CSR15_ALLf,                                 CS_CSR15r,  CS_BASE + 0x3c, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "CS_CSR15"),
    HILINK_REG_DEF(H25_LCPLL_KEEP_LOOP_INITf,                         CS_CSR15r,  CS_BASE + 0x3c, 0, 0, 29, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_KEEP_LOOP_INIT"),
    HILINK_REG_DEF(H25_LCPLL_PHE_OVERBOUNDf,                          CS_CSR15r,  CS_BASE + 0x3c, 0, 0, 28, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_PHE_OVERBOUND"),
    HILINK_REG_DEF(H25_LCPLL_PHE_UNDERBOUNDf,                         CS_CSR15r,  CS_BASE + 0x3c, 0, 0, 27, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_PHE_UNDERBOUND"),
    HILINK_REG_DEF(H25_LCPLL_LARGE_TDEVf,                             CS_CSR15r,  CS_BASE + 0x3c, 0, 0, 26, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_LARGE_TDEV"),
    HILINK_REG_DEF(H25_LCPLL_LARGE_FERRf,                             CS_CSR15r,  CS_BASE + 0x3c, 0, 0, 25, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_LARGE_FERR"),
    HILINK_REG_DEF(H25_LCPLL_PFD_TDEV_OUT_DISABLEf,                   CS_CSR15r,  CS_BASE + 0x3c, 0, 0, 24, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_PFD_TDEV_OUT_DISABLE"),
    HILINK_REG_DEF(H25_LCPLL_TDEV_If,                                 CS_CSR15r,  CS_BASE + 0x3c, 0, 0, 16, 8,  0x400,    0x00,       HILINK_REG_VER_25BP,  "LCPLL_TDEV_I"),
    HILINK_REG_DEF(H25_LCPLL_TDEV_Ff,                                 CS_CSR15r,  CS_BASE + 0x3c, 0, 0, 0,  16, 0x400,    0x0000,     HILINK_REG_VER_25BP,  "LCPLL_TDEV_F"),
    HILINK_REG_DEF(H25_CS_CSR16_ALLf,                                 CS_CSR16r,  CS_BASE + 0x40, 1, 0, 0,  32, 0x400,    0x31000000, HILINK_REG_VER_25BP,  "CS_CSR16"),
    HILINK_REG_DEF(H25_LCPLL_PHE_OFSTf,                               CS_CSR16r,  CS_BASE + 0x40, 0, 0, 24, 7,  0x400,    0x31,       HILINK_REG_VER_25BP,  "LCPLL_PHE_OFST"),
    HILINK_REG_DEF(H25_LCPLL_REG_FDWf,                                CS_CSR16r,  CS_BASE + 0x40, 0, 0, 16, 8,  0x400,    0x00,       HILINK_REG_VER_25BP,  "LCPLL_REG_FDW"),
    HILINK_REG_DEF(H25_LCPLL_REG_PHEf,                                CS_CSR16r,  CS_BASE + 0x40, 0, 0, 10, 6,  0x400,    0x00,       HILINK_REG_VER_25BP,  "LCPLL_REG_PHE"),
    HILINK_REG_DEF(H25_LCPLL_PHE_OVERBOUND_CNTf,                      CS_CSR16r,  CS_BASE + 0x40, 0, 0, 5,  5,  0x400,    0x00,       HILINK_REG_VER_25BP,  "LCPLL_PHE_OVERBOUND_CNT"),
    HILINK_REG_DEF(H25_LCPLL_PHE_UNDERBOUND_CNTf,                     CS_CSR16r,  CS_BASE + 0x40, 0, 0, 0,  5,  0x400,    0x00,       HILINK_REG_VER_25BP,  "LCPLL_PHE_UNDERBOUND_CNT"),
    HILINK_REG_DEF(H25_CS_CSR17_ALLf,                                 CS_CSR17r,  CS_BASE + 0x44, 1, 0, 0,  32, 0x400,    0x000C186A, HILINK_REG_VER_25BP,  "CS_CSR17"),
    HILINK_REG_DEF(H25_LCPLL_MASH_DITHER_BYPASSf,                     CS_CSR17r,  CS_BASE + 0x44, 0, 0, 29, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_MASH_DITHER_BYPASS"),
    HILINK_REG_DEF(H25_LCPLL_TMODEf,                                  CS_CSR17r,  CS_BASE + 0x44, 0, 0, 26, 3,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_TMODE"),
    HILINK_REG_DEF(H25_LCPLL_ABANK_STEP_SIZEf,                        CS_CSR17r,  CS_BASE + 0x44, 0, 0, 24, 2,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_ABANK_STEP_SIZE"),
    HILINK_REG_DEF(H25_LCPLL_KP_FINEf,                                CS_CSR17r,  CS_BASE + 0x44, 0, 0, 16, 8,  0x400,    0x0C,       HILINK_REG_VER_25BP,  "LCPLL_KP_FINE"),
    HILINK_REG_DEF(H25_LCPLL_KP_FINE_SSCf,                            CS_CSR17r,  CS_BASE + 0x44, 0, 0, 8,  8,  0x400,    0x18,       HILINK_REG_VER_25BP,  "LCPLL_KP_FINE_SSC"),
    HILINK_REG_DEF(H25_LCPLL_KI_FINE_SSCf,                            CS_CSR17r,  CS_BASE + 0x44, 0, 0, 4,  4,  0x400,    0x6,        HILINK_REG_VER_25BP,  "LCPLL_KI_FINE_SSC"),
    HILINK_REG_DEF(H25_LCPLL_KI_FINEf,                                CS_CSR17r,  CS_BASE + 0x44, 0, 0, 0,  4,  0x400,    0xA,        HILINK_REG_VER_25BP,  "LCPLL_KI_FINE"),
    HILINK_REG_DEF(H25_CS_CSR18_ALLf,                                 CS_CSR18r,  CS_BASE + 0x48, 1, 0, 0,  32, 0x400,    0x000004B2, HILINK_REG_VER_25BP,  "CS_CSR18"),
    HILINK_REG_DEF(H25_LCPLL_KP_COARSEf,                              CS_CSR18r,  CS_BASE + 0x48, 0, 0, 4,  8,  0x400,    0x4B,       HILINK_REG_VER_25BP,  "LCPLL_KP_COARSE"),
    HILINK_REG_DEF(H25_LCPLL_KI_COARSEf,                              CS_CSR18r,  CS_BASE + 0x48, 0, 0, 0,  4,  0x400,    0x2,        HILINK_REG_VER_25BP,  "LCPLL_KI_COARSE"),
    HILINK_REG_DEF(H25_CS_CSR19_ALLf,                                 CS_CSR19r,  CS_BASE + 0x4c, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "CS_CSR19"),
    HILINK_REG_DEF(H25_LCPLL_PBANK_CODEf,                             CS_CSR19r,  CS_BASE + 0x4c, 0, 0, 18, 7,  0x400,    0x00,       HILINK_REG_VER_25BP,  "LCPLL_PBANK_CODE"),
    HILINK_REG_DEF(H25_LCPLL_ABANK_CODEf,                             CS_CSR19r,  CS_BASE + 0x4c, 0, 0, 9,  9,  0x400,    0x000,      HILINK_REG_VER_25BP,  "LCPLL_ABANK_CODE"),
    HILINK_REG_DEF(H25_LCPLL_TCAL_ABANK_CODEf,                        CS_CSR19r,  CS_BASE + 0x4c, 0, 0, 0,  9,  0x400,    0x000,      HILINK_REG_VER_25BP,  "LCPLL_TCAL_ABANK_CODE"),
    HILINK_REG_DEF(H25_CS_CSR20_ALLf,                                 CS_CSR20r,  CS_BASE + 0x50, 1, 0, 0,  32, 0x400,    0x003C0402, HILINK_REG_VER_25BP,  "CS_CSR20"),
    HILINK_REG_DEF(H25_LCPLL_TMODE_LPF_INT_CODE_0f,                   CS_CSR20r,  CS_BASE + 0x50, 0, 0, 18, 9,  0x400,    0x00F,      HILINK_REG_VER_25BP,  "LCPLL_TMODE_LPF_INT_CODE_0"),
    HILINK_REG_DEF(H25_LCPLL_TMODE_LPF_FRAC_CODE_0f,                  CS_CSR20r,  CS_BASE + 0x50, 0, 0, 9,  9,  0x400,    0x002,      HILINK_REG_VER_25BP,  "LCPLL_TMODE_LPF_FRAC_CODE_0"),
    HILINK_REG_DEF(H25_LCPLL_TMODE_RC_CODE_0f,                        CS_CSR20r,  CS_BASE + 0x50, 0, 0, 0,  9,  0x400,    0x002,      HILINK_REG_VER_25BP,  "LCPLL_TMODE_RC_CODE_0"),
    HILINK_REG_DEF(H25_CS_CSR21_ALLf,                                 CS_CSR21r,  CS_BASE + 0x54, 1, 0, 0,  32, 0x400,    0x00081E02, HILINK_REG_VER_25BP,  "CS_CSR21"),
    HILINK_REG_DEF(H25_LCPLL_TMODE_LPF_INT_CODE_1f,                   CS_CSR21r,  CS_BASE + 0x54, 0, 0, 18, 9,  0x400,    0x002,      HILINK_REG_VER_25BP,  "LCPLL_TMODE_LPF_INT_CODE_1"),
    HILINK_REG_DEF(H25_LCPLL_TMODE_LPF_FRAC_CODE_1f,                  CS_CSR21r,  CS_BASE + 0x54, 0, 0, 9,  9,  0x400,    0x00F,      HILINK_REG_VER_25BP,  "LCPLL_TMODE_LPF_FRAC_CODE_1"),
    HILINK_REG_DEF(H25_LCPLL_TMODE_RC_CODE_1f,                        CS_CSR21r,  CS_BASE + 0x54, 0, 0, 0,  9,  0x400,    0x002,      HILINK_REG_VER_25BP,  "LCPLL_TMODE_RC_CODE_1"),
    HILINK_REG_DEF(H25_CS_CSR22_ALLf,                                 CS_CSR22r,  CS_BASE + 0x58, 1, 0, 0,  32, 0x400,    0x00004034, HILINK_REG_VER_25BP,  "CS_CSR22"),
    HILINK_REG_DEF(H25_LCPLL_TSEN_BYPASSf,                            CS_CSR22r,  CS_BASE + 0x58, 0, 0, 17, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_TSEN_BYPASS"),
    HILINK_REG_DEF(H25_LCPLL_TSEN_PARA_Kf,                            CS_CSR22r,  CS_BASE + 0x58, 0, 0, 10, 7,  0x400,    0x10,       HILINK_REG_VER_25BP,  "LCPLL_TSEN_PARA_K"),
    HILINK_REG_DEF(H25_LCPLL_TSEN_PARA_Bf,                            CS_CSR22r,  CS_BASE + 0x58, 0, 0, 0,  10, 0x400,    0x034,      HILINK_REG_VER_25BP,  "LCPLL_TSEN_PARA_B"),
    HILINK_REG_DEF(H25_CS_CSR23_ALLf,                                 CS_CSR23r,  CS_BASE + 0x5c, 1, 0, 0,  32, 0x400,    0x0000AA74, HILINK_REG_VER_25BP,  "CS_CSR23"),
    HILINK_REG_DEF(H25_LCPLL_TSEN_PARA_OFFSETf,                       CS_CSR23r,  CS_BASE + 0x5c, 0, 0, 10, 9,  0x400,    0x02A,      HILINK_REG_VER_25BP,  "LCPLL_TSEN_PARA_OFFSET"),
    HILINK_REG_DEF(H25_LCPLL_TSEN_TEMP_INf,                           CS_CSR23r,  CS_BASE + 0x5c, 0, 0, 0,  10, 0x400,    0x274,      HILINK_REG_VER_25BP,  "LCPLL_TSEN_TEMP_IN"),
    HILINK_REG_DEF(H25_CS_CSR24_ALLf,                                 CS_CSR24r,  CS_BASE + 0x60, 1, 0, 0,  32, 0x400,    0x00140BF8, HILINK_REG_VER_25BP,  "CS_CSR24"),
    HILINK_REG_DEF(H25_LCPLL_AFC_CNT_MODEf,                           CS_CSR24r,  CS_BASE + 0x60, 0, 0, 20, 2,  0x400,    0x1,        HILINK_REG_VER_25BP,  "LCPLL_AFC_CNT_MODE"),
    HILINK_REG_DEF(H25_LCPLL_AFC_DIFF_THf,                            CS_CSR24r,  CS_BASE + 0x60, 0, 0, 17, 3,  0x400,    0x2,        HILINK_REG_VER_25BP,  "LCPLL_AFC_DIFF_TH"),
    HILINK_REG_DEF(H25_LCPLL_AFC_WAIT_TIMEf,                          CS_CSR24r,  CS_BASE + 0x60, 0, 0, 10, 7,  0x400,    0x02,       HILINK_REG_VER_25BP,  "LCPLL_AFC_WAIT_TIME"),
    HILINK_REG_DEF(H25_LCPLL_MAX_PBANK_CODEf,                         CS_CSR24r,  CS_BASE + 0x60, 0, 0, 3,  7,  0x400,    0x7F,       HILINK_REG_VER_25BP,  "LCPLL_MAX_PBANK_CODE"),
    HILINK_REG_DEF(H25_LCPLL_OBSV_PBANK_SELf,                         CS_CSR24r,  CS_BASE + 0x60, 0, 0, 0,  3,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_OBSV_PBANK_SEL"),
    HILINK_REG_DEF(H25_CS_CSR25_ALLf,                                 CS_CSR25r,  CS_BASE + 0x64, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "CS_CSR25"),
    HILINK_REG_DEF(H25_LCPLL_OBSV_PBANKf,                             CS_CSR25r,  CS_BASE + 0x64, 0, 0, 12, 7,  0x400,    0x00,       HILINK_REG_VER_25BP,  "LCPLL_OBSV_PBANK"),
    HILINK_REG_DEF(H25_LCPLL_OBSV_PBANK_TRANSITION_CNTf,              CS_CSR25r,  CS_BASE + 0x64, 0, 0, 8,  4,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_OBSV_PBANK_TRANSITION_CNT"),
    HILINK_REG_DEF(H25_LCPLL_OBSV_DIFF_ABS_FIRST_S1f,                 CS_CSR25r,  CS_BASE + 0x64, 0, 0, 4,  4,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_OBSV_DIFF_ABS_FIRST_S1"),
    HILINK_REG_DEF(H25_LCPLL_OBSV_DIFF_ABS_FIRST_S2f,                 CS_CSR25r,  CS_BASE + 0x64, 0, 0, 0,  4,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_OBSV_DIFF_ABS_FIRST_S2"),
    HILINK_REG_DEF(H25_CS_CSR26_ALLf,                                 CS_CSR26r,  CS_BASE + 0x68, 1, 0, 0,  32, 0x400,    0x84800000, HILINK_REG_VER_25BP,  "CS_CSR26"),
    HILINK_REG_DEF(H25_LCPLL_DTC_BYPASSf,                             CS_CSR26r,  CS_BASE + 0x68, 0, 0, 31, 1,  0x400,    0x1,        HILINK_REG_VER_25BP,  "LCPLL_DTC_BYPASS"),
    HILINK_REG_DEF(H25_LCPLL_SSC_ENf,                                 CS_CSR26r,  CS_BASE + 0x68, 0, 0, 30, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_SSC_EN"),
    HILINK_REG_DEF(H25_LCPLL_SSC_STARTf,                              CS_CSR26r,  CS_BASE + 0x68, 0, 0, 29, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_SSC_START"),
    HILINK_REG_DEF(H25_LCPLL_SSC_START_SOURCE_SELf,                   CS_CSR26r,  CS_BASE + 0x68, 0, 0, 28, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_SSC_START_SOURCE_SEL"),
    HILINK_REG_DEF(H25_LCPLL_SSC_MODEf,                               CS_CSR26r,  CS_BASE + 0x68, 0, 0, 26, 2,  0x400,    0x1,        HILINK_REG_VER_25BP,  "LCPLL_SSC_MODE"),
    HILINK_REG_DEF(H25_LCPLL_SSC_DYNAMIC_SHUTOFF_MODEf,               CS_CSR26r,  CS_BASE + 0x68, 0, 0, 24, 2,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_SSC_DYNAMIC_SHUTOFF_MODE"),
    HILINK_REG_DEF(H25_LCPLL_SSC_PPM_OFST_GEN_STEPSIZE_CFGf,          CS_CSR26r,  CS_BASE + 0x68, 0, 0, 22, 2,  0x400,    0x2,        HILINK_REG_VER_25BP,  "LCPLL_SSC_PPM_OFST_GEN_STEPSIZE_CFG"),
    HILINK_REG_DEF(H25_LCPLL_SSC_PPM_OFST_CFGf,                       CS_CSR26r,  CS_BASE + 0x68, 0, 0, 12, 10, 0x400,    0x000,      HILINK_REG_VER_25BP,  "LCPLL_SSC_PPM_OFST_CFG"),
    HILINK_REG_DEF(H25_LCPLL_SSC_QRT_PERD_NCYCLE_CFGf,                CS_CSR26r,  CS_BASE + 0x68, 0, 0, 0,  12, 0x400,    0x000,      HILINK_REG_VER_25BP,  "LCPLL_SSC_QRT_PERD_NCYCLE_CFG"),
    HILINK_REG_DEF(H25_CS_CSR27_ALLf,                                 CS_CSR27r,  CS_BASE + 0x6c, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "CS_CSR27"),
    HILINK_REG_DEF(H25_LCPLL_SSC_EN_PIN_STf,                          CS_CSR27r,  CS_BASE + 0x6c, 0, 0, 24, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_SSC_EN_PIN_ST"),
    HILINK_REG_DEF(H25_LCPLL_SSC_STEP_SIZE_CFGf,                      CS_CSR27r,  CS_BASE + 0x6c, 0, 0, 0,  24, 0x400,    0x000000,   HILINK_REG_VER_25BP,  "LCPLL_SSC_STEP_SIZE_CFG"),
    HILINK_REG_DEF(H25_CS_CSR28_ALLf,                                 CS_CSR28r,  CS_BASE + 0x70, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "CS_CSR28"),
    HILINK_REG_DEF(H25_LCPLL_FCW_CFGf,                                CS_CSR28r,  CS_BASE + 0x70, 0, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "LCPLL_FCW_CFG"),
    HILINK_REG_DEF(H25_CS_CSR29_ALLf,                                 CS_CSR29r,  CS_BASE + 0x74, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "CS_CSR29"),
    HILINK_REG_DEF(H25_LCPLL_FCW_RECIPROCAL_CFGf,                     CS_CSR29r,  CS_BASE + 0x74, 0, 0, 11, 14, 0x400,    0x0000,     HILINK_REG_VER_25BP,  "LCPLL_FCW_RECIPROCAL_CFG"),
    HILINK_REG_DEF(H25_LCPLL_KA_SELf,                                 CS_CSR29r,  CS_BASE + 0x74, 0, 0, 7,  2,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_KA_SEL"),
    HILINK_REG_DEF(H25_LCPLL_KA_DIV1P5_DCD_THMf,                      CS_CSR29r,  CS_BASE + 0x74, 0, 0, 0,  3,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_KA_DIV1P5_DCD_THM"),
    HILINK_REG_DEF(H25_CS_CSR30_ALLf,                                 CS_CSR30r,  CS_BASE + 0x78, 1, 0, 0,  32, 0x400,    0x00008040, HILINK_REG_VER_25BP,  "CS_CSR30"),
    HILINK_REG_DEF(H25_LCPLL_ABANK_CODE_CFGf,                         CS_CSR30r,  CS_BASE + 0x78, 0, 0, 7,  9,  0x400,    0x100,      HILINK_REG_VER_25BP,  "LCPLL_ABANK_CODE_CFG"),
    HILINK_REG_DEF(H25_LCPLL_PBANK_CODE_CFGf,                         CS_CSR30r,  CS_BASE + 0x78, 0, 0, 0,  7,  0x400,    0x40,       HILINK_REG_VER_25BP,  "LCPLL_PBANK_CODE_CFG"),
    HILINK_REG_DEF(H25_CS_CSR31_ALLf,                                 CS_CSR31r,  CS_BASE + 0x7c, 1, 0, 0,  32, 0x400,    0x0177012C, HILINK_REG_VER_25BP,  "CS_CSR31"),
    HILINK_REG_DEF(H25_LCPLL_DTC_K2DECODER_CFGf,                      CS_CSR31r,  CS_BASE + 0x7c, 0, 0, 12, 16, 0x400,    0x1770,     HILINK_REG_VER_25BP,  "LCPLL_DTC_K2DECODER_CFG"),
    HILINK_REG_DEF(H25_LCPLL_TDEV_COMPENSATE_K_CFGf,                  CS_CSR31r,  CS_BASE + 0x7c, 0, 0, 0,  12, 0x400,    0x12C,      HILINK_REG_VER_25BP,  "LCPLL_TDEV_COMPENSATE_K_CFG"),
    HILINK_REG_DEF(H25_CS_CSR32_ALLf,                                 CS_CSR32r,  CS_BASE + 0x80, 1, 0, 0,  32, 0x400,    0x00008200, HILINK_REG_VER_25BP,  "CS_CSR32"),
    HILINK_REG_DEF(H25_CS_LLD_LCK_THRESHOLDf,                         CS_CSR32r,  CS_BASE + 0x80, 0, 0, 13, 6,  0x400,    0x04,       HILINK_REG_VER_25BP,  "CS_LLD_LCK_THRESHOLD"),
    HILINK_REG_DEF(H25_CS_LLD_WAIT_THRESHOLDf,                        CS_CSR32r,  CS_BASE + 0x80, 0, 0, 3,  10, 0x400,    0x040,      HILINK_REG_VER_25BP,  "CS_LLD_WAIT_THRESHOLD"),
    HILINK_REG_DEF(H25_CS_LLD_STARTf,                                 CS_CSR32r,  CS_BASE + 0x80, 0, 0, 2,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_LLD_START"),
    HILINK_REG_DEF(H25_CS_LLD_ONCEf,                                  CS_CSR32r,  CS_BASE + 0x80, 0, 0, 1,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_LLD_ONCE"),
    HILINK_REG_DEF(H25_CS_LLD_CLRf,                                   CS_CSR32r,  CS_BASE + 0x80, 0, 0, 0,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_LLD_CLR"),
    HILINK_REG_DEF(H25_CS_CSR33_ALLf,                                 CS_CSR33r,  CS_BASE + 0x84, 1, 0, 0,  32, 0x400,    0x03E81388, HILINK_REG_VER_25BP,  "CS_CSR33"),
    HILINK_REG_DEF(H25_CS_LLD_REF_CNT_LVf,                            CS_CSR33r,  CS_BASE + 0x84, 0, 0, 16, 16, 0x400,    0x03E8,     HILINK_REG_VER_25BP,  "CS_LLD_REF_CNT_LV"),
    HILINK_REG_DEF(H25_CS_LLD_FB_CNT_LVf,                             CS_CSR33r,  CS_BASE + 0x84, 0, 0, 0,  16, 0x400,    0x1388,     HILINK_REG_VER_25BP,  "CS_LLD_FB_CNT_LV"),
    HILINK_REG_DEF(H25_CS_CSR34_ALLf,                                 CS_CSR34r,  CS_BASE + 0x88, 1, 0, 0,  32, 0x400,    0x00200002, HILINK_REG_VER_25BP,  "CS_CSR34"),
    HILINK_REG_DEF(H25_CS_LLD_HISTORY_CLRf,                           CS_CSR34r,  CS_BASE + 0x88, 0, 0, 22, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_LLD_HISTORY_CLR"),
    HILINK_REG_DEF(H25_CS_LLD_HISTORY_STATUSf,                        CS_CSR34r,  CS_BASE + 0x88, 0, 0, 21, 1,  0x400,    0x1,        HILINK_REG_VER_25BP,  "CS_LLD_HISTORY_STATUS"),
    HILINK_REG_DEF(H25_CS_LLD_FB_FREQf,                               CS_CSR34r,  CS_BASE + 0x88, 0, 0, 5,  16, 0x400,    0x0000,     HILINK_REG_VER_25BP,  "CS_LLD_FB_FREQ"),
    HILINK_REG_DEF(H25_CS_LLD_FD_STATEf,                              CS_CSR34r,  CS_BASE + 0x88, 0, 0, 3,  2,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_LLD_FD_STATE"),
    HILINK_REG_DEF(H25_CS_LLD_CMP_STATUSf,                            CS_CSR34r,  CS_BASE + 0x88, 0, 0, 2,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_LLD_CMP_STATUS"),
    HILINK_REG_DEF(H25_CS_LLD_LCK_STATUSf,                            CS_CSR34r,  CS_BASE + 0x88, 0, 0, 1,  1,  0x400,    0x1,        HILINK_REG_VER_25BP,  "CS_LLD_LCK_STATUS"),
    HILINK_REG_DEF(H25_CS_LLD_DONEf,                                  CS_CSR34r,  CS_BASE + 0x88, 0, 0, 0,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_LLD_DONE"),
    HILINK_REG_DEF(H25_CS_CSR35_ALLf,                                 CS_CSR35r,  CS_BASE + 0x8c, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "CS_CSR35"),
    HILINK_REG_DEF(H25_CS_LLD_DIFF_FREQf,                             CS_CSR35r,  CS_BASE + 0x8c, 0, 0, 16, 16, 0x400,    0x0000,     HILINK_REG_VER_25BP,  "CS_LLD_DIFF_FREQ"),
    HILINK_REG_DEF(H25_CS_LLD_REF_FREQf,                              CS_CSR35r,  CS_BASE + 0x8c, 0, 0, 0,  16, 0x400,    0x0000,     HILINK_REG_VER_25BP,  "CS_LLD_REF_FREQ"),
    HILINK_REG_DEF(H25_CS_CSR36_ALLf,                                 CS_CSR36r,  CS_BASE + 0x90, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "CS_CSR36"),
    HILINK_REG_DEF(H25_CS_CSR37_ALLf,                                 CS_CSR37r,  CS_BASE + 0x94, 1, 0, 0,  32, 0x400,    0x0F000000, HILINK_REG_VER_25BP,  "CS_CSR37"),
    HILINK_REG_DEF(H25_CS_BOOSTOSC_FCWf,                              CS_CSR37r,  CS_BASE + 0x94, 0, 0, 0,  32, 0x400,    0x0F000000, HILINK_REG_VER_25BP,  "CS_BOOSTOSC_FCW"),
    HILINK_REG_DEF(H25_CS_CSR38_ALLf,                                 CS_CSR38r,  CS_BASE + 0x98, 1, 0, 0,  32, 0x400,    0x000A04F8, HILINK_REG_VER_25BP,  "CS_CSR38"),
    HILINK_REG_DEF(H25_CS_BOOSTOSC_AFC_WORK_ENf,                      CS_CSR38r,  CS_BASE + 0x98, 0, 0, 21, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BOOSTOSC_AFC_WORK_EN"),
    HILINK_REG_DEF(H25_CS_BOOSTOSC_AFC_CNT_MODEf,                     CS_CSR38r,  CS_BASE + 0x98, 0, 0, 19, 2,  0x400,    0x1,        HILINK_REG_VER_25BP,  "CS_BOOSTOSC_AFC_CNT_MODE"),
    HILINK_REG_DEF(H25_CS_BOOSTOSC_AFC_DIFF_THf,                      CS_CSR38r,  CS_BASE + 0x98, 0, 0, 16, 3,  0x400,    0x2,        HILINK_REG_VER_25BP,  "CS_BOOSTOSC_AFC_DIFF_TH"),
    HILINK_REG_DEF(H25_CS_BOOSTOSC_AFC_WAIT_TIMEf,                    CS_CSR38r,  CS_BASE + 0x98, 0, 0, 9,  7,  0x400,    0x02,       HILINK_REG_VER_25BP,  "CS_BOOSTOSC_AFC_WAIT_TIME"),
    HILINK_REG_DEF(H25_CS_BOOSTOSC_MAX_IDAC_CALf,                     CS_CSR38r,  CS_BASE + 0x98, 0, 0, 3,  6,  0x400,    0x1F,       HILINK_REG_VER_25BP,  "CS_BOOSTOSC_MAX_IDAC_CAL"),
    HILINK_REG_DEF(H25_CS_BOOSTOSC_OBSV_IDAC_CAL_SELf,                CS_CSR38r,  CS_BASE + 0x98, 0, 0, 0,  3,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BOOSTOSC_OBSV_IDAC_CAL_SEL"),
    HILINK_REG_DEF(H25_CS_CSR39_ALLf,                                 CS_CSR39r,  CS_BASE + 0x9c, 1, 0, 0,  32, 0x400,    0x00400000, HILINK_REG_VER_25BP,  "CS_CSR39"),
    HILINK_REG_DEF(H25_CS_BOOSTOSC_IDAC_CAL_SELf,                     CS_CSR39r,  CS_BASE + 0x9c, 0, 0, 25, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BOOSTOSC_IDAC_CAL_SEL"),
    HILINK_REG_DEF(H25_CS_BOOSTOSC_INIT_IDAC_CALf,                    CS_CSR39r,  CS_BASE + 0x9c, 0, 0, 19, 6,  0x400,    0x08,       HILINK_REG_VER_25BP,  "CS_BOOSTOSC_INIT_IDAC_CAL"),
    HILINK_REG_DEF(H25_CS_BOOSTOSC_AFC_DONEf,                         CS_CSR39r,  CS_BASE + 0x9c, 0, 0, 18, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BOOSTOSC_AFC_DONE"),
    HILINK_REG_DEF(H25_CS_BOOSTOSC_OBSV_IDAC_CALf,                    CS_CSR39r,  CS_BASE + 0x9c, 0, 0, 12, 6,  0x400,    0x00,       HILINK_REG_VER_25BP,  "CS_BOOSTOSC_OBSV_IDAC_CAL"),
    HILINK_REG_DEF(H25_CS_BOOSTOSC_OBSV_IDAC_CAL_TRANSITION_CNTf,     CS_CSR39r,  CS_BASE + 0x9c, 0, 0, 8,  4,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BOOSTOSC_OBSV_IDAC_CAL_TRANSITION_CNT"),
    HILINK_REG_DEF(H25_CS_BOOSTOSC_OBSV_DIFF_ABS_FIRST_S1f,           CS_CSR39r,  CS_BASE + 0x9c, 0, 0, 4,  4,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BOOSTOSC_OBSV_DIFF_ABS_FIRST_S1"),
    HILINK_REG_DEF(H25_CS_BOOSTOSC_OBSV_DIFF_ABS_FIRST_S2f,           CS_CSR39r,  CS_BASE + 0x9c, 0, 0, 0,  4,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BOOSTOSC_OBSV_DIFF_ABS_FIRST_S2"),
    HILINK_REG_DEF(H25_CS_CSR40_ALLf,                                 CS_CSR40r,  CS_BASE + 0xa0, 1, 0, 0,  32, 0x400,    0x04207F00, HILINK_REG_VER_25BP,  "CS_CSR40"),
    HILINK_REG_DEF(H25_CS_CALIB_TRIGGER_SELf,                         CS_CSR40r,  CS_BASE + 0xa0, 0, 0, 30, 2,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_CALIB_TRIGGER_SEL"),
    HILINK_REG_DEF(H25_CS_GCALIB_CODE_FORMATf,                        CS_CSR40r,  CS_BASE + 0xa0, 0, 0, 29, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_GCALIB_CODE_FORMAT"),
    HILINK_REG_DEF(H25_CS_GCALIB_DIRECTIONf,                          CS_CSR40r,  CS_BASE + 0xa0, 0, 0, 28, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_GCALIB_DIRECTION"),
    HILINK_REG_DEF(H25_CS_GCALIB_TRANS_MAXf,                          CS_CSR40r,  CS_BASE + 0xa0, 0, 0, 24, 4,  0x400,    0x4,        HILINK_REG_VER_25BP,  "CS_GCALIB_TRANS_MAX"),
    HILINK_REG_DEF(H25_CS_GCALIB_INIT_CTRL_CODEf,                     CS_CSR40r,  CS_BASE + 0xa0, 0, 0, 16, 8,  0x400,    0x20,       HILINK_REG_VER_25BP,  "CS_GCALIB_INIT_CTRL_CODE"),
    HILINK_REG_DEF(H25_CS_GCALIB_CTRL_CODE_MAXf,                      CS_CSR40r,  CS_BASE + 0xa0, 0, 0, 8,  8,  0x400,    0x7F,       HILINK_REG_VER_25BP,  "CS_GCALIB_CTRL_CODE_MAX"),
    HILINK_REG_DEF(H25_CS_GCALIB_CTRL_CODE_MINf,                      CS_CSR40r,  CS_BASE + 0xa0, 0, 0, 0,  8,  0x400,    0x00,       HILINK_REG_VER_25BP,  "CS_GCALIB_CTRL_CODE_MIN"),
    HILINK_REG_DEF(H25_CS_CSR41_ALLf,                                 CS_CSR41r,  CS_BASE + 0xa4, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "CS_CSR41"),
    HILINK_REG_DEF(H25_CS_GCALIB_CLRf,                                CS_CSR41r,  CS_BASE + 0xa4, 0, 0, 23, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_GCALIB_CLR"),
    HILINK_REG_DEF(H25_CS_GCALIB_TRANS_CNTf,                          CS_CSR41r,  CS_BASE + 0xa4, 0, 0, 19, 4,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_GCALIB_TRANS_CNT"),
    HILINK_REG_DEF(H25_CS_GCALIB_DONEf,                               CS_CSR41r,  CS_BASE + 0xa4, 0, 0, 18, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_GCALIB_DONE"),
    HILINK_REG_DEF(H25_CS_CALIB_STARTf,                               CS_CSR41r,  CS_BASE + 0xa4, 0, 0, 17, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_CALIB_START"),
    HILINK_REG_DEF(H25_CS_CTRL_CODE_GET_TYPEf,                        CS_CSR41r,  CS_BASE + 0xa4, 0, 0, 13, 3,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_CTRL_CODE_GET_TYPE"),
    HILINK_REG_DEF(H25_CS_DECIMATION_READYf,                          CS_CSR41r,  CS_BASE + 0xa4, 0, 0, 12, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_DECIMATION_READY"),
    HILINK_REG_DEF(H25_CS_DECIMATION_DATAf,                           CS_CSR41r,  CS_BASE + 0xa4, 0, 0, 0,  12, 0x400,    0x000,      HILINK_REG_VER_25BP,  "CS_DECIMATION_DATA"),
    HILINK_REG_DEF(H25_CS_CSR42_ALLf,                                 CS_CSR42r,  CS_BASE + 0xa8, 1, 0, 0,  32, 0x400,    0x00000200, HILINK_REG_VER_25BP,  "CS_CSR42"),
    HILINK_REG_DEF(H25_CS_ADC_COMPARE_STATUSf,                        CS_CSR42r,  CS_BASE + 0xa8, 0, 0, 21, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_ADC_COMPARE_STATUS"),
    HILINK_REG_DEF(H25_CS_ADC_COMPSTATUS_DEADBAND_Pf,                 CS_CSR42r,  CS_BASE + 0xa8, 0, 0, 20, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_ADC_COMPSTATUS_DEADBAND_P"),
    HILINK_REG_DEF(H25_CS_ADC_COMPSTATUS_DEADBAND_Mf,                 CS_CSR42r,  CS_BASE + 0xa8, 0, 0, 19, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_ADC_COMPSTATUS_DEADBAND_M"),
    HILINK_REG_DEF(H25_CS_ADC_CONVERSION_MODEf,                       CS_CSR42r,  CS_BASE + 0xa8, 0, 0, 18, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_ADC_CONVERSION_MODE"),
    HILINK_REG_DEF(H25_CS_ADC_DEADBAND_SELf,                          CS_CSR42r,  CS_BASE + 0xa8, 0, 0, 16, 2,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_ADC_DEADBAND_SEL"),
    HILINK_REG_DEF(H25_CS_ADC_FILTER_ORDERf,                          CS_CSR42r,  CS_BASE + 0xa8, 0, 0, 15, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_ADC_FILTER_ORDER"),
    HILINK_REG_DEF(H25_CS_DECIMATION_FACTOR_SELf,                     CS_CSR42r,  CS_BASE + 0xa8, 0, 0, 13, 2,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_DECIMATION_FACTOR_SEL"),
    HILINK_REG_DEF(H25_CS_ADC_REFERENCE_VALUEf,                       CS_CSR42r,  CS_BASE + 0xa8, 0, 0, 1,  12, 0x400,    0x100,      HILINK_REG_VER_25BP,  "CS_ADC_REFERENCE_VALUE"),
    HILINK_REG_DEF(H25_CS_ADC_START_MEASUREMENTf,                     CS_CSR42r,  CS_BASE + 0xa8, 0, 0, 0,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_ADC_START_MEASUREMENT"),
    HILINK_REG_DEF(H25_CS_CSR43_ALLf,                                 CS_CSR43r,  CS_BASE + 0xac, 1, 0, 0,  32, 0x400,    0x00640000, HILINK_REG_VER_25BP,  "CS_CSR43"),
    HILINK_REG_DEF(H25_CS_TIMER_EXPf,                                 CS_CSR43r,  CS_BASE + 0xac, 0, 0, 30, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_TIMER_EXP"),
    HILINK_REG_DEF(H25_CS_TIMER_BASEf,                                CS_CSR43r,  CS_BASE + 0xac, 0, 0, 16, 14, 0x400,    0x0064,     HILINK_REG_VER_25BP,  "CS_TIMER_BASE"),
    HILINK_REG_DEF(H25_CS_TIMER_STARTf,                               CS_CSR43r,  CS_BASE + 0xac, 0, 0, 1,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_TIMER_START"),
    HILINK_REG_DEF(H25_CS_TIMER_CLRf,                                 CS_CSR43r,  CS_BASE + 0xac, 0, 0, 0,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_TIMER_CLR"),
    HILINK_REG_DEF(H25_CS_CSR44_ALLf,                                 CS_CSR44r,  CS_BASE + 0xb0, 1, 0, 0,  32, 0x400,    0x00000050, HILINK_REG_VER_25BP,  "CS_CSR44"),
    HILINK_REG_DEF(H25_CS_COMPARE_OUTf,                               CS_CSR44r,  CS_BASE + 0xb0, 0, 0, 17, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_COMPARE_OUT"),
    HILINK_REG_DEF(H25_CS_RD_REFRESHf,                                CS_CSR44r,  CS_BASE + 0xb0, 0, 0, 16, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_RD_REFRESH"),
    HILINK_REG_DEF(H25_CS_ADC_TIMER_CLRf,                             CS_CSR44r,  CS_BASE + 0xb0, 0, 0, 15, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_ADC_TIMER_CLR"),
    HILINK_REG_DEF(H25_CS_ADC_TIMER_EXPf,                             CS_CSR44r,  CS_BASE + 0xb0, 0, 0, 14, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_ADC_TIMER_EXP"),
    HILINK_REG_DEF(H25_CS_ADC_TIMER_BASEf,                            CS_CSR44r,  CS_BASE + 0xb0, 0, 0, 0,  14, 0x400,    0x0050,     HILINK_REG_VER_25BP,  "CS_ADC_TIMER_BASE"),
    HILINK_REG_DEF(H25_CS_CSR45_ALLf,                                 CS_CSR45r,  CS_BASE + 0xb4, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "CS_CSR45"),
    HILINK_REG_DEF(H25_CS_CSR46_ALLf,                                 CS_CSR46r,  CS_BASE + 0xb8, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "CS_CSR46"),
    HILINK_REG_DEF(H25_CS_CSR47_ALLf,                                 CS_CSR47r,  CS_BASE + 0xbc, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "CS_CSR47"),
    HILINK_REG_DEF(H25_LCPLL_LOCK2UNLOCK_INTf,                        CS_CSR47r,  CS_BASE + 0xbc, 0, 0, 4,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_LOCK2UNLOCK_INT"),
    HILINK_REG_DEF(H25_LCPLL_AFC_FAIL_INTf,                           CS_CSR47r,  CS_BASE + 0xbc, 0, 0, 3,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_AFC_FAIL_INT"),
    HILINK_REG_DEF(H25_CS_CALIB_GCAL_INTf,                            CS_CSR47r,  CS_BASE + 0xbc, 0, 0, 2,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_CALIB_GCAL_INT"),
    HILINK_REG_DEF(H25_CS_BOOSTOSC_AFC_FAIL_INTf,                     CS_CSR47r,  CS_BASE + 0xbc, 0, 0, 1,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BOOSTOSC_AFC_FAIL_INT"),
    HILINK_REG_DEF(H25_CS_SOFT_INTf,                                  CS_CSR47r,  CS_BASE + 0xbc, 0, 0, 0,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_SOFT_INT"),
    HILINK_REG_DEF(H25_CS_CSR48_ALLf,                                 CS_CSR48r,  CS_BASE + 0xc0, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "CS_CSR48"),
    HILINK_REG_DEF(H25_LCPLL_LOCK2UNLOCK_INT_SOURCEf,                 CS_CSR48r,  CS_BASE + 0xc0, 0, 0, 4,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_LOCK2UNLOCK_INT_SOURCE"),
    HILINK_REG_DEF(H25_LCPLL_AFC_FAIL_INT_SOURCEf,                    CS_CSR48r,  CS_BASE + 0xc0, 0, 0, 3,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_AFC_FAIL_INT_SOURCE"),
    HILINK_REG_DEF(H25_CS_CALIB_GCAL_INT_SOURCEf,                     CS_CSR48r,  CS_BASE + 0xc0, 0, 0, 2,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_CALIB_GCAL_INT_SOURCE"),
    HILINK_REG_DEF(H25_CS_BOOSTOSC_AFC_FAIL_INT_SOURCEf,              CS_CSR48r,  CS_BASE + 0xc0, 0, 0, 1,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BOOSTOSC_AFC_FAIL_INT_SOURCE"),
    HILINK_REG_DEF(H25_CS_SOFT_INT_SOURCEf,                           CS_CSR48r,  CS_BASE + 0xc0, 0, 0, 0,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_SOFT_INT_SOURCE"),
    HILINK_REG_DEF(H25_CS_CSR49_ALLf,                                 CS_CSR49r,  CS_BASE + 0xc4, 1, 0, 0,  32, 0x400,    0x0000001F, HILINK_REG_VER_25BP,  "CS_CSR49"),
    HILINK_REG_DEF(H25_CS_DTB_OUT_SELf,                               CS_CSR49r,  CS_BASE + 0xc4, 0, 0, 5,  4,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_DTB_OUT_SEL"),
    HILINK_REG_DEF(H25_LCPLL_LOCK2UNLOCK_INT_MASKf,                   CS_CSR49r,  CS_BASE + 0xc4, 0, 0, 4,  1,  0x400,    0x1,        HILINK_REG_VER_25BP,  "LCPLL_LOCK2UNLOCK_INT_MASK"),
    HILINK_REG_DEF(H25_LCPLL_AFC_FAIL_INT_MASKf,                      CS_CSR49r,  CS_BASE + 0xc4, 0, 0, 3,  1,  0x400,    0x1,        HILINK_REG_VER_25BP,  "LCPLL_AFC_FAIL_INT_MASK"),
    HILINK_REG_DEF(H25_CS_CALIB_GCAL_INT_MASKf,                       CS_CSR49r,  CS_BASE + 0xc4, 0, 0, 2,  1,  0x400,    0x1,        HILINK_REG_VER_25BP,  "CS_CALIB_GCAL_INT_MASK"),
    HILINK_REG_DEF(H25_CS_BOOSTOSC_AFC_FAIL_INT_MASKf,                CS_CSR49r,  CS_BASE + 0xc4, 0, 0, 1,  1,  0x400,    0x1,        HILINK_REG_VER_25BP,  "CS_BOOSTOSC_AFC_FAIL_INT_MASK"),
    HILINK_REG_DEF(H25_CS_SOFT_INT_MASKf,                             CS_CSR49r,  CS_BASE + 0xc4, 0, 0, 0,  1,  0x400,    0x1,        HILINK_REG_VER_25BP,  "CS_SOFT_INT_MASK"),
    HILINK_REG_DEF(H25_CS_CSR50_ALLf,                                 CS_CSR50r,  CS_BASE + 0xc8, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "CS_CSR50"),
    HILINK_REG_DEF(H25_CS_SPARE_OUTf,                                 CS_CSR50r,  CS_BASE + 0xc8, 0, 0, 2,  2,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_SPARE_OUT"),
    HILINK_REG_DEF(H25_CS_SPARE_INf,                                  CS_CSR50r,  CS_BASE + 0xc8, 0, 0, 0,  2,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_SPARE_IN"),
    HILINK_REG_DEF(H25_CS_CSR51_ALLf,                                 CS_CSR51r,  CS_BASE + 0xcc, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "CS_CSR51"),
    HILINK_REG_DEF(H25_CS_DIG_SPARE0f,                                CS_CSR51r,  CS_BASE + 0xcc, 0, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "CS_DIG_SPARE0"),
    HILINK_REG_DEF(H25_CS_CSR52_ALLf,                                 CS_CSR52r,  CS_BASE + 0xd0, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "CS_CSR52"),
    HILINK_REG_DEF(H25_CS_DIG_SPARE1f,                                CS_CSR52r,  CS_BASE + 0xd0, 0, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "CS_DIG_SPARE1"),
    HILINK_REG_DEF(H25_CS_CSR53_ALLf,                                 CS_CSR53r,  CS_BASE + 0xd4, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "CS_CSR53"),
    HILINK_REG_DEF(H25_CS_CSR54_ALLf,                                 CS_CSR54r,  CS_BASE + 0xd8, 1, 0, 0,  32, 0x400,    0x00001000, HILINK_REG_VER_25BP,  "CS_CSR54"),
    HILINK_REG_DEF(H25_CS_VBG_PWRDNBf,                                CS_CSR54r,  CS_BASE + 0xd8, 0, 0, 23, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_VBG_PWRDNB"),
    HILINK_REG_DEF(H25_CS_BIASMST_TEST_ENf,                           CS_CSR54r,  CS_BASE + 0xd8, 0, 0, 22, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BIASMST_TEST_EN"),
    HILINK_REG_DEF(H25_CS_RCVLDO_BLEED_ENf,                           CS_CSR54r,  CS_BASE + 0xd8, 0, 0, 21, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_RCVLDO_BLEED_EN"),
    HILINK_REG_DEF(H25_CS_BIASMST_ICC_PWRDNBf,                        CS_CSR54r,  CS_BASE + 0xd8, 0, 0, 20, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BIASMST_ICC_PWRDNB"),
    HILINK_REG_DEF(H25_CS_BIASMST_ICV_PWRDNBf,                        CS_CSR54r,  CS_BASE + 0xd8, 0, 0, 19, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BIASMST_ICV_PWRDNB"),
    HILINK_REG_DEF(H25_CS_BOOSTOSC_CAL_ENf,                           CS_CSR54r,  CS_BASE + 0xd8, 0, 0, 18, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BOOSTOSC_CAL_EN"),
    HILINK_REG_DEF(H25_CS_BOOSTOSC_PWRDNBf,                           CS_CSR54r,  CS_BASE + 0xd8, 0, 0, 17, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BOOSTOSC_PWRDNB"),
    HILINK_REG_DEF(H25_CS_BOOSTOSC_RPLL_PWRDNBf,                      CS_CSR54r,  CS_BASE + 0xd8, 0, 0, 16, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BOOSTOSC_RPLL_PWRDNB"),
    HILINK_REG_DEF(H25_CS_BOOSTOSC_LCPLL_PWRDNBf,                     CS_CSR54r,  CS_BASE + 0xd8, 0, 0, 15, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BOOSTOSC_LCPLL_PWRDNB"),
    HILINK_REG_DEF(H25_CS_BOOSTOSC_CLKNORTH_PWRDNBf,                  CS_CSR54r,  CS_BASE + 0xd8, 0, 0, 14, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BOOSTOSC_CLKNORTH_PWRDNB"),
    HILINK_REG_DEF(H25_CS_BOOSTOSC_CLKSOUTH_PWRDNBf,                  CS_CSR54r,  CS_BASE + 0xd8, 0, 0, 13, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BOOSTOSC_CLKSOUTH_PWRDNB"),
    HILINK_REG_DEF(H25_CS_HSCLK_SUPPLY_SELf,                          CS_CSR54r,  CS_BASE + 0xd8, 0, 0, 12, 1,  0x400,    0x1,        HILINK_REG_VER_25BP,  "CS_HSCLK_SUPPLY_SEL"),
    HILINK_REG_DEF(H25_CS_HSCLK_NORTH_PWRDNBf,                        CS_CSR54r,  CS_BASE + 0xd8, 0, 0, 11, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_HSCLK_NORTH_PWRDNB"),
    HILINK_REG_DEF(H25_CS_HSCLK_SOUTH_PWRDNBf,                        CS_CSR54r,  CS_BASE + 0xd8, 0, 0, 10, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_HSCLK_SOUTH_PWRDNB"),
    HILINK_REG_DEF(H25_CS_HSCLKLDO_PGATE_PWRDNBf,                     CS_CSR54r,  CS_BASE + 0xd8, 0, 0, 9,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_HSCLKLDO_PGATE_PWRDNB"),
    HILINK_REG_DEF(H25_CS_HSCLK_STG1_PWRDNBf,                         CS_CSR54r,  CS_BASE + 0xd8, 0, 0, 8,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_HSCLK_STG1_PWRDNB"),
    HILINK_REG_DEF(H25_CS_HSCLK_STG2_PWRDNBf,                         CS_CSR54r,  CS_BASE + 0xd8, 0, 0, 7,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_HSCLK_STG2_PWRDNB"),
    HILINK_REG_DEF(H25_CS_HSCLK_STG3_PWRDNBf,                         CS_CSR54r,  CS_BASE + 0xd8, 0, 0, 6,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_HSCLK_STG3_PWRDNB"),
    HILINK_REG_DEF(H25_CS_SPINECLK_HSCLK_SOUTH_DRVSELf,               CS_CSR54r,  CS_BASE + 0xd8, 0, 0, 3,  3,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_SPINECLK_HSCLK_SOUTH_DRVSEL"),
    HILINK_REG_DEF(H25_CS_SPINECLK_HSCLK_NORTH_DRVSELf,               CS_CSR54r,  CS_BASE + 0xd8, 0, 0, 0,  3,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_SPINECLK_HSCLK_NORTH_DRVSEL"),
    HILINK_REG_DEF(H25_CS_CSR55_ALLf,                                 CS_CSR55r,  CS_BASE + 0xdc, 1, 0, 0,  32, 0x400,    0x0A800002, HILINK_REG_VER_25BP,  "CS_CSR55"),
    HILINK_REG_DEF(H25_LCPLL_KM_SELf,                                 CS_CSR55r,  CS_BASE + 0xdc, 0, 0, 25, 4,  0x400,    0x5,        HILINK_REG_VER_25BP,  "LCPLL_KM_SEL"),
    HILINK_REG_DEF(H25_LCPLL_KS_SELf,                                 CS_CSR55r,  CS_BASE + 0xdc, 0, 0, 23, 2,  0x400,    0x1,        HILINK_REG_VER_25BP,  "LCPLL_KS_SEL"),
    HILINK_REG_DEF(H25_LCPLL_LDOBST_BLEED_ENf,                        CS_CSR55r,  CS_BASE + 0xdc, 0, 0, 22, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_LDOBST_BLEED_EN"),
    HILINK_REG_DEF(H25_LCPLL_LDOBST_PREOPAMP_PWRDNBf,                 CS_CSR55r,  CS_BASE + 0xdc, 0, 0, 21, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_LDOBST_PREOPAMP_PWRDNB"),
    HILINK_REG_DEF(H25_LCPLL_CPUMP_PWRDNBf,                           CS_CSR55r,  CS_BASE + 0xdc, 0, 0, 20, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_CPUMP_PWRDNB"),
    HILINK_REG_DEF(H25_LCPLL_DCOLDO_VREF_PWRDNBf,                     CS_CSR55r,  CS_BASE + 0xdc, 0, 0, 18, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_DCOLDO_VREF_PWRDNB"),
    HILINK_REG_DEF(H25_LCPLL_DTCLDO_VREF_PWRDNBf,                     CS_CSR55r,  CS_BASE + 0xdc, 0, 0, 17, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_DTCLDO_VREF_PWRDNB"),
    HILINK_REG_DEF(H25_LCPLL_PFDLDO_VREF_PWRDNBf,                     CS_CSR55r,  CS_BASE + 0xdc, 0, 0, 16, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_PFDLDO_VREF_PWRDNB"),
    HILINK_REG_DEF(H25_CS_HSCLKLDO_VREF_PWRDNBf,                      CS_CSR55r,  CS_BASE + 0xdc, 0, 0, 15, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_HSCLKLDO_VREF_PWRDNB"),
    HILINK_REG_DEF(H25_LCPLL_DTCLDO_BLEED_ENf,                        CS_CSR55r,  CS_BASE + 0xdc, 0, 0, 14, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_DTCLDO_BLEED_EN"),
    HILINK_REG_DEF(H25_LCPLL_PFDLDO_BLEED_ENf,                        CS_CSR55r,  CS_BASE + 0xdc, 0, 0, 13, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_PFDLDO_BLEED_EN"),
    HILINK_REG_DEF(H25_LCPLL_DCOLDO_BLEED_ENf,                        CS_CSR55r,  CS_BASE + 0xdc, 0, 0, 12, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_DCOLDO_BLEED_EN"),
    HILINK_REG_DEF(H25_CS_HSCLKLDO_BLEED_ENf,                         CS_CSR55r,  CS_BASE + 0xdc, 0, 0, 11, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_HSCLKLDO_BLEED_EN"),
    HILINK_REG_DEF(H25_LCPLL_DCOLDO_PGATE_PWRDNBf,                    CS_CSR55r,  CS_BASE + 0xdc, 0, 0, 10, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_DCOLDO_PGATE_PWRDNB"),
    HILINK_REG_DEF(H25_LCPLL_DTCLDO_PGATE_PWRDNBf,                    CS_CSR55r,  CS_BASE + 0xdc, 0, 0, 9,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_DTCLDO_PGATE_PWRDNB"),
    HILINK_REG_DEF(H25_LCPLL_PFDLDO_PGATE_PWRDNBf,                    CS_CSR55r,  CS_BASE + 0xdc, 0, 0, 8,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_PFDLDO_PGATE_PWRDNB"),
    HILINK_REG_DEF(H25_LCPLL_DCOLDO_PWRDNBf,                          CS_CSR55r,  CS_BASE + 0xdc, 0, 0, 7,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_DCOLDO_PWRDNB"),
    HILINK_REG_DEF(H25_LCPLL_DTCLDO_PWRDNBf,                          CS_CSR55r,  CS_BASE + 0xdc, 0, 0, 6,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_DTCLDO_PWRDNB"),
    HILINK_REG_DEF(H25_LCPLL_PFDLDO_PWRDNBf,                          CS_CSR55r,  CS_BASE + 0xdc, 0, 0, 5,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_PFDLDO_PWRDNB"),
    HILINK_REG_DEF(H25_CS_HSCLKLDO_PWRDNBf,                           CS_CSR55r,  CS_BASE + 0xdc, 0, 0, 4,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_HSCLKLDO_PWRDNB"),
    HILINK_REG_DEF(H25_LCPLL_KA_PWRDNBf,                              CS_CSR55r,  CS_BASE + 0xdc, 0, 0, 3,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_KA_PWRDNB"),
    HILINK_REG_DEF(H25_LCPLL_KF_SELf,                                 CS_CSR55r,  CS_BASE + 0xdc, 0, 0, 1,  2,  0x400,    0x1,        HILINK_REG_VER_25BP,  "LCPLL_KF_SEL"),
    HILINK_REG_DEF(H25_LCPLL_KM_PWRDNBf,                              CS_CSR55r,  CS_BASE + 0xdc, 0, 0, 0,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_KM_PWRDNB"),
    HILINK_REG_DEF(H25_CS_CSR56_ALLf,                                 CS_CSR56r,  CS_BASE + 0xe0, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "CS_CSR56"),
    HILINK_REG_DEF(H25_CS_CSR57_ALLf,                                 CS_CSR57r,  CS_BASE + 0xe4, 1, 0, 0,  32, 0x400,    0x06306000, HILINK_REG_VER_25BP,  "CS_CSR57"),
    HILINK_REG_DEF(H25_CS_VBG_STARTUP_BYPASSf,                        CS_CSR57r,  CS_BASE + 0xe4, 0, 0, 28, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_VBG_STARTUP_BYPASS"),
    HILINK_REG_DEF(H25_CS_VBG_FORCE_STARTUPf,                         CS_CSR57r,  CS_BASE + 0xe4, 0, 0, 27, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_VBG_FORCE_STARTUP"),
    HILINK_REG_DEF(H25_CS_VBG_CHOP_ENf,                               CS_CSR57r,  CS_BASE + 0xe4, 0, 0, 26, 1,  0x400,    0x1,        HILINK_REG_VER_25BP,  "CS_VBG_CHOP_EN"),
    HILINK_REG_DEF(H25_CS_VBG_DEM_ENf,                                CS_CSR57r,  CS_BASE + 0xe4, 0, 0, 25, 1,  0x400,    0x1,        HILINK_REG_VER_25BP,  "CS_VBG_DEM_EN"),
    HILINK_REG_DEF(H25_CS_VBG_RSTf,                                   CS_CSR57r,  CS_BASE + 0xe4, 0, 0, 24, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_VBG_RST"),
    HILINK_REG_DEF(H25_CS_VBG_BYPASSf,                                CS_CSR57r,  CS_BASE + 0xe4, 0, 0, 23, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_VBG_BYPASS"),
    HILINK_REG_DEF(H25_CS_VBG_LEVEL_SELf,                             CS_CSR57r,  CS_BASE + 0xe4, 0, 0, 20, 3,  0x400,    0x3,        HILINK_REG_VER_25BP,  "CS_VBG_LEVEL_SEL"),
    HILINK_REG_DEF(H25_CS_VBG_CLKFREQ_SELf,                           CS_CSR57r,  CS_BASE + 0xe4, 0, 0, 18, 2,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_VBG_CLKFREQ_SEL"),
    HILINK_REG_DEF(H25_CS_VBG_DEMCLK_SELf,                            CS_CSR57r,  CS_BASE + 0xe4, 0, 0, 17, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_VBG_DEMCLK_SEL"),
    HILINK_REG_DEF(H25_CS_VBG_CHOPCLK_SELf,                           CS_CSR57r,  CS_BASE + 0xe4, 0, 0, 16, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_VBG_CHOPCLK_SEL"),
    HILINK_REG_DEF(H25_CS_VBG_TEMPCOEFf,                              CS_CSR57r,  CS_BASE + 0xe4, 0, 0, 13, 3,  0x400,    0x3,        HILINK_REG_VER_25BP,  "CS_VBG_TEMPCOEF"),
    HILINK_REG_DEF(H25_CS_BIASMST_VREF_BYPSELf,                       CS_CSR57r,  CS_BASE + 0xe4, 0, 0, 11, 2,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BIASMST_VREF_BYPSEL"),
    HILINK_REG_DEF(H25_CS_BIASMST_BG_SPAREf,                          CS_CSR57r,  CS_BASE + 0xe4, 0, 0, 7,  3,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BIASMST_BG_SPARE"),
    HILINK_REG_DEF(H25_CS_BIASMST_BGBUF_OFST_GRAYf,                   CS_CSR57r,  CS_BASE + 0xe4, 0, 0, 2,  5,  0x400,    0x00,       HILINK_REG_VER_25BP,  "CS_BIASMST_BGBUF_OFST_GRAY"),
    HILINK_REG_DEF(H25_CS_BIASMST_BGBUF_PWRDNBf,                      CS_CSR57r,  CS_BASE + 0xe4, 0, 0, 1,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BIASMST_BGBUF_PWRDNB"),
    HILINK_REG_DEF(H25_CS_BIASMST_BGBUF_CAL_ENf,                      CS_CSR57r,  CS_BASE + 0xe4, 0, 0, 0,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BIASMST_BGBUF_CAL_EN"),
    HILINK_REG_DEF(H25_CS_CSR58_ALLf,                                 CS_CSR58r,  CS_BASE + 0xe8, 1, 0, 0,  32, 0x400,    0x0020300F, HILINK_REG_VER_25BP,  "CS_CSR58"),
    HILINK_REG_DEF(H25_CS_BIASMST_ICC_STARTUP_BYPASSf,                CS_CSR58r,  CS_BASE + 0xe8, 0, 0, 26, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BIASMST_ICC_STARTUP_BYPASS"),
    HILINK_REG_DEF(H25_CS_BIASMST_ICV_STARTUP_BYPASSf,                CS_CSR58r,  CS_BASE + 0xe8, 0, 0, 25, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BIASMST_ICV_STARTUP_BYPASS"),
    HILINK_REG_DEF(H25_CS_BIASMST_ICC_FORCE_STARTUPf,                 CS_CSR58r,  CS_BASE + 0xe8, 0, 0, 24, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BIASMST_ICC_FORCE_STARTUP"),
    HILINK_REG_DEF(H25_CS_BIASMST_ICV_FORCE_STARTUPf,                 CS_CSR58r,  CS_BASE + 0xe8, 0, 0, 23, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BIASMST_ICV_FORCE_STARTUP"),
    HILINK_REG_DEF(H25_CS_VBGBUF_CALIB_OUTf,                          CS_CSR58r,  CS_BASE + 0xe8, 0, 0, 22, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_VBGBUF_CALIB_OUT"),
    HILINK_REG_DEF(H25_CS_LVRf,                                       CS_CSR58r,  CS_BASE + 0xe8, 0, 0, 21, 1,  0x400,    0x1,        HILINK_REG_VER_25BP,  "CS_LVR"),
    HILINK_REG_DEF(H25_CS_RCVLDO_HTOL_ENf,                            CS_CSR58r,  CS_BASE + 0xe8, 0, 0, 17, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_RCVLDO_HTOL_EN"),
    HILINK_REG_DEF(H25_CS_RCVLDO_PGATE_PWRDNBf,                       CS_CSR58r,  CS_BASE + 0xe8, 0, 0, 16, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_RCVLDO_PGATE_PWRDNB"),
    HILINK_REG_DEF(H25_CS_RCVLDO_FAST_STUPf,                          CS_CSR58r,  CS_BASE + 0xe8, 0, 0, 15, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_RCVLDO_FAST_STUP"),
    HILINK_REG_DEF(H25_CS_RCVLDO_VREF_SELf,                           CS_CSR58r,  CS_BASE + 0xe8, 0, 0, 10, 5,  0x400,    0x0C,       HILINK_REG_VER_25BP,  "CS_RCVLDO_VREF_SEL"),
    HILINK_REG_DEF(H25_CS_REFCLK2LCPLL_SELf,                          CS_CSR58r,  CS_BASE + 0xe8, 0, 0, 7,  3,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_REFCLK2LCPLL_SEL"),
    HILINK_REG_DEF(H25_CS_REFCLK2RPLL_SELf,                           CS_CSR58r,  CS_BASE + 0xe8, 0, 0, 4,  3,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_REFCLK2RPLL_SEL"),
    HILINK_REG_DEF(H25_CS_CRYSTAL_DRV_THMf,                           CS_CSR58r,  CS_BASE + 0xe8, 0, 0, 0,  4,  0x400,    0xF,        HILINK_REG_VER_25BP,  "CS_CRYSTAL_DRV_THM"),
    HILINK_REG_DEF(H25_CS_CSR59_ALLf,                                 CS_CSR59r,  CS_BASE + 0xec, 1, 0, 0,  32, 0x400,    0x0058C640, HILINK_REG_VER_25BP,  "CS_CSR59"),
    HILINK_REG_DEF(H25_LCPLL_LDO_HTOL_ENf,                            CS_CSR59r,  CS_BASE + 0xec, 0, 0, 25, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_LDO_HTOL_EN"),
    HILINK_REG_DEF(H25_LCPLL_DCO_LDOVREF_SOURCE_SELf,                 CS_CSR59r,  CS_BASE + 0xec, 0, 0, 24, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_DCO_LDOVREF_SOURCE_SEL"),
    HILINK_REG_DEF(H25_LCPLL_DCOLDO_FAST_STUPf,                       CS_CSR59r,  CS_BASE + 0xec, 0, 0, 23, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_DCOLDO_FAST_STUP"),
    HILINK_REG_DEF(H25_LCPLL_LDOBST_CLKDIV2_SELf,                     CS_CSR59r,  CS_BASE + 0xec, 0, 0, 22, 1,  0x400,    0x1,        HILINK_REG_VER_25BP,  "LCPLL_LDOBST_CLKDIV2_SEL"),
    HILINK_REG_DEF(H25_LCPLL_DCOLDO_VREF_SELf,                        CS_CSR59r,  CS_BASE + 0xec, 0, 0, 17, 5,  0x400,    0x0C,       HILINK_REG_VER_25BP,  "LCPLL_DCOLDO_VREF_SEL"),
    HILINK_REG_DEF(H25_LCPLL_PFDLDO_VREF_SELf,                        CS_CSR59r,  CS_BASE + 0xec, 0, 0, 12, 5,  0x400,    0x0C,       HILINK_REG_VER_25BP,  "LCPLL_PFDLDO_VREF_SEL"),
    HILINK_REG_DEF(H25_LCPLL_DTCLDO_VREF_SELf,                        CS_CSR59r,  CS_BASE + 0xec, 0, 0, 7,  5,  0x400,    0x0C,       HILINK_REG_VER_25BP,  "LCPLL_DTCLDO_VREF_SEL"),
    HILINK_REG_DEF(H25_LCPLL_LDOBST_VREF_SELf,                        CS_CSR59r,  CS_BASE + 0xec, 0, 0, 2,  5,  0x400,    0x10,       HILINK_REG_VER_25BP,  "LCPLL_LDOBST_VREF_SEL"),
    HILINK_REG_DEF(H25_LCPLL_LDOBST_BYPASSf,                          CS_CSR59r,  CS_BASE + 0xec, 0, 0, 1,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_LDOBST_BYPASS"),
    HILINK_REG_DEF(H25_LCPLL_PFDLDO_FAST_STUPf,                       CS_CSR59r,  CS_BASE + 0xec, 0, 0, 0,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_PFDLDO_FAST_STUP"),
    HILINK_REG_DEF(H25_CS_CSR60_ALLf,                                 CS_CSR60r,  CS_BASE + 0xf0, 1, 0, 0,  32, 0x400,    0x00000040, HILINK_REG_VER_25BP,  "CS_CSR60"),
    HILINK_REG_DEF(H25_LCPLL_K160_PWRDNBf,                            CS_CSR60r,  CS_BASE + 0xf0, 0, 0, 16, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_K160_PWRDNB"),
    HILINK_REG_DEF(H25_LCPLL_K160_SELf,                               CS_CSR60r,  CS_BASE + 0xf0, 0, 0, 14, 2,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_K160_SEL"),
    HILINK_REG_DEF(H25_LCPLL_SPAREf,                                  CS_CSR60r,  CS_BASE + 0xf0, 0, 0, 8,  6,  0x400,    0x00,       HILINK_REG_VER_25BP,  "LCPLL_SPARE"),
    HILINK_REG_DEF(H25_LCPLL_TDC_DELAY_SELf,                          CS_CSR60r,  CS_BASE + 0xf0, 0, 0, 6,  2,  0x400,    0x1,        HILINK_REG_VER_25BP,  "LCPLL_TDC_DELAY_SEL"),
    HILINK_REG_DEF(H25_LCPLL_TDC_TEST_ENf,                            CS_CSR60r,  CS_BASE + 0xf0, 0, 0, 5,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_TDC_TEST_EN"),
    HILINK_REG_DEF(H25_LCPLL_TDC_TEST_ALLHIf,                         CS_CSR60r,  CS_BASE + 0xf0, 0, 0, 4,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_TDC_TEST_ALLHI"),
    HILINK_REG_DEF(H25_LCPLL_CTB_ENf,                                 CS_CSR60r,  CS_BASE + 0xf0, 0, 0, 3,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_CTB_EN"),
    HILINK_REG_DEF(H25_LCPLL_DCO_LDOVREF_HVCC_SELf,                   CS_CSR60r,  CS_BASE + 0xf0, 0, 0, 0,  3,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_DCO_LDOVREF_HVCC_SEL"),
    HILINK_REG_DEF(H25_CS_CSR61_ALLf,                                 CS_CSR61r,  CS_BASE + 0xf4, 1, 0, 0,  32, 0x400,    0x0000C000, HILINK_REG_VER_25BP,  "CS_CSR61"),
    HILINK_REG_DEF(H25_CS_HSCLKLDO_HTOL_ENf,                          CS_CSR61r,  CS_BASE + 0xf4, 0, 0, 18, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_HSCLKLDO_HTOL_EN"),
    HILINK_REG_DEF(H25_CS_HSCLKLDO_FAST_STUPf,                        CS_CSR61r,  CS_BASE + 0xf4, 0, 0, 17, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_HSCLKLDO_FAST_STUP"),
    HILINK_REG_DEF(H25_CS_HSCLKLDO_VREF_SELf,                         CS_CSR61r,  CS_BASE + 0xf4, 0, 0, 12, 5,  0x400,    0x0C,       HILINK_REG_VER_25BP,  "CS_HSCLKLDO_VREF_SEL"),
    HILINK_REG_DEF(H25_CS_REPEATER_N2S_DRVSELf,                       CS_CSR61r,  CS_BASE + 0xf4, 0, 0, 9,  3,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_REPEATER_N2S_DRVSEL"),
    HILINK_REG_DEF(H25_CS_REPEATER_S2N_DRVSELf,                       CS_CSR61r,  CS_BASE + 0xf4, 0, 0, 6,  3,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_REPEATER_S2N_DRVSEL"),
    HILINK_REG_DEF(H25_CS_REPEATER_N2S_TERMf,                         CS_CSR61r,  CS_BASE + 0xf4, 0, 0, 3,  3,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_REPEATER_N2S_TERM"),
    HILINK_REG_DEF(H25_CS_REPEATER_S2N_TERMf,                         CS_CSR61r,  CS_BASE + 0xf4, 0, 0, 0,  3,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_REPEATER_S2N_TERM"),
    HILINK_REG_DEF(H25_CS_CSR62_ALLf,                                 CS_CSR62r,  CS_BASE + 0xf8, 1, 0, 0,  32, 0x400,    0x00002A00, HILINK_REG_VER_25BP,  "CS_CSR62"),
    HILINK_REG_DEF(H25_CS_ADC_PWRDNBf,                                CS_CSR62r,  CS_BASE + 0xf8, 0, 0, 15, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_ADC_PWRDNB"),
    HILINK_REG_DEF(H25_CS_TSENSOR_ENf,                                CS_CSR62r,  CS_BASE + 0xf8, 0, 0, 14, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_TSENSOR_EN"),
    HILINK_REG_DEF(H25_CS_ADC_VREF_SELf,                              CS_CSR62r,  CS_BASE + 0xf8, 0, 0, 13, 1,  0x400,    0x1,        HILINK_REG_VER_25BP,  "CS_ADC_VREF_SEL"),
    HILINK_REG_DEF(H25_CS_ADC_RSTf,                                   CS_CSR62r,  CS_BASE + 0xf8, 0, 0, 11, 1,  0x400,    0x1,        HILINK_REG_VER_25BP,  "CS_ADC_RST"),
    HILINK_REG_DEF(H25_CS_ADC_TEST_ENf,                               CS_CSR62r,  CS_BASE + 0xf8, 0, 0, 10, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_ADC_TEST_EN"),
    HILINK_REG_DEF(H25_CS_ADC_VCM_SELf,                               CS_CSR62r,  CS_BASE + 0xf8, 0, 0, 8,  2,  0x400,    0x2,        HILINK_REG_VER_25BP,  "CS_ADC_VCM_SEL"),
    HILINK_REG_DEF(H25_CS_ADC_BITSTREAMOUTf,                          CS_CSR62r,  CS_BASE + 0xf8, 0, 0, 7,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_ADC_BITSTREAMOUT"),
    HILINK_REG_DEF(H25_CS_TXTERM_CAL_ICCN_PWRDNBf,                    CS_CSR62r,  CS_BASE + 0xf8, 0, 0, 1,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_TXTERM_CAL_ICCN_PWRDNB"),
    HILINK_REG_DEF(H25_CS_TXTERM_CAL_ICCP_PWRDNBf,                    CS_CSR62r,  CS_BASE + 0xf8, 0, 0, 0,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_TXTERM_CAL_ICCP_PWRDNB"),
    HILINK_REG_DEF(H25_CS_CSR63_ALLf,                                 CS_CSR63r,  CS_BASE + 0xfc, 1, 0, 0,  32, 0x400,    0x001F0000, HILINK_REG_VER_25BP,  "CS_CSR63"),
    HILINK_REG_DEF(H25_CS_RXTERM_CAL_ENf,                             CS_CSR63r,  CS_BASE + 0xfc, 0, 0, 30, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_RXTERM_CAL_EN"),
    HILINK_REG_DEF(H25_CS_TXDRV_UP_OCBf,                              CS_CSR63r,  CS_BASE + 0xfc, 0, 0, 29, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_TXDRV_UP_OCB"),
    HILINK_REG_DEF(H25_CS_TXDRV_UP_SCf,                               CS_CSR63r,  CS_BASE + 0xfc, 0, 0, 28, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_TXDRV_UP_SC"),
    HILINK_REG_DEF(H25_CS_TXDRV_DN_OCf,                               CS_CSR63r,  CS_BASE + 0xfc, 0, 0, 27, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_TXDRV_DN_OC"),
    HILINK_REG_DEF(H25_CS_TXDRV_DN_SCBf,                              CS_CSR63r,  CS_BASE + 0xfc, 0, 0, 26, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_TXDRV_DN_SCB"),
    HILINK_REG_DEF(H25_CS_TXDRV_DN_CALf,                              CS_CSR63r,  CS_BASE + 0xfc, 0, 0, 21, 5,  0x400,    0x00,       HILINK_REG_VER_25BP,  "CS_TXDRV_DN_CAL"),
    HILINK_REG_DEF(H25_CS_TXDRV_UPB_CALf,                             CS_CSR63r,  CS_BASE + 0xfc, 0, 0, 16, 5,  0x400,    0x1F,       HILINK_REG_VER_25BP,  "CS_TXDRV_UPB_CAL"),
    HILINK_REG_DEF(H25_CS_REFCLK_COM_SPAREf,                          CS_CSR63r,  CS_BASE + 0xfc, 0, 0, 8,  8,  0x400,    0x00,       HILINK_REG_VER_25BP,  "CS_REFCLK_COM_SPARE"),
    HILINK_REG_DEF(H25_CS_SS_SPAREf,                                  CS_CSR63r,  CS_BASE + 0xfc, 0, 0, 0,  8,  0x400,    0x00,       HILINK_REG_VER_25BP,  "CS_SS_SPARE"),
    HILINK_REG_DEF(H25_CS_CSR64_ALLf,                                 CS_CSR64r,  CS_BASE + 0x100, 1, 0, 0,  32, 0x400,    0x00F00008, HILINK_REG_VER_25BP,  "CS_CSR64"),
    HILINK_REG_DEF(H25_CS_RCD2RCV_PWRDNBf,                            CS_CSR64r,  CS_BASE + 0x100, 0, 0, 27, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_RCD2RCV_PWRDNB"),
    HILINK_REG_DEF(H25_CS_RCD_X_BUF_PWRDNBf,                          CS_CSR64r,  CS_BASE + 0x100, 0, 0, 26, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_RCD_X_BUF_PWRDNB"),
    HILINK_REG_DEF(H25_CS_RCD_NORTH_BUF_PWRDNBf,                      CS_CSR64r,  CS_BASE + 0x100, 0, 0, 25, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_RCD_NORTH_BUF_PWRDNB"),
    HILINK_REG_DEF(H25_CS_RCD_SOUTH_BUF_PWRDNBf,                      CS_CSR64r,  CS_BASE + 0x100, 0, 0, 24, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_RCD_SOUTH_BUF_PWRDNB"),
    HILINK_REG_DEF(H25_CS_RCD_NORTH_BIAS_SELf,                        CS_CSR64r,  CS_BASE + 0x100, 0, 0, 22, 2,  0x400,    0x3,        HILINK_REG_VER_25BP,  "CS_RCD_NORTH_BIAS_SEL"),
    HILINK_REG_DEF(H25_CS_RCD_SOUTH_BIAS_SELf,                        CS_CSR64r,  CS_BASE + 0x100, 0, 0, 20, 2,  0x400,    0x3,        HILINK_REG_VER_25BP,  "CS_RCD_SOUTH_BIAS_SEL"),
    HILINK_REG_DEF(H25_CS_SEL_N2Xf,                                   CS_CSR64r,  CS_BASE + 0x100, 0, 0, 19, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_SEL_N2X"),
    HILINK_REG_DEF(H25_CS_SEL_S2Xf,                                   CS_CSR64r,  CS_BASE + 0x100, 0, 0, 18, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_SEL_S2X"),
    HILINK_REG_DEF(H25_CS_SEL_X2Nf,                                   CS_CSR64r,  CS_BASE + 0x100, 0, 0, 17, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_SEL_X2N"),
    HILINK_REG_DEF(H25_CS_SEL_X2Sf,                                   CS_CSR64r,  CS_BASE + 0x100, 0, 0, 16, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_SEL_X2S"),
    HILINK_REG_DEF(H25_CS_BOOSTOSC_DIV2SELf,                          CS_CSR64r,  CS_BASE + 0x100, 0, 0, 7,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BOOSTOSC_DIV2SEL"),
    HILINK_REG_DEF(H25_CS_BOOSTOSC_IDAC_CALf,                         CS_CSR64r,  CS_BASE + 0x100, 0, 0, 0,  6,  0x400,    0x08,       HILINK_REG_VER_25BP,  "CS_BOOSTOSC_IDAC_CAL"),
    HILINK_REG_DEF(H25_CS_CSR65_ALLf,                                 CS_CSR65r,  CS_BASE + 0x104, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "CS_CSR65"),
    HILINK_REG_DEF(H25_CS_BANDGAP_ATB_SELf,                           CS_CSR65r,  CS_BASE + 0x104, 0, 0, 29, 3,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BANDGAP_ATB_SEL"),
    HILINK_REG_DEF(H25_CS_TSENSOR_ATB_SELf,                           CS_CSR65r,  CS_BASE + 0x104, 0, 0, 27, 2,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_TSENSOR_ATB_SEL"),
    HILINK_REG_DEF(H25_CS_SUPPLYHALF_ATB_SELf,                        CS_CSR65r,  CS_BASE + 0x104, 0, 0, 25, 2,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_SUPPLYHALF_ATB_SEL"),
    HILINK_REG_DEF(H25_CS_BIASMST_ATB_SELf,                           CS_CSR65r,  CS_BASE + 0x104, 0, 0, 22, 3,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BIASMST_ATB_SEL"),
    HILINK_REG_DEF(H25_CS_REFCLK_COM_ATB_SELf,                        CS_CSR65r,  CS_BASE + 0x104, 0, 0, 20, 2,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_REFCLK_COM_ATB_SEL"),
    HILINK_REG_DEF(H25_CS_RCVLDO_ATB_SELf,                            CS_CSR65r,  CS_BASE + 0x104, 0, 0, 17, 3,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_RCVLDO_ATB_SEL"),
    HILINK_REG_DEF(H25_LCPLL_LDOBST_ATB_SELf,                         CS_CSR65r,  CS_BASE + 0x104, 0, 0, 14, 3,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_LDOBST_ATB_SEL"),
    HILINK_REG_DEF(H25_LCPLL_LDO_ATB_SELf,                            CS_CSR65r,  CS_BASE + 0x104, 0, 0, 11, 3,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LCPLL_LDO_ATB_SEL"),
    HILINK_REG_DEF(H25_CS_BOOSTOSC_ATB_SELf,                          CS_CSR65r,  CS_BASE + 0x104, 0, 0, 9,  2,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BOOSTOSC_ATB_SEL"),
    HILINK_REG_DEF(H25_CS_SPINECLK_ATB_SELf,                          CS_CSR65r,  CS_BASE + 0x104, 0, 0, 6,  3,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_SPINECLK_ATB_SEL"),
    HILINK_REG_DEF(H25_CS_ATB_SELf,                                   CS_CSR65r,  CS_BASE + 0x104, 0, 0, 3,  3,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_ATB_SEL"),
    HILINK_REG_DEF(H25_CS_ADC_ATB_SELf,                               CS_CSR65r,  CS_BASE + 0x104, 0, 0, 0,  3,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_ADC_ATB_SEL"),
    HILINK_REG_DEF(H25_CS_CSR66_ALLf,                                 CS_CSR66r,  CS_BASE + 0x108, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "CS_CSR66"),
    HILINK_REG_DEF(H25_CS_PIN_ATB_SELf,                               CS_CSR66r,  CS_BASE + 0x108, 0, 0, 20, 3,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_PIN_ATB_SEL"),
    HILINK_REG_DEF(H25_CS_BIASMST_VGS_SENSOR_ATB_SELf,                CS_CSR66r,  CS_BASE + 0x108, 0, 0, 16, 4,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_BIASMST_VGS_SENSOR_ATB_SEL"),
    HILINK_REG_DEF(H25_CS_CTB_ENf,                                    CS_CSR66r,  CS_BASE + 0x108, 0, 0, 7,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_CTB_EN"),
    HILINK_REG_DEF(H25_CS_CTB_LOCALSELf,                              CS_CSR66r,  CS_BASE + 0x108, 0, 0, 6,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_CTB_LOCALSEL"),
    HILINK_REG_DEF(H25_CS_CTB_SELf,                                   CS_CSR66r,  CS_BASE + 0x108, 0, 0, 2,  4,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_CTB_SEL"),
    HILINK_REG_DEF(H25_CS_DFX_ENf,                                    CS_CSR66r,  CS_BASE + 0x108, 0, 0, 1,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_DFX_EN"),
    HILINK_REG_DEF(H25_CS_DFX_OUTf,                                   CS_CSR66r,  CS_BASE + 0x108, 0, 0, 0,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "CS_DFX_OUT"),
    HILINK_REG_DEF(H25_TX_CSR0_ALLf,                                  TX_CSR0r,   TX_BASE + 0x0, 1, 0, 0,  32, 0x800,    0x00000008, HILINK_REG_VER_25BP,  "TX_CSR0"),
    HILINK_REG_DEF(H25_TX_DIG_IDf,                                    TX_CSR0r,   TX_BASE + 0x0, 0, 0, 6,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_DIG_ID"),
    HILINK_REG_DEF(H25_DDS_ANA_IDf,                                   TX_CSR0r,   TX_BASE + 0x0, 0, 0, 0,  6,  0x800,    0x08,       HILINK_REG_VER_25BP,  "DDS_ANA_ID"),
    HILINK_REG_DEF(H25_TX_CSR1_ALLf,                                  TX_CSR1r,   TX_BASE + 0x4, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR1"),
    HILINK_REG_DEF(H25_TX_FSM_OPERAND_Lf,                             TX_CSR1r,   TX_BASE + 0x4, 0, 0, 16, 16, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "TX_FSM_OPERAND_L"),
    HILINK_REG_DEF(H25_TX_FSM_OPERAND_Rf,                             TX_CSR1r,   TX_BASE + 0x4, 0, 0, 0,  16, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "TX_FSM_OPERAND_R"),
    HILINK_REG_DEF(H25_TX_CSR2_ALLf,                                  TX_CSR2r,   TX_BASE + 0x8, 1, 0, 0,  32, 0x800,    0x40000000, HILINK_REG_VER_25BP,  "TX_CSR2"),
    HILINK_REG_DEF(H25_TX_FSM_PAGE_SELf,                              TX_CSR2r,   TX_BASE + 0x8, 0, 0, 28, 3,  0x800,    0x4,        HILINK_REG_VER_25BP,  "TX_FSM_PAGE_SEL"),
    HILINK_REG_DEF(H25_TX_FSM_SRAM_OFST_ADDRf,                        TX_CSR2r,   TX_BASE + 0x8, 0, 0, 14, 14, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "TX_FSM_SRAM_OFST_ADDR"),
    HILINK_REG_DEF(H25_TX_FSM_OFST_ADDRf,                             TX_CSR2r,   TX_BASE + 0x8, 0, 0, 0,  14, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "TX_FSM_OFST_ADDR"),
    HILINK_REG_DEF(H25_TX_CSR3_ALLf,                                  TX_CSR3r,   TX_BASE + 0xc, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR3"),
    HILINK_REG_DEF(H25_TX_FSM_STARTf,                                 TX_CSR3r,   TX_BASE + 0xc, 0, 0, 14, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FSM_START"),
    HILINK_REG_DEF(H25_TX_FSM_START_ADDRf,                            TX_CSR3r,   TX_BASE + 0xc, 0, 0, 0,  14, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "TX_FSM_START_ADDR"),
    HILINK_REG_DEF(H25_TX_CSR4_ALLf,                                  TX_CSR4r,   TX_BASE + 0x10, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR4"),
    HILINK_REG_DEF(H25_TX_FSM_CALC_RESULTf,                           TX_CSR4r,   TX_BASE + 0x10, 0, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_FSM_CALC_RESULT"),
    HILINK_REG_DEF(H25_TX_CSR5_ALLf,                                  TX_CSR5r,   TX_BASE + 0x14, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR5"),
    HILINK_REG_DEF(H25_TX_FSM_OPERATE_DATAf,                          TX_CSR5r,   TX_BASE + 0x14, 0, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_FSM_OPERATE_DATA"),
    HILINK_REG_DEF(H25_TX_CSR6_ALLf,                                  TX_CSR6r,   TX_BASE + 0x18, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR6"),
    HILINK_REG_DEF(H25_TX_FSM_OPERATE_ADDRf,                          TX_CSR6r,   TX_BASE + 0x18, 0, 0, 15, 17, 0x800,    0x00000,    HILINK_REG_VER_25BP,  "TX_FSM_OPERATE_ADDR"),
    HILINK_REG_DEF(H25_TX_FSM_CMD_POINTERf,                           TX_CSR6r,   TX_BASE + 0x18, 0, 0, 0,  14, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "TX_FSM_CMD_POINTER"),
    HILINK_REG_DEF(H25_TX_CSR7_ALLf,                                  TX_CSR7r,   TX_BASE + 0x1c, 1, 0, 0,  32, 0x800,    0x00010000, HILINK_REG_VER_25BP,  "TX_CSR7"),
    HILINK_REG_DEF(H25_TX_FSM_OPERATE_MASKf,                          TX_CSR7r,   TX_BASE + 0x1c, 0, 0, 22, 10, 0x800,    0x000,      HILINK_REG_VER_25BP,  "TX_FSM_OPERATE_MASK"),
    HILINK_REG_DEF(H25_TX_FSM_OPERATORf,                              TX_CSR7r,   TX_BASE + 0x1c, 0, 0, 17, 4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FSM_OPERATOR"),
    HILINK_REG_DEF(H25_TX_FSM_DONEf,                                  TX_CSR7r,   TX_BASE + 0x1c, 0, 0, 16, 1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "TX_FSM_DONE"),
    HILINK_REG_DEF(H25_TX_FSM_CMDf,                                   TX_CSR7r,   TX_BASE + 0x1c, 0, 0, 8,  8,  0x800,    0x00,       HILINK_REG_VER_25BP,  "TX_FSM_CMD"),
    HILINK_REG_DEF(H25_TX_FSM_STATUSf,                                TX_CSR7r,   TX_BASE + 0x1c, 0, 0, 0,  2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FSM_STATUS"),
    HILINK_REG_DEF(H25_TX_CSR8_ALLf,                                  TX_CSR8r,   TX_BASE + 0x20, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR8"),
    HILINK_REG_DEF(H25_TX_FSM_STACK_ADDR1f,                           TX_CSR8r,   TX_BASE + 0x20, 0, 0, 14, 14, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "TX_FSM_STACK_ADDR1"),
    HILINK_REG_DEF(H25_TX_FSM_STACK_ADDR0f,                           TX_CSR8r,   TX_BASE + 0x20, 0, 0, 0,  14, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "TX_FSM_STACK_ADDR0"),
    HILINK_REG_DEF(H25_TX_CSR9_ALLf,                                  TX_CSR9r,   TX_BASE + 0x24, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR9"),
    HILINK_REG_DEF(H25_TX_FSM_STACK_ADDR3f,                           TX_CSR9r,   TX_BASE + 0x24, 0, 0, 14, 14, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "TX_FSM_STACK_ADDR3"),
    HILINK_REG_DEF(H25_TX_FSM_STACK_ADDR2f,                           TX_CSR9r,   TX_BASE + 0x24, 0, 0, 0,  14, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "TX_FSM_STACK_ADDR2"),
    HILINK_REG_DEF(H25_TX_CSR10_ALLf,                                 TX_CSR10r,  TX_BASE + 0x28, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR10"),
    HILINK_REG_DEF(H25_TX_FSM_VARIABLE_Af,                            TX_CSR10r,  TX_BASE + 0x28, 0, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_FSM_VARIABLE_A"),
    HILINK_REG_DEF(H25_TX_CSR11_ALLf,                                 TX_CSR11r,  TX_BASE + 0x2c, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR11"),
    HILINK_REG_DEF(H25_TX_FSM_VARIABLE_Bf,                            TX_CSR11r,  TX_BASE + 0x2c, 0, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_FSM_VARIABLE_B"),
    HILINK_REG_DEF(H25_TX_CSR12_ALLf,                                 TX_CSR12r,  TX_BASE + 0x30, 1, 0, 0,  32, 0x800,    0x00100000, HILINK_REG_VER_25BP,  "TX_CSR12"),
    HILINK_REG_DEF(H25_TX_FSM_HOLD_ENf,                               TX_CSR12r,  TX_BASE + 0x30, 0, 0, 20, 1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "TX_FSM_HOLD_EN"),
    HILINK_REG_DEF(H25_TX_FSM_STEP_DEBUGf,                            TX_CSR12r,  TX_BASE + 0x30, 0, 0, 19, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FSM_STEP_DEBUG"),
    HILINK_REG_DEF(H25_TX_FSM_CLRf,                                   TX_CSR12r,  TX_BASE + 0x30, 0, 0, 18, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FSM_CLR"),
    HILINK_REG_DEF(H25_TX_FSM_TIMER_EXPf,                             TX_CSR12r,  TX_BASE + 0x30, 0, 0, 14, 4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FSM_TIMER_EXP"),
    HILINK_REG_DEF(H25_TX_FSM_TIMER_BASEf,                            TX_CSR12r,  TX_BASE + 0x30, 0, 0, 0,  14, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "TX_FSM_TIMER_BASE"),
    HILINK_REG_DEF(H25_TX_CSR13_ALLf,                                 TX_CSR13r,  TX_BASE + 0x34, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR13"),
    HILINK_REG_DEF(H25_TX_INIT_STATUSf,                               TX_CSR13r,  TX_BASE + 0x34, 0, 0, 20, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_INIT_STATUS"),
    HILINK_REG_DEF(H25_TX_PLL1_STATUSf,                               TX_CSR13r,  TX_BASE + 0x34, 0, 0, 19, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_PLL1_STATUS"),
    HILINK_REG_DEF(H25_TX_PLL0_STATUSf,                               TX_CSR13r,  TX_BASE + 0x34, 0, 0, 18, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_PLL0_STATUS"),
    HILINK_REG_DEF(H25_TX_ALL_SLICE_INIT_REQf,                        TX_CSR13r,  TX_BASE + 0x34, 0, 0, 17, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_ALL_SLICE_INIT_REQ"),
    HILINK_REG_DEF(H25_TX_ALL_SLICE_PLL1_REQf,                        TX_CSR13r,  TX_BASE + 0x34, 0, 0, 16, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_ALL_SLICE_PLL1_REQ"),
    HILINK_REG_DEF(H25_TX_ALL_SLICE_PLL0_REQf,                        TX_CSR13r,  TX_BASE + 0x34, 0, 0, 15, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_ALL_SLICE_PLL0_REQ"),
    HILINK_REG_DEF(H25_TX_INIT_REQf,                                  TX_CSR13r,  TX_BASE + 0x34, 0, 0, 14, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_INIT_REQ"),
    HILINK_REG_DEF(H25_TX_PLL1_REQf,                                  TX_CSR13r,  TX_BASE + 0x34, 0, 0, 13, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_PLL1_REQ"),
    HILINK_REG_DEF(H25_TX_PLL0_REQf,                                  TX_CSR13r,  TX_BASE + 0x34, 0, 0, 12, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_PLL0_REQ"),
    HILINK_REG_DEF(H25_TX_FSM_INT2f,                                  TX_CSR13r,  TX_BASE + 0x34, 0, 0, 8,  4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FSM_INT2"),
    HILINK_REG_DEF(H25_TX_FSM_INT1f,                                  TX_CSR13r,  TX_BASE + 0x34, 0, 0, 4,  4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FSM_INT1"),
    HILINK_REG_DEF(H25_TX_FSM_INT0f,                                  TX_CSR13r,  TX_BASE + 0x34, 0, 0, 0,  4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FSM_INT0"),
    HILINK_REG_DEF(H25_TX_CSR14_ALLf,                                 TX_CSR14r,  TX_BASE + 0x38, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR14"),
    HILINK_REG_DEF(H25_TX_CSR15_ALLf,                                 TX_CSR15r,  TX_BASE + 0x3c, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR15"),
    HILINK_REG_DEF(H25_TX_FSM_WAIT_FLAG_CTRLf,                        TX_CSR15r,  TX_BASE + 0x3c, 0, 0, 29, 2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FSM_WAIT_FLAG_CTRL"),
    HILINK_REG_DEF(H25_TX_FSM_CLR_ENf,                                TX_CSR15r,  TX_BASE + 0x3c, 0, 0, 28, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FSM_CLR_EN"),
    HILINK_REG_DEF(H25_TX_FSM_TRX_INT_ADDRf,                          TX_CSR15r,  TX_BASE + 0x3c, 0, 0, 14, 14, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "TX_FSM_TRX_INT_ADDR"),
    HILINK_REG_DEF(H25_TX_FSM_SDPI_START_ADDRf,                       TX_CSR15r,  TX_BASE + 0x3c, 0, 0, 0,  14, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "TX_FSM_SDPI_START_ADDR"),
    HILINK_REG_DEF(H25_TX_CSR16_ALLf,                                 TX_CSR16r,  TX_BASE + 0x40, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR16"),
    HILINK_REG_DEF(H25_TX_FSM_CURR_FWf,                               TX_CSR16r,  TX_BASE + 0x40, 0, 0, 18, 6,  0x800,    0x00,       HILINK_REG_VER_25BP,  "TX_FSM_CURR_FW"),
    HILINK_REG_DEF(H25_TX_SDPI_EVENT_ACKf,                            TX_CSR16r,  TX_BASE + 0x40, 0, 0, 17, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_SDPI_EVENT_ACK"),
    HILINK_REG_DEF(H25_TX_SDPI_READYf,                                TX_CSR16r,  TX_BASE + 0x40, 0, 0, 16, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_SDPI_READY"),
    HILINK_REG_DEF(H25_TX_SDPI_EVENT_STATUSf,                         TX_CSR16r,  TX_BASE + 0x40, 0, 0, 0,  16, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "TX_SDPI_EVENT_STATUS"),
    HILINK_REG_DEF(H25_TX_CSR17_ALLf,                                 TX_CSR17r,  TX_BASE + 0x44, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR17"),
    HILINK_REG_DEF(H25_TX_SDPI_EVENT_CMD_PINf,                        TX_CSR17r,  TX_BASE + 0x44, 0, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_SDPI_EVENT_CMD_PIN"),
    HILINK_REG_DEF(H25_TX_CSR18_ALLf,                                 TX_CSR18r,  TX_BASE + 0x48, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR18"),
    HILINK_REG_DEF(H25_TX_CSR19_ALLf,                                 TX_CSR19r,  TX_BASE + 0x4c, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR19"),
    HILINK_REG_DEF(H25_TX_SDPI_EVENT_CMDf,                            TX_CSR19r,  TX_BASE + 0x4c, 0, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_SDPI_EVENT_CMD"),
    HILINK_REG_DEF(H25_TX_CSR20_ALLf,                                 TX_CSR20r,  TX_BASE + 0x50, 1, 0, 0,  32, 0x800,    0x09000000, HILINK_REG_VER_25BP,  "TX_CSR20"),
    HILINK_REG_DEF(H25_TX_SDPI_PHY_MODE_PIN_ENf,                      TX_CSR20r,  TX_BASE + 0x50, 0, 0, 29, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_SDPI_PHY_MODE_PIN_EN"),
    HILINK_REG_DEF(H25_TX_SDPI_RESET_PIN_ENf,                         TX_CSR20r,  TX_BASE + 0x50, 0, 0, 28, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_SDPI_RESET_PIN_EN"),
    HILINK_REG_DEF(H25_TX_SDPI_EVENT_PIN_ENf,                         TX_CSR20r,  TX_BASE + 0x50, 0, 0, 27, 1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "TX_SDPI_EVENT_PIN_EN"),
    HILINK_REG_DEF(H25_TX_SDPI_RESET_FSM_ENf,                         TX_CSR20r,  TX_BASE + 0x50, 0, 0, 26, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_SDPI_RESET_FSM_EN"),
    HILINK_REG_DEF(H25_TX_SDPI_EVENT_FSM_ENf,                         TX_CSR20r,  TX_BASE + 0x50, 0, 0, 18, 8,  0x800,    0x40,       HILINK_REG_VER_25BP,  "TX_SDPI_EVENT_FSM_EN"),
    HILINK_REG_DEF(H25_TX_SDPI_MODEf,                                 TX_CSR20r,  TX_BASE + 0x50, 0, 0, 14, 4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_SDPI_MODE"),
    HILINK_REG_DEF(H25_TX_SDPI_RESETf,                                TX_CSR20r,  TX_BASE + 0x50, 0, 0, 13, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_SDPI_RESET"),
    HILINK_REG_DEF(H25_TX_SDPI_EVENT_REQf,                            TX_CSR20r,  TX_BASE + 0x50, 0, 0, 12, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_SDPI_EVENT_REQ"),
    HILINK_REG_DEF(H25_TX_SDPI_MODE_STATUSf,                          TX_CSR20r,  TX_BASE + 0x50, 0, 0, 8,  4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_SDPI_MODE_STATUS"),
    HILINK_REG_DEF(H25_TX_SDPI_RESET_STATUSf,                         TX_CSR20r,  TX_BASE + 0x50, 0, 0, 7,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_SDPI_RESET_STATUS"),
    HILINK_REG_DEF(H25_TX_SDPI_EVENT_ENABLE_STATUSf,                  TX_CSR20r,  TX_BASE + 0x50, 0, 0, 6,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_SDPI_EVENT_ENABLE_STATUS"),
    HILINK_REG_DEF(H25_TX_SDPI_MODE_PINf,                             TX_CSR20r,  TX_BASE + 0x50, 0, 0, 2,  4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_SDPI_MODE_PIN"),
    HILINK_REG_DEF(H25_TX_SDPI_RESET_PINf,                            TX_CSR20r,  TX_BASE + 0x50, 0, 0, 1,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_SDPI_RESET_PIN"),
    HILINK_REG_DEF(H25_TX_SDPI_EVENT_ENABLE_PINf,                     TX_CSR20r,  TX_BASE + 0x50, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_SDPI_EVENT_ENABLE_PIN"),
    HILINK_REG_DEF(H25_TX_CSR21_ALLf,                                 TX_CSR21r,  TX_BASE + 0x54, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR21"),
    HILINK_REG_DEF(H25_TX_CURR_RATE_STATUSf,                          TX_CSR21r,  TX_BASE + 0x54, 0, 0, 16, 6,  0x800,    0x00,       HILINK_REG_VER_25BP,  "TX_CURR_RATE_STATUS"),
    HILINK_REG_DEF(H25_TX_CURR_POWER_STATUSf,                         TX_CSR21r,  TX_BASE + 0x54, 0, 0, 12, 4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_CURR_POWER_STATUS"),
    HILINK_REG_DEF(H25_TX_LOCAL_LFf,                                  TX_CSR21r,  TX_BASE + 0x54, 0, 0, 6,  6,  0x800,    0x00,       HILINK_REG_VER_25BP,  "TX_LOCAL_LF"),
    HILINK_REG_DEF(H25_TX_LOCAL_FSf,                                  TX_CSR21r,  TX_BASE + 0x54, 0, 0, 0,  6,  0x800,    0x00,       HILINK_REG_VER_25BP,  "TX_LOCAL_FS"),
    HILINK_REG_DEF(H25_TX_CSR22_ALLf,                                 TX_CSR22r,  TX_BASE + 0x58, 1, 0, 0,  32, 0x800,    0x0000007F, HILINK_REG_VER_25BP,  "TX_CSR22"),
    HILINK_REG_DEF(H25_TX_RWREG_CLK_ONLINE_ENf,                       TX_CSR22r,  TX_BASE + 0x58, 0, 0, 16, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_RWREG_CLK_ONLINE_EN"),
    HILINK_REG_DEF(H25_TX_WCLK_ENf,                                   TX_CSR22r,  TX_BASE + 0x58, 0, 0, 15, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_WCLK_EN"),
    HILINK_REG_DEF(H25_TX_WCLK_GATEf,                                 TX_CSR22r,  TX_BASE + 0x58, 0, 0, 14, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_WCLK_GATE"),
    HILINK_REG_DEF(H25_TX_PRBS_CLK_ENf,                               TX_CSR22r,  TX_BASE + 0x58, 0, 0, 13, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_PRBS_CLK_EN"),
    HILINK_REG_DEF(H25_TX_PA_CLK_ENf,                                 TX_CSR22r,  TX_BASE + 0x58, 0, 0, 12, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_PA_CLK_EN"),
    HILINK_REG_DEF(H25_TX_DETECTRX_CLK_ENf,                           TX_CSR22r,  TX_BASE + 0x58, 0, 0, 11, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_DETECTRX_CLK_EN"),
    HILINK_REG_DEF(H25_TX_FFE_MAPPING_DGf,                            TX_CSR22r,  TX_BASE + 0x58, 0, 0, 10, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FFE_MAPPING_DG"),
    HILINK_REG_DEF(H25_TX_FFE_MAPPING_CLK_ENf,                        TX_CSR22r,  TX_BASE + 0x58, 0, 0, 9,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FFE_MAPPING_CLK_EN"),
    HILINK_REG_DEF(H25_TX_FSM_CLK_ENf,                                TX_CSR22r,  TX_BASE + 0x58, 0, 0, 8,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FSM_CLK_EN"),
    HILINK_REG_DEF(H25_TX_TXO_CLK_ENf,                                TX_CSR22r,  TX_BASE + 0x58, 0, 0, 7,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_TXO_CLK_EN"),
    HILINK_REG_DEF(H25_TX_CALIB_SOFT_RSTNf,                           TX_CSR22r,  TX_BASE + 0x58, 0, 0, 6,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "TX_CALIB_SOFT_RSTN"),
    HILINK_REG_DEF(H25_TX_PRBS_SOFT_RSTNf,                            TX_CSR22r,  TX_BASE + 0x58, 0, 0, 5,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "TX_PRBS_SOFT_RSTN"),
    HILINK_REG_DEF(H25_TX_SOFT_RSTNf,                                 TX_CSR22r,  TX_BASE + 0x58, 0, 0, 4,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "TX_SOFT_RSTN"),
    HILINK_REG_DEF(H25_TX_PA_GRBX_SOFT_RSTNf,                         TX_CSR22r,  TX_BASE + 0x58, 0, 0, 3,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "TX_PA_GRBX_SOFT_RSTN"),
    HILINK_REG_DEF(H25_TX_FFE_SOFT_RSTNf,                             TX_CSR22r,  TX_BASE + 0x58, 0, 0, 2,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "TX_FFE_SOFT_RSTN"),
    HILINK_REG_DEF(H25_TX_FSM_SOFT_RSTNf,                             TX_CSR22r,  TX_BASE + 0x58, 0, 0, 1,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "TX_FSM_SOFT_RSTN"),
    HILINK_REG_DEF(H25_TX_DETECTRX_SOFT_RSTNf,                        TX_CSR22r,  TX_BASE + 0x58, 0, 0, 0,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "TX_DETECTRX_SOFT_RSTN"),
    HILINK_REG_DEF(H25_TX_CSR23_ALLf,                                 TX_CSR23r,  TX_BASE + 0x5c, 1, 0, 0,  32, 0x800,    0x00004F9E, HILINK_REG_VER_25BP,  "TX_CSR23"),
    HILINK_REG_DEF(H25_TX_ADC_CLK_DIV_RATIOf,                         TX_CSR23r,  TX_BASE + 0x5c, 0, 0, 8,  7,  0x800,    0x4F,       HILINK_REG_VER_25BP,  "TX_ADC_CLK_DIV_RATIO"),
    HILINK_REG_DEF(H25_TX_COMP_CLK_DIV_RATIOf,                        TX_CSR23r,  TX_BASE + 0x5c, 0, 0, 1,  7,  0x800,    0x4F,       HILINK_REG_VER_25BP,  "TX_COMP_CLK_DIV_RATIO"),
    HILINK_REG_DEF(H25_TX_CALIB_CLK_ENf,                              TX_CSR23r,  TX_BASE + 0x5c, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_CALIB_CLK_EN"),
    HILINK_REG_DEF(H25_TX_CSR24_ALLf,                                 TX_CSR24r,  TX_BASE + 0x60, 1, 0, 0,  32, 0x800,    0x00000019, HILINK_REG_VER_25BP,  "TX_CSR24"),
    HILINK_REG_DEF(H25_TX_IDLE_EN_POSEDGE_DLYf,                       TX_CSR24r,  TX_BASE + 0x60, 0, 0, 3,  3,  0x800,    0x3,        HILINK_REG_VER_25BP,  "TX_IDLE_EN_POSEDGE_DLY"),
    HILINK_REG_DEF(H25_TX_IDLE_EN_NEGEDGE_DLYf,                       TX_CSR24r,  TX_BASE + 0x60, 0, 0, 0,  3,  0x800,    0x1,        HILINK_REG_VER_25BP,  "TX_IDLE_EN_NEGEDGE_DLY"),
    HILINK_REG_DEF(H25_TX_CSR25_ALLf,                                 TX_CSR25r,  TX_BASE + 0x64, 1, 0, 0,  32, 0x800,    0x1C000000, HILINK_REG_VER_25BP,  "TX_CSR25"),
    HILINK_REG_DEF(H25_TX_LFDATA_ENABLE_PIN_ENf,                      TX_CSR25r,  TX_BASE + 0x64, 0, 0, 29, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_LFDATA_ENABLE_PIN_EN"),
    HILINK_REG_DEF(H25_TX_CTB_DRV_PWRDNB_CTRL_MODEf,                  TX_CSR25r,  TX_BASE + 0x64, 0, 0, 28, 1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "TX_CTB_DRV_PWRDNB_CTRL_MODE"),
    HILINK_REG_DEF(H25_TXCP_SOURCE_SEL_CTRL_MODEf,                    TX_CSR25r,  TX_BASE + 0x64, 0, 0, 27, 1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "TXCP_SOURCE_SEL_CTRL_MODE"),
    HILINK_REG_DEF(H25_TX_LFDATA_PIN_ENf,                             TX_CSR25r,  TX_BASE + 0x64, 0, 0, 26, 1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "TX_LFDATA_PIN_EN"),
    HILINK_REG_DEF(H25_TX_ELECIDLE_PIN_ENf,                           TX_CSR25r,  TX_BASE + 0x64, 0, 0, 25, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_ELECIDLE_PIN_EN"),
    HILINK_REG_DEF(H25_TX_LFDATA_ENABLEf,                             TX_CSR25r,  TX_BASE + 0x64, 0, 0, 24, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_LFDATA_ENABLE"),
    HILINK_REG_DEF(H25_TX_ELECIDLEf,                                  TX_CSR25r,  TX_BASE + 0x64, 0, 0, 16, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_ELECIDLE"),
    HILINK_REG_DEF(H25_TX_CTB_DRV_PWRDNBf,                            TX_CSR25r,  TX_BASE + 0x64, 0, 0, 15, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_CTB_DRV_PWRDNB"),
    HILINK_REG_DEF(H25_TXCP_SOURCE_SELf,                              TX_CSR25r,  TX_BASE + 0x64, 0, 0, 13, 2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXCP_SOURCE_SEL"),
    HILINK_REG_DEF(H25_TX_LFDATA_ENABLE_PIN_STf,                      TX_CSR25r,  TX_BASE + 0x64, 0, 0, 12, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_LFDATA_ENABLE_PIN_ST"),
    HILINK_REG_DEF(H25_TX_ELECIDLE_PIN_STf,                           TX_CSR25r,  TX_BASE + 0x64, 0, 0, 4,  8,  0x800,    0x00,       HILINK_REG_VER_25BP,  "TX_ELECIDLE_PIN_ST"),
    HILINK_REG_DEF(H25_TX_CTB_DRV_PWRDNB_CURR_STf,                    TX_CSR25r,  TX_BASE + 0x64, 0, 0, 3,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_CTB_DRV_PWRDNB_CURR_ST"),
    HILINK_REG_DEF(H25_TXCP_SOURCE_SEL_CURR_STf,                      TX_CSR25r,  TX_BASE + 0x64, 0, 0, 1,  2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXCP_SOURCE_SEL_CURR_ST"),
    HILINK_REG_DEF(H25_TX_TXDRV_IDLE_EN_CURR_STf,                     TX_CSR25r,  TX_BASE + 0x64, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_TXDRV_IDLE_EN_CURR_ST"),
    HILINK_REG_DEF(H25_TX_CSR26_ALLf,                                 TX_CSR26r,  TX_BASE + 0x68, 1, 0, 0,  32, 0x800,    0x007D03E8, HILINK_REG_VER_25BP,  "TX_CSR26"),
    HILINK_REG_DEF(H25_TX_DETECTRX_ENABLEf,                           TX_CSR26r,  TX_BASE + 0x68, 0, 0, 26, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_DETECTRX_ENABLE"),
    HILINK_REG_DEF(H25_TX_DETECTRX_WAIT1_TIMEf,                       TX_CSR26r,  TX_BASE + 0x68, 0, 0, 13, 13, 0x800,    0x03E8,     HILINK_REG_VER_25BP,  "TX_DETECTRX_WAIT1_TIME"),
    HILINK_REG_DEF(H25_TX_DETECTRX_WAIT2_TIMEf,                       TX_CSR26r,  TX_BASE + 0x68, 0, 0, 0,  13, 0x800,    0x03E8,     HILINK_REG_VER_25BP,  "TX_DETECTRX_WAIT2_TIME"),
    HILINK_REG_DEF(H25_TX_CSR27_ALLf,                                 TX_CSR27r,  TX_BASE + 0x6c, 1, 0, 0,  32, 0x800,    0x00258FA0, HILINK_REG_VER_25BP,  "TX_CSR27"),
    HILINK_REG_DEF(H25_TX_DETECTRX_CHARGE_TIMEf,                      TX_CSR27r,  TX_BASE + 0x6c, 0, 0, 13, 11, 0x800,    0x12C,      HILINK_REG_VER_25BP,  "TX_DETECTRX_CHARGE_TIME"),
    HILINK_REG_DEF(H25_TX_DETECTRX_DISCHARGE_TIMEf,                   TX_CSR27r,  TX_BASE + 0x6c, 0, 0, 2,  11, 0x800,    0x3E8,      HILINK_REG_VER_25BP,  "TX_DETECTRX_DISCHARGE_TIME"),
    HILINK_REG_DEF(H25_TX_DETECTRX_READYf,                            TX_CSR27r,  TX_BASE + 0x6c, 0, 0, 1,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_DETECTRX_READY"),
    HILINK_REG_DEF(H25_TX_DETECTRX_RESULTf,                           TX_CSR27r,  TX_BASE + 0x6c, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_DETECTRX_RESULT"),
    HILINK_REG_DEF(H25_TX_CSR28_ALLf,                                 TX_CSR28r,  TX_BASE + 0x70, 1, 0, 0,  32, 0x800,    0x00E00040, HILINK_REG_VER_25BP,  "TX_CSR28"),
    HILINK_REG_DEF(H25_TX_DEEMPHf,                                    TX_CSR28r,  TX_BASE + 0x70, 0, 0, 13, 18, 0x800,    0x00700,    HILINK_REG_VER_25BP,  "TX_DEEMPH"),
    HILINK_REG_DEF(H25_TX_MARGINf,                                    TX_CSR28r,  TX_BASE + 0x70, 0, 0, 9,  4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_MARGIN"),
    HILINK_REG_DEF(H25_TX_TERMINATION_CTRLf,                          TX_CSR28r,  TX_BASE + 0x70, 0, 0, 8,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_TERMINATION_CTRL "),
    HILINK_REG_DEF(H25_TX_FFE_MODEf,                                  TX_CSR28r,  TX_BASE + 0x70, 0, 0, 6,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "TX_FFE_MODE"),
    HILINK_REG_DEF(H25_TX_FFE_ENABLE_NEG_DLYf,                        TX_CSR28r,  TX_BASE + 0x70, 0, 0, 4,  2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FFE_ENABLE_NEG_DLY"),
    HILINK_REG_DEF(H25_TX_FFE_ENABLEf,                                TX_CSR28r,  TX_BASE + 0x70, 0, 0, 3,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FFE_ENABLE"),
    HILINK_REG_DEF(H25_TX_FFE_ENABLE_PIN_ENf,                         TX_CSR28r,  TX_BASE + 0x70, 0, 0, 2,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FFE_ENABLE_PIN_EN"),
    HILINK_REG_DEF(H25_TX_FFE_ENABLE_PIN_STf,                         TX_CSR28r,  TX_BASE + 0x70, 0, 0, 1,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FFE_ENABLE_PIN_ST"),
    HILINK_REG_DEF(H25_TX_FFE_ENABLE_CURR_STf,                        TX_CSR28r,  TX_BASE + 0x70, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FFE_ENABLE_CURR_ST"),
    HILINK_REG_DEF(H25_TX_CSR29_ALLf,                                 TX_CSR29r,  TX_BASE + 0x74, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR29"),
    HILINK_REG_DEF(H25_TXDRV_PRE1TAP_PWRDNB_CURR_STf,                 TX_CSR29r,  TX_BASE + 0x74, 0, 0, 21, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXDRV_PRE1TAP_PWRDNB_CURR_ST"),
    HILINK_REG_DEF(H25_TXDRV_POST1TAP_PWRDNB_CURR_STf,                TX_CSR29r,  TX_BASE + 0x74, 0, 0, 20, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXDRV_POST1TAP_PWRDNB_CURR_ST"),
    HILINK_REG_DEF(H25_TXDRV_POST1XTAP_PWRDNB_CURR_STf,               TX_CSR29r,  TX_BASE + 0x74, 0, 0, 19, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXDRV_POST1XTAP_PWRDNB_CURR_ST"),
    HILINK_REG_DEF(H25_TXDRV_PRE1_SEL_CURR_STf,                       TX_CSR29r,  TX_BASE + 0x74, 0, 0, 12, 7,  0x800,    0x00,       HILINK_REG_VER_25BP,  "TXDRV_PRE1_SEL_CURR_ST"),
    HILINK_REG_DEF(H25_TXDRV_POST1_SEL_CURR_STf,                      TX_CSR29r,  TX_BASE + 0x74, 0, 0, 6,  6,  0x800,    0x00,       HILINK_REG_VER_25BP,  "TXDRV_POST1_SEL_CURR_ST"),
    HILINK_REG_DEF(H25_TXDRV_POST1X_SEL_CURR_STf,                     TX_CSR29r,  TX_BASE + 0x74, 0, 0, 0,  6,  0x800,    0x00,       HILINK_REG_VER_25BP,  "TXDRV_POST1X_SEL_CURR_ST"),
    HILINK_REG_DEF(H25_TX_CSR30_ALLf,                                 TX_CSR30r,  TX_BASE + 0x78, 1, 0, 0,  32, 0x800,    0x0FFFFFFF, HILINK_REG_VER_25BP,  "TX_CSR30"),
    HILINK_REG_DEF(H25_TXDRV_DN_SCB_CURR_STf,                         TX_CSR30r,  TX_BASE + 0x78, 0, 0, 0,  28, 0x800,    0xFFFFFFF,  HILINK_REG_VER_25BP,  "TXDRV_DN_SCB_CURR_ST"),
    HILINK_REG_DEF(H25_TX_CSR31_ALLf,                                 TX_CSR31r,  TX_BASE + 0x7c, 1, 0, 0,  32, 0x800,    0x00000820, HILINK_REG_VER_25BP,  "TX_CSR31"),
    HILINK_REG_DEF(H25_TX_DATA_VALID_PIN_ENf,                         TX_CSR31r,  TX_BASE + 0x7c, 0, 0, 20, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_DATA_VALID_PIN_EN"),
    HILINK_REG_DEF(H25_TX_POLARITY_ENf,                               TX_CSR31r,  TX_BASE + 0x7c, 0, 0, 19, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_POLARITY_EN"),
    HILINK_REG_DEF(H25_TX_TX2RX_PARLPBK_ENf,                          TX_CSR31r,  TX_BASE + 0x7c, 0, 0, 18, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_TX2RX_PARLPBK_EN"),
    HILINK_REG_DEF(H25_TX_RX2TX_PARLPBK_ENf,                          TX_CSR31r,  TX_BASE + 0x7c, 0, 0, 17, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_RX2TX_PARLPBK_EN"),
    HILINK_REG_DEF(H25_TXCP_CLKSLIP_SELf,                             TX_CSR31r,  TX_BASE + 0x7c, 0, 0, 15, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXCP_CLKSLIP_SEL"),
    HILINK_REG_DEF(H25_TX_PA_TEST_ENf,                                TX_CSR31r,  TX_BASE + 0x7c, 0, 0, 13, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_PA_TEST_EN"),
    HILINK_REG_DEF(H25_TX_PA_LOCK_SUCCESSf,                           TX_CSR31r,  TX_BASE + 0x7c, 0, 0, 12, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_PA_LOCK_SUCCESS"),
    HILINK_REG_DEF(H25_TX_PA_COMPARE_COUNT_THf,                       TX_CSR31r,  TX_BASE + 0x7c, 0, 0, 8,  4,  0x800,    0x8,        HILINK_REG_VER_25BP,  "TX_PA_COMPARE_COUNT_TH"),
    HILINK_REG_DEF(H25_TX_PA_STARTf,                                  TX_CSR31r,  TX_BASE + 0x7c, 0, 0, 7,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_PA_START"),
    HILINK_REG_DEF(H25_TX_PA_WAIT_TIMEf,                              TX_CSR31r,  TX_BASE + 0x7c, 0, 0, 5,  2,  0x800,    0x1,        HILINK_REG_VER_25BP,  "TX_PA_WAIT_TIME"),
    HILINK_REG_DEF(H25_TX_PA_ADJ_TIMESf,                              TX_CSR31r,  TX_BASE + 0x7c, 0, 0, 0,  5,  0x800,    0x00,       HILINK_REG_VER_25BP,  "TX_PA_ADJ_TIMES"),
    HILINK_REG_DEF(H25_TX_CSR32_ALLf,                                 TX_CSR32r,  TX_BASE + 0x80, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR32"),
    HILINK_REG_DEF(H25_TX_PRBS_WIDTH_SELf,                            TX_CSR32r,  TX_BASE + 0x80, 0, 0, 18, 2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_PRBS_WIDTH_SEL"),
    HILINK_REG_DEF(H25_TX_PRBS_ENf,                                   TX_CSR32r,  TX_BASE + 0x80, 0, 0, 17, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_PRBS_EN"),
    HILINK_REG_DEF(H25_TX_PRBS_PATT_SELf,                             TX_CSR32r,  TX_BASE + 0x80, 0, 0, 12, 5,  0x800,    0x00,       HILINK_REG_VER_25BP,  "TX_PRBS_PATT_SEL"),
    HILINK_REG_DEF(H25_TX_PRBS_ERR_INJ_ENf,                           TX_CSR32r,  TX_BASE + 0x80, 0, 0, 11, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_PRBS_ERR_INJ_EN"),
    HILINK_REG_DEF(H25_TX_PRBS_ERR_INJ_ONCEf,                         TX_CSR32r,  TX_BASE + 0x80, 0, 0, 10, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_PRBS_ERR_INJ_ONCE"),
    HILINK_REG_DEF(H25_TX_PRBS_ERR_INJ_POSITIONf,                     TX_CSR32r,  TX_BASE + 0x80, 0, 0, 4,  6,  0x800,    0x00,       HILINK_REG_VER_25BP,  "TX_PRBS_ERR_INJ_POSITION"),
    HILINK_REG_DEF(H25_TX_PRBS_ERR_INJ_INTVLf,                        TX_CSR32r,  TX_BASE + 0x80, 0, 0, 0,  4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_PRBS_ERR_INJ_INTVL"),
    HILINK_REG_DEF(H25_TX_CSR33_ALLf,                                 TX_CSR33r,  TX_BASE + 0x84, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR33"),
    HILINK_REG_DEF(H25_TX_PRBS_CUST_PATT_0f,                          TX_CSR33r,  TX_BASE + 0x84, 0, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_PRBS_CUST_PATT_0"),
    HILINK_REG_DEF(H25_TX_CSR34_ALLf,                                 TX_CSR34r,  TX_BASE + 0x88, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR34"),
    HILINK_REG_DEF(H25_TX_PRBS_CUST_PATT_1f,                          TX_CSR34r,  TX_BASE + 0x88, 0, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_PRBS_CUST_PATT_1"),
    HILINK_REG_DEF(H25_TX_CSR35_ALLf,                                 TX_CSR35r,  TX_BASE + 0x8c, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR35"),
    HILINK_REG_DEF(H25_TX_PRBS_CUST_PATT_2f,                          TX_CSR35r,  TX_BASE + 0x8c, 0, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_PRBS_CUST_PATT_2"),
    HILINK_REG_DEF(H25_TX_CSR36_ALLf,                                 TX_CSR36r,  TX_BASE + 0x90, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR36"),
    HILINK_REG_DEF(H25_TX_PRBS_CUST_PATT_3f,                          TX_CSR36r,  TX_BASE + 0x90, 0, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_PRBS_CUST_PATT_3"),
    HILINK_REG_DEF(H25_TX_CSR37_ALLf,                                 TX_CSR37r,  TX_BASE + 0x94, 1, 0, 0,  32, 0x800,    0x04207F00, HILINK_REG_VER_25BP,  "TX_CSR37"),
    HILINK_REG_DEF(H25_DDS_CALIB_TRIGGER_SELf,                        TX_CSR37r,  TX_BASE + 0x94, 0, 0, 30, 2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_CALIB_TRIGGER_SEL"),
    HILINK_REG_DEF(H25_DDS_GCALIB_CODE_FORMATf,                       TX_CSR37r,  TX_BASE + 0x94, 0, 0, 29, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_GCALIB_CODE_FORMAT"),
    HILINK_REG_DEF(H25_DDS_GCALIB_DIRECTIONf,                         TX_CSR37r,  TX_BASE + 0x94, 0, 0, 28, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_GCALIB_DIRECTION"),
    HILINK_REG_DEF(H25_DDS_GCALIB_TRANS_MAXf,                         TX_CSR37r,  TX_BASE + 0x94, 0, 0, 24, 4,  0x800,    0x4,        HILINK_REG_VER_25BP,  "DDS_GCALIB_TRANS_MAX"),
    HILINK_REG_DEF(H25_DDS_GCALIB_INIT_CTRL_CODEf,                    TX_CSR37r,  TX_BASE + 0x94, 0, 0, 16, 8,  0x800,    0x20,       HILINK_REG_VER_25BP,  "DDS_GCALIB_INIT_CTRL_CODE"),
    HILINK_REG_DEF(H25_DDS_GCALIB_CTRL_CODE_MAXf,                     TX_CSR37r,  TX_BASE + 0x94, 0, 0, 8,  8,  0x800,    0x7F,       HILINK_REG_VER_25BP,  "DDS_GCALIB_CTRL_CODE_MAX"),
    HILINK_REG_DEF(H25_DDS_GCALIB_CTRL_CODE_MINf,                     TX_CSR37r,  TX_BASE + 0x94, 0, 0, 0,  8,  0x800,    0x00,       HILINK_REG_VER_25BP,  "DDS_GCALIB_CTRL_CODE_MIN"),
    HILINK_REG_DEF(H25_TX_CSR38_ALLf,                                 TX_CSR38r,  TX_BASE + 0x98, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR38"),
    HILINK_REG_DEF(H25_DDS_GCALIB_CLRf,                               TX_CSR38r,  TX_BASE + 0x98, 0, 0, 23, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_GCALIB_CLR"),
    HILINK_REG_DEF(H25_DDS_GCALIB_TRANS_CNTf,                         TX_CSR38r,  TX_BASE + 0x98, 0, 0, 19, 4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_GCALIB_TRANS_CNT"),
    HILINK_REG_DEF(H25_DDS_GCALIB_DONEf,                              TX_CSR38r,  TX_BASE + 0x98, 0, 0, 18, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_GCALIB_DONE"),
    HILINK_REG_DEF(H25_DDS_CALIB_STARTf,                              TX_CSR38r,  TX_BASE + 0x98, 0, 0, 17, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_CALIB_START"),
    HILINK_REG_DEF(H25_DDS_CTRL_CODE_GET_TYPEf,                       TX_CSR38r,  TX_BASE + 0x98, 0, 0, 13, 3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_CTRL_CODE_GET_TYPE"),
    HILINK_REG_DEF(H25_DDS_DECIMATION_READYf,                         TX_CSR38r,  TX_BASE + 0x98, 0, 0, 12, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_DECIMATION_READY"),
    HILINK_REG_DEF(H25_DDS_DECIMATION_DATAf,                          TX_CSR38r,  TX_BASE + 0x98, 0, 0, 0,  12, 0x800,    0x000,      HILINK_REG_VER_25BP,  "DDS_DECIMATION_DATA"),
    HILINK_REG_DEF(H25_TX_CSR39_ALLf,                                 TX_CSR39r,  TX_BASE + 0x9c, 1, 0, 0,  32, 0x800,    0x00000200, HILINK_REG_VER_25BP,  "TX_CSR39"),
    HILINK_REG_DEF(H25_DDS_ADC_COMPARE_STATUSf,                       TX_CSR39r,  TX_BASE + 0x9c, 0, 0, 21, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_ADC_COMPARE_STATUS"),
    HILINK_REG_DEF(H25_DDS_ADC_COMPSTATUS_DEADBAND_Pf,                TX_CSR39r,  TX_BASE + 0x9c, 0, 0, 20, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_ADC_COMPSTATUS_DEADBAND_P"),
    HILINK_REG_DEF(H25_DDS_ADC_COMPSTATUS_DEADBAND_Mf,                TX_CSR39r,  TX_BASE + 0x9c, 0, 0, 19, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_ADC_COMPSTATUS_DEADBAND_M"),
    HILINK_REG_DEF(H25_DDS_ADC_CONVERSION_MODEf,                      TX_CSR39r,  TX_BASE + 0x9c, 0, 0, 18, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_ADC_CONVERSION_MODE"),
    HILINK_REG_DEF(H25_DDS_ADC_DEADBAND_SELf,                         TX_CSR39r,  TX_BASE + 0x9c, 0, 0, 16, 2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_ADC_DEADBAND_SEL"),
    HILINK_REG_DEF(H25_DDS_ADC_FILTER_ORDERf,                         TX_CSR39r,  TX_BASE + 0x9c, 0, 0, 15, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_ADC_FILTER_ORDER"),
    HILINK_REG_DEF(H25_DDS_DECIMATION_FACTOR_SELf,                    TX_CSR39r,  TX_BASE + 0x9c, 0, 0, 13, 2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_DECIMATION_FACTOR_SEL"),
    HILINK_REG_DEF(H25_DDS_ADC_REFERENCE_VALUEf,                      TX_CSR39r,  TX_BASE + 0x9c, 0, 0, 1,  12, 0x800,    0x100,      HILINK_REG_VER_25BP,  "DDS_ADC_REFERENCE_VALUE"),
    HILINK_REG_DEF(H25_DDS_ADC_START_MEASUREMENTf,                    TX_CSR39r,  TX_BASE + 0x9c, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_ADC_START_MEASUREMENT"),
    HILINK_REG_DEF(H25_TX_CSR40_ALLf,                                 TX_CSR40r,  TX_BASE + 0xa0, 1, 0, 0,  32, 0x800,    0x00640000, HILINK_REG_VER_25BP,  "TX_CSR40"),
    HILINK_REG_DEF(H25_DDS_TIMER_EXPf,                                TX_CSR40r,  TX_BASE + 0xa0, 0, 0, 30, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_TIMER_EXP"),
    HILINK_REG_DEF(H25_DDS_TIMER_BASEf,                               TX_CSR40r,  TX_BASE + 0xa0, 0, 0, 16, 14, 0x800,    0x0064,     HILINK_REG_VER_25BP,  "DDS_TIMER_BASE"),
    HILINK_REG_DEF(H25_DDS_TIMER_STARTf,                              TX_CSR40r,  TX_BASE + 0xa0, 0, 0, 1,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_TIMER_START"),
    HILINK_REG_DEF(H25_DDS_TIMER_CLRf,                                TX_CSR40r,  TX_BASE + 0xa0, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_TIMER_CLR"),
    HILINK_REG_DEF(H25_TX_CSR41_ALLf,                                 TX_CSR41r,  TX_BASE + 0xa4, 1, 0, 0,  32, 0x800,    0x00200050, HILINK_REG_VER_25BP,  "TX_CSR41"),
    HILINK_REG_DEF(H25_DDS_RXSUMMER_OFST_CALIBf,                      TX_CSR41r,  TX_BASE + 0xa4, 0, 0, 23, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_RXSUMMER_OFST_CALIB"),
    HILINK_REG_DEF(H25_DDS_RX_CALIB_PWM_HSDECT_WINDOWf,               TX_CSR41r,  TX_BASE + 0xa4, 0, 0, 21, 2,  0x800,    0x1,        HILINK_REG_VER_25BP,  "DDS_RX_CALIB_PWM_HSDECT_WINDOW"),
    HILINK_REG_DEF(H25_DDS_RX_CALIB_PWM_HSDECT_SELf,                  TX_CSR41r,  TX_BASE + 0xa4, 0, 0, 20, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_RX_CALIB_PWM_HSDECT_SEL"),
    HILINK_REG_DEF(H25_DDS_RX1_CALIB_PWM_HSDECT_DETE_STARTf,          TX_CSR41r,  TX_BASE + 0xa4, 0, 0, 19, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_RX1_CALIB_PWM_HSDECT_DETE_START"),
    HILINK_REG_DEF(H25_DDS_RX0_CALIB_PWM_HSDECT_DETE_STARTf,          TX_CSR41r,  TX_BASE + 0xa4, 0, 0, 18, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_RX0_CALIB_PWM_HSDECT_DETE_START"),
    HILINK_REG_DEF(H25_DDS_COMPARE_OUTf,                              TX_CSR41r,  TX_BASE + 0xa4, 0, 0, 17, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_COMPARE_OUT"),
    HILINK_REG_DEF(H25_DDS_RD_REFRESHf,                               TX_CSR41r,  TX_BASE + 0xa4, 0, 0, 16, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_RD_REFRESH"),
    HILINK_REG_DEF(H25_DDS_ADC_TIMER_CLRf,                            TX_CSR41r,  TX_BASE + 0xa4, 0, 0, 15, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_ADC_TIMER_CLR"),
    HILINK_REG_DEF(H25_DDS_ADC_TIMER_EXPf,                            TX_CSR41r,  TX_BASE + 0xa4, 0, 0, 14, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_ADC_TIMER_EXP"),
    HILINK_REG_DEF(H25_DDS_ADC_TIMER_BASEf,                           TX_CSR41r,  TX_BASE + 0xa4, 0, 0, 0,  14, 0x800,    0x0050,     HILINK_REG_VER_25BP,  "DDS_ADC_TIMER_BASE"),
    HILINK_REG_DEF(H25_TX_CSR42_ALLf,                                 TX_CSR42r,  TX_BASE + 0xa8, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR42"),
    HILINK_REG_DEF(H25_TXDRV_DN_OC_CURR_STf,                          TX_CSR42r,  TX_BASE + 0xa8, 0, 0, 0,  28, 0x800,    0x0000000,  HILINK_REG_VER_25BP,  "TXDRV_DN_OC_CURR_ST"),
    HILINK_REG_DEF(H25_TX_CSR43_ALLf,                                 TX_CSR43r,  TX_BASE + 0xac, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR43"),
    HILINK_REG_DEF(H25_TX_MARGIN_ERR_INTf,                            TX_CSR43r,  TX_BASE + 0xac, 0, 0, 10, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_MARGIN_ERR_INT"),
    HILINK_REG_DEF(H25_TX_FFE_C_MIN1_ERR_INTf,                        TX_CSR43r,  TX_BASE + 0xac, 0, 0, 9,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FFE_C_MIN1_ERR_INT"),
    HILINK_REG_DEF(H25_TX_FFE_C_PLUS1_ERR_INTf,                       TX_CSR43r,  TX_BASE + 0xac, 0, 0, 8,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FFE_C_PLUS1_ERR_INT"),
    HILINK_REG_DEF(H25_TX_FFE_C_0_ERR_INTf,                           TX_CSR43r,  TX_BASE + 0xac, 0, 0, 7,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FFE_C_0_ERR_INT"),
    HILINK_REG_DEF(H25_TX_FSM_POINT_ERROR_INTf,                       TX_CSR43r,  TX_BASE + 0xac, 0, 0, 6,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FSM_POINT_ERROR_INT"),
    HILINK_REG_DEF(H25_TX_FSM_CMD_ERROR_INTf,                         TX_CSR43r,  TX_BASE + 0xac, 0, 0, 5,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FSM_CMD_ERROR_INT"),
    HILINK_REG_DEF(H25_TX_FSM_APB_SLVERR_INTf,                        TX_CSR43r,  TX_BASE + 0xac, 0, 0, 4,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FSM_APB_SLVERR_INT"),
    HILINK_REG_DEF(H25_TX_FSM_WAIT_OUT_FLAG_INTf,                     TX_CSR43r,  TX_BASE + 0xac, 0, 0, 3,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FSM_WAIT_OUT_FLAG_INT"),
    HILINK_REG_DEF(H25_TX_SDPI_ERROR_INTf,                            TX_CSR43r,  TX_BASE + 0xac, 0, 0, 2,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_SDPI_ERROR_INT"),
    HILINK_REG_DEF(H25_DDS_CALIB_GCAL_INTf,                           TX_CSR43r,  TX_BASE + 0xac, 0, 0, 1,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_CALIB_GCAL_INT"),
    HILINK_REG_DEF(H25_TX_SOFT_INTf,                                  TX_CSR43r,  TX_BASE + 0xac, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_SOFT_INT"),
    HILINK_REG_DEF(H25_TX_CSR44_ALLf,                                 TX_CSR44r,  TX_BASE + 0xb0, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR44"),
    HILINK_REG_DEF(H25_TX_MARGIN_ERR_INT_SOURCEf,                     TX_CSR44r,  TX_BASE + 0xb0, 0, 0, 10, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_MARGIN_ERR_INT_SOURCE"),
    HILINK_REG_DEF(H25_TX_FFE_C_MIN1_ERR_INT_SOURCEf,                 TX_CSR44r,  TX_BASE + 0xb0, 0, 0, 9,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FFE_C_MIN1_ERR_INT_SOURCE"),
    HILINK_REG_DEF(H25_TX_FFE_C_PLUS1_ERR_INT_SOURCEf,                TX_CSR44r,  TX_BASE + 0xb0, 0, 0, 8,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FFE_C_PLUS1_ERR_INT_SOURCE"),
    HILINK_REG_DEF(H25_TX_FFE_C_0_ERR_INT_SOURCEf,                    TX_CSR44r,  TX_BASE + 0xb0, 0, 0, 7,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FFE_C_0_ERR_INT_SOURCE"),
    HILINK_REG_DEF(H25_TX_FSM_POINT_ERROR_INT_SOURCEf,                TX_CSR44r,  TX_BASE + 0xb0, 0, 0, 6,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FSM_POINT_ERROR_INT_SOURCE"),
    HILINK_REG_DEF(H25_TX_FSM_CMD_ERROR_INT_SOURCEf,                  TX_CSR44r,  TX_BASE + 0xb0, 0, 0, 5,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FSM_CMD_ERROR_INT_SOURCE"),
    HILINK_REG_DEF(H25_TX_FSM_APB_SLVERR_INT_SOURCEf,                 TX_CSR44r,  TX_BASE + 0xb0, 0, 0, 4,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FSM_APB_SLVERR_INT_SOURCE"),
    HILINK_REG_DEF(H25_TX_FSM_WAIT_OUT_FLAG_INT_SOURCEf,              TX_CSR44r,  TX_BASE + 0xb0, 0, 0, 3,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_FSM_WAIT_OUT_FLAG_INT_SOURCE"),
    HILINK_REG_DEF(H25_TX_SDPI_ERROR_INT_SOURCEf,                     TX_CSR44r,  TX_BASE + 0xb0, 0, 0, 2,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_SDPI_ERROR_INT_SOURCE"),
    HILINK_REG_DEF(H25_DDS_CALIB_GCAL_INT_SOURCEf,                    TX_CSR44r,  TX_BASE + 0xb0, 0, 0, 1,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_CALIB_GCAL_INT_SOURCE"),
    HILINK_REG_DEF(H25_TX_SOFT_INT_SOURCEf,                           TX_CSR44r,  TX_BASE + 0xb0, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_SOFT_INT_SOURCE"),
    HILINK_REG_DEF(H25_TX_CSR45_ALLf,                                 TX_CSR45r,  TX_BASE + 0xb4, 1, 0, 0,  32, 0x800,    0x000007FF, HILINK_REG_VER_25BP,  "TX_CSR45"),
    HILINK_REG_DEF(H25_DDS_DTB_OUT_SELf,                              TX_CSR45r,  TX_BASE + 0xb4, 0, 0, 15, 3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_DTB_OUT_SEL"),
    HILINK_REG_DEF(H25_TX_DTB_OUT_SELf,                               TX_CSR45r,  TX_BASE + 0xb4, 0, 0, 11, 4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_DTB_OUT_SEL"),
    HILINK_REG_DEF(H25_TX_MARGIN_ERR_INT_MASKf,                       TX_CSR45r,  TX_BASE + 0xb4, 0, 0, 10, 1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "TX_MARGIN_ERR_INT_MASK"),
    HILINK_REG_DEF(H25_TX_FFE_C_MIN1_ERR_INT_MASKf,                   TX_CSR45r,  TX_BASE + 0xb4, 0, 0, 9,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "TX_FFE_C_MIN1_ERR_INT_MASK"),
    HILINK_REG_DEF(H25_TX_FFE_C_PLUS1_ERR_INT_MASKf,                  TX_CSR45r,  TX_BASE + 0xb4, 0, 0, 8,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "TX_FFE_C_PLUS1_ERR_INT_MASK"),
    HILINK_REG_DEF(H25_TX_FFE_C_0_ERR_INT_MASKf,                      TX_CSR45r,  TX_BASE + 0xb4, 0, 0, 7,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "TX_FFE_C_0_ERR_INT_MASK"),
    HILINK_REG_DEF(H25_TX_FSM_POINT_ERROR_INT_MASKf,                  TX_CSR45r,  TX_BASE + 0xb4, 0, 0, 6,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "TX_FSM_POINT_ERROR_INT_MASK"),
    HILINK_REG_DEF(H25_TX_FSM_CMD_ERROR_INT_MASKf,                    TX_CSR45r,  TX_BASE + 0xb4, 0, 0, 5,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "TX_FSM_CMD_ERROR_INT_MASK"),
    HILINK_REG_DEF(H25_TX_FSM_APB_SLVERR_INT_MASKf,                   TX_CSR45r,  TX_BASE + 0xb4, 0, 0, 4,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "TX_FSM_APB_SLVERR_INT_MASK"),
    HILINK_REG_DEF(H25_TX_FSM_WAIT_OUT_FLAG_INT_MASKf,                TX_CSR45r,  TX_BASE + 0xb4, 0, 0, 3,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "TX_FSM_WAIT_OUT_FLAG_INT_MASK"),
    HILINK_REG_DEF(H25_TX_SDPI_ERROR_INT_MASKf,                       TX_CSR45r,  TX_BASE + 0xb4, 0, 0, 2,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "TX_SDPI_ERROR_INT_MASK"),
    HILINK_REG_DEF(H25_DDS_CALIB_GCAL_INT_MASKf,                      TX_CSR45r,  TX_BASE + 0xb4, 0, 0, 1,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "DDS_CALIB_GCAL_INT_MASK"),
    HILINK_REG_DEF(H25_TX_SOFT_INT_MASKf,                             TX_CSR45r,  TX_BASE + 0xb4, 0, 0, 0,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "TX_SOFT_INT_MASK"),
    HILINK_REG_DEF(H25_TX_CSR46_ALLf,                                 TX_CSR46r,  TX_BASE + 0xb8, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR46"),
    HILINK_REG_DEF(H25_TX_BSEf,                                       TX_CSR46r,  TX_BASE + 0xb8, 0, 0, 12, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_BSE"),
    HILINK_REG_DEF(H25_TX_SPARE_OUTf,                                 TX_CSR46r,  TX_BASE + 0xb8, 0, 0, 10, 2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_SPARE_OUT"),
    HILINK_REG_DEF(H25_TX_SPARE_INf,                                  TX_CSR46r,  TX_BASE + 0xb8, 0, 0, 8,  2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_SPARE_IN"),
    HILINK_REG_DEF(H25_TX_SPAREf,                                     TX_CSR46r,  TX_BASE + 0xb8, 0, 0, 0,  8,  0x800,    0x00,       HILINK_REG_VER_25BP,  "TX_SPARE"),
    HILINK_REG_DEF(H25_TX_CSR47_ALLf,                                 TX_CSR47r,  TX_BASE + 0xbc, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR47"),
    HILINK_REG_DEF(H25_TX_DIG_SPARE0f,                                TX_CSR47r,  TX_BASE + 0xbc, 0, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_DIG_SPARE0"),
    HILINK_REG_DEF(H25_TX_CSR48_ALLf,                                 TX_CSR48r,  TX_BASE + 0xc0, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR48"),
    HILINK_REG_DEF(H25_TX_DIG_SPARE1f,                                TX_CSR48r,  TX_BASE + 0xc0, 0, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_DIG_SPARE1"),
    HILINK_REG_DEF(H25_TX_CSR49_ALLf,                                 TX_CSR49r,  TX_BASE + 0xc4, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR49"),
    HILINK_REG_DEF(H25_TX_CSR50_ALLf,                                 TX_CSR50r,  TX_BASE + 0xc8, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR50"),
    HILINK_REG_DEF(H25_DDS_BIASRCV_ICC_TESTMODEf,                     TX_CSR50r,  TX_BASE + 0xc8, 0, 0, 28, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_BIASRCV_ICC_TESTMODE"),
    HILINK_REG_DEF(H25_DDS_BIASRCV_ICV_TESTMODEf,                     TX_CSR50r,  TX_BASE + 0xc8, 0, 0, 27, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_BIASRCV_ICV_TESTMODE"),
    HILINK_REG_DEF(H25_TXDRV_MAINTAP_PWRDNBf,                         TX_CSR50r,  TX_BASE + 0xc8, 0, 0, 23, 4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXDRV_MAINTAP_PWRDNB"),
    HILINK_REG_DEF(H25_TXDP_P2S_PWRDNBf,                              TX_CSR50r,  TX_BASE + 0xc8, 0, 0, 22, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXDP_P2S_PWRDNB"),
    HILINK_REG_DEF(H25_TXCP_CKTREE_PWRDNBf,                           TX_CSR50r,  TX_BASE + 0xc8, 0, 0, 21, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXCP_CKTREE_PWRDNB"),
    HILINK_REG_DEF(H25_TXCP_QDIV_PWRDNBf,                             TX_CSR50r,  TX_BASE + 0xc8, 0, 0, 20, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXCP_QDIV_PWRDNB"),
    HILINK_REG_DEF(H25_TXCP_PDIV_HALF_PWRDNBf,                        TX_CSR50r,  TX_BASE + 0xc8, 0, 0, 19, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXCP_PDIV_HALF_PWRDNB"),
    HILINK_REG_DEF(H25_TXCP_PDIV_PWRDNBf,                             TX_CSR50r,  TX_BASE + 0xc8, 0, 0, 18, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXCP_PDIV_PWRDNB"),
    HILINK_REG_DEF(H25_TXDRVLDO_PWRDNBf,                              TX_CSR50r,  TX_BASE + 0xc8, 0, 0, 17, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXDRVLDO_PWRDNB"),
    HILINK_REG_DEF(H25_TXDRVLDO_PGATE_PWRDNBf,                        TX_CSR50r,  TX_BASE + 0xc8, 0, 0, 16, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXDRVLDO_PGATE_PWRDNB"),
    HILINK_REG_DEF(H25_TXDRVLDO_BLEED_ENf,                            TX_CSR50r,  TX_BASE + 0xc8, 0, 0, 15, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXDRVLDO_BLEED_EN"),
    HILINK_REG_DEF(H25_TXDRV_LVCCPGATE_PWRDNBf,                       TX_CSR50r,  TX_BASE + 0xc8, 0, 0, 14, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXDRV_LVCCPGATE_PWRDNB"),
    HILINK_REG_DEF(H25_TXCP_LVCCPGATE_PWRDNBf,                        TX_CSR50r,  TX_BASE + 0xc8, 0, 0, 13, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXCP_LVCCPGATE_PWRDNB"),
    HILINK_REG_DEF(H25_DSCP_HSCLK1RCV_1STAGE_PWRDNBf,                 TX_CSR50r,  TX_BASE + 0xc8, 0, 0, 12, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DSCP_HSCLK1RCV_1STAGE_PWRDNB"),
    HILINK_REG_DEF(H25_DSCP_HSCLK1RCV_2NDSTAGE_PWRDNBf,               TX_CSR50r,  TX_BASE + 0xc8, 0, 0, 11, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DSCP_HSCLK1RCV_2NDSTAGE_PWRDNB"),
    HILINK_REG_DEF(H25_DSCP_HSCLK0RCV_1STAGE_PWRDNBf,                 TX_CSR50r,  TX_BASE + 0xc8, 0, 0, 10, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DSCP_HSCLK0RCV_1STAGE_PWRDNB"),
    HILINK_REG_DEF(H25_DSCP_HSCLK0RCV_2NDSTAGE_PWRDNBf,               TX_CSR50r,  TX_BASE + 0xc8, 0, 0, 9,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DSCP_HSCLK0RCV_2NDSTAGE_PWRDNB"),
    HILINK_REG_DEF(H25_TXCLKLDO_PWRDNBf,                              TX_CSR50r,  TX_BASE + 0xc8, 0, 0, 8,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXCLKLDO_PWRDNB"),
    HILINK_REG_DEF(H25_TXCLKLDO_PGATE_PWRDNBf,                        TX_CSR50r,  TX_BASE + 0xc8, 0, 0, 7,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXCLKLDO_PGATE_PWRDNB"),
    HILINK_REG_DEF(H25_TXCLKLDO_BLEED_ENf,                            TX_CSR50r,  TX_BASE + 0xc8, 0, 0, 6,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXCLKLDO_BLEED_EN"),
    HILINK_REG_DEF(H25_DDS_CPUMP_PWRDNBf,                             TX_CSR50r,  TX_BASE + 0xc8, 0, 0, 5,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_CPUMP_PWRDNB"),
    HILINK_REG_DEF(H25_DDS_LDOBST_PREOPAMP_PWRDNBf,                   TX_CSR50r,  TX_BASE + 0xc8, 0, 0, 4,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_LDOBST_PREOPAMP_PWRDNB"),
    HILINK_REG_DEF(H25_DDS_LDOBST_BLEED_ENf,                          TX_CSR50r,  TX_BASE + 0xc8, 0, 0, 3,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_LDOBST_BLEED_EN"),
    HILINK_REG_DEF(H25_DS_LDO_VREF_PWRDNBf,                           TX_CSR50r,  TX_BASE + 0xc8, 0, 0, 2,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DS_LDO_VREF_PWRDNB"),
    HILINK_REG_DEF(H25_DDS_BIASRCV_ICV_PWRDNBf,                       TX_CSR50r,  TX_BASE + 0xc8, 0, 0, 1,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_BIASRCV_ICV_PWRDNB"),
    HILINK_REG_DEF(H25_DDS_BIASRCV_ICC_PWRDNBf,                       TX_CSR50r,  TX_BASE + 0xc8, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_BIASRCV_ICC_PWRDNB"),
    HILINK_REG_DEF(H25_TX_CSR51_ALLf,                                 TX_CSR51r,  TX_BASE + 0xcc, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR51"),
    HILINK_REG_DEF(H25_TXCP_DCD_ADJ_CODEf,                            TX_CSR51r,  TX_BASE + 0xcc, 0, 0, 17, 5,  0x800,    0x00,       HILINK_REG_VER_25BP,  "TXCP_DCD_ADJ_CODE"),
    HILINK_REG_DEF(H25_TXCP_CKTREE_AC_BYPASSf,                        TX_CSR51r,  TX_BASE + 0xcc, 0, 0, 12, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXCP_CKTREE_AC_BYPASS"),
    HILINK_REG_DEF(H25_TXCP_SUPPLY_SELf,                              TX_CSR51r,  TX_BASE + 0xcc, 0, 0, 11, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXCP_SUPPLY_SEL"),
    HILINK_REG_DEF(H25_TX_WIDTHf,                                     TX_CSR51r,  TX_BASE + 0xcc, 0, 0, 8,  3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_WIDTH"),
    HILINK_REG_DEF(H25_TXDP_WDIV_SELf,                                TX_CSR51r,  TX_BASE + 0xcc, 0, 0, 6,  2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXDP_WDIV_SEL"),
    HILINK_REG_DEF(H25_TXCP_PREDIV_SELf,                              TX_CSR51r,  TX_BASE + 0xcc, 0, 0, 3,  3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXCP_PREDIV_SEL"),
    HILINK_REG_DEF(H25_DSCP_RCV_HSCLK0_AC_BYPASSf,                    TX_CSR51r,  TX_BASE + 0xcc, 0, 0, 2,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DSCP_RCV_HSCLK0_AC_BYPASS"),
    HILINK_REG_DEF(H25_DSCP_RCV_HSCLK1_AC_BYPASSf,                    TX_CSR51r,  TX_BASE + 0xcc, 0, 0, 1,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DSCP_RCV_HSCLK1_AC_BYPASS"),
    HILINK_REG_DEF(H25_DSCP_SPINECLK_SELf,                            TX_CSR51r,  TX_BASE + 0xcc, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DSCP_SPINECLK_SEL"),
    HILINK_REG_DEF(H25_TX_CSR52_ALLf,                                 TX_CSR52r,  TX_BASE + 0xd0, 1, 0, 0,  32, 0x800,    0x22000000, HILINK_REG_VER_25BP,  "TX_CSR52"),
    HILINK_REG_DEF(H25_TX_SPINECLK_TERM_HSf,                          TX_CSR52r,  TX_BASE + 0xd0, 0, 0, 27, 4,  0x800,    0x4,        HILINK_REG_VER_25BP,  "TX_SPINECLK_TERM_HS"),
    HILINK_REG_DEF(H25_TX_SPINECLK_TERM_LSf,                          TX_CSR52r,  TX_BASE + 0xd0, 0, 0, 23, 4,  0x800,    0x4,        HILINK_REG_VER_25BP,  "TX_SPINECLK_TERM_LS"),
    HILINK_REG_DEF(H25_TXDRV_SUPPLY_SELf,                             TX_CSR52r,  TX_BASE + 0xd0, 0, 0, 21, 2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXDRV_SUPPLY_SEL"),
    HILINK_REG_DEF(H25_TXDRV_IBST_ENf,                                TX_CSR52r,  TX_BASE + 0xd0, 0, 0, 17, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXDRV_IBST_EN"),
    HILINK_REG_DEF(H25_TXDRV_IBST_ICCN_SELf,                          TX_CSR52r,  TX_BASE + 0xd0, 0, 0, 15, 2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXDRV_IBST_ICCN_SEL"),
    HILINK_REG_DEF(H25_TXDRV_IBST_ICCP_SELf,                          TX_CSR52r,  TX_BASE + 0xd0, 0, 0, 13, 2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXDRV_IBST_ICCP_SEL"),
    HILINK_REG_DEF(H25_TXDRV_IBST_NEXTf,                              TX_CSR52r,  TX_BASE + 0xd0, 0, 0, 11, 2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXDRV_IBST_NEXT"),
    HILINK_REG_DEF(H25_TXDRV_IBST_PEXTf,                              TX_CSR52r,  TX_BASE + 0xd0, 0, 0, 9,  2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXDRV_IBST_PEXT"),
    HILINK_REG_DEF(H25_TXCP_CLKSLIP_1UI_ENf,                          TX_CSR52r,  TX_BASE + 0xd0, 0, 0, 5,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXCP_CLKSLIP_1UI_EN"),
    HILINK_REG_DEF(H25_TXCP_CLKSLIP_2UI_ENf,                          TX_CSR52r,  TX_BASE + 0xd0, 0, 0, 4,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXCP_CLKSLIP_2UI_EN"),
    HILINK_REG_DEF(H25_TXCP_WCLK_SLIP_TRIGGERf,                       TX_CSR52r,  TX_BASE + 0xd0, 0, 0, 3,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXCP_WCLK_SLIP_TRIGGER"),
    HILINK_REG_DEF(H25_TXCP_WCLK_TIMINGWINDOW_SELf,                   TX_CSR52r,  TX_BASE + 0xd0, 0, 0, 2,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXCP_WCLK_TIMINGWINDOW_SEL"),
    HILINK_REG_DEF(H25_TXDRVLDO_PGATE_BULK_SELf,                      TX_CSR52r,  TX_BASE + 0xd0, 0, 0, 1,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXDRVLDO_PGATE_BULK_SEL"),
    HILINK_REG_DEF(H25_TXCLKLDO_PGATE_BULK_SELf,                      TX_CSR52r,  TX_BASE + 0xd0, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXCLKLDO_PGATE_BULK_SEL"),
    HILINK_REG_DEF(H25_TX_CSR53_ALLf,                                 TX_CSR53r,  TX_BASE + 0xd4, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR53"),
    HILINK_REG_DEF(H25_TX_CSR54_ALLf,                                 TX_CSR54r,  TX_BASE + 0xd8, 1, 0, 0,  32, 0x800,    0x00801740, HILINK_REG_VER_25BP,  "TX_CSR54"),
    HILINK_REG_DEF(H25_TXCP_DCD_ADJ_SIGNf,                            TX_CSR54r,  TX_BASE + 0xd8, 0, 0, 23, 1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "TXCP_DCD_ADJ_SIGN"),
    HILINK_REG_DEF(H25_TXCP_DCD_ADJ_ENf,                              TX_CSR54r,  TX_BASE + 0xd8, 0, 0, 19, 4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXCP_DCD_ADJ_EN"),
    HILINK_REG_DEF(H25_DS_CTBSPINE_PWRDNBf,                           TX_CSR54r,  TX_BASE + 0xd8, 0, 0, 18, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DS_CTBSPINE_PWRDNB"),
    HILINK_REG_DEF(H25_DS_CTB_SOURCE_SELf,                            TX_CSR54r,  TX_BASE + 0xd8, 0, 0, 17, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DS_CTB_SOURCE_SEL"),
    HILINK_REG_DEF(H25_DS_CTB_TXRX_SELf,                              TX_CSR54r,  TX_BASE + 0xd8, 0, 0, 16, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DS_CTB_TXRX_SEL"),
    HILINK_REG_DEF(H25_TXCP_CTB_AC_BYPASSf,                           TX_CSR54r,  TX_BASE + 0xd8, 0, 0, 15, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXCP_CTB_AC_BYPASS"),
    HILINK_REG_DEF(H25_TXDRV_UPB_CALf,                                TX_CSR54r,  TX_BASE + 0xd8, 0, 0, 8,  5,  0x800,    0x17,       HILINK_REG_VER_25BP,  "TXDRV_UPB_CAL"),
    HILINK_REG_DEF(H25_TXDRV_DN_CALf,                                 TX_CSR54r,  TX_BASE + 0xd8, 0, 0, 3,  5,  0x800,    0x08,       HILINK_REG_VER_25BP,  "TXDRV_DN_CAL"),
    HILINK_REG_DEF(H25_TX_PWM_ENf,                                    TX_CSR54r,  TX_BASE + 0xd8, 0, 0, 2,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_PWM_EN"),
    HILINK_REG_DEF(H25_TX_DIFFN_DRV_PULL_ENf,                         TX_CSR54r,  TX_BASE + 0xd8, 0, 0, 1,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_DIFFN_DRV_PULL_EN"),
    HILINK_REG_DEF(H25_TX_DIFFN_2TO1_PULL_ENf,                        TX_CSR54r,  TX_BASE + 0xd8, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX_DIFFN_2TO1_PULL_EN"),
    HILINK_REG_DEF(H25_TX_CSR55_ALLf,                                 TX_CSR55r,  TX_BASE + 0xdc, 1, 0, 0,  32, 0x800,    0x0FFFFFFF, HILINK_REG_VER_25BP,  "TX_CSR55"),
    HILINK_REG_DEF(H25_TXDRV_DN_SCBf,                                 TX_CSR55r,  TX_BASE + 0xdc, 0, 0, 0,  28, 0x800,    0xFFFFFFF,  HILINK_REG_VER_25BP,  "TXDRV_DN_SCB"),
    HILINK_REG_DEF(H25_TX_CSR56_ALLf,                                 TX_CSR56r,  TX_BASE + 0xe0, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR56"),
    HILINK_REG_DEF(H25_TXDRV_PRE1TAP_PWRDNBf,                         TX_CSR56r,  TX_BASE + 0xe0, 0, 0, 28, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXDRV_PRE1TAP_PWRDNB"),
    HILINK_REG_DEF(H25_TXDRV_POST1TAP_PWRDNBf,                        TX_CSR56r,  TX_BASE + 0xe0, 0, 0, 27, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXDRV_POST1TAP_PWRDNB"),
    HILINK_REG_DEF(H25_TXDRV_POST1XTAP_PWRDNBf,                       TX_CSR56r,  TX_BASE + 0xe0, 0, 0, 26, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXDRV_POST1XTAP_PWRDNB"),
    HILINK_REG_DEF(H25_TXDRV_POST2TAP_PWRDNBf,                        TX_CSR56r,  TX_BASE + 0xe0, 0, 0, 25, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXDRV_POST2TAP_PWRDNB"),
    HILINK_REG_DEF(H25_TXDRV_PRE1_SELf,                               TX_CSR56r,  TX_BASE + 0xe0, 0, 0, 18, 7,  0x800,    0x00,       HILINK_REG_VER_25BP,  "TXDRV_PRE1_SEL"),
    HILINK_REG_DEF(H25_TXDRV_POST1_SELf,                              TX_CSR56r,  TX_BASE + 0xe0, 0, 0, 12, 6,  0x800,    0x00,       HILINK_REG_VER_25BP,  "TXDRV_POST1_SEL"),
    HILINK_REG_DEF(H25_TXDRV_POST1X_SELf,                             TX_CSR56r,  TX_BASE + 0xe0, 0, 0, 6,  6,  0x800,    0x00,       HILINK_REG_VER_25BP,  "TXDRV_POST1X_SEL"),
    HILINK_REG_DEF(H25_TXDRV_POST2_SELf,                              TX_CSR56r,  TX_BASE + 0xe0, 0, 0, 0,  6,  0x800,    0x00,       HILINK_REG_VER_25BP,  "TXDRV_POST2_SEL"),
    HILINK_REG_DEF(H25_TX_CSR57_ALLf,                                 TX_CSR57r,  TX_BASE + 0xe4, 1, 0, 0,  32, 0x800,    0x3E500088, HILINK_REG_VER_25BP,  "TX_CSR57"),
    HILINK_REG_DEF(H25_TXDRV_AMP_CTRLf,                               TX_CSR57r,  TX_BASE + 0xe4, 0, 0, 25, 5,  0x800,    0x1F,       HILINK_REG_VER_25BP,  "TXDRV_AMP_CTRL"),
    HILINK_REG_DEF(H25_TXDRV_DETRX_VREFf,                             TX_CSR57r,  TX_BASE + 0xe4, 0, 0, 22, 3,  0x800,    0x1,        HILINK_REG_VER_25BP,  "TXDRV_DETRX_VREF"),
    HILINK_REG_DEF(H25_TXDRV_DETRX_PWRDNBf,                           TX_CSR57r,  TX_BASE + 0xe4, 0, 0, 21, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXDRV_DETRX_PWRDNB"),
    HILINK_REG_DEF(H25_TXDRV_DETRX_DETTYPE_SELf,                      TX_CSR57r,  TX_BASE + 0xe4, 0, 0, 20, 1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "TXDRV_DETRX_DETTYPE_SEL"),
    HILINK_REG_DEF(H25_TXDRV_DETRX_CTRLf,                             TX_CSR57r,  TX_BASE + 0xe4, 0, 0, 17, 3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXDRV_DETRX_CTRL"),
    HILINK_REG_DEF(H25_TXDRV_DETRX_OUTf,                              TX_CSR57r,  TX_BASE + 0xe4, 0, 0, 16, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXDRV_DETRX_OUT"),
    HILINK_REG_DEF(H25_TXDRV_IDLE_ENf,                                TX_CSR57r,  TX_BASE + 0xe4, 0, 0, 11, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXDRV_IDLE_EN"),
    HILINK_REG_DEF(H25_TXDRV_IDLE_UP_SELf,                            TX_CSR57r,  TX_BASE + 0xe4, 0, 0, 7,  4,  0x800,    0x1,        HILINK_REG_VER_25BP,  "TXDRV_IDLE_UP_SEL"),
    HILINK_REG_DEF(H25_TXDRV_IDLE_DN_SELf,                            TX_CSR57r,  TX_BASE + 0xe4, 0, 0, 3,  4,  0x800,    0x1,        HILINK_REG_VER_25BP,  "TXDRV_IDLE_DN_SEL"),
    HILINK_REG_DEF(H25_TXDRV_IDLE_DLYf,                               TX_CSR57r,  TX_BASE + 0xe4, 0, 0, 0,  3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXDRV_IDLE_DLY"),
    HILINK_REG_DEF(H25_TX_CSR58_ALLf,                                 TX_CSR58r,  TX_BASE + 0xe8, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR58"),
    HILINK_REG_DEF(H25_TXDP_LPBK_PATH_PWRDNBf,                        TX_CSR58r,  TX_BASE + 0xe8, 0, 0, 15, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXDP_LPBK_PATH_PWRDNB"),
    HILINK_REG_DEF(H25_TX2RX_LPBK_LOCAL_PWRDNBf,                      TX_CSR58r,  TX_BASE + 0xe8, 0, 0, 14, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TX2RX_LPBK_LOCAL_PWRDNB"),
    HILINK_REG_DEF(H25_TXDP_LPBK_SELf,                                TX_CSR58r,  TX_BASE + 0xe8, 0, 0, 13, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXDP_LPBK_SEL"),
    HILINK_REG_DEF(H25_TXDRV_ATB_SELf,                                TX_CSR58r,  TX_BASE + 0xe8, 0, 0, 8,  3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXDRV_ATB_SEL"),
    HILINK_REG_DEF(H25_TXTOP_ATB_SELf,                                TX_CSR58r,  TX_BASE + 0xe8, 0, 0, 6,  2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXTOP_ATB_SEL"),
    HILINK_REG_DEF(H25_TXDRVLDO_ATB_SELf,                             TX_CSR58r,  TX_BASE + 0xe8, 0, 0, 3,  3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXDRVLDO_ATB_SEL"),
    HILINK_REG_DEF(H25_TXCLKLDO_ATB_SELf,                             TX_CSR58r,  TX_BASE + 0xe8, 0, 0, 0,  3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "TXCLKLDO_ATB_SEL"),
    HILINK_REG_DEF(H25_TX_CSR59_ALLf,                                 TX_CSR59r,  TX_BASE + 0xec, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR59"),
    HILINK_REG_DEF(H25_TXDRV_DN_OCf,                                  TX_CSR59r,  TX_BASE + 0xec, 0, 0, 0,  28, 0x800,    0x0000000,  HILINK_REG_VER_25BP,  "TXDRV_DN_OC"),
    HILINK_REG_DEF(H25_TX_CSR60_ALLf,                                 TX_CSR60r,  TX_BASE + 0xf0, 1, 0, 0,  32, 0x800,    0x00004400, HILINK_REG_VER_25BP,  "TX_CSR60"),
    HILINK_REG_DEF(H25_LVCCLDO_TX_VREF_SELf,                          TX_CSR60r,  TX_BASE + 0xf0, 0, 0, 12, 4,  0x800,    0x4,        HILINK_REG_VER_25BP,  "LVCCLDO_TX_VREF_SEL"),
    HILINK_REG_DEF(H25_LVCCLDO_RX_VREF_SELf,                          TX_CSR60r,  TX_BASE + 0xf0, 0, 0, 8,  4,  0x800,    0x4,        HILINK_REG_VER_25BP,  "LVCCLDO_RX_VREF_SEL"),
    HILINK_REG_DEF(H25_LVCCLDO_TX_BLEED_ENf,                          TX_CSR60r,  TX_BASE + 0xf0, 0, 0, 7,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "LVCCLDO_TX_BLEED_EN"),
    HILINK_REG_DEF(H25_LVCCLDO_RX_BLEED_ENf,                          TX_CSR60r,  TX_BASE + 0xf0, 0, 0, 6,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "LVCCLDO_RX_BLEED_EN"),
    HILINK_REG_DEF(H25_LVCCLDO_TX_ATB_SELf,                           TX_CSR60r,  TX_BASE + 0xf0, 0, 0, 3,  3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "LVCCLDO_TX_ATB_SEL"),
    HILINK_REG_DEF(H25_LVCCLDO_RX_ATB_SELf,                           TX_CSR60r,  TX_BASE + 0xf0, 0, 0, 0,  3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "LVCCLDO_RX_ATB_SEL"),
    HILINK_REG_DEF(H25_TX_CSR61_ALLf,                                 TX_CSR61r,  TX_BASE + 0xf4, 1, 0, 0,  32, 0x800,    0x00063230, HILINK_REG_VER_25BP,  "TX_CSR61"),
    HILINK_REG_DEF(H25_DS_TX_DRVLDO_VREF_SELf,                        TX_CSR61r,  TX_BASE + 0xf4, 0, 0, 15, 5,  0x800,    0x0C,       HILINK_REG_VER_25BP,  "DS_TX_DRVLDO_VREF_SEL"),
    HILINK_REG_DEF(H25_DS_TX_CLKLDO_VREF_SELf,                        TX_CSR61r,  TX_BASE + 0xf4, 0, 0, 10, 5,  0x800,    0x0C,       HILINK_REG_VER_25BP,  "DS_TX_CLKLDO_VREF_SEL"),
    HILINK_REG_DEF(H25_DS_RX_CLKLDO_VREF_SELf,                        TX_CSR61r,  TX_BASE + 0xf4, 0, 0, 5,  5,  0x800,    0x11,       HILINK_REG_VER_25BP,  "DS_RX_CLKLDO_VREF_SEL"),
    HILINK_REG_DEF(H25_DS_LDOBST_VREF_SELf,                           TX_CSR61r,  TX_BASE + 0xf4, 0, 0, 0,  5,  0x800,    0x10,       HILINK_REG_VER_25BP,  "DS_LDOBST_VREF_SEL"),
    HILINK_REG_DEF(H25_TX_CSR62_ALLf,                                 TX_CSR62r,  TX_BASE + 0xf8, 1, 0, 0,  32, 0x800,    0x00012A00, HILINK_REG_VER_25BP,  "TX_CSR62"),
    HILINK_REG_DEF(H25_DDS_LDOBST_BYPASSf,                            TX_CSR62r,  TX_BASE + 0xf8, 0, 0, 17, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_LDOBST_BYPASS"),
    HILINK_REG_DEF(H25_DDS_CPUMP_CLKDIV2_SELf,                        TX_CSR62r,  TX_BASE + 0xf8, 0, 0, 16, 1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "DDS_CPUMP_CLKDIV2_SEL"),
    HILINK_REG_DEF(H25_DDS_LDO_HTOL_ENf,                              TX_CSR62r,  TX_BASE + 0xf8, 0, 0, 15, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_LDO_HTOL_EN"),
    HILINK_REG_DEF(H25_DDS_ADC_PWRDNBf,                               TX_CSR62r,  TX_BASE + 0xf8, 0, 0, 14, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_ADC_PWRDNB"),
    HILINK_REG_DEF(H25_DDS_ADC_RSTf,                                  TX_CSR62r,  TX_BASE + 0xf8, 0, 0, 13, 1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "DDS_ADC_RST"),
    HILINK_REG_DEF(H25_DDS_ADC_VREF_SELf,                             TX_CSR62r,  TX_BASE + 0xf8, 0, 0, 11, 1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "DDS_ADC_VREF_SEL"),
    HILINK_REG_DEF(H25_DDS_ADC_TEST_ENf,                              TX_CSR62r,  TX_BASE + 0xf8, 0, 0, 10, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_ADC_TEST_EN"),
    HILINK_REG_DEF(H25_DDS_ADC_VCM_SELf,                              TX_CSR62r,  TX_BASE + 0xf8, 0, 0, 8,  2,  0x800,    0x2,        HILINK_REG_VER_25BP,  "DDS_ADC_VCM_SEL"),
    HILINK_REG_DEF(H25_DDS_ADC_BITSTREAMOUTf,                         TX_CSR62r,  TX_BASE + 0xf8, 0, 0, 7,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_ADC_BITSTREAMOUT"),
    HILINK_REG_DEF(H25_DDS_COMP_PWRDNBf,                              TX_CSR62r,  TX_BASE + 0xf8, 0, 0, 6,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_COMP_PWRDNB"),
    HILINK_REG_DEF(H25_DDS_COMP_MODE_SELf,                            TX_CSR62r,  TX_BASE + 0xf8, 0, 0, 5,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_COMP_MODE_SEL"),
    HILINK_REG_DEF(H25_DDS_COMP_OTB_SELf,                             TX_CSR62r,  TX_BASE + 0xf8, 0, 0, 1,  3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_COMP_OTB_SEL"),
    HILINK_REG_DEF(H25_DDS_COMP_OUTf,                                 TX_CSR62r,  TX_BASE + 0xf8, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_COMP_OUT"),
    HILINK_REG_DEF(H25_TX_CSR63_ALLf,                                 TX_CSR63r,  TX_BASE + 0xfc, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "TX_CSR63"),
    HILINK_REG_DEF(H25_DDS_BIASRCV_ICC_ATB_SELf,                      TX_CSR63r,  TX_BASE + 0xfc, 0, 0, 17, 3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_BIASRCV_ICC_ATB_SEL"),
    HILINK_REG_DEF(H25_DDS_BIASRCV_ICV_ATB_SELf,                      TX_CSR63r,  TX_BASE + 0xfc, 0, 0, 14, 3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_BIASRCV_ICV_ATB_SEL"),
    HILINK_REG_DEF(H25_DDS_LDOBST_ATB_SELf,                           TX_CSR63r,  TX_BASE + 0xfc, 0, 0, 11, 3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_LDOBST_ATB_SEL"),
    HILINK_REG_DEF(H25_DDS_SUPPLYHALF_ATB_SELf,                       TX_CSR63r,  TX_BASE + 0xfc, 0, 0, 9,  2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_SUPPLYHALF_ATB_SEL"),
    HILINK_REG_DEF(H25_DDS_COMP_ATB_SELf,                             TX_CSR63r,  TX_BASE + 0xfc, 0, 0, 6,  3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_COMP_ATB_SEL"),
    HILINK_REG_DEF(H25_DDS_ATB_SELf,                                  TX_CSR63r,  TX_BASE + 0xfc, 0, 0, 3,  3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_ATB_SEL"),
    HILINK_REG_DEF(H25_DDS_ADC_ATB_SELf,                              TX_CSR63r,  TX_BASE + 0xfc, 0, 0, 0,  3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DDS_ADC_ATB_SEL"),
    HILINK_REG_DEF(H25_RX_CSR0_ALLf,                                  RX_CSR0r,   RX_BASE + 0x0, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR0"),
    HILINK_REG_DEF(H25_RX_DIG_SLICE_IDf,                              RX_CSR0r,   RX_BASE + 0x0, 0, 0, 3,  3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_DIG_SLICE_ID"),
    HILINK_REG_DEF(H25_RX_ANA_SLICE_IDf,                              RX_CSR0r,   RX_BASE + 0x0, 0, 0, 0,  3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_ANA_SLICE_ID"),
    HILINK_REG_DEF(H25_RX_CSR1_ALLf,                                  RX_CSR1r,   RX_BASE + 0x4, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR1"),
    HILINK_REG_DEF(H25_RX_FSM_OPERAND_Lf,                             RX_CSR1r,   RX_BASE + 0x4, 0, 0, 16, 16, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "RX_FSM_OPERAND_L"),
    HILINK_REG_DEF(H25_RX_FSM_OPERAND_Rf,                             RX_CSR1r,   RX_BASE + 0x4, 0, 0, 0,  16, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "RX_FSM_OPERAND_R"),
    HILINK_REG_DEF(H25_RX_CSR2_ALLf,                                  RX_CSR2r,   RX_BASE + 0x8, 1, 0, 0,  32, 0x800,    0x40000000, HILINK_REG_VER_25BP,  "RX_CSR2"),
    HILINK_REG_DEF(H25_RX_FSM_PAGE_SELf,                              RX_CSR2r,   RX_BASE + 0x8, 0, 0, 28, 3,  0x800,    0x4,        HILINK_REG_VER_25BP,  "RX_FSM_PAGE_SEL"),
    HILINK_REG_DEF(H25_RX_FSM_SRAM_OFST_ADDRf,                        RX_CSR2r,   RX_BASE + 0x8, 0, 0, 14, 14, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "RX_FSM_SRAM_OFST_ADDR"),
    HILINK_REG_DEF(H25_RX_FSM_CSR_OFST_ADDRf,                         RX_CSR2r,   RX_BASE + 0x8, 0, 0, 0,  14, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "RX_FSM_CSR_OFST_ADDR"),
    HILINK_REG_DEF(H25_RX_CSR3_ALLf,                                  RX_CSR3r,   RX_BASE + 0xc, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR3"),
    HILINK_REG_DEF(H25_RX_FSM_STARTf,                                 RX_CSR3r,   RX_BASE + 0xc, 0, 0, 14, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_FSM_START"),
    HILINK_REG_DEF(H25_RX_FSM_START_ADDRf,                            RX_CSR3r,   RX_BASE + 0xc, 0, 0, 0,  14, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "RX_FSM_START_ADDR"),
    HILINK_REG_DEF(H25_RX_CSR4_ALLf,                                  RX_CSR4r,   RX_BASE + 0x10, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR4"),
    HILINK_REG_DEF(H25_RX_FSM_CALC_RESULTf,                           RX_CSR4r,   RX_BASE + 0x10, 0, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_FSM_CALC_RESULT"),
    HILINK_REG_DEF(H25_RX_CSR5_ALLf,                                  RX_CSR5r,   RX_BASE + 0x14, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR5"),
    HILINK_REG_DEF(H25_RX_FSM_OPERATE_DATAf,                          RX_CSR5r,   RX_BASE + 0x14, 0, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_FSM_OPERATE_DATA"),
    HILINK_REG_DEF(H25_RX_CSR6_ALLf,                                  RX_CSR6r,   RX_BASE + 0x18, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR6"),
    HILINK_REG_DEF(H25_RX_FSM_OPERATE_ADDRf,                          RX_CSR6r,   RX_BASE + 0x18, 0, 0, 15, 17, 0x800,    0x00000,    HILINK_REG_VER_25BP,  "RX_FSM_OPERATE_ADDR"),
    HILINK_REG_DEF(H25_RX_FSM_CMD_POINTERf,                           RX_CSR6r,   RX_BASE + 0x18, 0, 0, 0,  14, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "RX_FSM_CMD_POINTER"),
    HILINK_REG_DEF(H25_RX_CSR7_ALLf,                                  RX_CSR7r,   RX_BASE + 0x1c, 1, 0, 0,  32, 0x800,    0x00010000, HILINK_REG_VER_25BP,  "RX_CSR7"),
    HILINK_REG_DEF(H25_RX_FSM_OPERATE_MASKf,                          RX_CSR7r,   RX_BASE + 0x1c, 0, 0, 22, 10, 0x800,    0x000,      HILINK_REG_VER_25BP,  "RX_FSM_OPERATE_MASK"),
    HILINK_REG_DEF(H25_RX_FSM_OPERATORf,                              RX_CSR7r,   RX_BASE + 0x1c, 0, 0, 17, 4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_FSM_OPERATOR"),
    HILINK_REG_DEF(H25_RX_FSM_DONEf,                                  RX_CSR7r,   RX_BASE + 0x1c, 0, 0, 16, 1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_FSM_DONE"),
    HILINK_REG_DEF(H25_RX_FSM_CMDf,                                   RX_CSR7r,   RX_BASE + 0x1c, 0, 0, 8,  8,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RX_FSM_CMD"),
    HILINK_REG_DEF(H25_RX_FSM_STATUSf,                                RX_CSR7r,   RX_BASE + 0x1c, 0, 0, 0,  2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_FSM_STATUS"),
    HILINK_REG_DEF(H25_RX_CSR8_ALLf,                                  RX_CSR8r,   RX_BASE + 0x20, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR8"),
    HILINK_REG_DEF(H25_RX_FSM_STACK_ADDR1f,                           RX_CSR8r,   RX_BASE + 0x20, 0, 0, 14, 14, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "RX_FSM_STACK_ADDR1"),
    HILINK_REG_DEF(H25_RX_FSM_STACK_ADDR0f,                           RX_CSR8r,   RX_BASE + 0x20, 0, 0, 0,  14, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "RX_FSM_STACK_ADDR0"),
    HILINK_REG_DEF(H25_RX_CSR9_ALLf,                                  RX_CSR9r,   RX_BASE + 0x24, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR9"),
    HILINK_REG_DEF(H25_RX_FSM_STACK_ADDR3f,                           RX_CSR9r,   RX_BASE + 0x24, 0, 0, 14, 14, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "RX_FSM_STACK_ADDR3"),
    HILINK_REG_DEF(H25_RX_FSM_STACK_ADDR2f,                           RX_CSR9r,   RX_BASE + 0x24, 0, 0, 0,  14, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "RX_FSM_STACK_ADDR2"),
    HILINK_REG_DEF(H25_RX_CSR10_ALLf,                                 RX_CSR10r,  RX_BASE + 0x28, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR10"),
    HILINK_REG_DEF(H25_RX_FSM_VARIABLE_Af,                            RX_CSR10r,  RX_BASE + 0x28, 0, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_FSM_VARIABLE_A"),
    HILINK_REG_DEF(H25_RX_CSR11_ALLf,                                 RX_CSR11r,  RX_BASE + 0x2c, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR11"),
    HILINK_REG_DEF(H25_RX_FSM_VARIABLE_Bf,                            RX_CSR11r,  RX_BASE + 0x2c, 0, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_FSM_VARIABLE_B"),
    HILINK_REG_DEF(H25_RX_CSR12_ALLf,                                 RX_CSR12r,  RX_BASE + 0x30, 1, 0, 0,  32, 0x800,    0x00100000, HILINK_REG_VER_25BP,  "RX_CSR12"),
    HILINK_REG_DEF(H25_RX_FSM_HOLD_ENf,                               RX_CSR12r,  RX_BASE + 0x30, 0, 0, 20, 1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_FSM_HOLD_EN"),
    HILINK_REG_DEF(H25_RX_FSM_STEP_DEBUGf,                            RX_CSR12r,  RX_BASE + 0x30, 0, 0, 19, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_FSM_STEP_DEBUG"),
    HILINK_REG_DEF(H25_RX_FSM_CLRf,                                   RX_CSR12r,  RX_BASE + 0x30, 0, 0, 18, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_FSM_CLR"),
    HILINK_REG_DEF(H25_RX_FSM_TIMER_EXPf,                             RX_CSR12r,  RX_BASE + 0x30, 0, 0, 14, 4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_FSM_TIMER_EXP"),
    HILINK_REG_DEF(H25_RX_FSM_TIMER_BASEf,                            RX_CSR12r,  RX_BASE + 0x30, 0, 0, 0,  14, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "RX_FSM_TIMER_BASE"),
    HILINK_REG_DEF(H25_RX_CSR13_ALLf,                                 RX_CSR13r,  RX_BASE + 0x34, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR13"),
    HILINK_REG_DEF(H25_RX_INIT_STATUSf,                               RX_CSR13r,  RX_BASE + 0x34, 0, 0, 24, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_INIT_STATUS"),
    HILINK_REG_DEF(H25_RX_PLL1_STATUSf,                               RX_CSR13r,  RX_BASE + 0x34, 0, 0, 23, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_PLL1_STATUS"),
    HILINK_REG_DEF(H25_RX_PLL0_STATUSf,                               RX_CSR13r,  RX_BASE + 0x34, 0, 0, 22, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_PLL0_STATUS"),
    HILINK_REG_DEF(H25_RX_ALL_SLICE_INIT_REQf,                        RX_CSR13r,  RX_BASE + 0x34, 0, 0, 21, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_ALL_SLICE_INIT_REQ"),
    HILINK_REG_DEF(H25_RX_ALL_SLICE_PLL1_REQf,                        RX_CSR13r,  RX_BASE + 0x34, 0, 0, 20, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_ALL_SLICE_PLL1_REQ"),
    HILINK_REG_DEF(H25_RX_ALL_SLICE_PLL0_REQf,                        RX_CSR13r,  RX_BASE + 0x34, 0, 0, 19, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_ALL_SLICE_PLL0_REQ"),
    HILINK_REG_DEF(H25_RX_INIT_REQf,                                  RX_CSR13r,  RX_BASE + 0x34, 0, 0, 18, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_INIT_REQ"),
    HILINK_REG_DEF(H25_RX_PLL1_REQf,                                  RX_CSR13r,  RX_BASE + 0x34, 0, 0, 17, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_PLL1_REQ"),
    HILINK_REG_DEF(H25_RX_PLL0_REQf,                                  RX_CSR13r,  RX_BASE + 0x34, 0, 0, 16, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_PLL0_REQ"),
    HILINK_REG_DEF(H25_RX_FSM_INT3f,                                  RX_CSR13r,  RX_BASE + 0x34, 0, 0, 12, 4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_FSM_INT3"),
    HILINK_REG_DEF(H25_RX_FSM_INT2f,                                  RX_CSR13r,  RX_BASE + 0x34, 0, 0, 8,  4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_FSM_INT2"),
    HILINK_REG_DEF(H25_RX_FSM_INT1f,                                  RX_CSR13r,  RX_BASE + 0x34, 0, 0, 4,  4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_FSM_INT1"),
    HILINK_REG_DEF(H25_RX_FSM_INT0f,                                  RX_CSR13r,  RX_BASE + 0x34, 0, 0, 0,  4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_FSM_INT0"),
    HILINK_REG_DEF(H25_RX_CSR14_ALLf,                                 RX_CSR14r,  RX_BASE + 0x38, 1, 0, 0,  32, 0x800,    0x0000000A, HILINK_REG_VER_25BP,  "RX_CSR14"),
    HILINK_REG_DEF(H25_RX_FSM_WAIT_FLAG_CTRLf,                        RX_CSR14r,  RX_BASE + 0x38, 0, 0, 16, 3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_FSM_WAIT_FLAG_CTRL"),
    HILINK_REG_DEF(H25_RX_MARGIN_CNT_READYf,                          RX_CSR14r,  RX_BASE + 0x38, 0, 0, 15, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_MARGIN_CNT_READY"),
    HILINK_REG_DEF(H25_RX_FSM_CLR_ENf,                                RX_CSR14r,  RX_BASE + 0x38, 0, 0, 14, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_FSM_CLR_EN"),
    HILINK_REG_DEF(H25_RX_FSM_SDPI_START_ADDRf,                       RX_CSR14r,  RX_BASE + 0x38, 0, 0, 0,  14, 0x800,    0x000A,     HILINK_REG_VER_25BP,  "RX_FSM_SDPI_START_ADDR"),
    HILINK_REG_DEF(H25_RX_CSR15_ALLf,                                 RX_CSR15r,  RX_BASE + 0x3c, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR15"),
    HILINK_REG_DEF(H25_RX_FSM_CURR_FWf,                               RX_CSR15r,  RX_BASE + 0x3c, 0, 0, 28, 3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_FSM_CURR_FW"),
    HILINK_REG_DEF(H25_RX_CURR_RATE_STATUSf,                          RX_CSR15r,  RX_BASE + 0x3c, 0, 0, 22, 6,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RX_CURR_RATE_STATUS"),
    HILINK_REG_DEF(H25_RX_CURR_POWER_STATUSf,                         RX_CSR15r,  RX_BASE + 0x3c, 0, 0, 18, 4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CURR_POWER_STATUS"),
    HILINK_REG_DEF(H25_RX_SDPI_READYf,                                RX_CSR15r,  RX_BASE + 0x3c, 0, 0, 17, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_SDPI_READY"),
    HILINK_REG_DEF(H25_RX_SDPI_EVENT_STATUSf,                         RX_CSR15r,  RX_BASE + 0x3c, 0, 0, 1,  16, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "RX_SDPI_EVENT_STATUS"),
    HILINK_REG_DEF(H25_RX_SDPI_EVENT_ACKf,                            RX_CSR15r,  RX_BASE + 0x3c, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_SDPI_EVENT_ACK"),
    HILINK_REG_DEF(H25_RX_CSR16_ALLf,                                 RX_CSR16r,  RX_BASE + 0x40, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR16"),
    HILINK_REG_DEF(H25_RX_SDPI_EVENT_CMD_PINf,                        RX_CSR16r,  RX_BASE + 0x40, 0, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_SDPI_EVENT_CMD_PIN"),
    HILINK_REG_DEF(H25_RX_CSR17_ALLf,                                 RX_CSR17r,  RX_BASE + 0x44, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR17"),
    HILINK_REG_DEF(H25_RX_SDPI_EVENT_CMDf,                            RX_CSR17r,  RX_BASE + 0x44, 0, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_SDPI_EVENT_CMD"),
    HILINK_REG_DEF(H25_RX_CSR18_ALLf,                                 RX_CSR18r,  RX_BASE + 0x48, 1, 0, 0,  32, 0x800,    0x12000000, HILINK_REG_VER_25BP,  "RX_CSR18"),
    HILINK_REG_DEF(H25_RX_SDPI_PHY_MODE_PIN_ENf,                      RX_CSR18r,  RX_BASE + 0x48, 0, 0, 30, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_SDPI_PHY_MODE_PIN_EN"),
    HILINK_REG_DEF(H25_RX_SDPI_RESET_PIN_ENf,                         RX_CSR18r,  RX_BASE + 0x48, 0, 0, 29, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_SDPI_RESET_PIN_EN"),
    HILINK_REG_DEF(H25_RX_SDPI_EVENT_PIN_ENf,                         RX_CSR18r,  RX_BASE + 0x48, 0, 0, 28, 1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_SDPI_EVENT_PIN_EN"),
    HILINK_REG_DEF(H25_RX_SDPI_RESET_FSM_ENf,                         RX_CSR18r,  RX_BASE + 0x48, 0, 0, 27, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_SDPI_RESET_FSM_EN"),
    HILINK_REG_DEF(H25_RX_SDPI_EVENT_FSM_ENf,                         RX_CSR18r,  RX_BASE + 0x48, 0, 0, 18, 9,  0x800,    0x080,      HILINK_REG_VER_25BP,  "RX_SDPI_EVENT_FSM_EN"),
    HILINK_REG_DEF(H25_RX_SDPI_MODEf,                                 RX_CSR18r,  RX_BASE + 0x48, 0, 0, 14, 4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_SDPI_MODE"),
    HILINK_REG_DEF(H25_RX_SDPI_RESETf,                                RX_CSR18r,  RX_BASE + 0x48, 0, 0, 13, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_SDPI_RESET"),
    HILINK_REG_DEF(H25_RX_SDPI_EVENT_REQf,                            RX_CSR18r,  RX_BASE + 0x48, 0, 0, 12, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_SDPI_EVENT_REQ"),
    HILINK_REG_DEF(H25_RX_SDPI_MODE_STATUSf,                          RX_CSR18r,  RX_BASE + 0x48, 0, 0, 8,  4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_SDPI_MODE_STATUS"),
    HILINK_REG_DEF(H25_RX_SDPI_RESET_STATUSf,                         RX_CSR18r,  RX_BASE + 0x48, 0, 0, 7,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_SDPI_RESET_STATUS"),
    HILINK_REG_DEF(H25_RX_SDPI_EVENT_ENABLE_STATUSf,                  RX_CSR18r,  RX_BASE + 0x48, 0, 0, 6,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_SDPI_EVENT_ENABLE_STATUS"),
    HILINK_REG_DEF(H25_RX_SDPI_MODE_PINf,                             RX_CSR18r,  RX_BASE + 0x48, 0, 0, 2,  4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_SDPI_MODE_PIN"),
    HILINK_REG_DEF(H25_RX_SDPI_RESET_PINf,                            RX_CSR18r,  RX_BASE + 0x48, 0, 0, 1,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_SDPI_RESET_PIN"),
    HILINK_REG_DEF(H25_RX_SDPI_EVENT_ENABLE_PINf,                     RX_CSR18r,  RX_BASE + 0x48, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_SDPI_EVENT_ENABLE_PIN"),
    HILINK_REG_DEF(H25_RX_CSR19_ALLf,                                 RX_CSR19r,  RX_BASE + 0x4c, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR19"),
    HILINK_REG_DEF(H25_RX_SPARE_INf,                                  RX_CSR19r,  RX_BASE + 0x4c, 0, 0, 2,  2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_SPARE_IN"),
    HILINK_REG_DEF(H25_RX_SPARE_OUTf,                                 RX_CSR19r,  RX_BASE + 0x4c, 0, 0, 0,  2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_SPARE_OUT"),
    HILINK_REG_DEF(H25_RX_CSR20_ALLf,                                 RX_CSR20r,  RX_BASE + 0x50, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR20"),
    HILINK_REG_DEF(H25_RX_CSR21_ALLf,                                 RX_CSR21r,  RX_BASE + 0x54, 1, 0, 0,  32, 0x800,    0x00003800, HILINK_REG_VER_25BP,  "RX_CSR21"),
    HILINK_REG_DEF(H25_RX_RWREG_CLK_ONLINE_ENf,                       RX_CSR21r,  RX_BASE + 0x54, 0, 0, 18, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_RWREG_CLK_ONLINE_EN"),
    HILINK_REG_DEF(H25_RX_SPINECLK_SELf,                              RX_CSR21r,  RX_BASE + 0x54, 0, 0, 17, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_SPINECLK_SEL"),
    HILINK_REG_DEF(H25_RX_CM_COARSE_ALIGN_CLK_ENf,                    RX_CSR21r,  RX_BASE + 0x54, 0, 0, 16, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CM_COARSE_ALIGN_CLK_EN"),
    HILINK_REG_DEF(H25_RX_RX2TX_PARLPBK_CLK_ENf,                      RX_CSR21r,  RX_BASE + 0x54, 0, 0, 15, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_RX2TX_PARLPBK_CLK_EN"),
    HILINK_REG_DEF(H25_RX_PRBS_CLK_ENf,                               RX_CSR21r,  RX_BASE + 0x54, 0, 0, 14, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_PRBS_CLK_EN"),
    HILINK_REG_DEF(H25_RX_ICLK_ENf,                                   RX_CSR21r,  RX_BASE + 0x54, 0, 0, 13, 1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_ICLK_EN"),
    HILINK_REG_DEF(H25_RX_DCLK_ENf,                                   RX_CSR21r,  RX_BASE + 0x54, 0, 0, 12, 1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_DCLK_EN"),
    HILINK_REG_DEF(H25_RX_REFCLK_ENf,                                 RX_CSR21r,  RX_BASE + 0x54, 0, 0, 11, 1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_REFCLK_EN"),
    HILINK_REG_DEF(H25_RX_LFSIGDET_CLK_ENf,                           RX_CSR21r,  RX_BASE + 0x54, 0, 0, 10, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_LFSIGDET_CLK_EN"),
    HILINK_REG_DEF(H25_RX_DLOS_CLK_ENf,                               RX_CSR21r,  RX_BASE + 0x54, 0, 0, 9,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_DLOS_CLK_EN"),
    HILINK_REG_DEF(H25_RX_EYEMONITOR_CLK_ENf,                         RX_CSR21r,  RX_BASE + 0x54, 0, 0, 8,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_EYEMONITOR_CLK_EN"),
    HILINK_REG_DEF(H25_RX_LATCH_START_ENf,                            RX_CSR21r,  RX_BASE + 0x54, 0, 0, 7,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_LATCH_START_EN"),
    HILINK_REG_DEF(H25_RX_OCLK_ENf,                                   RX_CSR21r,  RX_BASE + 0x54, 0, 0, 6,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_OCLK_EN"),
    HILINK_REG_DEF(H25_RX_PCLK_GATEf,                                 RX_CSR21r,  RX_BASE + 0x54, 0, 0, 5,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_PCLK_GATE"),
    HILINK_REG_DEF(H25_RX_PCLK_ENf,                                   RX_CSR21r,  RX_BASE + 0x54, 0, 0, 4,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_PCLK_EN"),
    HILINK_REG_DEF(H25_RX_HFSIGDET_CLK_ENf,                           RX_CSR21r,  RX_BASE + 0x54, 0, 0, 3,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_HFSIGDET_CLK_EN"),
    HILINK_REG_DEF(H25_RX_HFSIGDET_CLK_GATEf,                         RX_CSR21r,  RX_BASE + 0x54, 0, 0, 2,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_HFSIGDET_CLK_GATE"),
    HILINK_REG_DEF(H25_RX_WCLK_ENf,                                   RX_CSR21r,  RX_BASE + 0x54, 0, 0, 1,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_WCLK_EN"),
    HILINK_REG_DEF(H25_RX_WCLK_GATEf,                                 RX_CSR21r,  RX_BASE + 0x54, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_WCLK_GATE"),
    HILINK_REG_DEF(H25_RX_CSR22_ALLf,                                 RX_CSR22r,  RX_BASE + 0x58, 1, 0, 0,  32, 0x800,    0x000000FF, HILINK_REG_VER_25BP,  "RX_CSR22"),
    HILINK_REG_DEF(H25_RX_EYEMONITOR_SOFT_RSTNf,                      RX_CSR22r,  RX_BASE + 0x58, 0, 0, 7,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_EYEMONITOR_SOFT_RSTN"),
    HILINK_REG_DEF(H25_RX_CALIB_SOFT_RSTNf,                           RX_CSR22r,  RX_BASE + 0x58, 0, 0, 6,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_CALIB_SOFT_RSTN"),
    HILINK_REG_DEF(H25_RX_FSM_SOFT_RSTNf,                             RX_CSR22r,  RX_BASE + 0x58, 0, 0, 5,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_FSM_SOFT_RSTN"),
    HILINK_REG_DEF(H25_RX_PRBS_SOFT_RSTNf,                            RX_CSR22r,  RX_BASE + 0x58, 0, 0, 4,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_PRBS_SOFT_RSTN"),
    HILINK_REG_DEF(H25_RX_SOFT_RSTNf,                                 RX_CSR22r,  RX_BASE + 0x58, 0, 0, 3,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_SOFT_RSTN"),
    HILINK_REG_DEF(H25_RX_CDR_SOFT_RSTNf,                             RX_CSR22r,  RX_BASE + 0x58, 0, 0, 2,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_CDR_SOFT_RSTN"),
    HILINK_REG_DEF(H25_RX_LOS_SOFT_RSTNf,                             RX_CSR22r,  RX_BASE + 0x58, 0, 0, 1,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_LOS_SOFT_RSTN"),
    HILINK_REG_DEF(H25_RX_GRBX_SOFT_RSTNf,                            RX_CSR22r,  RX_BASE + 0x58, 0, 0, 0,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_GRBX_SOFT_RSTN"),
    HILINK_REG_DEF(H25_RX_CSR23_ALLf,                                 RX_CSR23r,  RX_BASE + 0x5c, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR23"),
    HILINK_REG_DEF(H25_RX_PRBS_ENf,                                   RX_CSR23r,  RX_BASE + 0x5c, 0, 0, 23, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_PRBS_EN"),
    HILINK_REG_DEF(H25_RX_PRBS_CHK_MODEf,                             RX_CSR23r,  RX_BASE + 0x5c, 0, 0, 22, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_PRBS_CHK_MODE"),
    HILINK_REG_DEF(H25_RX_PRBS_ERROR_READ_CLEARf,                     RX_CSR23r,  RX_BASE + 0x5c, 0, 0, 21, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_PRBS_ERROR_READ_CLEAR"),
    HILINK_REG_DEF(H25_RX_PRBS_PATT_SELf,                             RX_CSR23r,  RX_BASE + 0x5c, 0, 0, 16, 5,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RX_PRBS_PATT_SEL"),
    HILINK_REG_DEF(H25_RX_PRBS_ERRCNT_EXPf,                           RX_CSR23r,  RX_BASE + 0x5c, 0, 0, 12, 4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_PRBS_ERRCNT_EXP"),
    HILINK_REG_DEF(H25_RX_PRBS_ERRCNT_MTSf,                           RX_CSR23r,  RX_BASE + 0x5c, 0, 0, 1,  11, 0x800,    0x000,      HILINK_REG_VER_25BP,  "RX_PRBS_ERRCNT_MTS"),
    HILINK_REG_DEF(H25_RX_PRBS_ERROR_STATUSf,                         RX_CSR23r,  RX_BASE + 0x5c, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_PRBS_ERROR_STATUS"),
    HILINK_REG_DEF(H25_RX_CSR24_ALLf,                                 RX_CSR24r,  RX_BASE + 0x60, 1, 0, 0,  32, 0x800,    0x01818000, HILINK_REG_VER_25BP,  "RX_CSR24"),
    HILINK_REG_DEF(H25_RX_DLOS_DETf,                                  RX_CSR24r,  RX_BASE + 0x60, 0, 0, 31, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_DLOS_DET"),
    HILINK_REG_DEF(H25_RX_LFLOS_DETf,                                 RX_CSR24r,  RX_BASE + 0x60, 0, 0, 30, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_LFLOS_DET"),
    HILINK_REG_DEF(H25_RX_HFLOS_DETf,                                 RX_CSR24r,  RX_BASE + 0x60, 0, 0, 29, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_HFLOS_DET"),
    HILINK_REG_DEF(H25_RX_OOBLOS_DETf,                                RX_CSR24r,  RX_BASE + 0x60, 0, 0, 28, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_OOBLOS_DET"),
    HILINK_REG_DEF(H25_RX_LOS_DETf,                                   RX_CSR24r,  RX_BASE + 0x60, 0, 0, 27, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_LOS_DET"),
    HILINK_REG_DEF(H25_RX_LOS_OOB_WINf,                               RX_CSR24r,  RX_BASE + 0x60, 0, 0, 23, 4,  0x800,    0x3,        HILINK_REG_VER_25BP,  "RX_LOS_OOB_WIN"),
    HILINK_REG_DEF(H25_RX_LOS_OOB_WIN_THRf,                           RX_CSR24r,  RX_BASE + 0x60, 0, 0, 14, 9,  0x800,    0x006,      HILINK_REG_VER_25BP,  "RX_LOS_OOB_WIN_THR"),
    HILINK_REG_DEF(H25_RX_LOS_ENf,                                    RX_CSR24r,  RX_BASE + 0x60, 0, 0, 13, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_LOS_EN"),
    HILINK_REG_DEF(H25_RX_LOS_HFSIG_ENf,                              RX_CSR24r,  RX_BASE + 0x60, 0, 0, 12, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_LOS_HFSIG_EN"),
    HILINK_REG_DEF(H25_RX_LOS_DLOS_ENf,                               RX_CSR24r,  RX_BASE + 0x60, 0, 0, 11, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_LOS_DLOS_EN"),
    HILINK_REG_DEF(H25_RX_LOS_OOB_ENf,                                RX_CSR24r,  RX_BASE + 0x60, 0, 0, 10, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_LOS_OOB_EN"),
    HILINK_REG_DEF(H25_RX_LOS_EIOS_ENDf,                              RX_CSR24r,  RX_BASE + 0x60, 0, 0, 9,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_LOS_EIOS_END"),
    HILINK_REG_DEF(H25_RX_LFLOS_HISTORYf,                             RX_CSR24r,  RX_BASE + 0x60, 0, 0, 8,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_LFLOS_HISTORY"),
    HILINK_REG_DEF(H25_RX_LOS_MODEf,                                  RX_CSR24r,  RX_BASE + 0x60, 0, 0, 6,  2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_LOS_MODE"),
    HILINK_REG_DEF(H25_RX_LOS_DLOS_WINf,                              RX_CSR24r,  RX_BASE + 0x60, 0, 0, 3,  3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_LOS_DLOS_WIN"),
    HILINK_REG_DEF(H25_RX_LOS_DLOS_THRf,                              RX_CSR24r,  RX_BASE + 0x60, 0, 0, 0,  3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_LOS_DLOS_THR"),
    HILINK_REG_DEF(H25_RX_CSR25_ALLf,                                 RX_CSR25r,  RX_BASE + 0x64, 1, 0, 0,  32, 0x800,    0x08002606, HILINK_REG_VER_25BP,  "RX_CSR25"),
    HILINK_REG_DEF(H25_RX_LOS_HFSIGDET_WIN1f,                         RX_CSR25r,  RX_BASE + 0x64, 0, 0, 24, 4,  0x800,    0x8,        HILINK_REG_VER_25BP,  "RX_LOS_HFSIGDET_WIN1"),
    HILINK_REG_DEF(H25_RX_LOS_HFSIGDET_WIN1_THRf,                     RX_CSR25r,  RX_BASE + 0x64, 0, 0, 13, 11, 0x800,    0x001,      HILINK_REG_VER_25BP,  "RX_LOS_HFSIGDET_WIN1_THR"),
    HILINK_REG_DEF(H25_RX_LOS_HFSIGDET_WIN2f,                         RX_CSR25r,  RX_BASE + 0x64, 0, 0, 9,  4,  0x800,    0x3,        HILINK_REG_VER_25BP,  "RX_LOS_HFSIGDET_WIN2"),
    HILINK_REG_DEF(H25_RX_LOS_HFSIGDET_WIN2_THRf,                     RX_CSR25r,  RX_BASE + 0x64, 0, 0, 0,  9,  0x800,    0x006,      HILINK_REG_VER_25BP,  "RX_LOS_HFSIGDET_WIN2_THR"),
    HILINK_REG_DEF(H25_RX_CSR26_ALLf,                                 RX_CSR26r,  RX_BASE + 0x68, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR26"),
    HILINK_REG_DEF(H25_RX_GRBX_MPHYG1G2_ENf,                          RX_CSR26r,  RX_BASE + 0x68, 0, 0, 3,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_GRBX_MPHYG1G2_EN"),
    HILINK_REG_DEF(H25_RX_GRBX_POLARITY_PIN_ENf,                      RX_CSR26r,  RX_BASE + 0x68, 0, 0, 2,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_GRBX_POLARITY_PIN_EN"),
    HILINK_REG_DEF(H25_RX_GRBX_POLARITYf,                             RX_CSR26r,  RX_BASE + 0x68, 0, 0, 1,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_GRBX_POLARITY"),
    HILINK_REG_DEF(H25_RX_GRBX_TX2RX_PARALPBK_ENf,                    RX_CSR26r,  RX_BASE + 0x68, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_GRBX_TX2RX_PARALPBK_EN"),
    HILINK_REG_DEF(H25_RX_CSR27_ALLf,                                 RX_CSR27r,  RX_BASE + 0x6c, 1, 0, 0,  32, 0x800,    0x00000011, HILINK_REG_VER_25BP,  "RX_CSR27"),
    HILINK_REG_DEF(H25_RX_POLARITY_STATUSf,                           RX_CSR27r,  RX_BASE + 0x6c, 0, 0, 13, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_POLARITY_STATUS"),
    HILINK_REG_DEF(H25_RX_POLARITY_FROMPINf,                          RX_CSR27r,  RX_BASE + 0x6c, 0, 0, 12, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_POLARITY_FROMPIN"),
    HILINK_REG_DEF(H25_RX_PCS_RCV_EIOS_HISTORYf,                      RX_CSR27r,  RX_BASE + 0x6c, 0, 0, 11, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_PCS_RCV_EIOS_HISTORY"),
    HILINK_REG_DEF(H25_RX_PCS_SYMBOL_UNLOCK_HISTORYf,                 RX_CSR27r,  RX_BASE + 0x6c, 0, 0, 10, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_PCS_SYMBOL_UNLOCK_HISTORY"),
    HILINK_REG_DEF(H25_RX_DC_AC_SELf,                                 RX_CSR27r,  RX_BASE + 0x6c, 0, 0, 9,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_DC_AC_SEL"),
    HILINK_REG_DEF(H25_RX_DC_AC_SEL_FROMPINf,                         RX_CSR27r,  RX_BASE + 0x6c, 0, 0, 8,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_DC_AC_SEL_FROMPIN"),
    HILINK_REG_DEF(H25_RX_TERM_CTRL_50OHM_FROMPINf,                   RX_CSR27r,  RX_BASE + 0x6c, 0, 0, 7,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_TERM_CTRL_50OHM_FROMPIN"),
    HILINK_REG_DEF(H25_RX_PCS_SYMBOL_LOCKf,                           RX_CSR27r,  RX_BASE + 0x6c, 0, 0, 6,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_PCS_SYMBOL_LOCK"),
    HILINK_REG_DEF(H25_RX_PCS_RCV_EIOSf,                              RX_CSR27r,  RX_BASE + 0x6c, 0, 0, 5,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_PCS_RCV_EIOS"),
    HILINK_REG_DEF(H25_RX_TERM_FLOATING_EN_50OHMf,                    RX_CSR27r,  RX_BASE + 0x6c, 0, 0, 4,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_TERM_FLOATING_EN_50OHM"),
    HILINK_REG_DEF(H25_RX_TERM_CTRL_50OHM_PIN_ENf,                    RX_CSR27r,  RX_BASE + 0x6c, 0, 0, 3,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_TERM_CTRL_50OHM_PIN_EN"),
    HILINK_REG_DEF(H25_RX_DC_AC_SEL_PIN_ENf,                          RX_CSR27r,  RX_BASE + 0x6c, 0, 0, 2,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_DC_AC_SEL_PIN_EN"),
    HILINK_REG_DEF(H25_RX_TERM_CTRLf,                                 RX_CSR27r,  RX_BASE + 0x6c, 0, 0, 0,  2,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_TERM_CTRL"),
    HILINK_REG_DEF(H25_RX_CSR28_ALLf,                                 RX_CSR28r,  RX_BASE + 0x70, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR28"),
    HILINK_REG_DEF(H25_RX_WIDTHf,                                     RX_CSR28r,  RX_BASE + 0x70, 0, 0, 19, 3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_WIDTH"),
    HILINK_REG_DEF(H25_RX_SDPI_DATA_VALIDf,                           RX_CSR28r,  RX_BASE + 0x70, 0, 0, 11, 8,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RX_SDPI_DATA_VALID"),
    HILINK_REG_DEF(H25_RX_CDR_CE_PHS_OFSTf,                           RX_CSR28r,  RX_BASE + 0x70, 0, 0, 4,  7,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RX_CDR_CE_PHS_OFST"),
    HILINK_REG_DEF(H25_RX_LFDATA_ENABLEf,                             RX_CSR28r,  RX_BASE + 0x70, 0, 0, 3,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_LFDATA_ENABLE"),
    HILINK_REG_DEF(H25_RX_CDR_CE_PHS_ADJUST_REQf,                     RX_CSR28r,  RX_BASE + 0x70, 0, 0, 2,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CDR_CE_PHS_ADJUST_REQ"),
    HILINK_REG_DEF(H25_RX_CDR_DCLK_DIV_COEFFf,                        RX_CSR28r,  RX_BASE + 0x70, 0, 0, 0,  2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CDR_DCLK_DIV_COEFF"),
    HILINK_REG_DEF(H25_RX_CSR29_ALLf,                                 RX_CSR29r,  RX_BASE + 0x74, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR29"),
    HILINK_REG_DEF(H25_RX_CDR_PPM_DET_UNLOCK_THf,                     RX_CSR29r,  RX_BASE + 0x74, 0, 0, 20, 12, 0x800,    0x000,      HILINK_REG_VER_25BP,  "RX_CDR_PPM_DET_UNLOCK_TH"),
    HILINK_REG_DEF(H25_RX_CDR_PPM_DET_TARGET_VALUEf,                  RX_CSR29r,  RX_BASE + 0x74, 0, 0, 0,  20, 0x800,    0x00000,    HILINK_REG_VER_25BP,  "RX_CDR_PPM_DET_TARGET_VALUE"),
    HILINK_REG_DEF(H25_RX_CSR30_ALLf,                                 RX_CSR30r,  RX_BASE + 0x78, 1, 0, 0,  32, 0x800,    0x00007E08, HILINK_REG_VER_25BP,  "RX_CSR30"),
    HILINK_REG_DEF(H25_RX_CDR_PPM_DET_REF_TIMERf,                     RX_CSR30r,  RX_BASE + 0x78, 0, 0, 15, 16, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "RX_CDR_PPM_DET_REF_TIMER"),
    HILINK_REG_DEF(H25_RX_CDR_F_INTG_SAT_ENf,                         RX_CSR30r,  RX_BASE + 0x78, 0, 0, 14, 1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_CDR_F_INTG_SAT_EN"),
    HILINK_REG_DEF(H25_RX_CDR_F_INTG_SAT_HIGH_THf,                    RX_CSR30r,  RX_BASE + 0x78, 0, 0, 9,  5,  0x800,    0x1F,       HILINK_REG_VER_25BP,  "RX_CDR_F_INTG_SAT_HIGH_TH"),
    HILINK_REG_DEF(H25_RX_CDR_F_INTG_SAT_LOW_THf,                     RX_CSR30r,  RX_BASE + 0x78, 0, 0, 4,  5,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RX_CDR_F_INTG_SAT_LOW_TH"),
    HILINK_REG_DEF(H25_RX_CDR_SSC_CANCEL_ENf,                         RX_CSR30r,  RX_BASE + 0x78, 0, 0, 3,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_CDR_SSC_CANCEL_EN"),
    HILINK_REG_DEF(H25_RX_CDR_SSC_CANCEL_Kf,                          RX_CSR30r,  RX_BASE + 0x78, 0, 0, 0,  3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CDR_SSC_CANCEL_K"),
    HILINK_REG_DEF(H25_RX_CSR31_ALLf,                                 RX_CSR31r,  RX_BASE + 0x7c, 1, 0, 0,  32, 0x800,    0x0000000C, HILINK_REG_VER_25BP,  "RX_CSR31"),
    HILINK_REG_DEF(H25_RX_CDR_F_INTG_MSB_6BITf,                       RX_CSR31r,  RX_BASE + 0x7c, 0, 0, 22, 6,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RX_CDR_F_INTG_MSB_6BIT"),
    HILINK_REG_DEF(H25_RX_CDR_F_INTG_PRESET_CODEf,                    RX_CSR31r,  RX_BASE + 0x7c, 0, 0, 10, 12, 0x800,    0x000,      HILINK_REG_VER_25BP,  "RX_CDR_F_INTG_PRESET_CODE"),
    HILINK_REG_DEF(H25_RX_CDR_TEST_MODE_ENf,                          RX_CSR31r,  RX_BASE + 0x7c, 0, 0, 9,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CDR_TEST_MODE_EN"),
    HILINK_REG_DEF(H25_RX_CDR_CLOSED_LOOP_EN_IN_TEST_MODEf,           RX_CSR31r,  RX_BASE + 0x7c, 0, 0, 8,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CDR_CLOSED_LOOP_EN_IN_TEST_MODE"),
    HILINK_REG_DEF(H25_RX_CDR_PD_ON_IN_TEST_MODEf,                    RX_CSR31r,  RX_BASE + 0x7c, 0, 0, 7,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CDR_PD_ON_IN_TEST_MODE"),
    HILINK_REG_DEF(H25_RX_CDR_F_INTG_CFG_IN_TEST_MODEf,               RX_CSR31r,  RX_BASE + 0x7c, 0, 0, 6,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CDR_F_INTG_CFG_IN_TEST_MODE"),
    HILINK_REG_DEF(H25_RX_CDR_KI_FINEf,                               RX_CSR31r,  RX_BASE + 0x7c, 0, 0, 3,  3,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_CDR_KI_FINE"),
    HILINK_REG_DEF(H25_RX_CDR_KI_COARSEf,                             RX_CSR31r,  RX_BASE + 0x7c, 0, 0, 0,  3,  0x800,    0x4,        HILINK_REG_VER_25BP,  "RX_CDR_KI_COARSE"),
    HILINK_REG_DEF(H25_RX_CSR32_ALLf,                                 RX_CSR32r,  RX_BASE + 0x80, 1, 0, 0,  32, 0x800,    0x040401CE, HILINK_REG_VER_25BP,  "RX_CSR32"),
    HILINK_REG_DEF(H25_RX_CDR_HARD_ENf,                               RX_CSR32r,  RX_BASE + 0x80, 0, 0, 30, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CDR_HARD_EN"),
    HILINK_REG_DEF(H25_RX_CDR_HARD_EN_SELf,                           RX_CSR32r,  RX_BASE + 0x80, 0, 0, 29, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CDR_HARD_EN_SEL"),
    HILINK_REG_DEF(H25_RX_CDR_HARD_EN_MASKf,                          RX_CSR32r,  RX_BASE + 0x80, 0, 0, 28, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CDR_HARD_EN_MASK"),
    HILINK_REG_DEF(H25_RX_CDR_SOFT_ENf,                               RX_CSR32r,  RX_BASE + 0x80, 0, 0, 27, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CDR_SOFT_EN"),
    HILINK_REG_DEF(H25_RX_CDR_AUTO_RELOCK_ENf,                        RX_CSR32r,  RX_BASE + 0x80, 0, 0, 26, 1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_CDR_AUTO_RELOCK_EN"),
    HILINK_REG_DEF(H25_RX_CDR_DYNAMIC_CTRL_STEP_TIMEf,                RX_CSR32r,  RX_BASE + 0x80, 0, 0, 18, 8,  0x800,    0x01,       HILINK_REG_VER_25BP,  "RX_CDR_DYNAMIC_CTRL_STEP_TIME"),
    HILINK_REG_DEF(H25_RX_CDR_COARSE_LOCK_TIMEf,                      RX_CSR32r,  RX_BASE + 0x80, 0, 0, 6,  12, 0x800,    0x007,      HILINK_REG_VER_25BP,  "RX_CDR_COARSE_LOCK_TIME"),
    HILINK_REG_DEF(H25_RX_CDR_KP_FINEf,                               RX_CSR32r,  RX_BASE + 0x80, 0, 0, 3,  3,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_CDR_KP_FINE"),
    HILINK_REG_DEF(H25_RX_CDR_KP_COARSEf,                             RX_CSR32r,  RX_BASE + 0x80, 0, 0, 0,  3,  0x800,    0x6,        HILINK_REG_VER_25BP,  "RX_CDR_KP_COARSE"),
    HILINK_REG_DEF(H25_RX_CSR33_ALLf,                                 RX_CSR33r,  RX_BASE + 0x84, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR33"),
    HILINK_REG_DEF(H25_RX_CDR_CM_PHS_ADJUST_DONEf,                    RX_CSR33r,  RX_BASE + 0x84, 0, 0, 17, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CDR_CM_PHS_ADJUST_DONE"),
    HILINK_REG_DEF(H25_RX_CDR_COMMON_PHS_ADJUST_REQf,                 RX_CSR33r,  RX_BASE + 0x84, 0, 0, 16, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CDR_COMMON_PHS_ADJUST_REQ"),
    HILINK_REG_DEF(H25_RX_CDR_COMMON_PHS_OFSTf,                       RX_CSR33r,  RX_BASE + 0x84, 0, 0, 9,  7,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RX_CDR_COMMON_PHS_OFST"),
    HILINK_REG_DEF(H25_RX_CDR_CM_PHS_ADJUST_REQf,                     RX_CSR33r,  RX_BASE + 0x84, 0, 0, 8,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CDR_CM_PHS_ADJUST_REQ"),
    HILINK_REG_DEF(H25_RX_CDR_CM_PHS_OFSTf,                           RX_CSR33r,  RX_BASE + 0x84, 0, 0, 0,  8,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RX_CDR_CM_PHS_OFST"),
    HILINK_REG_DEF(H25_RX_CSR34_ALLf,                                 RX_CSR34r,  RX_BASE + 0x88, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR34"),
    HILINK_REG_DEF(H25_RX_CDR_RO_REFRESH_ENf,                         RX_CSR34r,  RX_BASE + 0x88, 0, 0, 24, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CDR_RO_REFRESH_EN"),
    HILINK_REG_DEF(H25_RX_CDR_FSM_CURR_STATUSf,                       RX_CSR34r,  RX_BASE + 0x88, 0, 0, 21, 3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CDR_FSM_CURR_STATUS"),
    HILINK_REG_DEF(H25_RX_CDR_MON_PHASE_CODE_BINf,                    RX_CSR34r,  RX_BASE + 0x88, 0, 0, 14, 7,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RX_CDR_MON_PHASE_CODE_BIN"),
    HILINK_REG_DEF(H25_RX_CDR_EDG_PHASE_CODE_BINf,                    RX_CSR34r,  RX_BASE + 0x88, 0, 0, 7,  7,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RX_CDR_EDG_PHASE_CODE_BIN"),
    HILINK_REG_DEF(H25_RX_CDR_CEN_PHASE_CODE_BINf,                    RX_CSR34r,  RX_BASE + 0x88, 0, 0, 0,  7,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RX_CDR_CEN_PHASE_CODE_BIN"),
    HILINK_REG_DEF(H25_RX_CSR35_ALLf,                                 RX_CSR35r,  RX_BASE + 0x8c, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR35"),
    HILINK_REG_DEF(H25_RX_CDR_STUCK_DET_HIGH_THf,                     RX_CSR35r,  RX_BASE + 0x8c, 0, 0, 22, 6,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RX_CDR_STUCK_DET_HIGH_TH"),
    HILINK_REG_DEF(H25_RX_CDR_STUCK_DET_LOW_THf,                      RX_CSR35r,  RX_BASE + 0x8c, 0, 0, 16, 6,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RX_CDR_STUCK_DET_LOW_TH"),
    HILINK_REG_DEF(H25_RX_CDR_STUCK_DET_PERD_THf,                     RX_CSR35r,  RX_BASE + 0x8c, 0, 0, 10, 6,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RX_CDR_STUCK_DET_PERD_TH"),
    HILINK_REG_DEF(H25_RX_CDR_STUCK_DET_PERDf,                        RX_CSR35r,  RX_BASE + 0x8c, 0, 0, 2,  8,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RX_CDR_STUCK_DET_PERD"),
    HILINK_REG_DEF(H25_RX_CDR_STUCK_DET_MODEf,                        RX_CSR35r,  RX_BASE + 0x8c, 0, 0, 1,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CDR_STUCK_DET_MODE"),
    HILINK_REG_DEF(H25_RX_CDR_STUCK_DET_ENf,                          RX_CSR35r,  RX_BASE + 0x8c, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CDR_STUCK_DET_EN"),
    HILINK_REG_DEF(H25_RX_CSR36_ALLf,                                 RX_CSR36r,  RX_BASE + 0x90, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR36"),
    HILINK_REG_DEF(H25_RX_CDR_PPM_DET_UNLOCK_CNT_READ_CLEARf,         RX_CSR36r,  RX_BASE + 0x90, 0, 0, 31, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CDR_PPM_DET_UNLOCK_CNT_READ_CLEAR"),
    HILINK_REG_DEF(H25_RX_CDR_PPM_DET_UNLOCK_CNTf,                    RX_CSR36r,  RX_BASE + 0x90, 0, 0, 27, 4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CDR_PPM_DET_UNLOCK_CNT"),
    HILINK_REG_DEF(H25_RX_CDR_PPM_DET_UNLOCK_FLAG_MASKf,              RX_CSR36r,  RX_BASE + 0x90, 0, 0, 26, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CDR_PPM_DET_UNLOCK_FLAG_MASK"),
    HILINK_REG_DEF(H25_RX_CDR_PPM_DET_ENf,                            RX_CSR36r,  RX_BASE + 0x90, 0, 0, 25, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CDR_PPM_DET_EN"),
    HILINK_REG_DEF(H25_RX_CDR_PPM_DET_RESULTf,                        RX_CSR36r,  RX_BASE + 0x90, 0, 0, 5,  20, 0x800,    0x00000,    HILINK_REG_VER_25BP,  "RX_CDR_PPM_DET_RESULT"),
    HILINK_REG_DEF(H25_RX_CDR_STUCK_DET_UNLOCK_CNT_READ_CLEARf,       RX_CSR36r,  RX_BASE + 0x90, 0, 0, 4,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CDR_STUCK_DET_UNLOCK_CNT_READ_CLEAR"),
    HILINK_REG_DEF(H25_RX_CDR_STUCK_DET_UNLOCK_CNTf,                  RX_CSR36r,  RX_BASE + 0x90, 0, 0, 0,  4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CDR_STUCK_DET_UNLOCK_CNT"),
    HILINK_REG_DEF(H25_RX_CSR37_ALLf,                                 RX_CSR37r,  RX_BASE + 0x94, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR37"),
    HILINK_REG_DEF(H25_RX_CDR_SJ_INJ_FREQ_CFGf,                       RX_CSR37r,  RX_BASE + 0x94, 0, 0, 13, 16, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "RX_CDR_SJ_INJ_FREQ_CFG"),
    HILINK_REG_DEF(H25_RX_CDR_SJ_INJ_AMP_CFGf,                        RX_CSR37r,  RX_BASE + 0x94, 0, 0, 8,  5,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RX_CDR_SJ_INJ_AMP_CFG"),
    HILINK_REG_DEF(H25_RX_CDR_SJ_INJ_ENf,                             RX_CSR37r,  RX_BASE + 0x94, 0, 0, 7,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CDR_SJ_INJ_EN"),
    HILINK_REG_DEF(H25_RX_CDR_PPM_INJ_ENf,                            RX_CSR37r,  RX_BASE + 0x94, 0, 0, 6,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CDR_PPM_INJ_EN"),
    HILINK_REG_DEF(H25_RX_CDR_PPM_INJ_AMP_CFGf,                       RX_CSR37r,  RX_BASE + 0x94, 0, 0, 0,  6,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RX_CDR_PPM_INJ_AMP_CFG"),
    HILINK_REG_DEF(H25_RX_CSR38_ALLf,                                 RX_CSR38r,  RX_BASE + 0x98, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR38"),
    HILINK_REG_DEF(H25_RX_WCLK_C2M_EARLYf,                            RX_CSR38r,  RX_BASE + 0x98, 0, 0, 11, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_WCLK_C2M_EARLY"),
    HILINK_REG_DEF(H25_RX_WCLK_C2M_LATEf,                             RX_CSR38r,  RX_BASE + 0x98, 0, 0, 10, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_WCLK_C2M_LATE"),
    HILINK_REG_DEF(H25_RX_CM_COARSE_ALIGN_DONEf,                      RX_CSR38r,  RX_BASE + 0x98, 0, 0, 9,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CM_COARSE_ALIGN_DONE"),
    HILINK_REG_DEF(H25_RX_CM_COARSE_ALIGN_MODEf,                      RX_CSR38r,  RX_BASE + 0x98, 0, 0, 8,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CM_COARSE_ALIGN_MODE"),
    HILINK_REG_DEF(H25_RX_CM_POLARITYf,                               RX_CSR38r,  RX_BASE + 0x98, 0, 0, 7,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CM_POLARITY"),
    HILINK_REG_DEF(H25_RX_CM_COARSE_ALIGN_STEPf,                      RX_CSR38r,  RX_BASE + 0x98, 0, 0, 5,  2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CM_COARSE_ALIGN_STEP"),
    HILINK_REG_DEF(H25_RX_CM_COARSE_ALIGN_WAIT_TIMEf,                 RX_CSR38r,  RX_BASE + 0x98, 0, 0, 1,  4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CM_COARSE_ALIGN_WAIT_TIME"),
    HILINK_REG_DEF(H25_RX_CM_COARSE_ALIGN_ENf,                        RX_CSR38r,  RX_BASE + 0x98, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CM_COARSE_ALIGN_EN"),
    HILINK_REG_DEF(H25_RX_CSR39_ALLf,                                 RX_CSR39r,  RX_BASE + 0x9c, 1, 0, 0,  32, 0x800,    0x00000012, HILINK_REG_VER_25BP,  "RX_CSR39"),
    HILINK_REG_DEF(H25_RX_TRP_DET_STATUSf,                            RX_CSR39r,  RX_BASE + 0x9c, 0, 0, 6,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_TRP_DET_STATUS"),
    HILINK_REG_DEF(H25_RX_TRP_DET_THRf,                               RX_CSR39r,  RX_BASE + 0x9c, 0, 0, 3,  3,  0x800,    0x2,        HILINK_REG_VER_25BP,  "RX_TRP_DET_THR"),
    HILINK_REG_DEF(H25_RX_TRP_DET_WINf,                               RX_CSR39r,  RX_BASE + 0x9c, 0, 0, 1,  2,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_TRP_DET_WIN"),
    HILINK_REG_DEF(H25_RX_TRP_DET_ENf,                                RX_CSR39r,  RX_BASE + 0x9c, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_TRP_DET_EN"),
    HILINK_REG_DEF(H25_RX_CSR40_ALLf,                                 RX_CSR40r,  RX_BASE + 0xa0, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR40"),
    HILINK_REG_DEF(H25_RX_CSR41_ALLf,                                 RX_CSR41r,  RX_BASE + 0xa4, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR41"),
    HILINK_REG_DEF(H25_RX_LMS_TAP1_POLARITYf,                         RX_CSR41r,  RX_BASE + 0xa4, 0, 0, 31, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_LMS_TAP1_POLARITY"),
    HILINK_REG_DEF(H25_RX_LMS_TAP2_POLARITYf,                         RX_CSR41r,  RX_BASE + 0xa4, 0, 0, 30, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_LMS_TAP2_POLARITY"),
    HILINK_REG_DEF(H25_RX_LMS_DLEV_POLARITYf,                         RX_CSR41r,  RX_BASE + 0xa4, 0, 0, 29, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_LMS_DLEV_POLARITY"),
    HILINK_REG_DEF(H25_RX_LMS_DLEV_LIMITf,                            RX_CSR41r,  RX_BASE + 0xa4, 0, 0, 21, 8,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RX_LMS_DLEV_LIMIT"),
    HILINK_REG_DEF(H25_RX_LMS_TAP1_LIMITf,                            RX_CSR41r,  RX_BASE + 0xa4, 0, 0, 13, 8,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RX_LMS_TAP1_LIMIT"),
    HILINK_REG_DEF(H25_RX_LMS_TAP2_LIMITf,                            RX_CSR41r,  RX_BASE + 0xa4, 0, 0, 7,  6,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RX_LMS_TAP2_LIMIT"),
    HILINK_REG_DEF(H25_RX_LMS_MUf,                                    RX_CSR41r,  RX_BASE + 0xa4, 0, 0, 3,  4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_LMS_MU"),
    HILINK_REG_DEF(H25_RX_LMS_ENf,                                    RX_CSR41r,  RX_BASE + 0xa4, 0, 0, 0,  3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_LMS_EN"),
    HILINK_REG_DEF(H25_RX_CSR42_ALLf,                                 RX_CSR42r,  RX_BASE + 0xa8, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR42"),
    HILINK_REG_DEF(H25_RX_LMS_EN_MODEf,                               RX_CSR42r,  RX_BASE + 0xa8, 0, 0, 18, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_LMS_EN_MODE"),
    HILINK_REG_DEF(H25_RX_LMS_DLEV_TAP1_UPDATE_MODEf,                 RX_CSR42r,  RX_BASE + 0xa8, 0, 0, 17, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_LMS_DLEV_TAP1_UPDATE_MODE"),
    HILINK_REG_DEF(H25_RX_DLEV_CLRf,                                  RX_CSR42r,  RX_BASE + 0xa8, 0, 0, 16, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_DLEV_CLR"),
    HILINK_REG_DEF(H25_RX_LMS_CONV_VTH0f,                             RX_CSR42r,  RX_BASE + 0xa8, 0, 0, 12, 4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_LMS_CONV_VTH0"),
    HILINK_REG_DEF(H25_RX_LMS_CONV_VTH1f,                             RX_CSR42r,  RX_BASE + 0xa8, 0, 0, 8,  4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_LMS_CONV_VTH1"),
    HILINK_REG_DEF(H25_RX_LMS_CONV_VTH2f,                             RX_CSR42r,  RX_BASE + 0xa8, 0, 0, 4,  4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_LMS_CONV_VTH2"),
    HILINK_REG_DEF(H25_RX_LMS_CONV_WINf,                              RX_CSR42r,  RX_BASE + 0xa8, 0, 0, 0,  4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_LMS_CONV_WIN"),
    HILINK_REG_DEF(H25_RX_CSR43_ALLf,                                 RX_CSR43r,  RX_BASE + 0xac, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR43"),
    HILINK_REG_DEF(H25_RX_LMS_DONEf,                                  RX_CSR43r,  RX_BASE + 0xac, 0, 0, 27, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_LMS_DONE"),
    HILINK_REG_DEF(H25_RX_DLEV_CONV_DONEf,                            RX_CSR43r,  RX_BASE + 0xac, 0, 0, 26, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_DLEV_CONV_DONE"),
    HILINK_REG_DEF(H25_RX_TAP1_CONV_DONEf,                            RX_CSR43r,  RX_BASE + 0xac, 0, 0, 25, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_TAP1_CONV_DONE"),
    HILINK_REG_DEF(H25_RX_TAP2_CONV_DONEf,                            RX_CSR43r,  RX_BASE + 0xac, 0, 0, 24, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_TAP2_CONV_DONE"),
    HILINK_REG_DEF(H25_RX_CEN_DLEVf,                                  RX_CSR43r,  RX_BASE + 0xac, 0, 0, 16, 8,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RX_CEN_DLEV"),
    HILINK_REG_DEF(H25_RX_CEN_TAP1f,                                  RX_CSR43r,  RX_BASE + 0xac, 0, 0, 7,  9,  0x800,    0x000,      HILINK_REG_VER_25BP,  "RX_CEN_TAP1"),
    HILINK_REG_DEF(H25_RX_CEN_TAP2f,                                  RX_CSR43r,  RX_BASE + 0xac, 0, 0, 0,  7,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RX_CEN_TAP2"),
    HILINK_REG_DEF(H25_RX_CSR44_ALLf,                                 RX_CSR44r,  RX_BASE + 0xb0, 1, 0, 0,  32, 0x800,    0x000000A8, HILINK_REG_VER_25BP,  "RX_CSR44"),
    HILINK_REG_DEF(H25_RX_EYESCAN_INIT_PHASE_OFFSETf,                 RX_CSR44r,  RX_BASE + 0xb0, 0, 0, 25, 7,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RX_EYESCAN_INIT_PHASE_OFFSET"),
    HILINK_REG_DEF(H25_RX_EYESCAN_INIT_VOLTAGE_OFFSETf,               RX_CSR44r,  RX_BASE + 0xb0, 0, 0, 16, 9,  0x800,    0x000,      HILINK_REG_VER_25BP,  "RX_EYESCAN_INIT_VOLTAGE_OFFSET"),
    HILINK_REG_DEF(H25_RX_EYESCAN_BITMASK_SELf,                       RX_CSR44r,  RX_BASE + 0xb0, 0, 0, 12, 4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_EYESCAN_BITMASK_SEL"),
    HILINK_REG_DEF(H25_RX_EYESCAN_PATTERN0f,                          RX_CSR44r,  RX_BASE + 0xb0, 0, 0, 9,  3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_EYESCAN_PATTERN0"),
    HILINK_REG_DEF(H25_RX_EYESCAN_PATTERN1f,                          RX_CSR44r,  RX_BASE + 0xb0, 0, 0, 6,  3,  0x800,    0x2,        HILINK_REG_VER_25BP,  "RX_EYESCAN_PATTERN1"),
    HILINK_REG_DEF(H25_RX_EYESCAN_MASKf,                              RX_CSR44r,  RX_BASE + 0xb0, 0, 0, 3,  3,  0x800,    0x5,        HILINK_REG_VER_25BP,  "RX_EYESCAN_MASK"),
    HILINK_REG_DEF(H25_RX_EYESCAN_MODEf,                              RX_CSR44r,  RX_BASE + 0xb0, 0, 0, 1,  2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_EYESCAN_MODE"),
    HILINK_REG_DEF(H25_RX_EYESCAN_STARTf,                             RX_CSR44r,  RX_BASE + 0xb0, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_EYESCAN_START"),
    HILINK_REG_DEF(H25_RX_CSR45_ALLf,                                 RX_CSR45r,  RX_BASE + 0xb4, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR45"),
    HILINK_REG_DEF(H25_RX_EYESCAN_WINf,                               RX_CSR45r,  RX_BASE + 0xb4, 0, 0, 23, 5,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RX_EYESCAN_WIN"),
    HILINK_REG_DEF(H25_RX_EYESCAN_THRf,                               RX_CSR45r,  RX_BASE + 0xb4, 0, 0, 0,  23, 0x800,    0x000000,   HILINK_REG_VER_25BP,  "RX_EYESCAN_THR"),
    HILINK_REG_DEF(H25_RX_CSR46_ALLf,                                 RX_CSR46r,  RX_BASE + 0xb8, 1, 0, 0,  32, 0x800,    0x05400000, HILINK_REG_VER_25BP,  "RX_CSR46"),
    HILINK_REG_DEF(H25_RX_EYESCAN_MVISI_SELf,                         RX_CSR46r,  RX_BASE + 0xb8, 0, 0, 27, 5,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RX_EYESCAN_MVISI_SEL"),
    HILINK_REG_DEF(H25_RX_EYESCAN_PATH_SELECTf,                       RX_CSR46r,  RX_BASE + 0xb8, 0, 0, 23, 4,  0x800,    0xA,        HILINK_REG_VER_25BP,  "RX_EYESCAN_PATH_SELECT"),
    HILINK_REG_DEF(H25_RX_EYESCAN_PHASE_AUTO_ENf,                     RX_CSR46r,  RX_BASE + 0xb8, 0, 0, 22, 1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_EYESCAN_PHASE_AUTO_EN"),
    HILINK_REG_DEF(H25_RX_EYESCAN_CONTINE_ENf,                        RX_CSR46r,  RX_BASE + 0xb8, 0, 0, 21, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_EYESCAN_CONTINE_EN"),
    HILINK_REG_DEF(H25_RX_EYESCAN_WAIT_MON_TIMERf,                    RX_CSR46r,  RX_BASE + 0xb8, 0, 0, 17, 4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_EYESCAN_WAIT_MON_TIMER"),
    HILINK_REG_DEF(H25_RX_EYESCAN_PATH_UPDATE_ENf,                    RX_CSR46r,  RX_BASE + 0xb8, 0, 0, 16, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_EYESCAN_PATH_UPDATE_EN"),
    HILINK_REG_DEF(H25_RX_EYESCAN_PATTERN_UPDATE_ENf,                 RX_CSR46r,  RX_BASE + 0xb8, 0, 0, 15, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_EYESCAN_PATTERN_UPDATE_EN"),
    HILINK_REG_DEF(H25_RX_EYESCAN_RECOVER_ENf,                        RX_CSR46r,  RX_BASE + 0xb8, 0, 0, 14, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_EYESCAN_RECOVER_EN"),
    HILINK_REG_DEF(H25_RX_EYESCAN_LOS_THRf,                           RX_CSR46r,  RX_BASE + 0xb8, 0, 0, 5,  9,  0x800,    0x000,      HILINK_REG_VER_25BP,  "RX_EYESCAN_LOS_THR"),
    HILINK_REG_DEF(H25_RX_EYESCAN_CORNERGRDENf,                       RX_CSR46r,  RX_BASE + 0xb8, 0, 0, 4,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_EYESCAN_CORNERGRDEN"),
    HILINK_REG_DEF(H25_RX_EYESCAN_H0_POLARITYf,                       RX_CSR46r,  RX_BASE + 0xb8, 0, 0, 3,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_EYESCAN_H0_POLARITY"),
    HILINK_REG_DEF(H25_RX_EYESCAN_H1_POLARITYf,                       RX_CSR46r,  RX_BASE + 0xb8, 0, 0, 2,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_EYESCAN_H1_POLARITY"),
    HILINK_REG_DEF(H25_RX_EYESCAN_LOS_ENf,                            RX_CSR46r,  RX_BASE + 0xb8, 0, 0, 1,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_EYESCAN_LOS_EN"),
    HILINK_REG_DEF(H25_RX_EYESCAN_CLRf,                               RX_CSR46r,  RX_BASE + 0xb8, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_EYESCAN_CLR"),
    HILINK_REG_DEF(H25_RX_CSR47_ALLf,                                 RX_CSR47r,  RX_BASE + 0xbc, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR47"),
    HILINK_REG_DEF(H25_RX_EYESCAN_PATTERN_UPDATE_MODEf,               RX_CSR47r,  RX_BASE + 0xbc, 0, 0, 24, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_EYESCAN_PATTERN_UPDATE_MODE"),
    HILINK_REG_DEF(H25_RX_EYESCAN_FSM_CLR_ENf,                        RX_CSR47r,  RX_BASE + 0xbc, 0, 0, 23, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_EYESCAN_FSM_CLR_EN"),
    HILINK_REG_DEF(H25_RX_EYESCAN_INIT_STEPf,                         RX_CSR47r,  RX_BASE + 0xbc, 0, 0, 20, 3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_EYESCAN_INIT_STEP"),
    HILINK_REG_DEF(H25_RX_EYESCAN_INIT_BYPASSf,                       RX_CSR47r,  RX_BASE + 0xbc, 0, 0, 19, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_EYESCAN_INIT_BYPASS"),
    HILINK_REG_DEF(H25_RX_EYESCAN_INIT_DIRf,                          RX_CSR47r,  RX_BASE + 0xbc, 0, 0, 18, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_EYESCAN_INIT_DIR"),
    HILINK_REG_DEF(H25_RX_EYESCAN_MAXf,                               RX_CSR47r,  RX_BASE + 0xbc, 0, 0, 9,  9,  0x800,    0x000,      HILINK_REG_VER_25BP,  "RX_EYESCAN_MAX"),
    HILINK_REG_DEF(H25_RX_EYESCAN_MINf,                               RX_CSR47r,  RX_BASE + 0xbc, 0, 0, 0,  9,  0x800,    0x000,      HILINK_REG_VER_25BP,  "RX_EYESCAN_MIN"),
    HILINK_REG_DEF(H25_RX_CSR48_ALLf,                                 RX_CSR48r,  RX_BASE + 0xc0, 1, 0, 0,  32, 0x800,    0x80000000, HILINK_REG_VER_25BP,  "RX_CSR48"),
    HILINK_REG_DEF(H25_RX_EYESCAN_DONEf,                              RX_CSR48r,  RX_BASE + 0xc0, 0, 0, 31, 1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_EYESCAN_DONE"),
    HILINK_REG_DEF(H25_RX_EYESCAN_ERR_RATEf,                          RX_CSR48r,  RX_BASE + 0xc0, 0, 0, 0,  31, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_EYESCAN_ERR_RATE"),
    HILINK_REG_DEF(H25_RX_CSR49_ALLf,                                 RX_CSR49r,  RX_BASE + 0xc4, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR49"),
    HILINK_REG_DEF(H25_RX_EYESCAN_CORNER0f,                           RX_CSR49r,  RX_BASE + 0xc4, 0, 0, 9,  9,  0x800,    0x000,      HILINK_REG_VER_25BP,  "RX_EYESCAN_CORNER0"),
    HILINK_REG_DEF(H25_RX_EYESCAN_CORNER1f,                           RX_CSR49r,  RX_BASE + 0xc4, 0, 0, 0,  9,  0x800,    0x000,      HILINK_REG_VER_25BP,  "RX_EYESCAN_CORNER1"),
    HILINK_REG_DEF(H25_RX_CSR50_ALLf,                                 RX_CSR50r,  RX_BASE + 0xc8, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR50"),
    HILINK_REG_DEF(H25_RX_EYESCAN_ISIM3f,                             RX_CSR50r,  RX_BASE + 0xc8, 0, 0, 16, 16, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "RX_EYESCAN_ISIM3"),
    HILINK_REG_DEF(H25_RX_EYESCAN_ISIM2f,                             RX_CSR50r,  RX_BASE + 0xc8, 0, 0, 0,  16, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "RX_EYESCAN_ISIM2"),
    HILINK_REG_DEF(H25_RX_CSR51_ALLf,                                 RX_CSR51r,  RX_BASE + 0xcc, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR51"),
    HILINK_REG_DEF(H25_RX_EYESCAN_ISIM1f,                             RX_CSR51r,  RX_BASE + 0xcc, 0, 0, 16, 16, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "RX_EYESCAN_ISIM1"),
    HILINK_REG_DEF(H25_RX_EYESCAN_ISI0f,                              RX_CSR51r,  RX_BASE + 0xcc, 0, 0, 0,  16, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "RX_EYESCAN_ISI0"),
    HILINK_REG_DEF(H25_RX_CSR52_ALLf,                                 RX_CSR52r,  RX_BASE + 0xd0, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR52"),
    HILINK_REG_DEF(H25_RX_EYESCAN_ISI1f,                              RX_CSR52r,  RX_BASE + 0xd0, 0, 0, 16, 16, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "RX_EYESCAN_ISI1"),
    HILINK_REG_DEF(H25_RX_EYESCAN_ISI2f,                              RX_CSR52r,  RX_BASE + 0xd0, 0, 0, 0,  16, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "RX_EYESCAN_ISI2"),
    HILINK_REG_DEF(H25_RX_CSR53_ALLf,                                 RX_CSR53r,  RX_BASE + 0xd4, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR53"),
    HILINK_REG_DEF(H25_RX_EYESCAN_ISI3f,                              RX_CSR53r,  RX_BASE + 0xd4, 0, 0, 16, 16, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "RX_EYESCAN_ISI3"),
    HILINK_REG_DEF(H25_RX_EYESCAN_ISI4f,                              RX_CSR53r,  RX_BASE + 0xd4, 0, 0, 0,  16, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "RX_EYESCAN_ISI4"),
    HILINK_REG_DEF(H25_RX_CSR54_ALLf,                                 RX_CSR54r,  RX_BASE + 0xd8, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR54"),
    HILINK_REG_DEF(H25_RX_EYESCAN_ISI5f,                              RX_CSR54r,  RX_BASE + 0xd8, 0, 0, 16, 16, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "RX_EYESCAN_ISI5"),
    HILINK_REG_DEF(H25_RX_EYESCAN_ISI6f,                              RX_CSR54r,  RX_BASE + 0xd8, 0, 0, 0,  16, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "RX_EYESCAN_ISI6"),
    HILINK_REG_DEF(H25_RX_CSR55_ALLf,                                 RX_CSR55r,  RX_BASE + 0xdc, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR55"),
    HILINK_REG_DEF(H25_RX_EYESCAN_ISI7f,                              RX_CSR55r,  RX_BASE + 0xdc, 0, 0, 16, 16, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "RX_EYESCAN_ISI7"),
    HILINK_REG_DEF(H25_RX_EYESCAN_ISI8f,                              RX_CSR55r,  RX_BASE + 0xdc, 0, 0, 0,  16, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "RX_EYESCAN_ISI8"),
    HILINK_REG_DEF(H25_RX_CSR56_ALLf,                                 RX_CSR56r,  RX_BASE + 0xe0, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR56"),
    HILINK_REG_DEF(H25_RX_EMCTRL_CURR_STf,                            RX_CSR56r,  RX_BASE + 0xe0, 0, 0, 16, 3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_EMCTRL_CURR_ST"),
    HILINK_REG_DEF(H25_RX_EYESCAN_MVISIf,                             RX_CSR56r,  RX_BASE + 0xe0, 0, 0, 0,  16, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "RX_EYESCAN_MVISI"),
    HILINK_REG_DEF(H25_RX_CSR57_ALLf,                                 RX_CSR57r,  RX_BASE + 0xe4, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR57"),
    HILINK_REG_DEF(H25_RX_EYESCAN_DFE_VTH_OFFSET_2f,                  RX_CSR57r,  RX_BASE + 0xe4, 0, 0, 9,  9,  0x800,    0x000,      HILINK_REG_VER_25BP,  "RX_EYESCAN_DFE_VTH_OFFSET_2"),
    HILINK_REG_DEF(H25_RX_EYESCAN_DFE_VTH_OFFSET_1f,                  RX_CSR57r,  RX_BASE + 0xe4, 0, 0, 0,  9,  0x800,    0x000,      HILINK_REG_VER_25BP,  "RX_EYESCAN_DFE_VTH_OFFSET_1"),
    HILINK_REG_DEF(H25_RX_CSR58_ALLf,                                 RX_CSR58r,  RX_BASE + 0xe8, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR58"),
    HILINK_REG_DEF(H25_RX_CALIB_PWM_HSDECT_DETE_BIT1_NUMf,            RX_CSR58r,  RX_BASE + 0xe8, 0, 0, 16, 16, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "RX_CALIB_PWM_HSDECT_DETE_BIT1_NUM"),
    HILINK_REG_DEF(H25_RX_CALIB_DETE_BIT1_NUMf,                       RX_CSR58r,  RX_BASE + 0xe8, 0, 0, 0,  16, 0x800,    0x0000,     HILINK_REG_VER_25BP,  "RX_CALIB_DETE_BIT1_NUM"),
    HILINK_REG_DEF(H25_RX_CSR59_ALLf,                                 RX_CSR59r,  RX_BASE + 0xec, 1, 0, 0,  32, 0x800,    0x0007F000, HILINK_REG_VER_25BP,  "RX_CSR59"),
    HILINK_REG_DEF(H25_RX_CALIB_WARNINGf,                             RX_CSR59r,  RX_BASE + 0xec, 0, 0, 31, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CALIB_WARNING"),
    HILINK_REG_DEF(H25_RX_CALIB_DONEf,                                RX_CSR59r,  RX_BASE + 0xec, 0, 0, 30, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CALIB_DONE"),
    HILINK_REG_DEF(H25_RX_CALIB_STATUSf,                              RX_CSR59r,  RX_BASE + 0xec, 0, 0, 27, 3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CALIB_STATUS"),
    HILINK_REG_DEF(H25_RX_CALIB_CODE_MINf,                            RX_CSR59r,  RX_BASE + 0xec, 0, 0, 19, 8,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RX_CALIB_CODE_MIN"),
    HILINK_REG_DEF(H25_RX_CALIB_CODE_MAXf,                            RX_CSR59r,  RX_BASE + 0xec, 0, 0, 11, 8,  0x800,    0xFE,       HILINK_REG_VER_25BP,  "RX_CALIB_CODE_MAX"),
    HILINK_REG_DEF(H25_RX_CALIB_MAX_MIN_CODE_SELf,                    RX_CSR59r,  RX_BASE + 0xec, 0, 0, 10, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CALIB_MAX_MIN_CODE_SEL"),
    HILINK_REG_DEF(H25_RX_CALIB_SELf,                                 RX_CSR59r,  RX_BASE + 0xec, 0, 0, 6,  4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CALIB_SEL"),
    HILINK_REG_DEF(H25_RX_CALIB_WINDOWf,                              RX_CSR59r,  RX_BASE + 0xec, 0, 0, 4,  2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CALIB_WINDOW"),
    HILINK_REG_DEF(H25_RX_CALIB_DIRECTIONf,                           RX_CSR59r,  RX_BASE + 0xec, 0, 0, 3,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CALIB_DIRECTION"),
    HILINK_REG_DEF(H25_RX_CALIB_MODEf,                                RX_CSR59r,  RX_BASE + 0xec, 0, 0, 2,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CALIB_MODE"),
    HILINK_REG_DEF(H25_RX_CALIB_DETE_STARTf,                          RX_CSR59r,  RX_BASE + 0xec, 0, 0, 1,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CALIB_DETE_START"),
    HILINK_REG_DEF(H25_RX_CALIB_STARTf,                               RX_CSR59r,  RX_BASE + 0xec, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CALIB_START"),
    HILINK_REG_DEF(H25_RX_CSR60_ALLf,                                 RX_CSR60r,  RX_BASE + 0xf0, 1, 0, 0,  32, 0x800,    0x0000000A, HILINK_REG_VER_25BP,  "RX_CSR60"),
    HILINK_REG_DEF(H25_RX_DFE_CEN_WAIT_TIMEf,                         RX_CSR60r,  RX_BASE + 0xf0, 0, 0, 16, 2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_DFE_CEN_WAIT_TIME"),
    HILINK_REG_DEF(H25_RX_CALIB_TIMER_EXPf,                           RX_CSR60r,  RX_BASE + 0xf0, 0, 0, 14, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CALIB_TIMER_EXP"),
    HILINK_REG_DEF(H25_RX_CALIB_TIMERf,                               RX_CSR60r,  RX_BASE + 0xf0, 0, 0, 0,  14, 0x800,    0x000A,     HILINK_REG_VER_25BP,  "RX_CALIB_TIMER"),
    HILINK_REG_DEF(H25_RX_CSR61_ALLf,                                 RX_CSR61r,  RX_BASE + 0xf4, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR61"),
    HILINK_REG_DEF(H25_RXDFE_CEN_I_PLUS_LAT_OFST_DACf,                RX_CSR61r,  RX_BASE + 0xf4, 0, 0, 8,  8,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RXDFE_CEN_I_PLUS_LAT_OFST_DAC"),
    HILINK_REG_DEF(H25_RXDFE_CEN_I_MINUS_LAT_OFST_DACf,               RX_CSR61r,  RX_BASE + 0xf4, 0, 0, 0,  8,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RXDFE_CEN_I_MINUS_LAT_OFST_DAC"),
    HILINK_REG_DEF(H25_RX_CSR62_ALLf,                                 RX_CSR62r,  RX_BASE + 0xf8, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR62"),
    HILINK_REG_DEF(H25_RXDFE_CEN_IB_PLUS_LAT_OFST_DACf,               RX_CSR62r,  RX_BASE + 0xf8, 0, 0, 24, 8,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RXDFE_CEN_IB_PLUS_LAT_OFST_DAC"),
    HILINK_REG_DEF(H25_RXDFE_CEN_IB_MINUS_LAT_OFST_DACf,              RX_CSR62r,  RX_BASE + 0xf8, 0, 0, 16, 8,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RXDFE_CEN_IB_MINUS_LAT_OFST_DAC"),
    HILINK_REG_DEF(H25_RXDFE_CEN_Q_PLUS_LAT_OFST_DACf,                RX_CSR62r,  RX_BASE + 0xf8, 0, 0, 8,  8,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RXDFE_CEN_Q_PLUS_LAT_OFST_DAC"),
    HILINK_REG_DEF(H25_RXDFE_CEN_Q_MINUS_LAT_OFST_DACf,               RX_CSR62r,  RX_BASE + 0xf8, 0, 0, 0,  8,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RXDFE_CEN_Q_MINUS_LAT_OFST_DAC"),
    HILINK_REG_DEF(H25_RX_CSR63_ALLf,                                 RX_CSR63r,  RX_BASE + 0xfc, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR63"),
    HILINK_REG_DEF(H25_RXDFE_CEN_QB_PLUS_LAT_OFST_DACf,               RX_CSR63r,  RX_BASE + 0xfc, 0, 0, 24, 8,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RXDFE_CEN_QB_PLUS_LAT_OFST_DAC"),
    HILINK_REG_DEF(H25_RXDFE_CEN_QB_MINUS_LAT_OFST_DACf,              RX_CSR63r,  RX_BASE + 0xfc, 0, 0, 16, 8,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RXDFE_CEN_QB_MINUS_LAT_OFST_DAC"),
    HILINK_REG_DEF(H25_RXDFE_EDG_I_LAT_OFST_DACf,                     RX_CSR63r,  RX_BASE + 0xfc, 0, 0, 8,  8,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RXDFE_EDG_I_LAT_OFST_DAC"),
    HILINK_REG_DEF(H25_RXDFE_EDG_IB_LAT_OFST_DACf,                    RX_CSR63r,  RX_BASE + 0xfc, 0, 0, 0,  8,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RXDFE_EDG_IB_LAT_OFST_DAC"),
    HILINK_REG_DEF(H25_RX_CSR64_ALLf,                                 RX_CSR64r,  RX_BASE + 0x100, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR64"),
    HILINK_REG_DEF(H25_RXDFE_EDG_Q_LAT_OFST_DACf,                     RX_CSR64r,  RX_BASE + 0x100, 0, 0, 24, 8,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RXDFE_EDG_Q_LAT_OFST_DAC"),
    HILINK_REG_DEF(H25_RXDFE_EDG_QB_LAT_OFST_DACf,                    RX_CSR64r,  RX_BASE + 0x100, 0, 0, 16, 8,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RXDFE_EDG_QB_LAT_OFST_DAC"),
    HILINK_REG_DEF(H25_RXDFE_MON_I_LAT_OFST_DACf,                     RX_CSR64r,  RX_BASE + 0x100, 0, 0, 8,  8,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RXDFE_MON_I_LAT_OFST_DAC"),
    HILINK_REG_DEF(H25_RXDFE_MON_IB_LAT_OFST_DACf,                    RX_CSR64r,  RX_BASE + 0x100, 0, 0, 0,  8,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RXDFE_MON_IB_LAT_OFST_DAC"),
    HILINK_REG_DEF(H25_RX_CSR65_ALLf,                                 RX_CSR65r,  RX_BASE + 0x104, 1, 0, 0,  32, 0x800,    0x0000152A, HILINK_REG_VER_25BP,  "RX_CSR65"),
    HILINK_REG_DEF(H25_RXDFE_CEN_I_PLUS_LAT_OFST_DAC_CM_CODEf,        RX_CSR65r,  RX_BASE + 0x104, 0, 0, 7,  7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_CEN_I_PLUS_LAT_OFST_DAC_CM_CODE"),
    HILINK_REG_DEF(H25_RXDFE_CEN_I_MINUS_LAT_OFST_DAC_CM_CODEf,       RX_CSR65r,  RX_BASE + 0x104, 0, 0, 0,  7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_CEN_I_MINUS_LAT_OFST_DAC_CM_CODE"),
    HILINK_REG_DEF(H25_RX_CSR66_ALLf,                                 RX_CSR66r,  RX_BASE + 0x108, 1, 0, 0,  32, 0x800,    0x054A952A, HILINK_REG_VER_25BP,  "RX_CSR66"),
    HILINK_REG_DEF(H25_RXDFE_CEN_IB_PLUS_LAT_OFST_DAC_CM_CODEf,       RX_CSR66r,  RX_BASE + 0x108, 0, 0, 21, 7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_CEN_IB_PLUS_LAT_OFST_DAC_CM_CODE"),
    HILINK_REG_DEF(H25_RXDFE_CEN_IB_MINUS_LAT_OFST_DAC_CM_CODEf,      RX_CSR66r,  RX_BASE + 0x108, 0, 0, 14, 7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_CEN_IB_MINUS_LAT_OFST_DAC_CM_CODE"),
    HILINK_REG_DEF(H25_RXDFE_CEN_Q_PLUS_LAT_OFST_DAC_CM_CODEf,        RX_CSR66r,  RX_BASE + 0x108, 0, 0, 7,  7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_CEN_Q_PLUS_LAT_OFST_DAC_CM_CODE"),
    HILINK_REG_DEF(H25_RXDFE_CEN_Q_MINUS_LAT_OFST_DAC_CM_CODEf,       RX_CSR66r,  RX_BASE + 0x108, 0, 0, 0,  7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_CEN_Q_MINUS_LAT_OFST_DAC_CM_CODE"),
    HILINK_REG_DEF(H25_RX_CSR67_ALLf,                                 RX_CSR67r,  RX_BASE + 0x10c, 1, 0, 0,  32, 0x800,    0x054A952A, HILINK_REG_VER_25BP,  "RX_CSR67"),
    HILINK_REG_DEF(H25_RXDFE_CEN_QB_PLUS_LAT_OFST_DAC_CM_CODEf,       RX_CSR67r,  RX_BASE + 0x10c, 0, 0, 21, 7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_CEN_QB_PLUS_LAT_OFST_DAC_CM_CODE"),
    HILINK_REG_DEF(H25_RXDFE_CEN_QB_MINUS_LAT_OFST_DAC_CM_CODEf,      RX_CSR67r,  RX_BASE + 0x10c, 0, 0, 14, 7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_CEN_QB_MINUS_LAT_OFST_DAC_CM_CODE"),
    HILINK_REG_DEF(H25_RXDFE_EDG_I_LAT_OFST_DAC_CM_CODEf,             RX_CSR67r,  RX_BASE + 0x10c, 0, 0, 7,  7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_EDG_I_LAT_OFST_DAC_CM_CODE"),
    HILINK_REG_DEF(H25_RXDFE_EDG_IB_LAT_OFST_DAC_CM_CODEf,            RX_CSR67r,  RX_BASE + 0x10c, 0, 0, 0,  7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_EDG_IB_LAT_OFST_DAC_CM_CODE"),
    HILINK_REG_DEF(H25_RX_CSR68_ALLf,                                 RX_CSR68r,  RX_BASE + 0x110, 1, 0, 0,  32, 0x800,    0x054A952A, HILINK_REG_VER_25BP,  "RX_CSR68"),
    HILINK_REG_DEF(H25_RXDFE_EGE_Q_LAT_OFST_DAC_CM_CODEf,             RX_CSR68r,  RX_BASE + 0x110, 0, 0, 21, 7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_EGE_Q_LAT_OFST_DAC_CM_CODE"),
    HILINK_REG_DEF(H25_RXDFE_DGE_QB_LAT_OFST_DAC_CM_CODEf,            RX_CSR68r,  RX_BASE + 0x110, 0, 0, 14, 7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_DGE_QB_LAT_OFST_DAC_CM_CODE"),
    HILINK_REG_DEF(H25_RXDFE_MON_I_LAT_OFST_DAC_CM_CODEf,             RX_CSR68r,  RX_BASE + 0x110, 0, 0, 7,  7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_MON_I_LAT_OFST_DAC_CM_CODE"),
    HILINK_REG_DEF(H25_RXDFE_MON_IB_LAT_OFST_DAC_CM_CODEf,            RX_CSR68r,  RX_BASE + 0x110, 0, 0, 0,  7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_MON_IB_LAT_OFST_DAC_CM_CODE"),
    HILINK_REG_DEF(H25_RX_CSR69_ALLf,                                 RX_CSR69r,  RX_BASE + 0x114, 1, 0, 0,  32, 0x800,    0x00005555, HILINK_REG_VER_25BP,  "RX_CSR69"),
    HILINK_REG_DEF(H25_RXDFE_CEN_VTHMf,                               RX_CSR69r,  RX_BASE + 0x114, 0, 0, 8,  8,  0x800,    0x55,       HILINK_REG_VER_25BP,  "RXDFE_CEN_VTHM"),
    HILINK_REG_DEF(H25_RXDFE_CEN_VTHPf,                               RX_CSR69r,  RX_BASE + 0x114, 0, 0, 0,  8,  0x800,    0x55,       HILINK_REG_VER_25BP,  "RXDFE_CEN_VTHP"),
    HILINK_REG_DEF(H25_RX_CSR70_ALLf,                                 RX_CSR70r,  RX_BASE + 0x118, 1, 0, 0,  32, 0x800,    0x55555555, HILINK_REG_VER_25BP,  "RX_CSR70"),
    HILINK_REG_DEF(H25_RXDFE_MON_I_VTHP_CODEf,                        RX_CSR70r,  RX_BASE + 0x118, 0, 0, 24, 8,  0x800,    0x55,       HILINK_REG_VER_25BP,  "RXDFE_MON_I_VTHP_CODE"),
    HILINK_REG_DEF(H25_RXDFE_MON_I_VTHM_CODEf,                        RX_CSR70r,  RX_BASE + 0x118, 0, 0, 16, 8,  0x800,    0x55,       HILINK_REG_VER_25BP,  "RXDFE_MON_I_VTHM_CODE"),
    HILINK_REG_DEF(H25_RXDFE_MON_Q_VTHP_CODEf,                        RX_CSR70r,  RX_BASE + 0x118, 0, 0, 8,  8,  0x800,    0x55,       HILINK_REG_VER_25BP,  "RXDFE_MON_Q_VTHP_CODE"),
    HILINK_REG_DEF(H25_RXDFE_MON_Q_VTHM_CODEf,                        RX_CSR70r,  RX_BASE + 0x118, 0, 0, 0,  8,  0x800,    0x55,       HILINK_REG_VER_25BP,  "RXDFE_MON_Q_VTHM_CODE"),
    HILINK_REG_DEF(H25_RX_CSR71_ALLf,                                 RX_CSR71r,  RX_BASE + 0x11c, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR71"),
    HILINK_REG_DEF(H25_RX_CSR72_ALLf,                                 RX_CSR72r,  RX_BASE + 0x120, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR72"),
    HILINK_REG_DEF(H25_RX_SOFT_INT_SOURCEf,                           RX_CSR72r,  RX_BASE + 0x120, 0, 0, 9,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_SOFT_INT_SOURCE"),
    HILINK_REG_DEF(H25_RX_SDPI_ERROR_INT_SOURCEf,                     RX_CSR72r,  RX_BASE + 0x120, 0, 0, 8,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_SDPI_ERROR_INT_SOURCE"),
    HILINK_REG_DEF(H25_RX_EYESCAN_LOS_INT_SOURCEf,                    RX_CSR72r,  RX_BASE + 0x120, 0, 0, 7,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_EYESCAN_LOS_INT_SOURCE"),
    HILINK_REG_DEF(H25_RX_FSM_WAIT_OUT_FLAG_INT_SOURCEf,              RX_CSR72r,  RX_BASE + 0x120, 0, 0, 6,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_FSM_WAIT_OUT_FLAG_INT_SOURCE"),
    HILINK_REG_DEF(H25_RX_FSM_APB_SLVERR_INT_SOURCEf,                 RX_CSR72r,  RX_BASE + 0x120, 0, 0, 5,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_FSM_APB_SLVERR_INT_SOURCE"),
    HILINK_REG_DEF(H25_RX_FSM_POINTER_ERROR_INT_SOURCEf,              RX_CSR72r,  RX_BASE + 0x120, 0, 0, 4,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_FSM_POINTER_ERROR_INT_SOURCE"),
    HILINK_REG_DEF(H25_RX_FSM_CMD_ERROR_INT_SOURCEf,                  RX_CSR72r,  RX_BASE + 0x120, 0, 0, 3,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_FSM_CMD_ERROR_INT_SOURCE"),
    HILINK_REG_DEF(H25_RX_CALIB_INT_SOURCEf,                          RX_CSR72r,  RX_BASE + 0x120, 0, 0, 2,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CALIB_INT_SOURCE"),
    HILINK_REG_DEF(H25_RX_CDR_STUCK_DET_UNLOCK_INT_SOURCEf,           RX_CSR72r,  RX_BASE + 0x120, 0, 0, 1,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CDR_STUCK_DET_UNLOCK_INT_SOURCE"),
    HILINK_REG_DEF(H25_RX_CDR_PPM_DET_UNLOCK_INT_SOURCEf,             RX_CSR72r,  RX_BASE + 0x120, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CDR_PPM_DET_UNLOCK_INT_SOURCE"),
    HILINK_REG_DEF(H25_RX_CSR73_ALLf,                                 RX_CSR73r,  RX_BASE + 0x124, 1, 0, 0,  32, 0x800,    0x000003FF, HILINK_REG_VER_25BP,  "RX_CSR73"),
    HILINK_REG_DEF(H25_RX_DTB_SELf,                                   RX_CSR73r,  RX_BASE + 0x124, 0, 0, 10, 4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_DTB_SEL"),
    HILINK_REG_DEF(H25_RX_SOFT_INT_MASKf,                             RX_CSR73r,  RX_BASE + 0x124, 0, 0, 9,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_SOFT_INT_MASK"),
    HILINK_REG_DEF(H25_RX_SDPI_ERROR_INT_MASKf,                       RX_CSR73r,  RX_BASE + 0x124, 0, 0, 8,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_SDPI_ERROR_INT_MASK"),
    HILINK_REG_DEF(H25_RX_EYESCAN_LOS_INT_MASKf,                      RX_CSR73r,  RX_BASE + 0x124, 0, 0, 7,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_EYESCAN_LOS_INT_MASK"),
    HILINK_REG_DEF(H25_RX_FSM_WAIT_OUT_FLAG_INT_MASKf,                RX_CSR73r,  RX_BASE + 0x124, 0, 0, 6,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_FSM_WAIT_OUT_FLAG_INT_MASK"),
    HILINK_REG_DEF(H25_RX_FSM_APB_SLVERR_INT_MASKf,                   RX_CSR73r,  RX_BASE + 0x124, 0, 0, 5,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_FSM_APB_SLVERR_INT_MASK"),
    HILINK_REG_DEF(H25_RX_FSM_POINTER_ERROR_INT_MASKf,                RX_CSR73r,  RX_BASE + 0x124, 0, 0, 4,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_FSM_POINTER_ERROR_INT_MASK"),
    HILINK_REG_DEF(H25_RX_FSM_CMD_ERROR_INT_MASKf,                    RX_CSR73r,  RX_BASE + 0x124, 0, 0, 3,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_FSM_CMD_ERROR_INT_MASK"),
    HILINK_REG_DEF(H25_RX_CALIB_INT_MASKf,                            RX_CSR73r,  RX_BASE + 0x124, 0, 0, 2,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_CALIB_INT_MASK"),
    HILINK_REG_DEF(H25_RX_CDR_STUCK_DET_UNLOCK_INT_MASKf,             RX_CSR73r,  RX_BASE + 0x124, 0, 0, 1,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_CDR_STUCK_DET_UNLOCK_INT_MASK"),
    HILINK_REG_DEF(H25_RX_CDR_PPM_DET_UNLOCK_INT_MASKf,               RX_CSR73r,  RX_BASE + 0x124, 0, 0, 0,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_CDR_PPM_DET_UNLOCK_INT_MASK"),
    HILINK_REG_DEF(H25_RX_CSR74_ALLf,                                 RX_CSR74r,  RX_BASE + 0x128, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR74"),
    HILINK_REG_DEF(H25_RX_SOFT_INTf,                                  RX_CSR74r,  RX_BASE + 0x128, 0, 0, 9,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_SOFT_INT"),
    HILINK_REG_DEF(H25_RX_SDPI_ERROR_INTf,                            RX_CSR74r,  RX_BASE + 0x128, 0, 0, 8,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_SDPI_ERROR_INT"),
    HILINK_REG_DEF(H25_RX_EYESCAN_LOS_INTf,                           RX_CSR74r,  RX_BASE + 0x128, 0, 0, 7,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_EYESCAN_LOS_INT"),
    HILINK_REG_DEF(H25_RX_FSM_WAIT_OUT_FLAG_INTf,                     RX_CSR74r,  RX_BASE + 0x128, 0, 0, 6,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_FSM_WAIT_OUT_FLAG_INT"),
    HILINK_REG_DEF(H25_RX_FSM_APB_SLVERR_INTf,                        RX_CSR74r,  RX_BASE + 0x128, 0, 0, 5,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_FSM_APB_SLVERR_INT"),
    HILINK_REG_DEF(H25_RX_FSM_POINTER_ERROR_INTf,                     RX_CSR74r,  RX_BASE + 0x128, 0, 0, 4,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_FSM_POINTER_ERROR_INT"),
    HILINK_REG_DEF(H25_RX_FSM_CMD_ERROR_INTf,                         RX_CSR74r,  RX_BASE + 0x128, 0, 0, 3,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_FSM_CMD_ERROR_INT"),
    HILINK_REG_DEF(H25_RX_CALIB_INTf,                                 RX_CSR74r,  RX_BASE + 0x128, 0, 0, 2,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CALIB_INT"),
    HILINK_REG_DEF(H25_RX_CDR_STUCK_DET_UNLOCK_INTf,                  RX_CSR74r,  RX_BASE + 0x128, 0, 0, 1,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CDR_STUCK_DET_UNLOCK_INT"),
    HILINK_REG_DEF(H25_RX_CDR_PPM_DET_UNLOCK_INTf,                    RX_CSR74r,  RX_BASE + 0x128, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CDR_PPM_DET_UNLOCK_INT"),
    HILINK_REG_DEF(H25_RX_CSR75_ALLf,                                 RX_CSR75r,  RX_BASE + 0x12c, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR75"),
    HILINK_REG_DEF(H25_RX_DIG_SPARE0f,                                RX_CSR75r,  RX_BASE + 0x12c, 0, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_DIG_SPARE0"),
    HILINK_REG_DEF(H25_RX_CSR76_ALLf,                                 RX_CSR76r,  RX_BASE + 0x130, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR76"),
    HILINK_REG_DEF(H25_RX_DIG_SPARE1f,                                RX_CSR76r,  RX_BASE + 0x130, 0, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_DIG_SPARE1"),
    HILINK_REG_DEF(H25_RX_CSR77_ALLf,                                 RX_CSR77r,  RX_BASE + 0x134, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR77"),
    HILINK_REG_DEF(H25_RX_CSR78_ALLf,                                 RX_CSR78r,  RX_BASE + 0x138, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR78"),
    HILINK_REG_DEF(H25_RX_CSR79_ALLf,                                 RX_CSR79r,  RX_BASE + 0x13c, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR79"),
    HILINK_REG_DEF(H25_RX_CSR80_ALLf,                                 RX_CSR80r,  RX_BASE + 0x140, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR80"),
    HILINK_REG_DEF(H25_RX_SPAREf,                                     RX_CSR80r,  RX_BASE + 0x140, 0, 0, 0,  8,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RX_SPARE"),
    HILINK_REG_DEF(H25_RX_CSR81_ALLf,                                 RX_CSR81r,  RX_BASE + 0x144, 1, 0, 0,  32, 0x800,    0x0000A800, HILINK_REG_VER_25BP,  "RX_CSR81"),
    HILINK_REG_DEF(H25_RXCTLE_BYPASS_ENf,                             RX_CSR81r,  RX_BASE + 0x144, 0, 0, 27, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCTLE_BYPASS_EN"),
    HILINK_REG_DEF(H25_RXDFE_TAP2_PWRDNBf,                            RX_CSR81r,  RX_BASE + 0x144, 0, 0, 26, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDFE_TAP2_PWRDNB"),
    HILINK_REG_DEF(H25_RXDFE_MON_VTH_PWRDNBf,                         RX_CSR81r,  RX_BASE + 0x144, 0, 0, 25, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDFE_MON_VTH_PWRDNB"),
    HILINK_REG_DEF(H25_RXDFE_CEN_TAP1_PWRDNBf,                        RX_CSR81r,  RX_BASE + 0x144, 0, 0, 24, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDFE_CEN_TAP1_PWRDNB"),
    HILINK_REG_DEF(H25_RXDFE_CM_COARSEALIGN_ENf,                      RX_CSR81r,  RX_BASE + 0x144, 0, 0, 23, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDFE_CM_COARSEALIGN_EN"),
    HILINK_REG_DEF(H25_RXCLKLDO_BLEED_ENf,                            RX_CSR81r,  RX_BASE + 0x144, 0, 0, 22, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCLKLDO_BLEED_EN"),
    HILINK_REG_DEF(H25_RXCLKLDO_PGATE_PWRDNBf,                        RX_CSR81r,  RX_BASE + 0x144, 0, 0, 21, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCLKLDO_PGATE_PWRDNB"),
    HILINK_REG_DEF(H25_RXCLKLDO_PWRDNBf,                              RX_CSR81r,  RX_BASE + 0x144, 0, 0, 20, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCLKLDO_PWRDNB"),
    HILINK_REG_DEF(H25_RXATT_VCM_PWRDNBf,                             RX_CSR81r,  RX_BASE + 0x144, 0, 0, 19, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXATT_VCM_PWRDNB"),
    HILINK_REG_DEF(H25_RXCTLE_ICONSTGM_PWRDNBf,                       RX_CSR81r,  RX_BASE + 0x144, 0, 0, 18, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCTLE_ICONSTGM_PWRDNB"),
    HILINK_REG_DEF(H25_RXCTLE_PWRDNBf,                                RX_CSR81r,  RX_BASE + 0x144, 0, 0, 17, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCTLE_PWRDNB"),
    HILINK_REG_DEF(H25_RXCTLE_EQ1_PWRDNBf,                            RX_CSR81r,  RX_BASE + 0x144, 0, 0, 16, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCTLE_EQ1_PWRDNB"),
    HILINK_REG_DEF(H25_RXCTLE_EQ1_NEGC_ENf,                           RX_CSR81r,  RX_BASE + 0x144, 0, 0, 15, 1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RXCTLE_EQ1_NEGC_EN"),
    HILINK_REG_DEF(H25_RXCTLE_EQ2_PWRDNBf,                            RX_CSR81r,  RX_BASE + 0x144, 0, 0, 14, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCTLE_EQ2_PWRDNB"),
    HILINK_REG_DEF(H25_RXCTLE_EQ2_NEGC_ENf,                           RX_CSR81r,  RX_BASE + 0x144, 0, 0, 13, 1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RXCTLE_EQ2_NEGC_EN"),
    HILINK_REG_DEF(H25_RXCTLE_VGA1_PWRDNBf,                           RX_CSR81r,  RX_BASE + 0x144, 0, 0, 12, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCTLE_VGA1_PWRDNB"),
    HILINK_REG_DEF(H25_RXCTLE_VGA1_NEGC_ENf,                          RX_CSR81r,  RX_BASE + 0x144, 0, 0, 11, 1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RXCTLE_VGA1_NEGC_EN"),
    HILINK_REG_DEF(H25_RXCTLE_MIDBAND_PWRDNBf,                        RX_CSR81r,  RX_BASE + 0x144, 0, 0, 10, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCTLE_MIDBAND_PWRDNB"),
    HILINK_REG_DEF(H25_RXSUMMER_PWRDNBf,                              RX_CSR81r,  RX_BASE + 0x144, 0, 0, 9,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXSUMMER_PWRDNB"),
    HILINK_REG_DEF(H25_RXSUMMER_CM_COMP_PWRDNBf,                      RX_CSR81r,  RX_BASE + 0x144, 0, 0, 8,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXSUMMER_CM_COMP_PWRDNB"),
    HILINK_REG_DEF(H25_RXSUMMER_I_PWRDNBf,                            RX_CSR81r,  RX_BASE + 0x144, 0, 0, 7,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXSUMMER_I_PWRDNB"),
    HILINK_REG_DEF(H25_RXSUMMER_Q_PWRDNBf,                            RX_CSR81r,  RX_BASE + 0x144, 0, 0, 6,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXSUMMER_Q_PWRDNB"),
    HILINK_REG_DEF(H25_RXDFE_LAT_OFST_DAC_PWRDNBf,                    RX_CSR81r,  RX_BASE + 0x144, 0, 0, 5,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDFE_LAT_OFST_DAC_PWRDNB"),
    HILINK_REG_DEF(H25_RXDFE_I_TAP_PWRDNBf,                           RX_CSR81r,  RX_BASE + 0x144, 0, 0, 4,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDFE_I_TAP_PWRDNB"),
    HILINK_REG_DEF(H25_RXDFE_Q_TAP_PWRDNBf,                           RX_CSR81r,  RX_BASE + 0x144, 0, 0, 3,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDFE_Q_TAP_PWRDNB"),
    HILINK_REG_DEF(H25_RXCP_DIV_PWRDNBf,                              RX_CSR81r,  RX_BASE + 0x144, 0, 0, 2,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCP_DIV_PWRDNB"),
    HILINK_REG_DEF(H25_RXCP_QDIV_PWRDNBf,                             RX_CSR81r,  RX_BASE + 0x144, 0, 0, 1,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCP_QDIV_PWRDNB"),
    HILINK_REG_DEF(H25_RXCP_QDIV_CEN_PWRDNBf,                         RX_CSR81r,  RX_BASE + 0x144, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCP_QDIV_CEN_PWRDNB"),
    HILINK_REG_DEF(H25_RX_CSR82_ALLf,                                 RX_CSR82r,  RX_BASE + 0x148, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR82"),
    HILINK_REG_DEF(H25_RXPI_CEN_PI_I_PWRDNBf,                         RX_CSR82r,  RX_BASE + 0x148, 0, 0, 20, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_CEN_PI_I_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_CEN_PREDRV_I_PWRDNBf,                     RX_CSR82r,  RX_BASE + 0x148, 0, 0, 19, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_CEN_PREDRV_I_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_CEN_PICORE_I_PWRDNBf,                     RX_CSR82r,  RX_BASE + 0x148, 0, 0, 18, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_CEN_PICORE_I_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_CEN_CML2CMOS_I_PWRDNBf,                   RX_CSR82r,  RX_BASE + 0x148, 0, 0, 17, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_CEN_CML2CMOS_I_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_CEN_PI_Q_PWRDNBf,                         RX_CSR82r,  RX_BASE + 0x148, 0, 0, 16, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_CEN_PI_Q_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_CEN_PREDRV_Q_PWRDNBf,                     RX_CSR82r,  RX_BASE + 0x148, 0, 0, 15, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_CEN_PREDRV_Q_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_CEN_PICORE_Q_PWRDNBf,                     RX_CSR82r,  RX_BASE + 0x148, 0, 0, 14, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_CEN_PICORE_Q_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_CEN_CML2CMOS_Q_PWRDNBf,                   RX_CSR82r,  RX_BASE + 0x148, 0, 0, 13, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_CEN_CML2CMOS_Q_PWRDNB"),
    HILINK_REG_DEF(H25_RXCP_QDIV_EDG_I_PWRDNBf,                       RX_CSR82r,  RX_BASE + 0x148, 0, 0, 12, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCP_QDIV_EDG_I_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_EDG_PI_I_PWRDNBf,                         RX_CSR82r,  RX_BASE + 0x148, 0, 0, 11, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_EDG_PI_I_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_EDG_PREDRV_I_PWRDNBf,                     RX_CSR82r,  RX_BASE + 0x148, 0, 0, 10, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_EDG_PREDRV_I_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_EDG_PREDRV_HALF_I_PWRDNBf,                RX_CSR82r,  RX_BASE + 0x148, 0, 0, 9,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_EDG_PREDRV_HALF_I_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_EDG_PICORE_I_PWRDNBf,                     RX_CSR82r,  RX_BASE + 0x148, 0, 0, 8,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_EDG_PICORE_I_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_EDG_PICORE_HALF_I_PWRDNBf,                RX_CSR82r,  RX_BASE + 0x148, 0, 0, 7,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_EDG_PICORE_HALF_I_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_EDG_CML2CMOS_I_PWRDNBf,                   RX_CSR82r,  RX_BASE + 0x148, 0, 0, 6,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_EDG_CML2CMOS_I_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_EDG_CML2CMOS_HALF_I_PWRDNBf,              RX_CSR82r,  RX_BASE + 0x148, 0, 0, 5,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_EDG_CML2CMOS_HALF_I_PWRDNB"),
    HILINK_REG_DEF(H25_RXDFE_CEN_MINUS_LAT_CLKI_PWRDNBf,              RX_CSR82r,  RX_BASE + 0x148, 0, 0, 4,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDFE_CEN_MINUS_LAT_CLKI_PWRDNB"),
    HILINK_REG_DEF(H25_RXDFE_CEN_PLUS_LAT_CLKI_PWRDNBf,               RX_CSR82r,  RX_BASE + 0x148, 0, 0, 3,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDFE_CEN_PLUS_LAT_CLKI_PWRDNB"),
    HILINK_REG_DEF(H25_RXDFE_CEN_MINUS_LAT_CLKQ_PWRDNBf,              RX_CSR82r,  RX_BASE + 0x148, 0, 0, 2,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDFE_CEN_MINUS_LAT_CLKQ_PWRDNB"),
    HILINK_REG_DEF(H25_RXDFE_CEN_PLUS_LAT_CLKQ_PWRDNBf,               RX_CSR82r,  RX_BASE + 0x148, 0, 0, 1,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDFE_CEN_PLUS_LAT_CLKQ_PWRDNB"),
    HILINK_REG_DEF(H25_RXCDR_PDIV_PWRDNBf,                            RX_CSR82r,  RX_BASE + 0x148, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCDR_PDIV_PWRDNB"),
    HILINK_REG_DEF(H25_RX_CSR83_ALLf,                                 RX_CSR83r,  RX_BASE + 0x14c, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR83"),
    HILINK_REG_DEF(H25_RXCP_QDIV_EDG_Q_PWRDNBf,                       RX_CSR83r,  RX_BASE + 0x14c, 0, 0, 23, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCP_QDIV_EDG_Q_PWRDNB"),
    HILINK_REG_DEF(H25_RXCP_QDIV_EDG_THREE_QUARTERS_Q_PWRDNBf,        RX_CSR83r,  RX_BASE + 0x14c, 0, 0, 22, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCP_QDIV_EDG_THREE_QUARTERS_Q_PWRDNB"),
    HILINK_REG_DEF(H25_RXCP_QDIV_EDG_HALF_Q_PWRDNBf,                  RX_CSR83r,  RX_BASE + 0x14c, 0, 0, 21, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCP_QDIV_EDG_HALF_Q_PWRDNB"),
    HILINK_REG_DEF(H25_RXCP_QDIV_EDG_QUARTER_Q_PWRDNBf,               RX_CSR83r,  RX_BASE + 0x14c, 0, 0, 20, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCP_QDIV_EDG_QUARTER_Q_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_EDG_PI_Q_PWRDNBf,                         RX_CSR83r,  RX_BASE + 0x14c, 0, 0, 19, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_EDG_PI_Q_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_EDG_PREDRV_Q_PWRDNBf,                     RX_CSR83r,  RX_BASE + 0x14c, 0, 0, 18, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_EDG_PREDRV_Q_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_EDG_PREDRV_S5_Q_PWRDNBf,                  RX_CSR83r,  RX_BASE + 0x14c, 0, 0, 17, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_EDG_PREDRV_S5_Q_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_EDG_PREDRV_S4_Q_PWRDNBf,                  RX_CSR83r,  RX_BASE + 0x14c, 0, 0, 16, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_EDG_PREDRV_S4_Q_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_EDG_PREDRV_S3_Q_PWRDNBf,                  RX_CSR83r,  RX_BASE + 0x14c, 0, 0, 15, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_EDG_PREDRV_S3_Q_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_EDG_PREDRV_HALF_Q_PWRDNBf,                RX_CSR83r,  RX_BASE + 0x14c, 0, 0, 14, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_EDG_PREDRV_HALF_Q_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_EDG_PREDRV_S2_Q_PWRDNBf,                  RX_CSR83r,  RX_BASE + 0x14c, 0, 0, 13, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_EDG_PREDRV_S2_Q_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_EDG_PREDRV_S1_Q_PWRDNBf,                  RX_CSR83r,  RX_BASE + 0x14c, 0, 0, 12, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_EDG_PREDRV_S1_Q_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_EDG_PICORE_Q_PWRDNBf,                     RX_CSR83r,  RX_BASE + 0x14c, 0, 0, 11, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_EDG_PICORE_Q_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_EDG_PICORE_THREE_QUARTERS_Q_PWRDNBf,      RX_CSR83r,  RX_BASE + 0x14c, 0, 0, 10, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_EDG_PICORE_THREE_QUARTERS_Q_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_EDG_PICORE_HALF_Q_PWRDNBf,                RX_CSR83r,  RX_BASE + 0x14c, 0, 0, 9,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_EDG_PICORE_HALF_Q_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_EDG_CML2CMOS_Q_PWRDNBf,                   RX_CSR83r,  RX_BASE + 0x14c, 0, 0, 8,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_EDG_CML2CMOS_Q_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_EDG_CML2CMOS_HALF_Q_PWRDNBf,              RX_CSR83r,  RX_BASE + 0x14c, 0, 0, 7,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_EDG_CML2CMOS_HALF_Q_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_EDG_CML2CMOS_QUARTER_Q_PWRDNBf,           RX_CSR83r,  RX_BASE + 0x14c, 0, 0, 6,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_EDG_CML2CMOS_QUARTER_Q_PWRDNB"),
    HILINK_REG_DEF(H25_RX_EDG_Q_PWRDNBf,                              RX_CSR83r,  RX_BASE + 0x14c, 0, 0, 5,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_EDG_Q_PWRDNB"),
    HILINK_REG_DEF(H25_RX_EDG_QB_PWRDNBf,                             RX_CSR83r,  RX_BASE + 0x14c, 0, 0, 4,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_EDG_QB_PWRDNB"),
    HILINK_REG_DEF(H25_RXDFE_EDG_LAT_CLKQ_PWRDNBf,                    RX_CSR83r,  RX_BASE + 0x14c, 0, 0, 3,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDFE_EDG_LAT_CLKQ_PWRDNB"),
    HILINK_REG_DEF(H25_RXDEMUX_EDG_DIV_CLKQ_PWRDNBf,                  RX_CSR83r,  RX_BASE + 0x14c, 0, 0, 2,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDEMUX_EDG_DIV_CLKQ_PWRDNB"),
    HILINK_REG_DEF(H25_RXDEMUX_EDG_Q_PWRDNBf,                         RX_CSR83r,  RX_BASE + 0x14c, 0, 0, 1,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDEMUX_EDG_Q_PWRDNB"),
    HILINK_REG_DEF(H25_RXCDR_PD_EDG_Q_PWRDNBf,                        RX_CSR83r,  RX_BASE + 0x14c, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCDR_PD_EDG_Q_PWRDNB"),
    HILINK_REG_DEF(H25_RX_CSR84_ALLf,                                 RX_CSR84r,  RX_BASE + 0x150, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR84"),
    HILINK_REG_DEF(H25_RX_CEN_I_PWRDNBf,                              RX_CSR84r,  RX_BASE + 0x150, 0, 0, 13, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CEN_I_PWRDNB"),
    HILINK_REG_DEF(H25_RX_CEN_IB_PWRDNBf,                             RX_CSR84r,  RX_BASE + 0x150, 0, 0, 12, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CEN_IB_PWRDNB"),
    HILINK_REG_DEF(H25_RXDEMUX_CEN_DIV_CLKI_PWRDNBf,                  RX_CSR84r,  RX_BASE + 0x150, 0, 0, 11, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDEMUX_CEN_DIV_CLKI_PWRDNB"),
    HILINK_REG_DEF(H25_RXDEMUX_CEN_I_PWRDNBf,                         RX_CSR84r,  RX_BASE + 0x150, 0, 0, 10, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDEMUX_CEN_I_PWRDNB"),
    HILINK_REG_DEF(H25_RX_CEN_Q_PWRDNBf,                              RX_CSR84r,  RX_BASE + 0x150, 0, 0, 9,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CEN_Q_PWRDNB"),
    HILINK_REG_DEF(H25_RX_CEN_QB_PWRDNBf,                             RX_CSR84r,  RX_BASE + 0x150, 0, 0, 8,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CEN_QB_PWRDNB"),
    HILINK_REG_DEF(H25_RXDEMUX_CEN_DIV_CLKQ_PWRDNBf,                  RX_CSR84r,  RX_BASE + 0x150, 0, 0, 7,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDEMUX_CEN_DIV_CLKQ_PWRDNB"),
    HILINK_REG_DEF(H25_RXDEMUX_CEN_Q_PWRDNBf,                         RX_CSR84r,  RX_BASE + 0x150, 0, 0, 6,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDEMUX_CEN_Q_PWRDNB"),
    HILINK_REG_DEF(H25_RX_EDG_I_PWRDNBf,                              RX_CSR84r,  RX_BASE + 0x150, 0, 0, 5,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_EDG_I_PWRDNB"),
    HILINK_REG_DEF(H25_RX_EDG_IB_PWRDNBf,                             RX_CSR84r,  RX_BASE + 0x150, 0, 0, 4,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_EDG_IB_PWRDNB"),
    HILINK_REG_DEF(H25_RXDFE_EDG_LAT_CLKI_PWRDNBf,                    RX_CSR84r,  RX_BASE + 0x150, 0, 0, 3,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDFE_EDG_LAT_CLKI_PWRDNB"),
    HILINK_REG_DEF(H25_RXDEMUX_EDG_DIV_CLKI_PWRDNBf,                  RX_CSR84r,  RX_BASE + 0x150, 0, 0, 2,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDEMUX_EDG_DIV_CLKI_PWRDNB"),
    HILINK_REG_DEF(H25_RXDEMUX_EDG_I_PWRDNBf,                         RX_CSR84r,  RX_BASE + 0x150, 0, 0, 1,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDEMUX_EDG_I_PWRDNB"),
    HILINK_REG_DEF(H25_RXCDR_PD_PWRDNBf,                              RX_CSR84r,  RX_BASE + 0x150, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCDR_PD_PWRDNB"),
    HILINK_REG_DEF(H25_RX_CSR85_ALLf,                                 RX_CSR85r,  RX_BASE + 0x154, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR85"),
    HILINK_REG_DEF(H25_RXDFE_CEN_LAT_PLUS_SELf,                       RX_CSR85r,  RX_BASE + 0x154, 0, 0, 23, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDFE_CEN_LAT_PLUS_SEL"),
    HILINK_REG_DEF(H25_RXCP_QDIV_MON_PWRDNBf,                         RX_CSR85r,  RX_BASE + 0x154, 0, 0, 22, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCP_QDIV_MON_PWRDNB"),
    HILINK_REG_DEF(H25_RXCP_QDIV_MON_THREE_QUARTERS_PWRDNBf,          RX_CSR85r,  RX_BASE + 0x154, 0, 0, 21, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCP_QDIV_MON_THREE_QUARTERS_PWRDNB"),
    HILINK_REG_DEF(H25_RXCP_QDIV_MON_HALF_PWRDNBf,                    RX_CSR85r,  RX_BASE + 0x154, 0, 0, 20, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCP_QDIV_MON_HALF_PWRDNB"),
    HILINK_REG_DEF(H25_RXCP_QDIV_MON_QUARTER_PWRDNBf,                 RX_CSR85r,  RX_BASE + 0x154, 0, 0, 19, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCP_QDIV_MON_QUARTER_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_MON_PI_I_PWRDNBf,                         RX_CSR85r,  RX_BASE + 0x154, 0, 0, 18, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_MON_PI_I_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_MON_PREDRV_I_PWRDNBf,                     RX_CSR85r,  RX_BASE + 0x154, 0, 0, 17, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_MON_PREDRV_I_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_MON_PREDRV_S5_I_PWRDNBf,                  RX_CSR85r,  RX_BASE + 0x154, 0, 0, 16, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_MON_PREDRV_S5_I_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_MON_PREDRV_S4_I_PWRDNBf,                  RX_CSR85r,  RX_BASE + 0x154, 0, 0, 15, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_MON_PREDRV_S4_I_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_MON_PREDRV_S3_I_PWRDNBf,                  RX_CSR85r,  RX_BASE + 0x154, 0, 0, 14, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_MON_PREDRV_S3_I_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_MON_PREDRV_HALF_I_PWRDNBf,                RX_CSR85r,  RX_BASE + 0x154, 0, 0, 13, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_MON_PREDRV_HALF_I_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_MON_PREDRV_S2_I_PWRDNBf,                  RX_CSR85r,  RX_BASE + 0x154, 0, 0, 12, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_MON_PREDRV_S2_I_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_MON_PREDRV_S1_I_PWRDNBf,                  RX_CSR85r,  RX_BASE + 0x154, 0, 0, 11, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_MON_PREDRV_S1_I_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_MON_PICORE_I_PWRDNBf,                     RX_CSR85r,  RX_BASE + 0x154, 0, 0, 10, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_MON_PICORE_I_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_MON_PICORE_THREE_QUARTERS_I_PWRDNBf,      RX_CSR85r,  RX_BASE + 0x154, 0, 0, 9,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_MON_PICORE_THREE_QUARTERS_I_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_MON_PICORE_HALF_I_PWRDNBf,                RX_CSR85r,  RX_BASE + 0x154, 0, 0, 8,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_MON_PICORE_HALF_I_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_MON_CML2CMOS_I_PWRDNBf,                   RX_CSR85r,  RX_BASE + 0x154, 0, 0, 7,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_MON_CML2CMOS_I_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_MON_CML2CMOS_HALF_I_PWRDNBf,              RX_CSR85r,  RX_BASE + 0x154, 0, 0, 6,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_MON_CML2CMOS_HALF_I_PWRDNB"),
    HILINK_REG_DEF(H25_RXPI_MON_CML2CMOS_QUARTER_I_PWRDNBf,           RX_CSR85r,  RX_BASE + 0x154, 0, 0, 5,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_MON_CML2CMOS_QUARTER_I_PWRDNB"),
    HILINK_REG_DEF(H25_RX_MON_I_PWRDNBf,                              RX_CSR85r,  RX_BASE + 0x154, 0, 0, 4,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_MON_I_PWRDNB"),
    HILINK_REG_DEF(H25_RX_MON_IB_PWRDNBf,                             RX_CSR85r,  RX_BASE + 0x154, 0, 0, 3,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_MON_IB_PWRDNB"),
    HILINK_REG_DEF(H25_RXDFE_MON_LAT_CLKI_PWRDNBf,                    RX_CSR85r,  RX_BASE + 0x154, 0, 0, 2,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDFE_MON_LAT_CLKI_PWRDNB"),
    HILINK_REG_DEF(H25_RXDEMUX_MON_DIV_CLKI_PWRDNBf,                  RX_CSR85r,  RX_BASE + 0x154, 0, 0, 1,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDEMUX_MON_DIV_CLKI_PWRDNB"),
    HILINK_REG_DEF(H25_RXDEMUX_MON_I_PWRDNBf,                         RX_CSR85r,  RX_BASE + 0x154, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDEMUX_MON_I_PWRDNB"),
    HILINK_REG_DEF(H25_RX_CSR86_ALLf,                                 RX_CSR86r,  RX_BASE + 0x158, 1, 0, 0,  32, 0x800,    0x001BA38F, HILINK_REG_VER_25BP,  "RX_CSR86"),
    HILINK_REG_DEF(H25_RXPI_INL_ADJUST_ENf,                           RX_CSR86r,  RX_BASE + 0x158, 0, 0, 27, 5,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RXPI_INL_ADJUST_EN"),
    HILINK_REG_DEF(H25_RX_MODEf,                                      RX_CSR86r,  RX_BASE + 0x158, 0, 0, 25, 2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_MODE"),
    HILINK_REG_DEF(H25_RXCP_DIV_SELf,                                 RX_CSR86r,  RX_BASE + 0x158, 0, 0, 22, 3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCP_DIV_SEL"),
    HILINK_REG_DEF(H25_RXCDR_PD_TYPEf,                                RX_CSR86r,  RX_BASE + 0x158, 0, 0, 21, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCDR_PD_TYPE"),
    HILINK_REG_DEF(H25_RXDEMUX_WORD_WIDTH_SELf,                       RX_CSR86r,  RX_BASE + 0x158, 0, 0, 19, 2,  0x800,    0x3,        HILINK_REG_VER_25BP,  "RXDEMUX_WORD_WIDTH_SEL"),
    HILINK_REG_DEF(H25_RXHFSIGDET_LOW_VTH_SELf,                       RX_CSR86r,  RX_BASE + 0x158, 0, 0, 18, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXHFSIGDET_LOW_VTH_SEL"),
    HILINK_REG_DEF(H25_RXLFSIGDET_TYPE_SELf,                          RX_CSR86r,  RX_BASE + 0x158, 0, 0, 16, 2,  0x800,    0x3,        HILINK_REG_VER_25BP,  "RXLFSIGDET_TYPE_SEL"),
    HILINK_REG_DEF(H25_RXLFSIGDET_THR_Hf,                             RX_CSR86r,  RX_BASE + 0x158, 0, 0, 14, 2,  0x800,    0x2,        HILINK_REG_VER_25BP,  "RXLFSIGDET_THR_H"),
    HILINK_REG_DEF(H25_RXLFSIGDET_THR_Lf,                             RX_CSR86r,  RX_BASE + 0x158, 0, 0, 11, 3,  0x800,    0x4,        HILINK_REG_VER_25BP,  "RXLFSIGDET_THR_L"),
    HILINK_REG_DEF(H25_RXPI_PREDRV_CTRLf,                             RX_CSR86r,  RX_BASE + 0x158, 0, 0, 6,  5,  0x800,    0x0E,       HILINK_REG_VER_25BP,  "RXPI_PREDRV_CTRL"),
    HILINK_REG_DEF(H25_RXPI_PREDRV_CAP_SELf,                          RX_CSR86r,  RX_BASE + 0x158, 0, 0, 4,  2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_PREDRV_CAP_SEL"),
    HILINK_REG_DEF(H25_RXPI_CORE_CTRLf,                               RX_CSR86r,  RX_BASE + 0x158, 0, 0, 0,  4,  0x800,    0xF,        HILINK_REG_VER_25BP,  "RXPI_CORE_CTRL"),
    HILINK_REG_DEF(H25_RX_CSR87_ALLf,                                 RX_CSR87r,  RX_BASE + 0x15c, 1, 0, 0,  32, 0x800,    0x02C00000, HILINK_REG_VER_25BP,  "RX_CSR87"),
    HILINK_REG_DEF(H25_RX_CDR_ICLK_DIV_COEFFf,                        RX_CSR87r,  RX_BASE + 0x15c, 0, 0, 25, 1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RX_CDR_ICLK_DIV_COEFF"),
    HILINK_REG_DEF(H25_RXPI_ACMODE_SELf,                              RX_CSR87r,  RX_BASE + 0x15c, 0, 0, 24, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_ACMODE_SEL"),
    HILINK_REG_DEF(H25_RXPI_BUF_RES_CTRLf,                            RX_CSR87r,  RX_BASE + 0x15c, 0, 0, 22, 2,  0x800,    0x3,        HILINK_REG_VER_25BP,  "RXPI_BUF_RES_CTRL"),
    HILINK_REG_DEF(H25_RXPI_TGATE_CTRLf,                              RX_CSR87r,  RX_BASE + 0x15c, 0, 0, 20, 2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_TGATE_CTRL"),
    HILINK_REG_DEF(H25_RXPI_TAP_WEIGHT_CTRLf,                         RX_CSR87r,  RX_BASE + 0x15c, 0, 0, 18, 2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_TAP_WEIGHT_CTRL"),
    HILINK_REG_DEF(H25_RXDFE_CEN_CLKI_SKEWf,                          RX_CSR87r,  RX_BASE + 0x15c, 0, 0, 14, 4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDFE_CEN_CLKI_SKEW"),
    HILINK_REG_DEF(H25_RXDFE_CEN_CLKQ_SKEWf,                          RX_CSR87r,  RX_BASE + 0x15c, 0, 0, 10, 4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDFE_CEN_CLKQ_SKEW"),
    HILINK_REG_DEF(H25_RXDFE_EDGE_CLKI_SKEWf,                         RX_CSR87r,  RX_BASE + 0x15c, 0, 0, 6,  4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDFE_EDGE_CLKI_SKEW"),
    HILINK_REG_DEF(H25_RXDFE_EDGE_CLKQ_SKEWf,                         RX_CSR87r,  RX_BASE + 0x15c, 0, 0, 2,  4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDFE_EDGE_CLKQ_SKEW"),
    HILINK_REG_DEF(H25_RXCTLE_LOWPWR_ENf,                             RX_CSR87r,  RX_BASE + 0x15c, 0, 0, 1,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCTLE_LOWPWR_EN"),
    HILINK_REG_DEF(H25_RXSUMMER_LOWPWR_ENf,                           RX_CSR87r,  RX_BASE + 0x15c, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXSUMMER_LOWPWR_EN"),
    HILINK_REG_DEF(H25_RX_CSR88_ALLf,                                 RX_CSR88r,  RX_BASE + 0x160, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR88"),
    HILINK_REG_DEF(H25_RXCLKLDO_PGATE_BULK_SELf,                      RX_CSR88r,  RX_BASE + 0x160, 0, 0, 22, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCLKLDO_PGATE_BULK_SEL"),
    HILINK_REG_DEF(H25_RX_CTB_MUX_PWRDNBf,                            RX_CSR88r,  RX_BASE + 0x160, 0, 0, 21, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_CTB_MUX_PWRDNB"),
    HILINK_REG_DEF(H25_RXCP_CLK_CTB_SELf,                             RX_CSR88r,  RX_BASE + 0x160, 0, 0, 17, 4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCP_CLK_CTB_SEL"),
    HILINK_REG_DEF(H25_RXCP_HSCLK_CTB_SELf,                           RX_CSR88r,  RX_BASE + 0x160, 0, 0, 15, 2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCP_HSCLK_CTB_SEL"),
    HILINK_REG_DEF(H25_RXTOP_CTB_SELf,                                RX_CSR88r,  RX_BASE + 0x160, 0, 0, 12, 3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXTOP_CTB_SEL"),
    HILINK_REG_DEF(H25_RX_JTAG_DMf,                                   RX_CSR88r,  RX_BASE + 0x160, 0, 0, 4,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_JTAG_DM"),
    HILINK_REG_DEF(H25_RX_JTAG_DPf,                                   RX_CSR88r,  RX_BASE + 0x160, 0, 0, 3,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_JTAG_DP"),
    HILINK_REG_DEF(H25_RX_LINESTATUS_DETf,                            RX_CSR88r,  RX_BASE + 0x160, 0, 0, 2,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_LINESTATUS_DET"),
    HILINK_REG_DEF(H25_RX_PWMDf,                                      RX_CSR88r,  RX_BASE + 0x160, 0, 0, 1,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_PWMD"),
    HILINK_REG_DEF(H25_RX_PWMD_ENf,                                   RX_CSR88r,  RX_BASE + 0x160, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_PWMD_EN"),
    HILINK_REG_DEF(H25_RX_CSR89_ALLf,                                 RX_CSR89r,  RX_BASE + 0x164, 1, 0, 0,  32, 0x800,    0x04027702, HILINK_REG_VER_25BP,  "RX_CSR89"),
    HILINK_REG_DEF(H25_RXATT_BWC_ENf,                                 RX_CSR89r,  RX_BASE + 0x164, 0, 0, 27, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXATT_BWC_EN"),
    HILINK_REG_DEF(H25_RXATT_BWC_SELf,                                RX_CSR89r,  RX_BASE + 0x164, 0, 0, 24, 3,  0x800,    0x4,        HILINK_REG_VER_25BP,  "RXATT_BWC_SEL"),
    HILINK_REG_DEF(H25_RXATT_GAIN_GRAYf,                              RX_CSR89r,  RX_BASE + 0x164, 0, 0, 20, 4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXATT_GAIN_GRAY"),
    HILINK_REG_DEF(H25_RXATT_MUTE_ENf,                                RX_CSR89r,  RX_BASE + 0x164, 0, 0, 19, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXATT_MUTE_EN"),
    HILINK_REG_DEF(H25_RXATT_VCM_REF_SHORT_ENf,                       RX_CSR89r,  RX_BASE + 0x164, 0, 0, 18, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXATT_VCM_REF_SHORT_EN"),
    HILINK_REG_DEF(H25_RXATT_VCM_VREF_SELf,                           RX_CSR89r,  RX_BASE + 0x164, 0, 0, 17, 1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RXATT_VCM_VREF_SEL"),
    HILINK_REG_DEF(H25_RXATT_VCM_VREF_STEP_SIZEf,                     RX_CSR89r,  RX_BASE + 0x164, 0, 0, 16, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXATT_VCM_VREF_STEP_SIZE"),
    HILINK_REG_DEF(H25_RXATT_VCM_VREFMf,                              RX_CSR89r,  RX_BASE + 0x164, 0, 0, 12, 4,  0x800,    0x7,        HILINK_REG_VER_25BP,  "RXATT_VCM_VREFM"),
    HILINK_REG_DEF(H25_RXATT_VCM_VREFPf,                              RX_CSR89r,  RX_BASE + 0x164, 0, 0, 8,  4,  0x800,    0x7,        HILINK_REG_VER_25BP,  "RXATT_VCM_VREFP"),
    HILINK_REG_DEF(H25_RXCLK2CS_ENf,                                  RX_CSR89r,  RX_BASE + 0x164, 0, 0, 5,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCLK2CS_EN"),
    HILINK_REG_DEF(H25_RXCP_DIV_KJ_PWRDNBf,                           RX_CSR89r,  RX_BASE + 0x164, 0, 0, 4,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCP_DIV_KJ_PWRDNB"),
    HILINK_REG_DEF(H25_RXCP_IQDET_CLKI_PWRDNBf,                       RX_CSR89r,  RX_BASE + 0x164, 0, 0, 3,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCP_IQDET_CLKI_PWRDNB"),
    HILINK_REG_DEF(H25_RXCP_IQDET_CLKQ_PWRDNBf,                       RX_CSR89r,  RX_BASE + 0x164, 0, 0, 2,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCP_IQDET_CLKQ_PWRDNB"),
    HILINK_REG_DEF(H25_RXCP_PWR_SELf,                                 RX_CSR89r,  RX_BASE + 0x164, 0, 0, 1,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RXCP_PWR_SEL"),
    HILINK_REG_DEF(H25_RXCP_RCV_AC_BYPASSf,                           RX_CSR89r,  RX_BASE + 0x164, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCP_RCV_AC_BYPASS"),
    HILINK_REG_DEF(H25_RX_CSR90_ALLf,                                 RX_CSR90r,  RX_BASE + 0x168, 1, 0, 0,  32, 0x800,    0x0F5100CC, HILINK_REG_VER_25BP,  "RX_CSR90"),
    HILINK_REG_DEF(H25_RXCTLE_CONSTGM_BIAS_RTRIMf,                    RX_CSR90r,  RX_BASE + 0x168, 0, 0, 25, 4,  0x800,    0x7,        HILINK_REG_VER_25BP,  "RXCTLE_CONSTGM_BIAS_RTRIM"),
    HILINK_REG_DEF(H25_RXCTLE_EQ1_HFBOOST_GRAYf,                      RX_CSR90r,  RX_BASE + 0x168, 0, 0, 22, 3,  0x800,    0x5,        HILINK_REG_VER_25BP,  "RXCTLE_EQ1_HFBOOST_GRAY"),
    HILINK_REG_DEF(H25_RXCTLE_EQ1_IND_BYPASSf,                        RX_CSR90r,  RX_BASE + 0x168, 0, 0, 21, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCTLE_EQ1_IND_BYPASS"),
    HILINK_REG_DEF(H25_RXCTLE_EQ1_LFBOOST_GRAYf,                      RX_CSR90r,  RX_BASE + 0x168, 0, 0, 17, 4,  0x800,    0x8,        HILINK_REG_VER_25BP,  "RXCTLE_EQ1_LFBOOST_GRAY"),
    HILINK_REG_DEF(H25_RXCTLE_EQ1_NEGC_GRAYf,                         RX_CSR90r,  RX_BASE + 0x168, 0, 0, 14, 3,  0x800,    0x4,        HILINK_REG_VER_25BP,  "RXCTLE_EQ1_NEGC_GRAY"),
    HILINK_REG_DEF(H25_RXCTLE_EQ1_OFST_GRAYf,                         RX_CSR90r,  RX_BASE + 0x168, 0, 0, 9,  5,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RXCTLE_EQ1_OFST_GRAY"),
    HILINK_REG_DEF(H25_RXCTLE_EQ1_RTRIMf,                             RX_CSR90r,  RX_BASE + 0x168, 0, 0, 5,  4,  0x800,    0x6,        HILINK_REG_VER_25BP,  "RXCTLE_EQ1_RTRIM"),
    HILINK_REG_DEF(H25_RXCTLE_EQ1_SQUELCH_GRAYf,                      RX_CSR90r,  RX_BASE + 0x168, 0, 0, 1,  4,  0x800,    0x6,        HILINK_REG_VER_25BP,  "RXCTLE_EQ1_SQUELCH_GRAY"),
    HILINK_REG_DEF(H25_RXCTLE_EQ2_IND_BYPASSf,                        RX_CSR90r,  RX_BASE + 0x168, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCTLE_EQ2_IND_BYPASS"),
    HILINK_REG_DEF(H25_RX_CSR91_ALLf,                                 RX_CSR91r,  RX_BASE + 0x16c, 1, 0, 0,  32, 0x800,    0x1620199D, HILINK_REG_VER_25BP,  "RX_CSR91"),
    HILINK_REG_DEF(H25_RXCTLE_EQ2_HFBOOST_GRAYf,                      RX_CSR91r,  RX_BASE + 0x16c, 0, 0, 26, 3,  0x800,    0x5,        HILINK_REG_VER_25BP,  "RXCTLE_EQ2_HFBOOST_GRAY"),
    HILINK_REG_DEF(H25_RXCTLE_EQ2_LFBOOST_GRAYf,                      RX_CSR91r,  RX_BASE + 0x16c, 0, 0, 22, 4,  0x800,    0x8,        HILINK_REG_VER_25BP,  "RXCTLE_EQ2_LFBOOST_GRAY"),
    HILINK_REG_DEF(H25_RXCTLE_EQ2_NEGC_GRAYf,                         RX_CSR91r,  RX_BASE + 0x16c, 0, 0, 19, 3,  0x800,    0x4,        HILINK_REG_VER_25BP,  "RXCTLE_EQ2_NEGC_GRAY"),
    HILINK_REG_DEF(H25_RXCTLE_EQ2_OFST_GRAYf,                         RX_CSR91r,  RX_BASE + 0x16c, 0, 0, 14, 5,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RXCTLE_EQ2_OFST_GRAY"),
    HILINK_REG_DEF(H25_RXCTLE_EQ2_RTRIMf,                             RX_CSR91r,  RX_BASE + 0x16c, 0, 0, 10, 4,  0x800,    0x6,        HILINK_REG_VER_25BP,  "RXCTLE_EQ2_RTRIM"),
    HILINK_REG_DEF(H25_RXCTLE_EQ2_SQUELCH_GRAYf,                      RX_CSR91r,  RX_BASE + 0x16c, 0, 0, 6,  4,  0x800,    0x6,        HILINK_REG_VER_25BP,  "RXCTLE_EQ2_SQUELCH_GRAY"),
    HILINK_REG_DEF(H25_RXCTLE_IBIAS_SELf,                             RX_CSR91r,  RX_BASE + 0x16c, 0, 0, 3,  3,  0x800,    0x3,        HILINK_REG_VER_25BP,  "RXCTLE_IBIAS_SEL"),
    HILINK_REG_DEF(H25_RXCTLE_IBIAS_TC_SELf,                          RX_CSR91r,  RX_BASE + 0x16c, 0, 0, 0,  3,  0x800,    0x5,        HILINK_REG_VER_25BP,  "RXCTLE_IBIAS_TC_SEL"),
    HILINK_REG_DEF(H25_RX_CSR92_ALLf,                                 RX_CSR92r,  RX_BASE + 0x170, 1, 0, 0,  32, 0x800,    0x0192BE80, HILINK_REG_VER_25BP,  "RX_CSR92"),
    HILINK_REG_DEF(H25_RXCLK2EXTPLL_ENf,                              RX_CSR92r,  RX_BASE + 0x170, 0, 0, 27, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCLK2EXTPLL_EN"),
    HILINK_REG_DEF(H25_RXDFE_CEN_LAT_MINUS_SELf,                      RX_CSR92r,  RX_BASE + 0x170, 0, 0, 26, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDFE_CEN_LAT_MINUS_SEL"),
    HILINK_REG_DEF(H25_RXCTLE_VGA1_RTRIMf,                            RX_CSR92r,  RX_BASE + 0x170, 0, 0, 22, 4,  0x800,    0x6,        HILINK_REG_VER_25BP,  "RXCTLE_VGA1_RTRIM"),
    HILINK_REG_DEF(H25_RXCTLE_LPBK_BUF_GAINf,                         RX_CSR92r,  RX_BASE + 0x170, 0, 0, 19, 3,  0x800,    0x2,        HILINK_REG_VER_25BP,  "RXCTLE_LPBK_BUF_GAIN"),
    HILINK_REG_DEF(H25_RXCTLE_LPBK_ENf,                               RX_CSR92r,  RX_BASE + 0x170, 0, 0, 18, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCTLE_LPBK_EN"),
    HILINK_REG_DEF(H25_RXCTLE_MIDBAND_FREQ_GRAYf,                     RX_CSR92r,  RX_BASE + 0x170, 0, 0, 15, 3,  0x800,    0x5,        HILINK_REG_VER_25BP,  "RXCTLE_MIDBAND_FREQ_GRAY"),
    HILINK_REG_DEF(H25_RXCTLE_MIDBAND_MFBOOST_GRAYf,                  RX_CSR92r,  RX_BASE + 0x170, 0, 0, 12, 3,  0x800,    0x3,        HILINK_REG_VER_25BP,  "RXCTLE_MIDBAND_MFBOOST_GRAY"),
    HILINK_REG_DEF(H25_RXCTLE_VGA1_GAIN_GRAYf,                        RX_CSR92r,  RX_BASE + 0x170, 0, 0, 9,  3,  0x800,    0x7,        HILINK_REG_VER_25BP,  "RXCTLE_VGA1_GAIN_GRAY"),
    HILINK_REG_DEF(H25_RXCTLE_VGA1_IND_BYPASSf,                       RX_CSR92r,  RX_BASE + 0x170, 0, 0, 8,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCTLE_VGA1_IND_BYPASS"),
    HILINK_REG_DEF(H25_RXCTLE_VGA1_NEGC_GRAYf,                        RX_CSR92r,  RX_BASE + 0x170, 0, 0, 5,  3,  0x800,    0x4,        HILINK_REG_VER_25BP,  "RXCTLE_VGA1_NEGC_GRAY"),
    HILINK_REG_DEF(H25_RXCTLE_VGA1_OFST_GRAYf,                        RX_CSR92r,  RX_BASE + 0x170, 0, 0, 0,  5,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RXCTLE_VGA1_OFST_GRAY"),
    HILINK_REG_DEF(H25_RX_CSR93_ALLf,                                 RX_CSR93r,  RX_BASE + 0x174, 1, 0, 0,  32, 0x800,    0x152A152A, HILINK_REG_VER_25BP,  "RX_CSR93"),
    HILINK_REG_DEF(H25_RXDFE_CEN_I_PLUS_LAT_OFST_DACPf,               RX_CSR93r,  RX_BASE + 0x174, 0, 0, 23, 7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_CEN_I_PLUS_LAT_OFST_DACP"),
    HILINK_REG_DEF(H25_RXDFE_CEN_I_PLUS_LAT_OFST_DACMf,               RX_CSR93r,  RX_BASE + 0x174, 0, 0, 16, 7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_CEN_I_PLUS_LAT_OFST_DACM"),
    HILINK_REG_DEF(H25_RXDFE_CEN_I_MINUS_LAT_OFST_DACPf,              RX_CSR93r,  RX_BASE + 0x174, 0, 0, 7,  7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_CEN_I_MINUS_LAT_OFST_DACP"),
    HILINK_REG_DEF(H25_RXDFE_CEN_I_MINUS_LAT_OFST_DACMf,              RX_CSR93r,  RX_BASE + 0x174, 0, 0, 0,  7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_CEN_I_MINUS_LAT_OFST_DACM"),
    HILINK_REG_DEF(H25_RX_CSR94_ALLf,                                 RX_CSR94r,  RX_BASE + 0x178, 1, 0, 0,  32, 0x800,    0x152A152A, HILINK_REG_VER_25BP,  "RX_CSR94"),
    HILINK_REG_DEF(H25_RXDFE_CEN_IB_PLUS_LAT_OFST_DACPf,              RX_CSR94r,  RX_BASE + 0x178, 0, 0, 23, 7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_CEN_IB_PLUS_LAT_OFST_DACP"),
    HILINK_REG_DEF(H25_RXDFE_CEN_IB_PLUS_LAT_OFST_DACMf,              RX_CSR94r,  RX_BASE + 0x178, 0, 0, 16, 7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_CEN_IB_PLUS_LAT_OFST_DACM"),
    HILINK_REG_DEF(H25_RXDFE_CEN_IB_MINUS_LAT_OFST_DACPf,             RX_CSR94r,  RX_BASE + 0x178, 0, 0, 7,  7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_CEN_IB_MINUS_LAT_OFST_DACP"),
    HILINK_REG_DEF(H25_RXDFE_CEN_IB_MINUS_LAT_OFST_DACMf,             RX_CSR94r,  RX_BASE + 0x178, 0, 0, 0,  7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_CEN_IB_MINUS_LAT_OFST_DACM"),
    HILINK_REG_DEF(H25_RX_CSR95_ALLf,                                 RX_CSR95r,  RX_BASE + 0x17c, 1, 0, 0,  32, 0x800,    0x152A152A, HILINK_REG_VER_25BP,  "RX_CSR95"),
    HILINK_REG_DEF(H25_RXDFE_CEN_Q_PLUS_LAT_OFST_DACPf,               RX_CSR95r,  RX_BASE + 0x17c, 0, 0, 23, 7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_CEN_Q_PLUS_LAT_OFST_DACP"),
    HILINK_REG_DEF(H25_RXDFE_CEN_Q_PLUS_LAT_OFST_DACMf,               RX_CSR95r,  RX_BASE + 0x17c, 0, 0, 16, 7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_CEN_Q_PLUS_LAT_OFST_DACM"),
    HILINK_REG_DEF(H25_RXDFE_CEN_Q_MINUS_LAT_OFST_DACPf,              RX_CSR95r,  RX_BASE + 0x17c, 0, 0, 7,  7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_CEN_Q_MINUS_LAT_OFST_DACP"),
    HILINK_REG_DEF(H25_RXDFE_CEN_Q_MINUS_LAT_OFST_DACMf,              RX_CSR95r,  RX_BASE + 0x17c, 0, 0, 0,  7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_CEN_Q_MINUS_LAT_OFST_DACM"),
    HILINK_REG_DEF(H25_RX_CSR96_ALLf,                                 RX_CSR96r,  RX_BASE + 0x180, 1, 0, 0,  32, 0x800,    0x152A152A, HILINK_REG_VER_25BP,  "RX_CSR96"),
    HILINK_REG_DEF(H25_RXDFE_CEN_QB_PLUS_LAT_OFST_DACPf,              RX_CSR96r,  RX_BASE + 0x180, 0, 0, 23, 7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_CEN_QB_PLUS_LAT_OFST_DACP"),
    HILINK_REG_DEF(H25_RXDFE_CEN_QB_PLUS_LAT_OFST_DACMf,              RX_CSR96r,  RX_BASE + 0x180, 0, 0, 16, 7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_CEN_QB_PLUS_LAT_OFST_DACM"),
    HILINK_REG_DEF(H25_RXDFE_CEN_QB_MINUS_LAT_OFST_DACPf,             RX_CSR96r,  RX_BASE + 0x180, 0, 0, 7,  7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_CEN_QB_MINUS_LAT_OFST_DACP"),
    HILINK_REG_DEF(H25_RXDFE_CEN_QB_MINUS_LAT_OFST_DACMf,             RX_CSR96r,  RX_BASE + 0x180, 0, 0, 0,  7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_CEN_QB_MINUS_LAT_OFST_DACM"),
    HILINK_REG_DEF(H25_RX_CSR97_ALLf,                                 RX_CSR97r,  RX_BASE + 0x184, 1, 0, 0,  32, 0x800,    0x152A152A, HILINK_REG_VER_25BP,  "RX_CSR97"),
    HILINK_REG_DEF(H25_RXDFE_EDG_I_LAT_OFST_DACPf,                    RX_CSR97r,  RX_BASE + 0x184, 0, 0, 23, 7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_EDG_I_LAT_OFST_DACP"),
    HILINK_REG_DEF(H25_RXDFE_EDG_I_LAT_OFST_DACMf,                    RX_CSR97r,  RX_BASE + 0x184, 0, 0, 16, 7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_EDG_I_LAT_OFST_DACM"),
    HILINK_REG_DEF(H25_RXDFE_EDG_IB_LAT_OFST_DACMf,                   RX_CSR97r,  RX_BASE + 0x184, 0, 0, 7,  7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_EDG_IB_LAT_OFST_DACM"),
    HILINK_REG_DEF(H25_RXDFE_EDG_IB_LAT_OFST_DACPf,                   RX_CSR97r,  RX_BASE + 0x184, 0, 0, 0,  7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_EDG_IB_LAT_OFST_DACP"),
    HILINK_REG_DEF(H25_RX_CSR98_ALLf,                                 RX_CSR98r,  RX_BASE + 0x188, 1, 0, 0,  32, 0x800,    0x152A152A, HILINK_REG_VER_25BP,  "RX_CSR98"),
    HILINK_REG_DEF(H25_RXDFE_EDG_Q_LAT_OFST_DACMf,                    RX_CSR98r,  RX_BASE + 0x188, 0, 0, 23, 7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_EDG_Q_LAT_OFST_DACM"),
    HILINK_REG_DEF(H25_RXDFE_EDG_Q_LAT_OFST_DACPf,                    RX_CSR98r,  RX_BASE + 0x188, 0, 0, 16, 7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_EDG_Q_LAT_OFST_DACP"),
    HILINK_REG_DEF(H25_RXDFE_EDG_QB_LAT_OFST_DACMf,                   RX_CSR98r,  RX_BASE + 0x188, 0, 0, 7,  7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_EDG_QB_LAT_OFST_DACM"),
    HILINK_REG_DEF(H25_RXDFE_EDG_QB_LAT_OFST_DACPf,                   RX_CSR98r,  RX_BASE + 0x188, 0, 0, 0,  7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_EDG_QB_LAT_OFST_DACP"),
    HILINK_REG_DEF(H25_RX_CSR99_ALLf,                                 RX_CSR99r,  RX_BASE + 0x18c, 1, 0, 0,  32, 0x800,    0x152A152A, HILINK_REG_VER_25BP,  "RX_CSR99"),
    HILINK_REG_DEF(H25_RXDFE_MON_I_LAT_OFST_DACMf,                    RX_CSR99r,  RX_BASE + 0x18c, 0, 0, 23, 7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_MON_I_LAT_OFST_DACM"),
    HILINK_REG_DEF(H25_RXDFE_MON_I_LAT_OFST_DACPf,                    RX_CSR99r,  RX_BASE + 0x18c, 0, 0, 16, 7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_MON_I_LAT_OFST_DACP"),
    HILINK_REG_DEF(H25_RXDFE_MON_IB_LAT_OFST_DACMf,                   RX_CSR99r,  RX_BASE + 0x18c, 0, 0, 7,  7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_MON_IB_LAT_OFST_DACM"),
    HILINK_REG_DEF(H25_RXDFE_MON_IB_LAT_OFST_DACPf,                   RX_CSR99r,  RX_BASE + 0x18c, 0, 0, 0,  7,  0x800,    0x2A,       HILINK_REG_VER_25BP,  "RXDFE_MON_IB_LAT_OFST_DACP"),
    HILINK_REG_DEF(H25_RX_CSR100_ALLf,                                RX_CSR100r, RX_BASE + 0x190, 1, 0, 0,  32, 0x800,    0x55555555, HILINK_REG_VER_25BP,  "RX_CSR100"),
    HILINK_REG_DEF(H25_RXDFE_CEN_VTHP1f,                              RX_CSR100r, RX_BASE + 0x190, 0, 0, 24, 8,  0x800,    0x55,       HILINK_REG_VER_25BP,  "RXDFE_CEN_VTHP1"),
    HILINK_REG_DEF(H25_RXDFE_CEN_VTHM1f,                              RX_CSR100r, RX_BASE + 0x190, 0, 0, 16, 8,  0x800,    0x55,       HILINK_REG_VER_25BP,  "RXDFE_CEN_VTHM1"),
    HILINK_REG_DEF(H25_RXDFE_CEN_VTHP2f,                              RX_CSR100r, RX_BASE + 0x190, 0, 0, 8,  8,  0x800,    0x55,       HILINK_REG_VER_25BP,  "RXDFE_CEN_VTHP2"),
    HILINK_REG_DEF(H25_RXDFE_CEN_VTHM2f,                              RX_CSR100r, RX_BASE + 0x190, 0, 0, 0,  8,  0x800,    0x55,       HILINK_REG_VER_25BP,  "RXDFE_CEN_VTHM2"),
    HILINK_REG_DEF(H25_RX_CSR101_ALLf,                                RX_CSR101r, RX_BASE + 0x194, 1, 0, 0,  32, 0x800,    0x55555555, HILINK_REG_VER_25BP,  "RX_CSR101"),
    HILINK_REG_DEF(H25_RXDFE_MON_I_VTHPf,                             RX_CSR101r, RX_BASE + 0x194, 0, 0, 24, 8,  0x800,    0x55,       HILINK_REG_VER_25BP,  "RXDFE_MON_I_VTHP"),
    HILINK_REG_DEF(H25_RXDFE_MON_I_VTHMf,                             RX_CSR101r, RX_BASE + 0x194, 0, 0, 16, 8,  0x800,    0x55,       HILINK_REG_VER_25BP,  "RXDFE_MON_I_VTHM"),
    HILINK_REG_DEF(H25_RXDFE_MON_Q_VTHPf,                             RX_CSR101r, RX_BASE + 0x194, 0, 0, 8,  8,  0x800,    0x55,       HILINK_REG_VER_25BP,  "RXDFE_MON_Q_VTHP"),
    HILINK_REG_DEF(H25_RXDFE_MON_Q_VTHMf,                             RX_CSR101r, RX_BASE + 0x194, 0, 0, 0,  8,  0x800,    0x55,       HILINK_REG_VER_25BP,  "RXDFE_MON_Q_VTHM"),
    HILINK_REG_DEF(H25_RX_CSR102_ALLf,                                RX_CSR102r, RX_BASE + 0x198, 1, 0, 0,  32, 0x800,    0x00C00000, HILINK_REG_VER_25BP,  "RX_CSR102"),
    HILINK_REG_DEF(H25_RXDFE_CEN_VTH_SW1f,                            RX_CSR102r, RX_BASE + 0x198, 0, 0, 23, 1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RXDFE_CEN_VTH_SW1"),
    HILINK_REG_DEF(H25_RXDFE_CEN_VTH_SW2f,                            RX_CSR102r, RX_BASE + 0x198, 0, 0, 22, 1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RXDFE_CEN_VTH_SW2"),
    HILINK_REG_DEF(H25_RXDFE_SALATCH_DPMf,                            RX_CSR102r, RX_BASE + 0x198, 0, 0, 20, 2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDFE_SALATCH_DPM"),
    HILINK_REG_DEF(H25_RXCLKLDO_ATB_SELf,                             RX_CSR102r, RX_BASE + 0x198, 0, 0, 10, 3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCLKLDO_ATB_SEL"),
    HILINK_REG_DEF(H25_RXDP_VSD_ATB_SELf,                             RX_CSR102r, RX_BASE + 0x198, 0, 0, 7,  3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDP_VSD_ATB_SEL"),
    HILINK_REG_DEF(H25_RXDP_VDIFF_ATB_SELf,                           RX_CSR102r, RX_BASE + 0x198, 0, 0, 4,  3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDP_VDIFF_ATB_SEL"),
    HILINK_REG_DEF(H25_RXCTLE_ATB_SELf,                               RX_CSR102r, RX_BASE + 0x198, 0, 0, 1,  3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCTLE_ATB_SEL"),
    HILINK_REG_DEF(H25_RXCP_IQDET_ATB_SELf,                           RX_CSR102r, RX_BASE + 0x198, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCP_IQDET_ATB_SEL"),
    HILINK_REG_DEF(H25_RX_CSR103_ALLf,                                RX_CSR103r, RX_BASE + 0x19c, 1, 0, 0,  32, 0x800,    0x00000000, HILINK_REG_VER_25BP,  "RX_CSR103"),
    HILINK_REG_DEF(H25_RXDFE_ATB_SELf,                                RX_CSR103r, RX_BASE + 0x19c, 0, 0, 27, 5,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RXDFE_ATB_SEL"),
    HILINK_REG_DEF(H25_RXDFE_OFST_DAC_ATB_SELf,                       RX_CSR103r, RX_BASE + 0x19c, 0, 0, 22, 5,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RXDFE_OFST_DAC_ATB_SEL"),
    HILINK_REG_DEF(H25_RXSUMMER_ATB_SELf,                             RX_CSR103r, RX_BASE + 0x19c, 0, 0, 18, 4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXSUMMER_ATB_SEL"),
    HILINK_REG_DEF(H25_RXHFSIGDET_ATB_SELf,                           RX_CSR103r, RX_BASE + 0x19c, 0, 0, 15, 3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXHFSIGDET_ATB_SEL"),
    HILINK_REG_DEF(H25_RXPI_ATB_SELf,                                 RX_CSR103r, RX_BASE + 0x19c, 0, 0, 12, 3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXPI_ATB_SEL"),
    HILINK_REG_DEF(H25_RXTOP_ATB_SELf,                                RX_CSR103r, RX_BASE + 0x19c, 0, 0, 9,  3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXTOP_ATB_SEL"),
    HILINK_REG_DEF(H25_RXDP_OTBM_SELf,                                RX_CSR103r, RX_BASE + 0x19c, 0, 0, 6,  3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDP_OTBM_SEL"),
    HILINK_REG_DEF(H25_RXDP_OTBP_SELf,                                RX_CSR103r, RX_BASE + 0x19c, 0, 0, 3,  3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDP_OTBP_SEL"),
    HILINK_REG_DEF(H25_RXCP_VGS_SENSOR_ATB_SELf,                      RX_CSR103r, RX_BASE + 0x19c, 0, 0, 0,  3,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCP_VGS_SENSOR_ATB_SEL"),
    HILINK_REG_DEF(H25_RX_CSR104_ALLf,                                RX_CSR104r, RX_BASE + 0x1a0, 1, 0, 0,  32, 0x800,    0x0008E3C0, HILINK_REG_VER_25BP,  "RX_CSR104"),
    HILINK_REG_DEF(H25_RXDFE_TAPINJ_TUNEf,                            RX_CSR104r, RX_BASE + 0x1a0, 0, 0, 18, 2,  0x800,    0x2,        HILINK_REG_VER_25BP,  "RXDFE_TAPINJ_TUNE"),
    HILINK_REG_DEF(H25_RXFDCLK_PWRDNBf,                               RX_CSR104r, RX_BASE + 0x1a0, 0, 0, 17, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXFDCLK_PWRDNB"),
    HILINK_REG_DEF(H25_RXHFSIGDET_BUF_GAIN_GRAYf,                     RX_CSR104r, RX_BASE + 0x1a0, 0, 0, 13, 4,  0x800,    0x7,        HILINK_REG_VER_25BP,  "RXHFSIGDET_BUF_GAIN_GRAY"),
    HILINK_REG_DEF(H25_RXHFSIGDET_BUF_MUTE_ENf,                       RX_CSR104r, RX_BASE + 0x1a0, 0, 0, 12, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXHFSIGDET_BUF_MUTE_EN"),
    HILINK_REG_DEF(H25_RXHFSIGDET_LAT_CLK_ENf,                        RX_CSR104r, RX_BASE + 0x1a0, 0, 0, 11, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXHFSIGDET_LAT_CLK_EN"),
    HILINK_REG_DEF(H25_RXHFSIGDET_VTH_GRAYf,                          RX_CSR104r, RX_BASE + 0x1a0, 0, 0, 7,  4,  0x800,    0x7,        HILINK_REG_VER_25BP,  "RXHFSIGDET_VTH_GRAY"),
    HILINK_REG_DEF(H25_RXHFSIGDET_VTH_HYS_ENf,                        RX_CSR104r, RX_BASE + 0x1a0, 0, 0, 6,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RXHFSIGDET_VTH_HYS_EN"),
    HILINK_REG_DEF(H25_RXHFSIGDET_BUF_OFST_GRAYf,                     RX_CSR104r, RX_BASE + 0x1a0, 0, 0, 1,  5,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RXHFSIGDET_BUF_OFST_GRAY"),
    HILINK_REG_DEF(H25_RXHFSIGDET_DIV_PWRDNBf,                        RX_CSR104r, RX_BASE + 0x1a0, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXHFSIGDET_DIV_PWRDNB"),
    HILINK_REG_DEF(H25_RX_CSR105_ALLf,                                RX_CSR105r, RX_BASE + 0x1a4, 1, 0, 0,  32, 0x800,    0x00000010, HILINK_REG_VER_25BP,  "RX_CSR105"),
    HILINK_REG_DEF(H25_RXHFSIGDET_LAT_M0_OFST_GRAYf,                  RX_CSR105r, RX_BASE + 0x1a4, 0, 0, 27, 4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXHFSIGDET_LAT_M0_OFST_GRAY"),
    HILINK_REG_DEF(H25_RXHFSIGDET_LAT_M180_OFST_GRAYf,                RX_CSR105r, RX_BASE + 0x1a4, 0, 0, 23, 4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXHFSIGDET_LAT_M180_OFST_GRAY"),
    HILINK_REG_DEF(H25_RXHFSIGDET_LAT_P0_OFST_GRAYf,                  RX_CSR105r, RX_BASE + 0x1a4, 0, 0, 19, 4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXHFSIGDET_LAT_P0_OFST_GRAY"),
    HILINK_REG_DEF(H25_RXHFSIGDET_LAT_P180_OFST_GRAYf,                RX_CSR105r, RX_BASE + 0x1a4, 0, 0, 15, 4,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXHFSIGDET_LAT_P180_OFST_GRAY"),
    HILINK_REG_DEF(H25_RXHFSIGDET_LAT_OFST_CAL_ENf,                   RX_CSR105r, RX_BASE + 0x1a4, 0, 0, 14, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXHFSIGDET_LAT_OFST_CAL_EN"),
    HILINK_REG_DEF(H25_RXHFSIGDET_LAT_OFST_CAL_SELf,                  RX_CSR105r, RX_BASE + 0x1a4, 0, 0, 12, 2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXHFSIGDET_LAT_OFST_CAL_SEL"),
    HILINK_REG_DEF(H25_RXHFSIGDET_PWRDNBf,                            RX_CSR105r, RX_BASE + 0x1a4, 0, 0, 11, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXHFSIGDET_PWRDNB"),
    HILINK_REG_DEF(H25_RXHFSIGDET_VTH_PWRDNBf,                        RX_CSR105r, RX_BASE + 0x1a4, 0, 0, 5,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXHFSIGDET_VTH_PWRDNB"),
    HILINK_REG_DEF(H25_RXJTAG_DET_TYPE_SELf,                          RX_CSR105r, RX_BASE + 0x1a4, 0, 0, 4,  1,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RXJTAG_DET_TYPE_SEL"),
    HILINK_REG_DEF(H25_RXJTAG_INITCLKf,                               RX_CSR105r, RX_BASE + 0x1a4, 0, 0, 3,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXJTAG_INITCLK"),
    HILINK_REG_DEF(H25_RXJTAG_INITMf,                                 RX_CSR105r, RX_BASE + 0x1a4, 0, 0, 2,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXJTAG_INITM"),
    HILINK_REG_DEF(H25_RXJTAG_INITPf,                                 RX_CSR105r, RX_BASE + 0x1a4, 0, 0, 1,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXJTAG_INITP"),
    HILINK_REG_DEF(H25_RXLFSIGDET_PWRDNBf,                            RX_CSR105r, RX_BASE + 0x1a4, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXLFSIGDET_PWRDNB"),
    HILINK_REG_DEF(H25_RX_CSR106_ALLf,                                RX_CSR106r, RX_BASE + 0x1a8, 1, 0, 0,  32, 0x800,    0x00022180, HILINK_REG_VER_25BP,  "RX_CSR106"),
    HILINK_REG_DEF(H25_RXSUMMER_AUX_OFST_ENf,                         RX_CSR106r, RX_BASE + 0x1a8, 0, 0, 21, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXSUMMER_AUX_OFST_EN"),
    HILINK_REG_DEF(H25_RXSUMMER_AUX_OFST_SELf,                        RX_CSR106r, RX_BASE + 0x1a8, 0, 0, 20, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXSUMMER_AUX_OFST_SEL"),
    HILINK_REG_DEF(H25_RXSUMMER_AUX_OFST_SIGNf,                       RX_CSR106r, RX_BASE + 0x1a8, 0, 0, 19, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXSUMMER_AUX_OFST_SIGN"),
    HILINK_REG_DEF(H25_RXSUMMER_BIAS_SELf,                            RX_CSR106r, RX_BASE + 0x1a8, 0, 0, 17, 2,  0x800,    0x1,        HILINK_REG_VER_25BP,  "RXSUMMER_BIAS_SEL"),
    HILINK_REG_DEF(H25_RXSUMMER_BOOSTf,                               RX_CSR106r, RX_BASE + 0x1a8, 0, 0, 15, 2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXSUMMER_BOOST"),
    HILINK_REG_DEF(H25_RXSUMMER_CM_COMP_SEL_GRAYf,                    RX_CSR106r, RX_BASE + 0x1a8, 0, 0, 10, 5,  0x800,    0x08,       HILINK_REG_VER_25BP,  "RXSUMMER_CM_COMP_SEL_GRAY"),
    HILINK_REG_DEF(H25_RXSUMMER_GAINf,                                RX_CSR106r, RX_BASE + 0x1a8, 0, 0, 7,  3,  0x800,    0x3,        HILINK_REG_VER_25BP,  "RXSUMMER_GAIN"),
    HILINK_REG_DEF(H25_RXSUMMER_I_MUTE_ENf,                           RX_CSR106r, RX_BASE + 0x1a8, 0, 0, 6,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXSUMMER_I_MUTE_EN"),
    HILINK_REG_DEF(H25_RXSUMMER_I_OFST_GRAYf,                         RX_CSR106r, RX_BASE + 0x1a8, 0, 0, 0,  6,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RXSUMMER_I_OFST_GRAY"),
    HILINK_REG_DEF(H25_RX_CSR107_ALLf,                                RX_CSR107r, RX_BASE + 0x1ac, 1, 0, 0,  32, 0x800,    0x00011000, HILINK_REG_VER_25BP,  "RX_CSR107"),
    HILINK_REG_DEF(H25_RXSUMMER_Q_MUTE_ENf,                           RX_CSR107r, RX_BASE + 0x1ac, 0, 0, 23, 1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXSUMMER_Q_MUTE_EN"),
    HILINK_REG_DEF(H25_RXSUMMER_Q_OFST_GRAYf,                         RX_CSR107r, RX_BASE + 0x1ac, 0, 0, 17, 6,  0x800,    0x00,       HILINK_REG_VER_25BP,  "RXSUMMER_Q_OFST_GRAY"),
    HILINK_REG_DEF(H25_RXSUMMER_RTRIMf,                               RX_CSR107r, RX_BASE + 0x1ac, 0, 0, 13, 4,  0x800,    0x8,        HILINK_REG_VER_25BP,  "RXSUMMER_RTRIM"),
    HILINK_REG_DEF(H25_RXTERM_CALf,                                   RX_CSR107r, RX_BASE + 0x1ac, 0, 0, 9,  4,  0x800,    0x8,        HILINK_REG_VER_25BP,  "RXTERM_CAL"),
    HILINK_REG_DEF(H25_RXTERM_SELf,                                   RX_CSR107r, RX_BASE + 0x1ac, 0, 0, 7,  2,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXTERM_SEL"),
    HILINK_REG_DEF(H25_RX_FSM_CLK_ENf,                                RX_CSR107r, RX_BASE + 0x1ac, 0, 0, 6,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RX_FSM_CLK_EN"),
    HILINK_REG_DEF(H25_RXCP_DIV_KJ_SELf,                              RX_CSR107r, RX_BASE + 0x1ac, 0, 0, 5,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXCP_DIV_KJ_SEL"),
    HILINK_REG_DEF(H25_RXLFSIGDET_COMP_MUTE_ENf,                      RX_CSR107r, RX_BASE + 0x1ac, 0, 0, 4,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXLFSIGDET_COMP_MUTE_EN"),
    HILINK_REG_DEF(H25_RXDFE_CEN_TAP1_ENf,                            RX_CSR107r, RX_BASE + 0x1ac, 0, 0, 3,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXDFE_CEN_TAP1_EN"),
    HILINK_REG_DEF(H25_RXJTAG_BYPASS_ENf,                             RX_CSR107r, RX_BASE + 0x1ac, 0, 0, 2,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "RXJTAG_BYPASS_EN"),
    HILINK_REG_DEF(H25_DFX_ENf,                                       RX_CSR107r, RX_BASE + 0x1ac, 0, 0, 1,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DFX_EN"),
    HILINK_REG_DEF(H25_DFX_OUTf,                                      RX_CSR107r, RX_BASE + 0x1ac, 0, 0, 0,  1,  0x800,    0x0,        HILINK_REG_VER_25BP,  "DFX_OUT"),

    HILINK_REG_DEF(H25_ADAP_CSR0_ALLf,                     ADAP_CSR0r, ADAP_BASE + 0x0, 1, 0, 0,  32, 0x400,    0x00000408, HILINK_REG_VER_25BP,  "ADAP_CSR0"),
    HILINK_REG_DEF(H25_BEACON_STATUS_LENf,                 ADAP_CSR0r, ADAP_BASE + 0x0, 0, 0, 10, 4,  0x400,    0x1,        HILINK_REG_VER_25BP,  "BEACON_STATUS_LEN"),
    HILINK_REG_DEF(H25_BEACON_SHT_LENf,                    ADAP_CSR0r, ADAP_BASE + 0x0, 0, 0, 3,  7,  0x400,    0x01,       HILINK_REG_VER_25BP,  "BEACON_SHT_LEN"),
    HILINK_REG_DEF(H25_LANE_CS_SELf,                       ADAP_CSR0r, ADAP_BASE + 0x0, 0, 0, 2,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LANE_CS_SEL"),
    HILINK_REG_DEF(H25_ADAP_SDPI_ENf,                      ADAP_CSR0r, ADAP_BASE + 0x0, 0, 0, 1,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "ADAP_SDPI_EN"),
    HILINK_REG_DEF(H25_LANE_MODEf,                         ADAP_CSR0r, ADAP_BASE + 0x0, 0, 0, 0,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LANE_MODE"),
    HILINK_REG_DEF(H25_ADAP_CSR1_ALLf,                     ADAP_CSR1r, ADAP_BASE + 0x4, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "ADAP_CSR1"),
    HILINK_REG_DEF(H25_MUBS_CLR_ENf,                       ADAP_CSR1r, ADAP_BASE + 0x4, 0, 0, 3,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "MUBS_CLR_EN"),
    HILINK_REG_DEF(H25_TX_MARGIN_MBUS_ENf,                 ADAP_CSR1r, ADAP_BASE + 0x4, 0, 0, 2,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "TX_MARGIN_MBUS_EN"),
    HILINK_REG_DEF(H25_TX_DEEMPH_MBUS_ENf,                 ADAP_CSR1r, ADAP_BASE + 0x4, 0, 0, 1,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "TX_DEEMPH_MBUS_EN"),
    HILINK_REG_DEF(H25_RX_LINK_TRAIN_MBUS_ENf,             ADAP_CSR1r, ADAP_BASE + 0x4, 0, 0, 0,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "RX_LINK_TRAIN_MBUS_EN"),
    HILINK_REG_DEF(H25_ADAP_CSR2_ALLf,                     ADAP_CSR2r, ADAP_BASE + 0x8, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "ADAP_CSR2"),
    HILINK_REG_DEF(H25_MBUS_RXEQVALf,                      ADAP_CSR2r, ADAP_BASE + 0x8, 0, 0, 30, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "MBUS_RXEQVAL"),
    HILINK_REG_DEF(H25_MBUS_LT_FBTYPSELf,                  ADAP_CSR2r, ADAP_BASE + 0x8, 0, 0, 28, 2,  0x400,    0x0,        HILINK_REG_VER_25BP,  "MBUS_LT_FBTYPSEL"),
    HILINK_REG_DEF(H25_MBUS_LT_REMOTE_REJECTf,             ADAP_CSR2r, ADAP_BASE + 0x8, 0, 0, 27, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "MBUS_LT_REMOTE_REJECT"),
    HILINK_REG_DEF(H25_MBUS_TX_MARGINf,                    ADAP_CSR2r, ADAP_BASE + 0x8, 0, 0, 24, 3,  0x400,    0x0,        HILINK_REG_VER_25BP,  "MBUS_TX_MARGIN"),
    HILINK_REG_DEF(H25_MBUS_LT_REMOTE_POST1_INITf,         ADAP_CSR2r, ADAP_BASE + 0x8, 0, 0, 18, 6,  0x400,    0x00,       HILINK_REG_VER_25BP,  "MBUS_LT_REMOTE_POST1_INIT"),
    HILINK_REG_DEF(H25_MBUS_LT_REMOTE_PRE1_INITf,          ADAP_CSR2r, ADAP_BASE + 0x8, 0, 0, 12, 6,  0x400,    0x00,       HILINK_REG_VER_25BP,  "MBUS_LT_REMOTE_PRE1_INIT"),
    HILINK_REG_DEF(H25_MBUS_RX_MARGIN_SAMPCNT_RESETf,      ADAP_CSR2r, ADAP_BASE + 0x8, 0, 0, 11, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "MBUS_RX_MARGIN_SAMPCNT_RESET"),
    HILINK_REG_DEF(H25_MBUS_RX_MARGIN_ERRCNT_RESETf,       ADAP_CSR2r, ADAP_BASE + 0x8, 0, 0, 10, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "MBUS_RX_MARGIN_ERRCNT_RESET"),
    HILINK_REG_DEF(H25_MBUS_RX_MARGIN_TYPEf,               ADAP_CSR2r, ADAP_BASE + 0x8, 0, 0, 9,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "MBUS_RX_MARGIN_TYPE"),
    HILINK_REG_DEF(H25_MBUS_RX_MARGIN_STARTf,              ADAP_CSR2r, ADAP_BASE + 0x8, 0, 0, 8,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "MBUS_RX_MARGIN_START"),
    HILINK_REG_DEF(H25_MBUS_RX_MARGIN_DIRf,                ADAP_CSR2r, ADAP_BASE + 0x8, 0, 0, 7,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "MBUS_RX_MARGIN_DIR"),
    HILINK_REG_DEF(H25_MBUS_RX_MARGIN_OFFSETf,             ADAP_CSR2r, ADAP_BASE + 0x8, 0, 0, 0,  7,  0x400,    0x00,       HILINK_REG_VER_25BP,  "MBUS_RX_MARGIN_OFFSET"),
    HILINK_REG_DEF(H25_ADAP_CSR3_ALLf,                     ADAP_CSR3r, ADAP_BASE + 0xc, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "ADAP_CSR3"),
    HILINK_REG_DEF(H25_MBUS_INVALID_REQUESTf,              ADAP_CSR3r, ADAP_BASE + 0xc, 0, 0, 31, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "MBUS_INVALID_REQUEST"),
    HILINK_REG_DEF(H25_MBUS_RXEQ_IN_PROGRESSf,             ADAP_CSR3r, ADAP_BASE + 0xc, 0, 0, 30, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "MBUS_RXEQ_IN_PROGRESS"),
    HILINK_REG_DEF(H25_MBUS_REMOTE_LFf,                    ADAP_CSR3r, ADAP_BASE + 0xc, 0, 0, 24, 6,  0x400,    0x00,       HILINK_REG_VER_25BP,  "MBUS_REMOTE_LF"),
    HILINK_REG_DEF(H25_MBUS_REMOTE_FSf,                    ADAP_CSR3r, ADAP_BASE + 0xc, 0, 0, 18, 6,  0x400,    0x00,       HILINK_REG_VER_25BP,  "MBUS_REMOTE_FS"),
    HILINK_REG_DEF(H25_MBUS_TX_DEEMPHf,                    ADAP_CSR3r, ADAP_BASE + 0xc, 0, 0, 0,  18, 0x400,    0x00000,    HILINK_REG_VER_25BP,  "MBUS_TX_DEEMPH"),
    HILINK_REG_DEF(H25_ADAP_CSR4_ALLf,                     ADAP_CSR4r, ADAP_BASE + 0x10, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "ADAP_CSR4"),
    HILINK_REG_DEF(H25_RXEYEDIAG_STAT_MBUSf,               ADAP_CSR4r, ADAP_BASE + 0x10, 0, 0, 16, 16, 0x400,    0x0000,     HILINK_REG_VER_25BP,  "RXEYEDIAG_STAT_MBUS"),
    HILINK_REG_DEF(H25_RX_MARGIN_ERRCNT_MBUSf,             ADAP_CSR4r, ADAP_BASE + 0x10, 0, 0, 9,  6,  0x400,    0x00,       HILINK_REG_VER_25BP,  "RX_MARGIN_ERRCNT_MBUS"),
    HILINK_REG_DEF(H25_RX_MARGIN_SAMPCNT_MBUSf,            ADAP_CSR4r, ADAP_BASE + 0x10, 0, 0, 2,  7,  0x400,    0x00,       HILINK_REG_VER_25BP,  "RX_MARGIN_SAMPCNT_MBUS"),
    HILINK_REG_DEF(H25_RX_MARGIN_STATUS_MBUSf,             ADAP_CSR4r, ADAP_BASE + 0x10, 0, 0, 1,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "RX_MARGIN_STATUS_MBUS"),
    HILINK_REG_DEF(H25_RX_MARGIN_NAK_MBUSf,                ADAP_CSR4r, ADAP_BASE + 0x10, 0, 0, 0,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "RX_MARGIN_NAK_MBUS"),
    HILINK_REG_DEF(H25_ADAP_CSR5_ALLf,                     ADAP_CSR5r, ADAP_BASE + 0x14, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "ADAP_CSR5"),
    HILINK_REG_DEF(H25_MSG_CPU_OP_ENf,                     ADAP_CSR5r, ADAP_BASE + 0x14, 0, 0, 31, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "MSG_CPU_OP_EN"),
    HILINK_REG_DEF(H25_MSG_OP_STARTf,                      ADAP_CSR5r, ADAP_BASE + 0x14, 0, 0, 30, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "MSG_OP_START"),
    HILINK_REG_DEF(H25_MSG_OP_CODEf,                       ADAP_CSR5r, ADAP_BASE + 0x14, 0, 0, 28, 2,  0x400,    0x0,        HILINK_REG_VER_25BP,  "MSG_OP_CODE"),
    HILINK_REG_DEF(H25_MSG_OP_ADDRf,                       ADAP_CSR5r, ADAP_BASE + 0x14, 0, 0, 16, 12, 0x400,    0x000,      HILINK_REG_VER_25BP,  "MSG_OP_ADDR"),
    HILINK_REG_DEF(H25_MSG_RD_DATAf,                       ADAP_CSR5r, ADAP_BASE + 0x14, 0, 0, 8,  8,  0x400,    0x00,       HILINK_REG_VER_25BP,  "MSG_RD_DATA"),
    HILINK_REG_DEF(H25_MSG_WR_DATAf,                       ADAP_CSR5r, ADAP_BASE + 0x14, 0, 0, 0,  8,  0x400,    0x00,       HILINK_REG_VER_25BP,  "MSG_WR_DATA"),
    HILINK_REG_DEF(H25_ADAP_CSR6_ALLf,                     ADAP_CSR6r, ADAP_BASE + 0x18, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "ADAP_CSR6"),
    HILINK_REG_DEF(H25_MBUS_TIMEOUTf,                      ADAP_CSR6r, ADAP_BASE + 0x18, 0, 0, 8,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "MBUS_TIMEOUT"),
    HILINK_REG_DEF(H25_MBUS_STATUSf,                       ADAP_CSR6r, ADAP_BASE + 0x18, 0, 0, 0,  8,  0x400,    0x00,       HILINK_REG_VER_25BP,  "MBUS_STATUS"),
    HILINK_REG_DEF(H25_ADAP_CSR7_ALLf,                     ADAP_CSR7r, ADAP_BASE + 0x1c, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "ADAP_CSR7"),
    HILINK_REG_DEF(H25_ADAP_TX_DETECTRX_RESULTf,           ADAP_CSR7r, ADAP_BASE + 0x1c, 0, 0, 27, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "ADAP_TX_DETECTRX_RESULT"),
    HILINK_REG_DEF(H25_TX_MARGIN_PIN_STATUSf,              ADAP_CSR7r, ADAP_BASE + 0x1c, 0, 0, 24, 3,  0x400,    0x0,        HILINK_REG_VER_25BP,  "TX_MARGIN_PIN_STATUS"),
    HILINK_REG_DEF(H25_TX_DEEMPH_PIN_STATUSf,              ADAP_CSR7r, ADAP_BASE + 0x1c, 0, 0, 6,  18, 0x400,    0x00000,    HILINK_REG_VER_25BP,  "TX_DEEMPH_PIN_STATUS"),
    HILINK_REG_DEF(H25_TX_DETECTRX_EN_PIN_STATUSf,         ADAP_CSR7r, ADAP_BASE + 0x1c, 0, 0, 5,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "TX_DETECTRX_EN_PIN_STATUS"),
    HILINK_REG_DEF(H25_TX_CURR_SDPI_EVENT_IDf,             ADAP_CSR7r, ADAP_BASE + 0x1c, 0, 0, 0,  5,  0x400,    0x00,       HILINK_REG_VER_25BP,  "TX_CURR_SDPI_EVENT_ID"),
    HILINK_REG_DEF(H25_ADAP_CSR8_ALLf,                     ADAP_CSR8r, ADAP_BASE + 0x20, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "ADAP_CSR8"),
    HILINK_REG_DEF(H25_ADAP_TX_SDPI_EVENT_CMDf,            ADAP_CSR8r, ADAP_BASE + 0x20, 0, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "ADAP_TX_SDPI_EVENT_CMD"),
    HILINK_REG_DEF(H25_ADAP_CSR9_ALLf,                     ADAP_CSR9r, ADAP_BASE + 0x24, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "ADAP_CSR9"),
    HILINK_REG_DEF(H25_ADAP_RX_SDPI_EVENT_STATUSf,         ADAP_CSR9r, ADAP_BASE + 0x24, 0, 0, 15, 16, 0x400,    0x0000,     HILINK_REG_VER_25BP,  "ADAP_RX_SDPI_EVENT_STATUS"),
    HILINK_REG_DEF(H25_RXEQ_COARSETUNE_START_PIN_STATUSf,  ADAP_CSR9r, ADAP_BASE + 0x24, 0, 0, 14, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "RXEQ_COARSETUNE_START_PIN_STATUS"),
    HILINK_REG_DEF(H25_RXEQ_FINETUNE_START_PIN_STATUSf,    ADAP_CSR9r, ADAP_BASE + 0x24, 0, 0, 13, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "RXEQ_FINETUNE_START_PIN_STATUS"),
    HILINK_REG_DEF(H25_RX_TERM_FLOATING_PIN_STATUSf,       ADAP_CSR9r, ADAP_BASE + 0x24, 0, 0, 12, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "RX_TERM_FLOATING_PIN_STATUS"),
    HILINK_REG_DEF(H25_RX_LT_REMOTE_REJECTf,               ADAP_CSR9r, ADAP_BASE + 0x24, 0, 0, 11, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "RX_LT_REMOTE_REJECT"),
    HILINK_REG_DEF(H25_RX_LT_FBTYPESELf,                   ADAP_CSR9r, ADAP_BASE + 0x24, 0, 0, 9,  2,  0x400,    0x0,        HILINK_REG_VER_25BP,  "RX_LT_FBTYPESEL"),
    HILINK_REG_DEF(H25_RXEYEDIAG_START_PIN_STATUSf,        ADAP_CSR9r, ADAP_BASE + 0x24, 0, 0, 8,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "RXEYEDIAG_START_PIN_STATUS"),
    HILINK_REG_DEF(H25_RX_CURR_SDPI_EVENT_IDf,             ADAP_CSR9r, ADAP_BASE + 0x24, 0, 0, 0,  8,  0x400,    0x00,       HILINK_REG_VER_25BP,  "RX_CURR_SDPI_EVENT_ID"),
    HILINK_REG_DEF(H25_ADAP_CSR10_ALLf,                    ADAP_CSR10r, ADAP_BASE + 0x28, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "ADAP_CSR10"),
    HILINK_REG_DEF(H25_ADAP_RX_SDPI_EVENT_CMDf,            ADAP_CSR10r, ADAP_BASE + 0x28, 0, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "ADAP_RX_SDPI_EVENT_CMD"),
    HILINK_REG_DEF(H25_ADAP_CSR11_ALLf,                    ADAP_CSR11r, ADAP_BASE + 0x2c, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "ADAP_CSR11"),
    HILINK_REG_DEF(H25_SDS_RELOAD_OP_PINf,                 ADAP_CSR11r, ADAP_BASE + 0x2c, 0, 0, 25, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "SDS_RELOAD_OP_PIN"),
    HILINK_REG_DEF(H25_LANE_REFCLK_ACKf,                   ADAP_CSR11r, ADAP_BASE + 0x2c, 0, 0, 24, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LANE_REFCLK_ACK"),
    HILINK_REG_DEF(H25_RXTX_STATUSf,                       ADAP_CSR11r, ADAP_BASE + 0x2c, 0, 0, 23, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "RXTX_STATUS"),
    HILINK_REG_DEF(H25_LANE_POWER_STATUSf,                 ADAP_CSR11r, ADAP_BASE + 0x2c, 0, 0, 20, 3,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LANE_POWER_STATUS"),
    HILINK_REG_DEF(H25_LANE_WIDTH_STATUSf,                 ADAP_CSR11r, ADAP_BASE + 0x2c, 0, 0, 17, 3,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LANE_WIDTH_STATUS"),
    HILINK_REG_DEF(H25_LANE_RATE_STATUSf,                  ADAP_CSR11r, ADAP_BASE + 0x2c, 0, 0, 14, 3,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LANE_RATE_STATUS"),
    HILINK_REG_DEF(H25_LOAD_REQ_PIN_STATUSf,               ADAP_CSR11r, ADAP_BASE + 0x2c, 0, 0, 13, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "LOAD_REQ_PIN_STATUS"),
    HILINK_REG_DEF(H25_STORE_REQ_PIN_STATUSf,              ADAP_CSR11r, ADAP_BASE + 0x2c, 0, 0, 12, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "STORE_REQ_PIN_STATUS"),
    HILINK_REG_DEF(H25_PWR_L12_PIN_STATUSf,                ADAP_CSR11r, ADAP_BASE + 0x2c, 0, 0, 11, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "PWR_L12_PIN_STATUS"),
    HILINK_REG_DEF(H25_RX_EIDETECT_DISABLE_PIN_STATUSf,    ADAP_CSR11r, ADAP_BASE + 0x2c, 0, 0, 10, 1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "RX_EIDETECT_DISABLE_PIN_STATUS"),
    HILINK_REG_DEF(H25_L1SS_ACTIVE_PIN_STATUSf,            ADAP_CSR11r, ADAP_BASE + 0x2c, 0, 0, 9,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "L1SS_ACTIVE_PIN_STATUS"),
    HILINK_REG_DEF(H25_RXL0S_ENABLE_PIN_STATUSf,           ADAP_CSR11r, ADAP_BASE + 0x2c, 0, 0, 8,  1,  0x400,    0x0,        HILINK_REG_VER_25BP,  "RXL0S_ENABLE_PIN_STATUS"),
    HILINK_REG_DEF(H25_POWERSTATUS_PIN_STATUSf,            ADAP_CSR11r, ADAP_BASE + 0x2c, 0, 0, 5,  3,  0x400,    0x0,        HILINK_REG_VER_25BP,  "POWERSTATUS_PIN_STATUS"),
    HILINK_REG_DEF(H25_DATAWIDTH_PIN_STATUSf,              ADAP_CSR11r, ADAP_BASE + 0x2c, 0, 0, 3,  2,  0x400,    0x0,        HILINK_REG_VER_25BP,  "DATAWIDTH_PIN_STATUS"),
    HILINK_REG_DEF(H25_DATARATE_PIN_STATUSf,               ADAP_CSR11r, ADAP_BASE + 0x2c, 0, 0, 0,  3,  0x400,    0x0,        HILINK_REG_VER_25BP,  "DATARATE_PIN_STATUS"),
    HILINK_REG_DEF(H25_ADAP_CSR12_ALLf,                    ADAP_CSR12r, ADAP_BASE + 0x30, 1, 0, 0,  32, 0x400,    0x00707540, HILINK_REG_VER_25BP,  "ADAP_CSR12"),
    HILINK_REG_DEF(H25_TX_FSf,                             ADAP_CSR12r, ADAP_BASE + 0x30, 0, 0, 18, 6,  0x400,    0x1C,       HILINK_REG_VER_25BP,  "TX_FS"),
    HILINK_REG_DEF(H25_TX_FFE_6DBf,                        ADAP_CSR12r, ADAP_BASE + 0x30, 0, 0, 0,  18, 0x400,    0x07540,    HILINK_REG_VER_25BP,  "TX_FFE_6DB"),
    HILINK_REG_DEF(H25_ADAP_CSR13_ALLf,                    ADAP_CSR13r, ADAP_BASE + 0x34, 1, 0, 0,  32, 0x400,    0x003055C0, HILINK_REG_VER_25BP,  "ADAP_CSR13"),
    HILINK_REG_DEF(H25_TX_LFf,                             ADAP_CSR13r, ADAP_BASE + 0x34, 0, 0, 18, 6,  0x400,    0x0C,       HILINK_REG_VER_25BP,  "TX_LF"),
    HILINK_REG_DEF(H25_TX_FFE_3P5DBf,                      ADAP_CSR13r, ADAP_BASE + 0x34, 0, 0, 0,  18, 0x400,    0x055C0,    HILINK_REG_VER_25BP,  "TX_FFE_3P5DB"),
    HILINK_REG_DEF(H25_ADAP_CSR14_ALLf,                    ADAP_CSR14r, ADAP_BASE + 0x38, 1, 0, 0,  32, 0x400,    0x00000700, HILINK_REG_VER_25BP,  "ADAP_CSR14"),
    HILINK_REG_DEF(H25_TX_FFE_0DBf,                        ADAP_CSR14r, ADAP_BASE + 0x38, 0, 0, 0,  18, 0x400,    0x00700,    HILINK_REG_VER_25BP,  "TX_FFE_0DB"),
    HILINK_REG_DEF(H25_ADAP_CSR15_ALLf,                    ADAP_CSR15r, ADAP_BASE + 0x3c, 1, 0, 0,  32, 0x400,    0x00000000, HILINK_REG_VER_25BP,  "ADAP_CSR15"),
    HILINK_REG_DEF(H25_TX_SDPI_CURR_REQf,                  ADAP_CSR15r, ADAP_BASE + 0x3c, 0, 0, 8,  5,  0x400,    0x00,       HILINK_REG_VER_25BP,  "TX_SDPI_CURR_REQ"),
    HILINK_REG_DEF(H25_RX_SDPI_CURR_REQf,                  ADAP_CSR15r, ADAP_BASE + 0x3c, 0, 0, 0,  8,  0x400,    0x00,       HILINK_REG_VER_25BP,  "RX_SDPI_CURR_REQ"),

/* API */
    HILINK_REG_DEF(H25_TOPAPI_CSR0_ALLf,                                  TOPAPI_CSR0r, TOPAPI_BASE + 0x0,    1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "TOPAPICSR0(TOP"), /* TOPAPICSR0(TOP */
    HILINK_REG_DEF(H25_TOP_HALTSINGLESTEP_APIf,                           TOPAPI_CSR0r, TOPAPI_BASE + 0x0,    0, 0, 31, 1,  0,    0x0, HILINK_REG_VER_25BP, "TOP_HALTSINGLESTEP_API"), /* TOP_HALTSINGLESTEP_API */
    HILINK_REG_DEF(H25_TOP_HALTSTATECHANGE_APIf,                          TOPAPI_CSR0r, TOPAPI_BASE + 0x0,    0, 0, 30, 1,  0,    0x0, HILINK_REG_VER_25BP, "TOP_HALTSTATECHANGE_API"), /* TOP_HALTSTATECHANGE_API */
    HILINK_REG_DEF(H25_TOP_HALTIMMEDIATELY_APIf,                          TOPAPI_CSR0r, TOPAPI_BASE + 0x0,    0, 0, 29, 1,  0,    0x0, HILINK_REG_VER_25BP, "TOP_HALTIMMEDIATELY_API"), /* TOP_HALTIMMEDIATELY_API */
    HILINK_REG_DEF(H25_TOP_HALT_ID_APIf,                                  TOPAPI_CSR0r, TOPAPI_BASE + 0x0,    0, 0, 21, 8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_HALT_ID_API"), /* TOP_HALT_ID_API */
    HILINK_REG_DEF(H25_TOP_CSR1_SPARE20TO1f,                              TOPAPI_CSR0r, TOPAPI_BASE + 0x0,    0, 0, 1,  20, 0,    0x0, HILINK_REG_VER_25BP, "TOP_CSR1_SPARE20TO1"), /* TOP_CSR1_SPARE20TO1 */
    HILINK_REG_DEF(H25_CODE_CRC_EN_APIf,                                  TOPAPI_CSR0r, TOPAPI_BASE + 0x0,    0, 0, 0,  1,  0,    0x0, HILINK_REG_VER_25BP, "CODE_CRC_EN_API"), /* CODE_CRC_EN_API */
    HILINK_REG_DEF(H25_TOPAPI_CSR1_ALLf,                                  TOPAPI_CSR1r, TOPAPI_BASE + 0x4,    1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "TOPAPICSR1"), /* TOPAPICSR1 */
    HILINK_REG_DEF(H25_TOP_CSR0_SPARE31TO14f,                             TOPAPI_CSR1r, TOPAPI_BASE + 0x4,    0, 0, 14, 18, 0,    0x0, HILINK_REG_VER_25BP, "TOP_CSR0_SPARE31TO14"), /* TOP_CSR0_SPARE31TO14 */
    HILINK_REG_DEF(H25_TOP_ERR_MSG_APIf,                                  TOPAPI_CSR1r, TOPAPI_BASE + 0x4,    0, 0, 10, 4,  0,    0x0, HILINK_REG_VER_25BP, "TOP_ERR_MSG_API"), /* TOP_ERR_MSG_API */
    HILINK_REG_DEF(H25_TOP_WARNING_MSG_APIf,                              TOPAPI_CSR1r, TOPAPI_BASE + 0x4,    0, 0, 6,  4,  0,    0x0, HILINK_REG_VER_25BP, "TOP_WARNING_MSG_API"), /* TOP_WARNING_MSG_API */
    HILINK_REG_DEF(H25_CODE_CRC_STATUS_APIf,                              TOPAPI_CSR1r, TOPAPI_BASE + 0x4,    0, 0, 5,  1,  0,    0x0, HILINK_REG_VER_25BP, "CODE_CRC_STATUS_API"), /* CODE_CRC_STATUS_API */
    HILINK_REG_DEF(H25_TOP_FSM_DONE_APIf,                                 TOPAPI_CSR1r, TOPAPI_BASE + 0x4,    0, 0, 4,  1,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_DONE_API"), /* TOP_FSM_DONE_API */
    HILINK_REG_DEF(H25_DS_SLICE_COUNT_APIf,                               TOPAPI_CSR1r, TOPAPI_BASE + 0x4,    0, 0, 0,  4,  0,    0x0, HILINK_REG_VER_25BP, "DS_SLICE_COUNT_API"), /* DS_SLICE_COUNT_API */
    HILINK_REG_DEF(H25_CSAPI_CSR0_ALLf,                                   CSAPI_CSR0r,  CSAPI_BASE + 0x0,     1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "CSAPICSR0"), /* CSAPICSR0 */
    HILINK_REG_DEF(H25_CS_HALTSINGLESTEP_APIf,                            CSAPI_CSR0r,  CSAPI_BASE + 0x0,     0, 0, 31, 1,  0,    0x0, HILINK_REG_VER_25BP, "CS_HALTSINGLESTEP_API"), /* CS_HALTSINGLESTEP_API */
    HILINK_REG_DEF(H25_CS_HALTSTATECHANGE_APIf,                           CSAPI_CSR0r,  CSAPI_BASE + 0x0,     0, 0, 30, 1,  0,    0x0, HILINK_REG_VER_25BP, "CS_HALTSTATECHANGE_API"), /* CS_HALTSTATECHANGE_API */
    HILINK_REG_DEF(H25_CS_HALTIMMEDIATELY_APIf,                           CSAPI_CSR0r,  CSAPI_BASE + 0x0,     0, 0, 29, 1,  0,    0x0, HILINK_REG_VER_25BP, "CS_HALTIMMEDIATELY_API"), /* CS_HALTIMMEDIATELY_API */
    HILINK_REG_DEF(H25_CS0_CALIB_EN_APIf,                                 CSAPI_CSR0r,  CSAPI_BASE + 0x0,     0, 0, 28, 1,  0,    0x0, HILINK_REG_VER_25BP, "CS0_CALIB_EN_API"), /* CS0_CALIB_EN_API */
    HILINK_REG_DEF(H25_CS1_CALIB_EN_APIf,                                 CSAPI_CSR0r,  CSAPI_BASE + 0x0,     0, 0, 27, 1,  0,    0x0, HILINK_REG_VER_25BP, "CS1_CALIB_EN_API"), /* CS1_CALIB_EN_API */
    HILINK_REG_DEF(H25_CS_TEMPERATURE_UPDATE_EN_APIf,                     CSAPI_CSR0r,  CSAPI_BASE + 0x0,     0, 0, 26, 1,  0,    0x0, HILINK_REG_VER_25BP, "CS_TEMPERATURE_UPDATE_EN_API"), /* CS_TEMPERATURE_UPDATE_EN_API */
    HILINK_REG_DEF(H25_CS_CSR0_SPARE25TO0f,                               CSAPI_CSR0r,  CSAPI_BASE + 0x0,     0, 0, 0,  26, 0,    0x0, HILINK_REG_VER_25BP, "CS_CSR0_SPARE25TO0"), /* CS_CSR0_SPARE25TO0 */
    HILINK_REG_DEF(H25_CSAPI_CSR1_ALLf,                                   CSAPI_CSR1r,  CSAPI_BASE + 0x4,     1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "CSAPICSR1"), /* CSAPICSR1 */
    HILINK_REG_DEF(H25_CS0_MCLK_SYS_DIV_APIf,                             CSAPI_CSR1r,  CSAPI_BASE + 0x4,     0, 0, 30, 2,  0,    0x0, HILINK_REG_VER_25BP, "CS0_MCLK_SYS_DIV_API"), /* CS0_MCLK_SYS_DIV_API */
    HILINK_REG_DEF(H25_CS0_HSCLK_DIRECTION_APIf,                          CSAPI_CSR1r,  CSAPI_BASE + 0x4,     0, 0, 28, 2,  0,    0x0, HILINK_REG_VER_25BP, "CS0_HSCLK_DIRECTION_API"), /* CS0_HSCLK_DIRECTION_API */
    HILINK_REG_DEF(H25_CS0_SSC_TYPE_APIf,                                 CSAPI_CSR1r,  CSAPI_BASE + 0x4,     0, 0, 23, 5,  0,    0x0, HILINK_REG_VER_25BP, "CS0_SSC_TYPE_API"), /* CS0_SSC_TYPE_API */
    HILINK_REG_DEF(H25_CS0_REFCLK_FREQ_SEL_APIf,                          CSAPI_CSR1r,  CSAPI_BASE + 0x4,     0, 0, 19, 4,  0,    0x0, HILINK_REG_VER_25BP, "CS0_REFCLK_FREQ_SEL_API"), /* CS0_REFCLK_FREQ_SEL_API */
    HILINK_REG_DEF(H25_CS0_COMMON_REFCLK_MODE_EN_APIf,                    CSAPI_CSR1r,  CSAPI_BASE + 0x4,     0, 0, 18, 1,  0,    0x0, HILINK_REG_VER_25BP, "CS0_COMMON_REFCLK_MODE_EN_API"), /* CS0_COMMON_REFCLK_MODE_EN_API */
    HILINK_REG_DEF(H25_CS0_MCLK_DIV_APIf,                                 CSAPI_CSR1r,  CSAPI_BASE + 0x4,     0, 0, 16, 2,  0,    0x0, HILINK_REG_VER_25BP, "CS0_MCLK_DIV_API"), /* CS0_MCLK_DIV_API */
    HILINK_REG_DEF(H25_CS_CSR1_SPARE17TO0f,                               CSAPI_CSR1r,  CSAPI_BASE + 0x4,     0, 0, 0,  16, 0,    0x0, HILINK_REG_VER_25BP, "CS_CSR1_SPARE17TO0"), /* CS_CSR1_SPARE17TO0 */
    HILINK_REG_DEF(H25_CSAPI_CSR2_ALLf,                                   CSAPI_CSR2r,  CSAPI_BASE + 0x8,     1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "CSAPICSR2"), /* CSAPICSR2 */
    HILINK_REG_DEF(H25_CS_CSR2_SPARE31TO24f,                              CSAPI_CSR2r,  CSAPI_BASE + 0x8,     0, 0, 24, 8,  0,    0x0, HILINK_REG_VER_25BP, "CS_CSR2_SPARE31TO24"), /* CS_CSR2_SPARE31TO24 */
    HILINK_REG_DEF(H25_CS0_CALIB_BOOSTOSC_BYPASS_APIf,                    CSAPI_CSR2r,  CSAPI_BASE + 0x8,     0, 0, 23, 1,  0,    0x0, HILINK_REG_VER_25BP, "CS0_CALIB_BOOSTOSC_BYPASS_API"), /* CS0_CALIB_BOOSTOSC_BYPASS_API */
    HILINK_REG_DEF(H25_CS0_CALIB_BOOSTLDO_BYPASS_APIf,                    CSAPI_CSR2r,  CSAPI_BASE + 0x8,     0, 0, 22, 1,  0,    0x0, HILINK_REG_VER_25BP, "CS0_CALIB_BOOSTLDO_BYPASS_API"), /* CS0_CALIB_BOOSTLDO_BYPASS_API */
    HILINK_REG_DEF(H25_CS0_CALIB_RCVLDO_BYPASS_APIf,                      CSAPI_CSR2r,  CSAPI_BASE + 0x8,     0, 0, 21, 1,  0,    0x0, HILINK_REG_VER_25BP, "CS0_CALIB_RCVLDO_BYPASS_API"), /* CS0_CALIB_RCVLDO_BYPASS_API */
    HILINK_REG_DEF(H25_CS0_CALIB_PFDLDO_BYPASS_APIf,                      CSAPI_CSR2r,  CSAPI_BASE + 0x8,     0, 0, 20, 1,  0,    0x0, HILINK_REG_VER_25BP, "CS0_CALIB_PFDLDO_BYPASS_API"), /* CS0_CALIB_PFDLDO_BYPASS_API */
    HILINK_REG_DEF(H25_CS0_CALIB_DCOLDO_BYPASS_APIf,                      CSAPI_CSR2r,  CSAPI_BASE + 0x8,     0, 0, 19, 1,  0,    0x0, HILINK_REG_VER_25BP, "CS0_CALIB_DCOLDO_BYPASS_API"), /* CS0_CALIB_DCOLDO_BYPASS_API */
    HILINK_REG_DEF(H25_CS0_CALIB_HSCLKLDO_BYPASS_APIf,                    CSAPI_CSR2r,  CSAPI_BASE + 0x8,     0, 0, 18, 1,  0,    0x0, HILINK_REG_VER_25BP, "CS0_CALIB_HSCLKLDO_BYPASS_API"), /* CS0_CALIB_HSCLKLDO_BYPASS_API */
    HILINK_REG_DEF(H25_CS0_CALIB_TSENSOR_BYPASS_APIf,                     CSAPI_CSR2r,  CSAPI_BASE + 0x8,     0, 0, 17, 1,  0,    0x0, HILINK_REG_VER_25BP, "CS0_CALIB_TSENSOR_BYPASS_API"), /* CS0_CALIB_TSENSOR_BYPASS_API */
    HILINK_REG_DEF(H25_CS0_CALIB_DCO_BYPASS_APIf,                         CSAPI_CSR2r,  CSAPI_BASE + 0x8,     0, 0, 16, 1,  0,    0x0, HILINK_REG_VER_25BP, "CS0_CALIB_DCO_BYPASS_API"), /* CS0_CALIB_DCO_BYPASS_API */
    HILINK_REG_DEF(H25_CS0_CALIB_TXTERM_BYPASS_APIf,                      CSAPI_CSR2r,  CSAPI_BASE + 0x8,     0, 0, 15, 1,  0,    0x0, HILINK_REG_VER_25BP, "CS0_CALIB_TXTERM_BYPASS_API"), /* CS0_CALIB_TXTERM_BYPASS_API */
    HILINK_REG_DEF(H25_CS0_CALIB_RXTERM_BYPASS_APIf,                      CSAPI_CSR2r,  CSAPI_BASE + 0x8,     0, 0, 14, 1,  0,    0x0, HILINK_REG_VER_25BP, "CS0_CALIB_RXTERM_BYPASS_API"), /* CS0_CALIB_RXTERM_BYPASS_API */
    HILINK_REG_DEF(H25_CS0_CALIB_BANDGAP_BYPASS_APIf,                     CSAPI_CSR2r,  CSAPI_BASE + 0x8,     0, 0, 13, 1,  0,    0x0, HILINK_REG_VER_25BP, "CS0_CALIB_BANDGAP_BYPASS_API"), /* CS0_CALIB_BANDGAP_BYPASS_API */
    HILINK_REG_DEF(H25_CS0_CALIB_LPF_BYPASS_APIf,                         CSAPI_CSR2r,  CSAPI_BASE + 0x8,     0, 0, 12, 1,  0,    0x0, HILINK_REG_VER_25BP, "CS0_CALIB_LPF_BYPASS_API"), /* CS0_CALIB_LPF_BYPASS_API */
    HILINK_REG_DEF(H25_CS0_CALIB_GEN3PLL_BYPASS_APIf,                     CSAPI_CSR2r,  CSAPI_BASE + 0x8,     0, 0, 11, 1,  0,    0x0, HILINK_REG_VER_25BP, "CS0_CALIB_GEN3PLL_BYPASS_API"), /* CS0_CALIB_GEN3PLL_BYPASS_API */
    HILINK_REG_DEF(H25_CS_CSR2_SPARE10TO0f,                               CSAPI_CSR2r,  CSAPI_BASE + 0x8,     0, 0, 0,  11, 0,    0x0, HILINK_REG_VER_25BP, "CS_CSR2_SPARE10TO0"), /* CS_CSR2_SPARE10TO0 */
    HILINK_REG_DEF(H25_CSAPI_CSR3_ALLf,                                   CSAPI_CSR3r,  CSAPI_BASE + 0xc,     1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "CSAPICSR3"), /* CSAPICSR3 */
    HILINK_REG_DEF(H25_CS1_MCLK_SYS_DIV_APIf,                             CSAPI_CSR3r,  CSAPI_BASE + 0xc,     0, 0, 30, 2,  0,    0x0, HILINK_REG_VER_25BP, "CS1_MCLK_SYS_DIV_API"), /* CS1_MCLK_SYS_DIV_API */
    HILINK_REG_DEF(H25_CS1_HSCLK_DIRECTION_APIf,                          CSAPI_CSR3r,  CSAPI_BASE + 0xc,     0, 0, 28, 2,  0,    0x0, HILINK_REG_VER_25BP, "CS1_HSCLK_DIRECTION_API"), /* CS1_HSCLK_DIRECTION_API */
    HILINK_REG_DEF(H25_CS1_SSC_TYPE_APIf,                                 CSAPI_CSR3r,  CSAPI_BASE + 0xc,     0, 0, 23, 5,  0,    0x0, HILINK_REG_VER_25BP, "CS1_SSC_TYPE_API"), /* CS1_SSC_TYPE_API */
    HILINK_REG_DEF(H25_CS1_REFCLK_FREQ_SEL_APIf,                          CSAPI_CSR3r,  CSAPI_BASE + 0xc,     0, 0, 19, 4,  0,    0x0, HILINK_REG_VER_25BP, "CS1_REFCLK_FREQ_SEL_API"), /* CS1_REFCLK_FREQ_SEL_API */
    HILINK_REG_DEF(H25_CS1_COMMON_REFCLK_MODE_EN_APIf,                    CSAPI_CSR3r,  CSAPI_BASE + 0xc,     0, 0, 18, 1,  0,    0x0, HILINK_REG_VER_25BP, "CS1_COMMON_REFCLK_MODE_EN_API"), /* CS1_COMMON_REFCLK_MODE_EN_API */
    HILINK_REG_DEF(H25_CS1_MCLK_DIV_APIf,                                 CSAPI_CSR3r,  CSAPI_BASE + 0xc,     0, 0, 16, 2,  0,    0x0, HILINK_REG_VER_25BP, "CS1_MCLK_DIV_API"), /* CS1_MCLK_DIV_API */
    HILINK_REG_DEF(H25_CS_CSR3_SPARE17TO0f,                               CSAPI_CSR3r,  CSAPI_BASE + 0xc,     0, 0, 0,  16, 0,    0x0, HILINK_REG_VER_25BP, "CS_CSR3_SPARE17TO0"), /* CS_CSR3_SPARE17TO0 */
    HILINK_REG_DEF(H25_CSAPI_CSR4_ALLf,                                   CSAPI_CSR4r,  CSAPI_BASE + 0x10,    1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "CSAPICSR4"), /* CSAPICSR4 */
    HILINK_REG_DEF(H25_CS_CSR4_SPARE31TO24f,                              CSAPI_CSR4r,  CSAPI_BASE + 0x10,    0, 0, 24, 8,  0,    0x0, HILINK_REG_VER_25BP, "CS_CSR4_SPARE31TO24"), /* CS_CSR4_SPARE31TO24 */
    HILINK_REG_DEF(H25_CS1_CALIB_BOOSTOSC_BYPASS_APIf,                    CSAPI_CSR4r,  CSAPI_BASE + 0x10,    0, 0, 23, 1,  0,    0x0, HILINK_REG_VER_25BP, "CS1_CALIB_BOOSTOSC_BYPASS_API"), /* CS1_CALIB_BOOSTOSC_BYPASS_API */
    HILINK_REG_DEF(H25_CS1_CALIB_BOOSTLDO_BYPASS_APIf,                    CSAPI_CSR4r,  CSAPI_BASE + 0x10,    0, 0, 22, 1,  0,    0x0, HILINK_REG_VER_25BP, "CS1_CALIB_BOOSTLDO_BYPASS_API"), /* CS1_CALIB_BOOSTLDO_BYPASS_API */
    HILINK_REG_DEF(H25_CS1_CALIB_RCVLDO_BYPASS_APIf,                      CSAPI_CSR4r,  CSAPI_BASE + 0x10,    0, 0, 21, 1,  0,    0x0, HILINK_REG_VER_25BP, "CS1_CALIB_RCVLDO_BYPASS_API"), /* CS1_CALIB_RCVLDO_BYPASS_API */
    HILINK_REG_DEF(H25_CS1_CALIB_PFDLDO_BYPASS_APIf,                      CSAPI_CSR4r,  CSAPI_BASE + 0x10,    0, 0, 20, 1,  0,    0x0, HILINK_REG_VER_25BP, "CS1_CALIB_PFDLDO_BYPASS_API"), /* CS1_CALIB_PFDLDO_BYPASS_API */
    HILINK_REG_DEF(H25_CS1_CALIB_DCOLDO_BYPASS_APIf,                      CSAPI_CSR4r,  CSAPI_BASE + 0x10,    0, 0, 19, 1,  0,    0x0, HILINK_REG_VER_25BP, "CS1_CALIB_DCOLDO_BYPASS_API"), /* CS1_CALIB_DCOLDO_BYPASS_API */
    HILINK_REG_DEF(H25_CS1_CALIB_HSCLKLDO_BYPASS_APIf,                    CSAPI_CSR4r,  CSAPI_BASE + 0x10,    0, 0, 18, 1,  0,    0x0, HILINK_REG_VER_25BP, "CS1_CALIB_HSCLKLDO_BYPASS_API"), /* CS1_CALIB_HSCLKLDO_BYPASS_API */
    HILINK_REG_DEF(H25_CS1_CALIB_TSENSOR_BYPASS_APIf,                     CSAPI_CSR4r,  CSAPI_BASE + 0x10,    0, 0, 17, 1,  0,    0x0, HILINK_REG_VER_25BP, "CS1_CALIB_TSENSOR_BYPASS_API"), /* CS1_CALIB_TSENSOR_BYPASS_API */
    HILINK_REG_DEF(H25_CS1_CALIB_DCO_BYPASS_APIf,                         CSAPI_CSR4r,  CSAPI_BASE + 0x10,    0, 0, 16, 1,  0,    0x0, HILINK_REG_VER_25BP, "CS1_CALIB_DCO_BYPASS_API"), /* CS1_CALIB_DCO_BYPASS_API */
    HILINK_REG_DEF(H25_CS_CSR4_SPARE15TO13f,                              CSAPI_CSR4r,  CSAPI_BASE + 0x10,    0, 0, 13, 3,  0,    0x0, HILINK_REG_VER_25BP, "CS_CSR4_SPARE15TO13"), /* CS_CSR4_SPARE15TO13 */
    HILINK_REG_DEF(H25_CS1_CALIB_LPF_BYPASS_APIf,                         CSAPI_CSR4r,  CSAPI_BASE + 0x10,    0, 0, 12, 1,  0,    0x0, HILINK_REG_VER_25BP, "CS1_CALIB_LPF_BYPASS_API"), /* CS1_CALIB_LPF_BYPASS_API */
    HILINK_REG_DEF(H25_CS1_CALIB_GEN3PLL_BYPASS_APIf,                     CSAPI_CSR4r,  CSAPI_BASE + 0x10,    0, 0, 11, 1,  0,    0x0, HILINK_REG_VER_25BP, "CS1_CALIB_GEN3PLL_BYPASS_API"), /* CS1_CALIB_GEN3PLL_BYPASS_API */
    HILINK_REG_DEF(H25_CS_CSR4_SPARE10TO0f,                               CSAPI_CSR4r,  CSAPI_BASE + 0x10,    0, 0, 0,  11, 0,    0x0, HILINK_REG_VER_25BP, "CS_CSR4_SPARE10TO0"), /* CS_CSR4_SPARE10TO0 */
    HILINK_REG_DEF(H25_CSAPI_CSR5_ALLf,                                   CSAPI_CSR5r,  CSAPI_BASE + 0x14,    1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "CSAPICSR5"), /* CSAPICSR5 */
    HILINK_REG_DEF(H25_CS_TOP_FSM_APIf,                                   CSAPI_CSR5r,  CSAPI_BASE + 0x14,    0, 0, 28, 4,  0,    0x0, HILINK_REG_VER_25BP, "CS_TOP_FSM_API"), /* CS_TOP_FSM_API */
    HILINK_REG_DEF(H25_CS_SUB0_FSM_APIf,                                  CSAPI_CSR5r,  CSAPI_BASE + 0x14,    0, 0, 24, 4,  0,    0x0, HILINK_REG_VER_25BP, "CS_SUB0_FSM_API"), /* CS_SUB0_FSM_API */
    HILINK_REG_DEF(H25_CS_SUB1_FSM_APIf,                                  CSAPI_CSR5r,  CSAPI_BASE + 0x14,    0, 0, 20, 4,  0,    0x0, HILINK_REG_VER_25BP, "CS_SUB1_FSM_API"), /* CS_SUB1_FSM_API */
    HILINK_REG_DEF(H25_CS_TOP_PLL0_FSM_APIf,                              CSAPI_CSR5r,  CSAPI_BASE + 0x14,    0, 0, 17, 3,  0,    0x0, HILINK_REG_VER_25BP, "CS_TOP_PLL0_FSM_API"), /* CS_TOP_PLL0_FSM_API */
    HILINK_REG_DEF(H25_CS_TOP_PLL1_FSM_APIf,                              CSAPI_CSR5r,  CSAPI_BASE + 0x14,    0, 0, 14, 3,  0,    0x0, HILINK_REG_VER_25BP, "CS_TOP_PLL1_FSM_API"), /* CS_TOP_PLL1_FSM_API */
    HILINK_REG_DEF(H25_CS_SUB0_PLL0_FSM_APIf,                             CSAPI_CSR5r,  CSAPI_BASE + 0x14,    0, 0, 10, 4,  0,    0x0, HILINK_REG_VER_25BP, "CS_SUB0_PLL0_FSM_API"), /* CS_SUB0_PLL0_FSM_API */
    HILINK_REG_DEF(H25_CS_SUB0_PLL1_FSM_APIf,                             CSAPI_CSR5r,  CSAPI_BASE + 0x14,    0, 0, 6,  4,  0,    0x0, HILINK_REG_VER_25BP, "CS_SUB0_PLL1_FSM_API"), /* CS_SUB0_PLL1_FSM_API */
    HILINK_REG_DEF(H25_CS_CSR5_SPARE5TO1f,                                CSAPI_CSR5r,  CSAPI_BASE + 0x14,    0, 0, 1,  5,  0,    0x0, HILINK_REG_VER_25BP, "CS_CSR5_SPARE5TO1"), /* CS_CSR5_SPARE5TO1 */
    HILINK_REG_DEF(H25_CS_DONE_STATUS_APIf,                               CSAPI_CSR5r,  CSAPI_BASE + 0x14,    0, 0, 0,  1,  0,    0x0, HILINK_REG_VER_25BP, "CS_DONE_STATUS_API"), /* CS_DONE_STATUS_API */
    HILINK_REG_DEF(H25_CSAPI_CSR6_ALLf,                                   CSAPI_CSR6r,  CSAPI_BASE + 0x18,    1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "CSAPICSR6"), /* CSAPICSR6 */
    HILINK_REG_DEF(H25_CS_CSR6_SPARE31TO24f,                              CSAPI_CSR6r,  CSAPI_BASE + 0x18,    0, 0, 24, 8,  0,    0x0, HILINK_REG_VER_25BP, "CS_CSR6_SPARE31TO24"), /* CS_CSR6_SPARE31TO24 */
    HILINK_REG_DEF(H25_CS_WARNING_MSG_APIf,                               CSAPI_CSR6r,  CSAPI_BASE + 0x18,    0, 0, 16, 8,  0,    0x0, HILINK_REG_VER_25BP, "CS_WARNING_MSG_API"), /* CS_WARNING_MSG_API */
    HILINK_REG_DEF(H25_CS_ERR_MSG_APIf,                                   CSAPI_CSR6r,  CSAPI_BASE + 0x18,    0, 0, 8,  8,  0,    0x0, HILINK_REG_VER_25BP, "CS_ERR_MSG_API"), /* CS_ERR_MSG_API */
    HILINK_REG_DEF(H25_CS_DEAD_LOOP_COUNTER_APIf,                         CSAPI_CSR6r,  CSAPI_BASE + 0x18,    0, 0, 0,  8,  0,    0x0, HILINK_REG_VER_25BP, "CS_DEAD_LOOP_COUNTER_API"), /* CS_DEAD_LOOP_COUNTER_API */
    HILINK_REG_DEF(H25_DSAPI_CSR0_ALLf,                                   DSAPI_CSR0r,  DSAPI_BASE + 0x0,     1, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DSAPICSR0"), /* DSAPICSR0 */
    HILINK_REG_DEF(H25_DS_HALTSINGLESTEP_APIf,                            DSAPI_CSR0r,  DSAPI_BASE + 0x0,     0, 0, 31, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_HALTSINGLESTEP_API"), /* DS_HALTSINGLESTEP_API */
    HILINK_REG_DEF(H25_DS_HALTSTATECHANGE_APIf,                           DSAPI_CSR0r,  DSAPI_BASE + 0x0,     0, 0, 30, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_HALTSTATECHANGE_API"), /* DS_HALTSTATECHANGE_API */
    HILINK_REG_DEF(H25_DS_HALTIMMEDIATELY_APIf,                           DSAPI_CSR0r,  DSAPI_BASE + 0x0,     0, 0, 29, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_HALTIMMEDIATELY_API"), /* DS_HALTIMMEDIATELY_API */
    HILINK_REG_DEF(H25_DS_SOFT_RESET_EN_APIf,                             DSAPI_CSR0r,  DSAPI_BASE + 0x0,     0, 0, 28, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_SOFT_RESET_EN_API"), /* DS_SOFT_RESET_EN_API */
    HILINK_REG_DEF(H25_DS_DFX_EN_APIf,                                    DSAPI_CSR0r,  DSAPI_BASE + 0x0,     0, 0, 27, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_DFX_EN_API"), /* DS_DFX_EN_API */
    HILINK_REG_DEF(H25_DS_INIT_ADAPT_EN_APIf,                             DSAPI_CSR0r,  DSAPI_BASE + 0x0,     0, 0, 26, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_INIT_ADAPT_EN_API"), /* DS_INIT_ADAPT_EN_API */
    HILINK_REG_DEF(H25_DS_CONT_ADAPT_EN_APIf,                             DSAPI_CSR0r,  DSAPI_BASE + 0x0,     0, 0, 25, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CONT_ADAPT_EN_API"), /* DS_CONT_ADAPT_EN_API */
    HILINK_REG_DEF(H25_DS_TX_TRAINING_EN_APIf,                            DSAPI_CSR0r,  DSAPI_BASE + 0x0,     0, 0, 24, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_TX_TRAINING_EN_API"), /* DS_TX_TRAINING_EN_API */
    HILINK_REG_DEF(H25_DS_DYN_DETECT_EN_APIf,                             DSAPI_CSR0r,  DSAPI_BASE + 0x0,     0, 0, 23, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_DYN_DETECT_EN_API"), /* DS_DYN_DETECT_EN_API */
    HILINK_REG_DEF(H25_DS_CALIB_EN_APIf,                                  DSAPI_CSR0r,  DSAPI_BASE + 0x0,     0, 0, 22, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CALIB_EN_API"), /* DS_CALIB_EN_API */
    HILINK_REG_DEF(H25_DS_DPM_EN_APIf,                                    DSAPI_CSR0r,  DSAPI_BASE + 0x0,     0, 0, 21, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_DPM_EN_API"), /* DS_DPM_EN_API */
    HILINK_REG_DEF(H25_DS_CSR0_SPARE20TO0_APIf,                           DSAPI_CSR0r,  DSAPI_BASE + 0x0,     0, 0, 0,  21, -56,  0x0, HILINK_REG_VER_25BP, "DS_CSR0_SPARE20TO0_API"), /* DS_CSR0_SPARE20TO0_API */
    HILINK_REG_DEF(H25_DSAPI_CSR1_ALLf,                                   DSAPI_CSR1r,  DSAPI_BASE + 0x4,     1, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DSAPICSR1"), /* DSAPICSR1 */
    HILINK_REG_DEF(H25_DS_POWER_MODE_APIf,                                DSAPI_CSR1r,  DSAPI_BASE + 0x4,     0, 0, 29, 3,  -56,  0x0, HILINK_REG_VER_25BP, "DS_POWER_MODE_API"), /* DS_POWER_MODE_API */
    HILINK_REG_DEF(H25_DS_PIN_CTRL_ENB_APIf,                              DSAPI_CSR1r,  DSAPI_BASE + 0x4,     0, 0, 28, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_PIN_CTRL_ENB_API"), /* DS_PIN_CTRL_ENB_API */
    HILINK_REG_DEF(H25_DS_PCIE_LINK_MAPPING_APIf,                         DSAPI_CSR1r,  DSAPI_BASE + 0x4,     0, 0, 27, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_PCIE_LINK_MAPPING_API"), /* DS_PCIE_LINK_MAPPING_API */
    HILINK_REG_DEF(H25_DS_FSM_SIGNAL_APIf,                                DSAPI_CSR1r,  DSAPI_BASE + 0x4,     0, 0, 23, 4,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_SIGNAL_API"), /* DS_FSM_SIGNAL_API */
    HILINK_REG_DEF(H25_DS_RX_CDR_RELOCK_EN_APIf,                          DSAPI_CSR1r,  DSAPI_BASE + 0x4,     0, 0, 22, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_RX_CDR_RELOCK_EN_API"), /* DS_RX_CDR_RELOCK_EN_API */
    HILINK_REG_DEF(H25_DS_CSR1_SPARE21TO0_APIf,                           DSAPI_CSR1r,  DSAPI_BASE + 0x4,     0, 0, 0,  22, -56,  0x0, HILINK_REG_VER_25BP, "DS_CSR1_SPARE21TO0_API"), /* DS_CSR1_SPARE21TO0_API */
    HILINK_REG_DEF(H25_DSAPI_CSR2_ALLf,                                   DSAPI_CSR2r,  DSAPI_BASE + 0x8,     1, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DSAPICSR2"), /* DSAPICSR2 */
    HILINK_REG_DEF(H25_DS_CSR2_SPARE31TO29_APIf,                          DSAPI_CSR2r,  DSAPI_BASE + 0x8,     0, 0, 29, 3,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CSR2_SPARE31TO29_API"), /* DS_CSR2_SPARE31TO29_API */
    HILINK_REG_DEF(H25_DSCALIB_TXLVCC_LDO_BYPASS_APIf,                    DSAPI_CSR2r,  DSAPI_BASE + 0x8,     0, 0, 28, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DSCALIB_TXLVCC_LDO_BYPASS_API"), /* DSCALIB_TXLVCC_LDO_BYPASS_API */
    HILINK_REG_DEF(H25_DSCALIB_RXLVCC_LDO_BYPASS_APIf,                    DSAPI_CSR2r,  DSAPI_BASE + 0x8,     0, 0, 27, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DSCALIB_RXLVCC_LDO_BYPASS_API"), /* DSCALIB_RXLVCC_LDO_BYPASS_API */
    HILINK_REG_DEF(H25_DSCALIB_DSBOOST_LDO_BYPASS_APIf,                   DSAPI_CSR2r,  DSAPI_BASE + 0x8,     0, 0, 26, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DSCALIB_DSBOOST_LDO_BYPASS_API"), /* DSCALIB_DSBOOST_LDO_BYPASS_API */
    HILINK_REG_DEF(H25_DSCALIB_TXCLOCK_LDO_BYPASS_APIf,                   DSAPI_CSR2r,  DSAPI_BASE + 0x8,     0, 0, 25, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DSCALIB_TXCLOCK_LDO_BYPASS_API"), /* DSCALIB_TXCLOCK_LDO_BYPASS_API */
    HILINK_REG_DEF(H25_DSCALIB_TXDRIVE_LDO_BYPASS_APIf,                   DSAPI_CSR2r,  DSAPI_BASE + 0x8,     0, 0, 24, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DSCALIB_TXDRIVE_LDO_BYPASS_API"), /* DSCALIB_TXDRIVE_LDO_BYPASS_API */
    HILINK_REG_DEF(H25_DSCALIB_RXCLOCK_LDO_BYPASS_APIf,                   DSAPI_CSR2r,  DSAPI_BASE + 0x8,     0, 0, 23, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DSCALIB_RXCLOCK_LDO_BYPASS_API"), /* DSCALIB_RXCLOCK_LDO_BYPASS_API */
    HILINK_REG_DEF(H25_DSCALIB_RXCTLE_INPUT_CM_BYPASS_APIf,               DSAPI_CSR2r,  DSAPI_BASE + 0x8,     0, 0, 22, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DSCALIB_RXCTLE_INPUT_CM_BYPASS_API"), /* DSCALIB_RXCTLE_INPUT_CM_BYPASS_API */
    HILINK_REG_DEF(H25_DSCALIB_RXCTLE_CONST_GM_BYPASS_APIf,               DSAPI_CSR2r,  DSAPI_BASE + 0x8,     0, 0, 21, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DSCALIB_RXCTLE_CONST_GM_BYPASS_API"), /* DSCALIB_RXCTLE_CONST_GM_BYPASS_API */
    HILINK_REG_DEF(H25_DSCALIB_RXCTLE1_CM_BYPASS_APIf,                    DSAPI_CSR2r,  DSAPI_BASE + 0x8,     0, 0, 20, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DSCALIB_RXCTLE1_CM_BYPASS_API"), /* DSCALIB_RXCTLE1_CM_BYPASS_API */
    HILINK_REG_DEF(H25_DSCALIB_RXCTLE1_OFFSET_BYPASS_APIf,                DSAPI_CSR2r,  DSAPI_BASE + 0x8,     0, 0, 19, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DSCALIB_RXCTLE1_OFFSET_BYPASS_API"), /* DSCALIB_RXCTLE1_OFFSET_BYPASS_API */
    HILINK_REG_DEF(H25_DSCALIB_RXCTLE2_CM_BYPASS_APIf,                    DSAPI_CSR2r,  DSAPI_BASE + 0x8,     0, 0, 18, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DSCALIB_RXCTLE2_CM_BYPASS_API"), /* DSCALIB_RXCTLE2_CM_BYPASS_API */
    HILINK_REG_DEF(H25_DSCALIB_RXCTLE2_OFFSET_BYPASS_APIf,                DSAPI_CSR2r,  DSAPI_BASE + 0x8,     0, 0, 17, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DSCALIB_RXCTLE2_OFFSET_BYPASS_API"), /* DSCALIB_RXCTLE2_OFFSET_BYPASS_API */
    HILINK_REG_DEF(H25_DSCALIB_RXAGC1_CM_BYPASS_APIf,                     DSAPI_CSR2r,  DSAPI_BASE + 0x8,     0, 0, 16, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DSCALIB_RXAGC1_CM_BYPASS_API"), /* DSCALIB_RXAGC1_CM_BYPASS_API */
    HILINK_REG_DEF(H25_DSCALIB_RXAGC1_OFFSET_BYPASS_APIf,                 DSAPI_CSR2r,  DSAPI_BASE + 0x8,     0, 0, 15, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DSCALIB_RXAGC1_OFFSET_BYPASS_API"), /* DSCALIB_RXAGC1_OFFSET_BYPASS_API */
    HILINK_REG_DEF(H25_DSCALIB_RXSUMMER_RLOAD_CM_BYPASS_APIf,             DSAPI_CSR2r,  DSAPI_BASE + 0x8,     0, 0, 14, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DSCALIB_RXSUMMER_RLOAD_CM_BYPASS_API"), /* DSCALIB_RXSUMMER_RLOAD_CM_BYPASS_API */
    HILINK_REG_DEF(H25_DSCALIB_RXSUMMER_TAP_CM_BYPASS_APIf,               DSAPI_CSR2r,  DSAPI_BASE + 0x8,     0, 0, 13, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DSCALIB_RXSUMMER_TAP_CM_BYPASS_API"), /* DSCALIB_RXSUMMER_TAP_CM_BYPASS_API */
    HILINK_REG_DEF(H25_DSCALIB_RXISUMMER_OFFSET_BYPASS_APIf,              DSAPI_CSR2r,  DSAPI_BASE + 0x8,     0, 0, 12, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DSCALIB_RXISUMMER_OFFSET_BYPASS_API"), /* DSCALIB_RXISUMMER_OFFSET_BYPASS_API */
    HILINK_REG_DEF(H25_DSCALIB_RXQSUMMER_OFFSET_BYPASS_APIf,              DSAPI_CSR2r,  DSAPI_BASE + 0x8,     0, 0, 11, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DSCALIB_RXQSUMMER_OFFSET_BYPASS_API"), /* DSCALIB_RXQSUMMER_OFFSET_BYPASS_API */
    HILINK_REG_DEF(H25_DSCALIB_RXCEN_LAT_CM_BYPASS_APIf,                  DSAPI_CSR2r,  DSAPI_BASE + 0x8,     0, 0, 10, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DSCALIB_RXCEN_LAT_CM_BYPASS_API"), /* DSCALIB_RXCEN_LAT_CM_BYPASS_API */
    HILINK_REG_DEF(H25_DSCALIB_RXMON_LAT_CM_BYPASS_APIf,                  DSAPI_CSR2r,  DSAPI_BASE + 0x8,     0, 0, 9,  1,  -56,  0x0, HILINK_REG_VER_25BP, "DSCALIB_RXMON_LAT_CM_BYPASS_API"), /* DSCALIB_RXMON_LAT_CM_BYPASS_API */
    HILINK_REG_DEF(H25_DSCALIB_RXLATCH_CM_BYPASS_APIf,                    DSAPI_CSR2r,  DSAPI_BASE + 0x8,     0, 0, 8,  1,  -56,  0x0, HILINK_REG_VER_25BP, "DSCALIB_RXLATCH_CM_BYPASS_API"), /* DSCALIB_RXLATCH_CM_BYPASS_API */
    HILINK_REG_DEF(H25_DSCALIB_RXLATCH_OFFSET_BYPASS_APIf,                DSAPI_CSR2r,  DSAPI_BASE + 0x8,     0, 0, 7,  1,  -56,  0x0, HILINK_REG_VER_25BP, "DSCALIB_RXLATCH_OFFSET_BYPASS_API"), /* DSCALIB_RXLATCH_OFFSET_BYPASS_API */
    HILINK_REG_DEF(H25_DSCALIB_RXIQ_OFFSET_BYPASS_APIf,                   DSAPI_CSR2r,  DSAPI_BASE + 0x8,     0, 0, 6,  1,  -56,  0x0, HILINK_REG_VER_25BP, "DSCALIB_RXIQ_OFFSET_BYPASS_API"), /* DSCALIB_RXIQ_OFFSET_BYPASS_API */
    HILINK_REG_DEF(H25_DSCALIB_TXDCD_BYPASS_APIf,                         DSAPI_CSR2r,  DSAPI_BASE + 0x8,     0, 0, 5,  1,  -56,  0x0, HILINK_REG_VER_25BP, "DSCALIB_TXDCD_BYPASS_API"), /* DSCALIB_TXDCD_BYPASS_API */
    HILINK_REG_DEF(H25_DSCALIB_LSDETECTOR_VREFGEN_BYPASS_APIf,            DSAPI_CSR2r,  DSAPI_BASE + 0x8,     0, 0, 4,  1,  -56,  0x0, HILINK_REG_VER_25BP, "DSCALIB_LSDETECTOR_VREFGEN_BYPASS_API"), /* DSCALIB_LSDETECTOR_VREFGEN_BYPASS_API */
    HILINK_REG_DEF(H25_DSCALIB_HSDETECTOR_OFFSET_BYPASS_APIf,             DSAPI_CSR2r,  DSAPI_BASE + 0x8,     0, 0, 3,  1,  -56,  0x0, HILINK_REG_VER_25BP, "DSCALIB_HSDETECTOR_OFFSET_BYPASS_API"), /* DSCALIB_HSDETECTOR_OFFSET_BYPASS_API */
    HILINK_REG_DEF(H25_DSCALIB_HSDETECTOR_GAIN_BYPASS_APIf,               DSAPI_CSR2r,  DSAPI_BASE + 0x8,     0, 0, 2,  1,  -56,  0x0, HILINK_REG_VER_25BP, "DSCALIB_HSDETECTOR_GAIN_BYPASS_API"), /* DSCALIB_HSDETECTOR_GAIN_BYPASS_API */
    HILINK_REG_DEF(H25_DSCALIB_HSDETECTOR_LAT_OFFSET_BYPASS_APIf,         DSAPI_CSR2r,  DSAPI_BASE + 0x8,     0, 0, 1,  1,  -56,  0x0, HILINK_REG_VER_25BP, "DSCALIB_HSDETECTOR_LAT_OFFSET_BYPASS_API"), /* DSCALIB_HSDETECTOR_LAT_OFFSET_BYPASS_API */
    HILINK_REG_DEF(H25_DS_CSR2_SPARE0TO0_APIf,                            DSAPI_CSR2r,  DSAPI_BASE + 0x8,     0, 0, 0,  1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CSR2_SPARE0TO0_API"), /* DS_CSR2_SPARE0TO0_API */
    HILINK_REG_DEF(H25_DSAPI_CSR3_ALLf,                                   DSAPI_CSR3r,  DSAPI_BASE + 0xc,     1, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DSAPICSR3"), /* DSAPICSR3 */
    HILINK_REG_DEF(H25_DS_CSR3_SPARE31TO12_APIf,                          DSAPI_CSR3r,  DSAPI_BASE + 0xc,     0, 0, 13, 19, -56,  0x0, HILINK_REG_VER_25BP, "DS_CSR3_SPARE31TO12_API"), /* DS_CSR3_SPARE31TO12_API */
    HILINK_REG_DEF(H25_DS_INIT_ADAPT_MODE_APIf,                           DSAPI_CSR3r,  DSAPI_BASE + 0xc,     0, 0, 10, 3,  -56,  0x0, HILINK_REG_VER_25BP, "DS_INIT_ADAPT_MODE_API"), /* DS_INIT_ADAPT_MODE_API */
    HILINK_REG_DEF(H25_DS_SIMU_INTERRUPT_TYPE_APIf,                       DSAPI_CSR3r,  DSAPI_BASE + 0xc,     0, 0, 6,  4,  -56,  0x0, HILINK_REG_VER_25BP, "DS_SIMU_INTERRUPT_TYPE_API"), /* DS_SIMU_INTERRUPT_TYPE_API */
    HILINK_REG_DEF(H25_DS_ADAPT_START_METHOD_APIf,                        DSAPI_CSR3r,  DSAPI_BASE + 0xc,     0, 0, 4,  2,  -56,  0x0, HILINK_REG_VER_25BP, "DS_ADAPT_START_METHOD_API"), /* DS_ADAPT_START_METHOD_API */
    HILINK_REG_DEF(H25_DS_RXMARGIN_WIN_APIf,                              DSAPI_CSR3r,  DSAPI_BASE + 0xc,     0, 0, 0,  4,  -56,  0x0, HILINK_REG_VER_25BP, "DS_RXMARGIN_WIN_API"), /* DS_RXMARGIN_WIN_API */
    HILINK_REG_DEF(H25_DS_CSR3_SPARE31TO25_APIf,                          DSAPI_CSR3r,  DSAPI_BASE + 0xc,     0, 0, 25, 7,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CSR3_SPARE31TO25_API"), /* DS_CSR3_SPARE31TO25_API */
    HILINK_REG_DEF(H25_DS_RX_BW_CFG_G1_APIf,                              DSAPI_CSR3r,  DSAPI_BASE + 0xc,     0, 0, 24, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_RX_BW_CFG_G1_API"), /* DS_RX_BW_CFG_G1_API */
    HILINK_REG_DEF(H25_DS_RX_ZERO_G1_APIf,                                DSAPI_CSR3r,  DSAPI_BASE + 0xc,     0, 0, 21, 3,  -56,  0x0, HILINK_REG_VER_25BP, "DS_RX_ZERO_G1_API"), /* DS_RX_ZERO_G1_API */
    HILINK_REG_DEF(H25_DS_RX_BOOST_G1_APIf,                               DSAPI_CSR3r,  DSAPI_BASE + 0xc,     0, 0, 18, 3,  -56,  0x0, HILINK_REG_VER_25BP, "DS_RX_BOOST_G1_API"), /* DS_RX_BOOST_G1_API */
    HILINK_REG_DEF(H25_DS_TX_DEEMPH_G1_APIf,                              DSAPI_CSR3r,  DSAPI_BASE + 0xc,     0, 0, 0,  18, -56,  0x0, HILINK_REG_VER_25BP, "DS_TX_DEEMPH_G1_API"), /* DS_TX_DEEMPH_G1_API */
    HILINK_REG_DEF(H25_DSAPI_CSR4_ALLf,                                   DSAPI_CSR4r,  DSAPI_BASE + 0x10,    1, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DSAPICSR4"), /* DSAPICSR4 */
    HILINK_REG_DEF(H25_DS_ADAPT_LOS_THR_EN_APIf,                          DSAPI_CSR4r,  DSAPI_BASE + 0x10,    0, 0, 31, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_ADAPT_LOS_THR_EN_API"), /* DS_ADAPT_LOS_THR_EN_API */
    HILINK_REG_DEF(H25_DS_ADAPT_HFLOS_PROT_EN_APIf,                       DSAPI_CSR4r,  DSAPI_BASE + 0x10,    0, 0, 30, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_ADAPT_HFLOS_PROT_EN_API"), /* DS_ADAPT_HFLOS_PROT_EN_API */
    HILINK_REG_DEF(H25_DS_ADAPT_DLOS_PROT_EN_APIf,                        DSAPI_CSR4r,  DSAPI_BASE + 0x10,    0, 0, 29, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_ADAPT_DLOS_PROT_EN_API"), /* DS_ADAPT_DLOS_PROT_EN_API */
    HILINK_REG_DEF(H25_DS_ADAPT_EYELOS_PROT_EN_APIf,                      DSAPI_CSR4r,  DSAPI_BASE + 0x10,    0, 0, 28, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_ADAPT_EYELOS_PROT_EN_API"), /* DS_ADAPT_EYELOS_PROT_EN_API */
    HILINK_REG_DEF(H25_DS_ADAPT_PPLOS_PROT_EN_APIf,                       DSAPI_CSR4r,  DSAPI_BASE + 0x10,    0, 0, 27, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_ADAPT_PPLOS_PROT_EN_API"), /* DS_ADAPT_PPLOS_PROT_EN_API */
    HILINK_REG_DEF(H25_DS_ADAPT_LFLOS_PROT_EN_APIf,                       DSAPI_CSR4r,  DSAPI_BASE + 0x10,    0, 0, 26, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_ADAPT_LFLOS_PROT_EN_API"), /* DS_ADAPT_LFLOS_PROT_EN_API */
    HILINK_REG_DEF(H25_DS_ADAPT_PCS_SYMBOL_PROT_EN_APIf,                  DSAPI_CSR4r,  DSAPI_BASE + 0x10,    0, 0, 25, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_ADAPT_PCS_SYMBOL_PROT_EN_API"), /* DS_ADAPT_PCS_SYMBOL_PROT_EN_API */
    HILINK_REG_DEF(H25_DS_ADAPT_PCS_EIOS_PROT_EN_APIf,                    DSAPI_CSR4r,  DSAPI_BASE + 0x10,    0, 0, 24, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_ADAPT_PCS_EIOS_PROT_EN_API"), /* DS_ADAPT_PCS_EIOS_PROT_EN_API */
    HILINK_REG_DEF(H25_DS_ADAPT_CM_LATOFST_APIf,                          DSAPI_CSR4r,  DSAPI_BASE + 0x10,    0, 0, 20, 4,  -56,  0x0, HILINK_REG_VER_25BP, "DS_ADAPT_CM_LATOFST_API"), /* DS_ADAPT_CM_LATOFST_API */
    HILINK_REG_DEF(H25_DS_ADAPT_CM_SKEW_APIf,                             DSAPI_CSR4r,  DSAPI_BASE + 0x10,    0, 0, 17, 3,  -56,  0x0, HILINK_REG_VER_25BP, "DS_ADAPT_CM_SKEW_API"), /* DS_ADAPT_CM_SKEW_API */
    HILINK_REG_DEF(H25_DS_ADAPT_CE_SKEW_APIf,                             DSAPI_CSR4r,  DSAPI_BASE + 0x10,    0, 0, 14, 3,  -56,  0x0, HILINK_REG_VER_25BP, "DS_ADAPT_CE_SKEW_API"), /* DS_ADAPT_CE_SKEW_API */
    HILINK_REG_DEF(H25_DS_ADAPT_DLEV_LMS_CONV_VTH_APIf,                   DSAPI_CSR4r,  DSAPI_BASE + 0x10,    0, 0, 10, 4,  -56,  0x0, HILINK_REG_VER_25BP, "DS_ADAPT_DLEV_LMS_CONV_VTH_API"), /* DS_ADAPT_DLEV_LMS_CONV_VTH_API */
    HILINK_REG_DEF(H25_DS_ADAPT_DLEV_TARGET_APIf,                         DSAPI_CSR4r,  DSAPI_BASE + 0x10,    0, 0, 7,  3,  -56,  0x0, HILINK_REG_VER_25BP, "DS_ADAPT_DLEV_TARGET_API"), /* DS_ADAPT_DLEV_TARGET_API */
    HILINK_REG_DEF(H25_DS_ADAPT_TAP_LMS_CONV_VTH_APIf,                    DSAPI_CSR4r,  DSAPI_BASE + 0x10,    0, 0, 3,  4,  -56,  0x0, HILINK_REG_VER_25BP, "DS_ADAPT_TAP_LMS_CONV_VTH_API"), /* DS_ADAPT_TAP_LMS_CONV_VTH_API */
    HILINK_REG_DEF(H25_DS_ADAPT_FORCE_STOP_APIf,                          DSAPI_CSR4r,  DSAPI_BASE + 0x10,    0, 0, 2,  1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_ADAPT_FORCE_STOP_API"), /* DS_ADAPT_FORCE_STOP_API */
    HILINK_REG_DEF(H25_DS_CSR4_SPARE1TO0_APIf,                            DSAPI_CSR4r,  DSAPI_BASE + 0x10,    0, 0, 0,  2,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CSR4_SPARE1TO0_API"), /* DS_CSR4_SPARE1TO0_API */
    HILINK_REG_DEF(H25_DS_CSR4_SPARE31TO25_APIf,                          DSAPI_CSR4r,  DSAPI_BASE + 0x10,    0, 0, 25, 7,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CSR4_SPARE31TO25_API"), /* DS_CSR4_SPARE31TO25_API */
    HILINK_REG_DEF(H25_DS_RX_BW_CFG_G2_APIf,                              DSAPI_CSR4r,  DSAPI_BASE + 0x10,    0, 0, 24, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_RX_BW_CFG_G2_API"), /* DS_RX_BW_CFG_G2_API */
    HILINK_REG_DEF(H25_DS_RX_ZERO_G2_APIf,                                DSAPI_CSR4r,  DSAPI_BASE + 0x10,    0, 0, 21, 3,  -56,  0x0, HILINK_REG_VER_25BP, "DS_RX_ZERO_G2_API"), /* DS_RX_ZERO_G2_API */
    HILINK_REG_DEF(H25_DS_RX_BOOST_G2_APIf,                               DSAPI_CSR4r,  DSAPI_BASE + 0x10,    0, 0, 18, 3,  -56,  0x0, HILINK_REG_VER_25BP, "DS_RX_BOOST_G2_API"), /* DS_RX_BOOST_G2_API */
    HILINK_REG_DEF(H25_DS_TX_DEEMPH_G2_APIf,                              DSAPI_CSR4r,  DSAPI_BASE + 0x10,    0, 0, 0,  18, -56,  0x0, HILINK_REG_VER_25BP, "DS_TX_DEEMPH_G2_API"), /* DS_TX_DEEMPH_G2_API */
    HILINK_REG_DEF(H25_DSAPI_CSR5_ALLf,                                   DSAPI_CSR5r,  DSAPI_BASE + 0x14,    1, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DSAPICSR5"), /* DSAPICSR5 */
    HILINK_REG_DEF(H25_DS_INIT_ALGORITHM_SEL_APIf,                        DSAPI_CSR5r,  DSAPI_BASE + 0x14,    0, 0, 31, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_INIT_ALGORITHM_SEL_API"), /* DS_INIT_ALGORITHM_SEL_API */
    HILINK_REG_DEF(H25_DS_INIT_EYE_SCAN_TYPE_APIf,                        DSAPI_CSR5r,  DSAPI_BASE + 0x14,    0, 0, 30, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_INIT_EYE_SCAN_TYPE_API"), /* DS_INIT_EYE_SCAN_TYPE_API */
    HILINK_REG_DEF(H25_DS_CSR5_SPARE29TO29_APIf,                          DSAPI_CSR5r,  DSAPI_BASE + 0x14,    0, 0, 29, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CSR5_SPARE29TO29_API"), /* DS_CSR5_SPARE29TO29_API */
    HILINK_REG_DEF(H25_DS_INIT_EYE_WINDOW_APIf,                           DSAPI_CSR5r,  DSAPI_BASE + 0x14,    0, 0, 25, 4,  -56,  0x0, HILINK_REG_VER_25BP, "DS_INIT_EYE_WINDOW_API"), /* DS_INIT_EYE_WINDOW_API */
    HILINK_REG_DEF(H25_DS_INIT_EYE_AVG_NUM_APIf,                          DSAPI_CSR5r,  DSAPI_BASE + 0x14,    0, 0, 22, 3,  -56,  0x0, HILINK_REG_VER_25BP, "DS_INIT_EYE_AVG_NUM_API"), /* DS_INIT_EYE_AVG_NUM_API */
    HILINK_REG_DEF(H25_DS_INIT_LMS_WINDOW_APIf,                           DSAPI_CSR5r,  DSAPI_BASE + 0x14,    0, 0, 19, 3,  -56,  0x0, HILINK_REG_VER_25BP, "DS_INIT_LMS_WINDOW_API"), /* DS_INIT_LMS_WINDOW_API */
    HILINK_REG_DEF(H25_DS_INIT_CTLEOFST_BYPASS_APIf,                      DSAPI_CSR5r,  DSAPI_BASE + 0x14,    0, 0, 18, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_INIT_CTLEOFST_BYPASS_API"), /* DS_INIT_CTLEOFST_BYPASS_API */
    HILINK_REG_DEF(H25_DS_INIT_MIDBAND_BYPASS_APIf,                       DSAPI_CSR5r,  DSAPI_BASE + 0x14,    0, 0, 17, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_INIT_MIDBAND_BYPASS_API"), /* DS_INIT_MIDBAND_BYPASS_API */
    HILINK_REG_DEF(H25_DS_INIT_SQUELCH_BYPASS_APIf,                       DSAPI_CSR5r,  DSAPI_BASE + 0x14,    0, 0, 16, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_INIT_SQUELCH_BYPASS_API"), /* DS_INIT_SQUELCH_BYPASS_API */
    HILINK_REG_DEF(H25_DS_INIT_ADAPT_ZERO_BYPASS_APIf,                    DSAPI_CSR5r,  DSAPI_BASE + 0x14,    0, 0, 15, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_INIT_ADAPT_ZERO_BYPASS_API"), /* DS_INIT_ADAPT_ZERO_BYPASS_API */
    HILINK_REG_DEF(H25_DS_INIT_DFE_TAP5_BYPASS_APIf,                      DSAPI_CSR5r,  DSAPI_BASE + 0x14,    0, 0, 14, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_INIT_DFE_TAP5_BYPASS_API"), /* DS_INIT_DFE_TAP5_BYPASS_API */
    HILINK_REG_DEF(H25_DS_INIT_DFE_TAP4_BYPASS_APIf,                      DSAPI_CSR5r,  DSAPI_BASE + 0x14,    0, 0, 13, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_INIT_DFE_TAP4_BYPASS_API"), /* DS_INIT_DFE_TAP4_BYPASS_API */
    HILINK_REG_DEF(H25_DS_INIT_DFE_TAP3_BYPASS_APIf,                      DSAPI_CSR5r,  DSAPI_BASE + 0x14,    0, 0, 12, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_INIT_DFE_TAP3_BYPASS_API"), /* DS_INIT_DFE_TAP3_BYPASS_API */
    HILINK_REG_DEF(H25_DS_INIT_DFE_TAP2_BYPASS_APIf,                      DSAPI_CSR5r,  DSAPI_BASE + 0x14,    0, 0, 11, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_INIT_DFE_TAP2_BYPASS_API"), /* DS_INIT_DFE_TAP2_BYPASS_API */
    HILINK_REG_DEF(H25_DS_INIT_DFE_TAP1_BYPASS_APIf,                      DSAPI_CSR5r,  DSAPI_BASE + 0x14,    0, 0, 10, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_INIT_DFE_TAP1_BYPASS_API"), /* DS_INIT_DFE_TAP1_BYPASS_API */
    HILINK_REG_DEF(H25_DS_INIT_CENTERING_COARSETUNE_BYPASS_APIf,          DSAPI_CSR5r,  DSAPI_BASE + 0x14,    0, 0, 9,  1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_INIT_CENTERING_COARSETUNE_BYPASS_API"), /* DS_INIT_CENTERING_COARSETUNE_BYPASS_API */
    HILINK_REG_DEF(H25_DS_INIT_ADAPT_MON_LATCH_BYPASS_APIf,               DSAPI_CSR5r,  DSAPI_BASE + 0x14,    0, 0, 8,  1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_INIT_ADAPT_MON_LATCH_BYPASS_API"), /* DS_INIT_ADAPT_MON_LATCH_BYPASS_API */
    HILINK_REG_DEF(H25_DS_INIT_ADAPT_CEN_LATCH_BYPASS_APIf,               DSAPI_CSR5r,  DSAPI_BASE + 0x14,    0, 0, 7,  1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_INIT_ADAPT_CEN_LATCH_BYPASS_API"), /* DS_INIT_ADAPT_CEN_LATCH_BYPASS_API */
    HILINK_REG_DEF(H25_DS_INIT_SAS_6G_ADAPT_BYPASS_APIf,                  DSAPI_CSR5r,  DSAPI_BASE + 0x14,    0, 0, 6,  1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_INIT_SAS_6G_ADAPT_BYPASS_API"), /* DS_INIT_SAS_6G_ADAPT_BYPASS_API */
    HILINK_REG_DEF(H25_DS_INIT_CENTERING_RATIO_APIf,                      DSAPI_CSR5r,  DSAPI_BASE + 0x14,    0, 0, 2,  4,  -56,  0x0, HILINK_REG_VER_25BP, "DS_INIT_CENTERING_RATIO_API"), /* DS_INIT_CENTERING_RATIO_API */
    HILINK_REG_DEF(H25_DS_INIT_CENTERING_FINETUNE_BYPASS_APIf,            DSAPI_CSR5r,  DSAPI_BASE + 0x14,    0, 0, 1,  1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_INIT_CENTERING_FINETUNE_BYPASS_API"), /* DS_INIT_CENTERING_FINETUNE_BYPASS_API */
    HILINK_REG_DEF(H25_DS_INIT_WINDOW_EN_APIf,                            DSAPI_CSR5r,  DSAPI_BASE + 0x14,    0, 0, 0,  1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_INIT_WINDOW_EN_API"), /* DS_INIT_WINDOW_EN_API */
    HILINK_REG_DEF(H25_DS_CSR5_SPARE31TO25_APIf,                          DSAPI_CSR5r,  DSAPI_BASE + 0x14,    0, 0, 25, 7,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CSR5_SPARE31TO25_API"), /* DS_CSR5_SPARE31TO25_API */
    HILINK_REG_DEF(H25_DS_RX_BW_CFG_G3_APIf,                              DSAPI_CSR5r,  DSAPI_BASE + 0x14,    0, 0, 24, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_RX_BW_CFG_G3_API"), /* DS_RX_BW_CFG_G3_API */
    HILINK_REG_DEF(H25_DS_RX_ZERO_G3_APIf,                                DSAPI_CSR5r,  DSAPI_BASE + 0x14,    0, 0, 21, 3,  -56,  0x0, HILINK_REG_VER_25BP, "DS_RX_ZERO_G3_API"), /* DS_RX_ZERO_G3_API */
    HILINK_REG_DEF(H25_DS_RX_BOOST_G3_APIf,                               DSAPI_CSR5r,  DSAPI_BASE + 0x14,    0, 0, 18, 3,  -56,  0x0, HILINK_REG_VER_25BP, "DS_RX_BOOST_G3_API"), /* DS_RX_BOOST_G3_API */
    HILINK_REG_DEF(H25_DS_TX_DEEMPH_G3_APIf,                              DSAPI_CSR5r,  DSAPI_BASE + 0x14,    0, 0, 0,  18, -56,  0x0, HILINK_REG_VER_25BP, "DS_TX_DEEMPH_G3_API"), /* DS_TX_DEEMPH_G3_API */
    HILINK_REG_DEF(H25_DSAPI_CSR6_ALLf,                                   DSAPI_CSR6r,  DSAPI_BASE + 0x18,    1, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DSAPICSR6"), /* DSAPICSR6 */
    HILINK_REG_DEF(H25_DS_INIT_GAIN_BYPASS_APIf,                          DSAPI_CSR6r,  DSAPI_BASE + 0x18,    0, 0, 31, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_INIT_GAIN_BYPASS_API"), /* DS_INIT_GAIN_BYPASS_API */
    HILINK_REG_DEF(H25_DS_INIT_COARSE_TBL_SEL_APIf,                       DSAPI_CSR6r,  DSAPI_BASE + 0x18,    0, 0, 30, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_INIT_COARSE_TBL_SEL_API"), /* DS_INIT_COARSE_TBL_SEL_API */
    HILINK_REG_DEF(H25_DS_INIT_FINE_TBL_SEL_APIf,                         DSAPI_CSR6r,  DSAPI_BASE + 0x18,    0, 0, 28, 2,  -56,  0x0, HILINK_REG_VER_25BP, "DS_INIT_FINE_TBL_SEL_API"), /* DS_INIT_FINE_TBL_SEL_API */
    HILINK_REG_DEF(H25_DS_INIT_BOOST_ALGORITHM_SEL_APIf,                  DSAPI_CSR6r,  DSAPI_BASE + 0x18,    0, 0, 27, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_INIT_BOOST_ALGORITHM_SEL_API"), /* DS_INIT_BOOST_ALGORITHM_SEL_API */
    HILINK_REG_DEF(H25_DS_INIT_CHANNEL_NUM_SEL_APIf,                      DSAPI_CSR6r,  DSAPI_BASE + 0x18,    0, 0, 26, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_INIT_CHANNEL_NUM_SEL_API"), /* DS_INIT_CHANNEL_NUM_SEL_API */
    HILINK_REG_DEF(H25_DS_INIT_SQH_ADJ_BY_TEMP_APIf,                      DSAPI_CSR6r,  DSAPI_BASE + 0x18,    0, 0, 25, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_INIT_SQH_ADJ_BY_TEMP_API"), /* DS_INIT_SQH_ADJ_BY_TEMP_API */
    HILINK_REG_DEF(H25_DS_CONT_ADAPT_TRIGGER_BOOST_TH1_APIf,              DSAPI_CSR6r,  DSAPI_BASE + 0x18,    0, 0, 18, 7,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CONT_ADAPT_TRIGGER_BOOST_TH1_API"), /* DS_CONT_ADAPT_TRIGGER_BOOST_TH1_API */
    HILINK_REG_DEF(H25_DS_CONT_ADAPT_TRIGGER_BOOST_TH2_APIf,              DSAPI_CSR6r,  DSAPI_BASE + 0x18,    0, 0, 11, 7,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CONT_ADAPT_TRIGGER_BOOST_TH2_API"), /* DS_CONT_ADAPT_TRIGGER_BOOST_TH2_API */
    HILINK_REG_DEF(H25_DS_CONT_ADAPT_TRIGGER_BOOST_TH3_APIf,              DSAPI_CSR6r,  DSAPI_BASE + 0x18,    0, 0, 6,  5,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CONT_ADAPT_TRIGGER_BOOST_TH3_API"), /* DS_CONT_ADAPT_TRIGGER_BOOST_TH3_API */
    HILINK_REG_DEF(H25_DS_CONT_ADAPT_TRIGGER_BOOST_TH4_APIf,              DSAPI_CSR6r,  DSAPI_BASE + 0x18,    0, 0, 1,  5,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CONT_ADAPT_TRIGGER_BOOST_TH4_API"), /* DS_CONT_ADAPT_TRIGGER_BOOST_TH4_API */
    HILINK_REG_DEF(H25_DS_INIT_EXCEPTION_RESTART_EN_APIf,                 DSAPI_CSR6r,  DSAPI_BASE + 0x18,    0, 0, 0,  1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_INIT_EXCEPTION_RESTART_EN_API"), /* DS_INIT_EXCEPTION_RESTART_EN_API */
    HILINK_REG_DEF(H25_DS_CSR6_SPARE31TO25_APIf,                          DSAPI_CSR6r,  DSAPI_BASE + 0x18,    0, 0, 25, 7,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CSR6_SPARE31TO25_API"), /* DS_CSR6_SPARE31TO25_API */
    HILINK_REG_DEF(H25_DS_RX_BW_CFG_G4_APIf,                              DSAPI_CSR6r,  DSAPI_BASE + 0x18,    0, 0, 24, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_RX_BW_CFG_G4_API"), /* DS_RX_BW_CFG_G4_API */
    HILINK_REG_DEF(H25_DS_RX_ZERO_G4_APIf,                                DSAPI_CSR6r,  DSAPI_BASE + 0x18,    0, 0, 21, 3,  -56,  0x0, HILINK_REG_VER_25BP, "DS_RX_ZERO_G4_API"), /* DS_RX_ZERO_G4_API */
    HILINK_REG_DEF(H25_DS_RX_BOOST_G4_APIf,                               DSAPI_CSR6r,  DSAPI_BASE + 0x18,    0, 0, 18, 3,  -56,  0x0, HILINK_REG_VER_25BP, "DS_RX_BOOST_G4_API"), /* DS_RX_BOOST_G4_API */
    HILINK_REG_DEF(H25_DS_TX_DEEMPH_G4_APIf,                              DSAPI_CSR6r,  DSAPI_BASE + 0x18,    0, 0, 0,  18, -56,  0x0, HILINK_REG_VER_25BP, "DS_TX_DEEMPH_G4_API"), /* DS_TX_DEEMPH_G4_API */
    HILINK_REG_DEF(H25_DSAPI_CSR7_ALLf,                                   DSAPI_CSR7r,  DSAPI_BASE + 0x1c,    1, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DSAPICSR7"), /* DSAPICSR7 */
    HILINK_REG_DEF(H25_DS_CONT_RESTART_INIT_ADAPT_EN_APIf,                DSAPI_CSR7r,  DSAPI_BASE + 0x1c,    0, 0, 31, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CONT_RESTART_INIT_ADAPT_EN_API"), /* DS_CONT_RESTART_INIT_ADAPT_EN_API */
    HILINK_REG_DEF(H25_DS_CONT_ALGORITHM_SEL_APIf,                        DSAPI_CSR7r,  DSAPI_BASE + 0x1c,    0, 0, 30, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CONT_ALGORITHM_SEL_API"), /* DS_CONT_ALGORITHM_SEL_API */
    HILINK_REG_DEF(H25_DS_CONT_EYE_WINDOW_APIf,                           DSAPI_CSR7r,  DSAPI_BASE + 0x1c,    0, 0, 26, 4,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CONT_EYE_WINDOW_API"), /* DS_CONT_EYE_WINDOW_API */
    HILINK_REG_DEF(H25_DS_CONT_EYE_AVG_NUM_APIf,                          DSAPI_CSR7r,  DSAPI_BASE + 0x1c,    0, 0, 23, 3,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CONT_EYE_AVG_NUM_API"), /* DS_CONT_EYE_AVG_NUM_API */
    HILINK_REG_DEF(H25_DS_CONT_LMS_WINDOW_APIf,                           DSAPI_CSR7r,  DSAPI_BASE + 0x1c,    0, 0, 19, 4,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CONT_LMS_WINDOW_API"), /* DS_CONT_LMS_WINDOW_API */
    HILINK_REG_DEF(H25_DS_CONT_EXIT_LOWPWR_EQ_EN_APIf,                    DSAPI_CSR7r,  DSAPI_BASE + 0x1c,    0, 0, 18, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CONT_EXIT_LOWPWR_EQ_EN_API"), /* DS_CONT_EXIT_LOWPWR_EQ_EN_API */
    HILINK_REG_DEF(H25_DS_CONT_LOS_PROT_CDR_BYPASS_APIf,                  DSAPI_CSR7r,  DSAPI_BASE + 0x1c,    0, 0, 17, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CONT_LOS_PROT_CDR_BYPASS_API"), /* DS_CONT_LOS_PROT_CDR_BYPASS_API */
    HILINK_REG_DEF(H25_DS_CONT_GAIN_EN_APIf,                              DSAPI_CSR7r,  DSAPI_BASE + 0x1c,    0, 0, 16, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CONT_GAIN_EN_API"), /* DS_CONT_GAIN_EN_API */
    HILINK_REG_DEF(H25_DS_CONT_SQH_ADJ_BY_TEMP_APIf,                      DSAPI_CSR7r,  DSAPI_BASE + 0x1c,    0, 0, 15, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CONT_SQH_ADJ_BY_TEMP_API"), /* DS_CONT_SQH_ADJ_BY_TEMP_API */
    HILINK_REG_DEF(H25_DS_CONT_SQH_ADJ_BY_TAP_APIf,                       DSAPI_CSR7r,  DSAPI_BASE + 0x1c,    0, 0, 14, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CONT_SQH_ADJ_BY_TAP_API"), /* DS_CONT_SQH_ADJ_BY_TAP_API */
    HILINK_REG_DEF(H25_DS_CONT_CTLEVCM_BYPASS_APIf,                       DSAPI_CSR7r,  DSAPI_BASE + 0x1c,    0, 0, 13, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CONT_CTLEVCM_BYPASS_API"), /* DS_CONT_CTLEVCM_BYPASS_API */
    HILINK_REG_DEF(H25_DS_CONT_TAP4_BYPASS_APIf,                          DSAPI_CSR7r,  DSAPI_BASE + 0x1c,    0, 0, 12, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CONT_TAP4_BYPASS_API"), /* DS_CONT_TAP4_BYPASS_API */
    HILINK_REG_DEF(H25_DS_CONT_TAP3_BYPASS_APIf,                          DSAPI_CSR7r,  DSAPI_BASE + 0x1c,    0, 0, 11, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CONT_TAP3_BYPASS_API"), /* DS_CONT_TAP3_BYPASS_API */
    HILINK_REG_DEF(H25_DS_CONT_TAP2_BYPASS_APIf,                          DSAPI_CSR7r,  DSAPI_BASE + 0x1c,    0, 0, 10, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CONT_TAP2_BYPASS_API"), /* DS_CONT_TAP2_BYPASS_API */
    HILINK_REG_DEF(H25_DS_CONT_TAP1_BYPASS_APIf,                          DSAPI_CSR7r,  DSAPI_BASE + 0x1c,    0, 0, 9,  1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CONT_TAP1_BYPASS_API"), /* DS_CONT_TAP1_BYPASS_API */
    HILINK_REG_DEF(H25_DS_CONT_CENTERING_BYPASS_APIf,                     DSAPI_CSR7r,  DSAPI_BASE + 0x1c,    0, 0, 8,  1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CONT_CENTERING_BYPASS_API"), /* DS_CONT_CENTERING_BYPASS_API */
    HILINK_REG_DEF(H25_DS_CONT_CTLEOFST_BYPASS_APIf,                      DSAPI_CSR7r,  DSAPI_BASE + 0x1c,    0, 0, 7,  1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CONT_CTLEOFST_BYPASS_API"), /* DS_CONT_CTLEOFST_BYPASS_API */
    HILINK_REG_DEF(H25_DS_CONT_TEMP_DIF_SEL_APIf,                         DSAPI_CSR7r,  DSAPI_BASE + 0x1c,    0, 0, 5,  2,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CONT_TEMP_DIF_SEL_API"), /* DS_CONT_TEMP_DIF_SEL_API */
    HILINK_REG_DEF(H25_DS_CONT_BST_ADJ_BY_TAP_APIf,                       DSAPI_CSR7r,  DSAPI_BASE + 0x1c,    0, 0, 4,  1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CONT_BST_ADJ_BY_TAP_API"), /* DS_CONT_BST_ADJ_BY_TAP_API */
    HILINK_REG_DEF(H25_DS_CONT_BST_ADJ_BY_TEMP_APIf,                      DSAPI_CSR7r,  DSAPI_BASE + 0x1c,    0, 0, 3,  1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CONT_BST_ADJ_BY_TEMP_API"), /* DS_CONT_BST_ADJ_BY_TEMP_API */
    HILINK_REG_DEF(H25_DS_CONT_RUN_INTERVAL_APIf,                         DSAPI_CSR7r,  DSAPI_BASE + 0x1c,    0, 0, 0,  3,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CONT_RUN_INTERVAL_API"), /* DS_CONT_RUN_INTERVAL_API */
    HILINK_REG_DEF(H25_DS_CSR7_SPARE31TO25_APIf,                          DSAPI_CSR7r,  DSAPI_BASE + 0x1c,    0, 0, 25, 7,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CSR7_SPARE31TO25_API"), /* DS_CSR7_SPARE31TO25_API */
    HILINK_REG_DEF(H25_DS_RX_BW_CFG_G5_APIf,                              DSAPI_CSR7r,  DSAPI_BASE + 0x1c,    0, 0, 24, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_RX_BW_CFG_G5_API"), /* DS_RX_BW_CFG_G5_API */
    HILINK_REG_DEF(H25_DS_RX_ZERO_G5_APIf,                                DSAPI_CSR7r,  DSAPI_BASE + 0x1c,    0, 0, 21, 3,  -56,  0x0, HILINK_REG_VER_25BP, "DS_RX_ZERO_G5_API"), /* DS_RX_ZERO_G5_API */
    HILINK_REG_DEF(H25_DS_RX_BOOST_G5_APIf,                               DSAPI_CSR7r,  DSAPI_BASE + 0x1c,    0, 0, 18, 3,  -56,  0x0, HILINK_REG_VER_25BP, "DS_RX_BOOST_G5_API"), /* DS_RX_BOOST_G5_API */
    HILINK_REG_DEF(H25_DS_TX_DEEMPH_G5_APIf,                              DSAPI_CSR7r,  DSAPI_BASE + 0x1c,    0, 0, 0,  18, -56,  0x0, HILINK_REG_VER_25BP, "DS_TX_DEEMPH_G5_API"), /* DS_TX_DEEMPH_G5_API */
    HILINK_REG_DEF(H25_DSAPI_CSR8_ALLf,                                   DSAPI_CSR8r,  DSAPI_BASE + 0x20,    1, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DSAPICSR8"), /* DSAPICSR8 */
    HILINK_REG_DEF(H25_DS_LT_FOM_ALGORITHM_SEL_APIf,                      DSAPI_CSR8r,  DSAPI_BASE + 0x20,    0, 0, 31, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_LT_FOM_ALGORITHM_SEL_API"), /* DS_LT_FOM_ALGORITHM_SEL_API */
    HILINK_REG_DEF(H25_DS_LT_CTLEOFST_EN_APIf,                            DSAPI_CSR8r,  DSAPI_BASE + 0x20,    0, 0, 30, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_LT_CTLEOFST_EN_API"), /* DS_LT_CTLEOFST_EN_API */
    HILINK_REG_DEF(H25_DS_LT_GAIN_BYPASS_APIf,                            DSAPI_CSR8r,  DSAPI_BASE + 0x20,    0, 0, 29, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_LT_GAIN_BYPASS_API"), /* DS_LT_GAIN_BYPASS_API */
    HILINK_REG_DEF(H25_DS_LT_CENTERING_EN_APIf,                           DSAPI_CSR8r,  DSAPI_BASE + 0x20,    0, 0, 28, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_LT_CENTERING_EN_API "), /* DS_LT_CENTERING_EN_API  */
    HILINK_REG_DEF(H25_DS_LT_FOM_TYPE_APIf,                               DSAPI_CSR8r,  DSAPI_BASE + 0x20,    0, 0, 26, 2,  -56,  0x0, HILINK_REG_VER_25BP, "DS_LT_FOM_TYPE_API"), /* DS_LT_FOM_TYPE_API */
    HILINK_REG_DEF(H25_DS_LT_DIR_ALGORITHM_SEL_APIf,                      DSAPI_CSR8r,  DSAPI_BASE + 0x20,    0, 0, 25, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_LT_DIR_ALGORITHM_SEL_API"), /* DS_LT_DIR_ALGORITHM_SEL_API */
    HILINK_REG_DEF(H25_DS_LT_DIR_PRE1_PRESET_APIf,                        DSAPI_CSR8r,  DSAPI_BASE + 0x20,    0, 0, 21, 4,  -56,  0x0, HILINK_REG_VER_25BP, "DS_LT_DIR_PRE1_PRESET_API"), /* DS_LT_DIR_PRE1_PRESET_API */
    HILINK_REG_DEF(H25_DS_LT_DIR_POST1_PRESET_APIf,                       DSAPI_CSR8r,  DSAPI_BASE + 0x20,    0, 0, 17, 4,  -56,  0x0, HILINK_REG_VER_25BP, "DS_LT_DIR_POST1_PRESET_API"), /* DS_LT_DIR_POST1_PRESET_API */
    HILINK_REG_DEF(H25_DS_LT_DIR_PRE1_TH1_APIf,                           DSAPI_CSR8r,  DSAPI_BASE + 0x20,    0, 0, 14, 3,  -56,  0x0, HILINK_REG_VER_25BP, "DS_LT_DIR_PRE1_TH1_API"), /* DS_LT_DIR_PRE1_TH1_API */
    HILINK_REG_DEF(H25_DS_LT_DIR_PRE1_TH2_APIf,                           DSAPI_CSR8r,  DSAPI_BASE + 0x20,    0, 0, 11, 3,  -56,  0x0, HILINK_REG_VER_25BP, "DS_LT_DIR_PRE1_TH2_API"), /* DS_LT_DIR_PRE1_TH2_API */
    HILINK_REG_DEF(H25_DS_LT_CHANNEL_NUM_SEL_APIf,                        DSAPI_CSR8r,  DSAPI_BASE + 0x20,    0, 0, 10, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_LT_CHANNEL_NUM_SEL_API"), /* DS_LT_CHANNEL_NUM_SEL_API */
    HILINK_REG_DEF(H25_DS_LT_DFE_TAP1_BYPASS_APIf,                        DSAPI_CSR8r,  DSAPI_BASE + 0x20,    0, 0, 9,  1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_LT_DFE_TAP1_BYPASS_API"), /* DS_LT_DFE_TAP1_BYPASS_API */
    HILINK_REG_DEF(H25_DS_CSR8_SPARE8TO0f,                                DSAPI_CSR8r,  DSAPI_BASE + 0x20,    0, 0, 0,  9,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CSR8_SPARE8TO0"), /* DS_CSR8_SPARE8TO0 */
    HILINK_REG_DEF(H25_DSAPI_CSR9_ALLf,                                   DSAPI_CSR9r,  DSAPI_BASE + 0x24,    1, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DSAPICSR9"), /* DSAPICSR9 */
    HILINK_REG_DEF(H25_DS_LT_DIR_PRE2_TH1_APIf,                           DSAPI_CSR9r,  DSAPI_BASE + 0x24,    0, 0, 29, 3,  -56,  0x0, HILINK_REG_VER_25BP, "DS_LT_DIR_PRE2_TH1_API"), /* DS_LT_DIR_PRE2_TH1_API */
    HILINK_REG_DEF(H25_DS_LT_DIR_PRE2_TH2_APIf,                           DSAPI_CSR9r,  DSAPI_BASE + 0x24,    0, 0, 26, 3,  -56,  0x0, HILINK_REG_VER_25BP, "DS_LT_DIR_PRE2_TH2_API"), /* DS_LT_DIR_PRE2_TH2_API */
    HILINK_REG_DEF(H25_DS_LT_DIR_POST1_TH1_APIf,                          DSAPI_CSR9r,  DSAPI_BASE + 0x24,    0, 0, 23, 3,  -56,  0x0, HILINK_REG_VER_25BP, "DS_LT_DIR_POST1_TH1_API"), /* DS_LT_DIR_POST1_TH1_API */
    HILINK_REG_DEF(H25_DS_LT_DIR_POST1_TH2_APIf,                          DSAPI_CSR9r,  DSAPI_BASE + 0x24,    0, 0, 20, 3,  -56,  0x0, HILINK_REG_VER_25BP, "DS_LT_DIR_POST1_TH2_API"), /* DS_LT_DIR_POST1_TH2_API */
    HILINK_REG_DEF(H25_DS_LT_DIR_POST2_TH1_APIf,                          DSAPI_CSR9r,  DSAPI_BASE + 0x24,    0, 0, 17, 3,  -56,  0x0, HILINK_REG_VER_25BP, "DS_LT_DIR_POST2_TH1_API"), /* DS_LT_DIR_POST2_TH1_API */
    HILINK_REG_DEF(H25_DS_LT_DIR_POST2_TH2_APIf,                          DSAPI_CSR9r,  DSAPI_BASE + 0x24,    0, 0, 14, 3,  -56,  0x0, HILINK_REG_VER_25BP, "DS_LT_DIR_POST2_TH2_API"), /* DS_LT_DIR_POST2_TH2_API */
    HILINK_REG_DEF(H25_DS_DFX_MODE_APIf,                                  DSAPI_CSR9r,  DSAPI_BASE + 0x24,    0, 0, 10, 4,  -56,  0x0, HILINK_REG_VER_25BP, "DS_DFX_MODE_API"), /* DS_DFX_MODE_API */
    HILINK_REG_DEF(H25_DS_CSR9_SPARE9TO0f,                                DSAPI_CSR9r,  DSAPI_BASE + 0x24,    0, 0, 0,  10, -56,  0x0, HILINK_REG_VER_25BP, "DS_CSR9_SPARE9TO0"), /* DS_CSR9_SPARE9TO0 */
    HILINK_REG_DEF(H25_DSAPI_CSR10_ALLf,                                  DSAPI_CSR10r, DSAPI_BASE + 0x28,    1, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DSAPICSR10"), /* DSAPICSR10 */
    HILINK_REG_DEF(H25_DS_TOP_FSM_APIf,                                   DSAPI_CSR10r, DSAPI_BASE + 0x28,    0, 0, 28, 4,  -56,  0x0, HILINK_REG_VER_25BP, "DS_TOP_FSM_API"), /* DS_TOP_FSM_API */
    HILINK_REG_DEF(H25_DS_SUB0_FSM_APIf,                                  DSAPI_CSR10r, DSAPI_BASE + 0x28,    0, 0, 20, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_SUB0_FSM_API"), /* DS_SUB0_FSM_API */
    HILINK_REG_DEF(H25_DS_SUB1_FSM_APIf,                                  DSAPI_CSR10r, DSAPI_BASE + 0x28,    0, 0, 16, 4,  -56,  0x0, HILINK_REG_VER_25BP, "DS_SUB1_FSM_API"), /* DS_SUB1_FSM_API */
    HILINK_REG_DEF(H25_DS_SUB2_FSM_APIf,                                  DSAPI_CSR10r, DSAPI_BASE + 0x28,    0, 0, 12, 4,  -56,  0x0, HILINK_REG_VER_25BP, "DS_SUB2_FSM_API"), /* DS_SUB2_FSM_API */
    HILINK_REG_DEF(H25_DS_SUB3_FSM_APIf,                                  DSAPI_CSR10r, DSAPI_BASE + 0x28,    0, 0, 8,  4,  -56,  0x0, HILINK_REG_VER_25BP, "DS_SUB3_FSM_API"), /* DS_SUB3_FSM_API */
    HILINK_REG_DEF(H25_DS_CSR10_SPARE7TO0f,                               DSAPI_CSR10r, DSAPI_BASE + 0x28,    0, 0, 0,  8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CSR10_SPARE7TO0"), /* DS_CSR10_SPARE7TO0 */
    HILINK_REG_DEF(H25_DSAPI_CSR11_ALLf,                                  DSAPI_CSR11r, DSAPI_BASE + 0x2c,    1, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DSAPICSR11"), /* DSAPICSR11 */
    HILINK_REG_DEF(H25_DS_DONE_STATUS_APIf,                               DSAPI_CSR11r, DSAPI_BASE + 0x2c,    0, 0, 31, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_DONE_STATUS_API"), /* DS_DONE_STATUS_API */
    HILINK_REG_DEF(H25_DS_SOFT_RESET_STATUS_APIf,                         DSAPI_CSR11r, DSAPI_BASE + 0x2c,    0, 0, 30, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_SOFT_RESET_STATUS_API"), /* DS_SOFT_RESET_STATUS_API */
    HILINK_REG_DEF(H25_DS_INIT_ADAPT_SUCCESS_STATUS_APIf,                 DSAPI_CSR11r, DSAPI_BASE + 0x2c,    0, 0, 29, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_INIT_ADAPT_SUCCESS_STATUS_API"), /* DS_INIT_ADAPT_SUCCESS_STATUS_API */
    HILINK_REG_DEF(H25_DS_DFX_SUCCESS_STATUS_APIf,                        DSAPI_CSR11r, DSAPI_BASE + 0x2c,    0, 0, 28, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_DFX_SUCCESS_STATUS_API"), /* DS_DFX_SUCCESS_STATUS_API */
    HILINK_REG_DEF(H25_DS_COARSETUNE_DONE_STATUS_APIf,                    DSAPI_CSR11r, DSAPI_BASE + 0x2c,    0, 0, 27, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_COARSETUNE_DONE_STATUS_API"), /* DS_COARSETUNE_DONE_STATUS_API */
    HILINK_REG_DEF(H25_DS_FINETUNE_DONE_STATUS_APIf,                      DSAPI_CSR11r, DSAPI_BASE + 0x2c,    0, 0, 26, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FINETUNE_DONE_STATUS_API"), /* DS_FINETUNE_DONE_STATUS_API */
    HILINK_REG_DEF(H25_DS_LOS_DET_STATUS_APIf,                            DSAPI_CSR11r, DSAPI_BASE + 0x2c,    0, 0, 25, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_LOS_DET_STATUS_API"), /* DS_LOS_DET_STATUS_API */
    HILINK_REG_DEF(H25_DS_HFLOS_STATUS_APIf,                              DSAPI_CSR11r, DSAPI_BASE + 0x2c,    0, 0, 24, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_HFLOS_STATUS_API"), /* DS_HFLOS_STATUS_API */
    HILINK_REG_DEF(H25_DS_DLOS_STATUS_APIf,                               DSAPI_CSR11r, DSAPI_BASE + 0x2c,    0, 0, 23, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_DLOS_STATUS_API"), /* DS_DLOS_STATUS_API */
    HILINK_REG_DEF(H25_DS_EYELOS_STATUS_APIf,                             DSAPI_CSR11r, DSAPI_BASE + 0x2c,    0, 0, 22, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_EYELOS_STATUS_API"), /* DS_EYELOS_STATUS_API */
    HILINK_REG_DEF(H25_DS_PPLOS_STATUS_APIf,                              DSAPI_CSR11r, DSAPI_BASE + 0x2c,    0, 0, 21, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_PPLOS_STATUS_API"), /* DS_PPLOS_STATUS_API */
    HILINK_REG_DEF(H25_DS_LFLOS_STATUS_APIf,                              DSAPI_CSR11r, DSAPI_BASE + 0x2c,    0, 0, 20, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_LFLOS_STATUS_API"), /* DS_LFLOS_STATUS_API */
    HILINK_REG_DEF(H25_DS_PCS_SYMBOL_LOS_STATUS_APIf,                     DSAPI_CSR11r, DSAPI_BASE + 0x2c,    0, 0, 19, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_PCS_SYMBOL_LOS_STATUS_API "), /* DS_PCS_SYMBOL_LOS_STATUS_API  */
    HILINK_REG_DEF(H25_DS_PCS_EIOS_LOS_STATUS_APIf,                       DSAPI_CSR11r, DSAPI_BASE + 0x2c,    0, 0, 18, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_PCS_EIOS_LOS_STATUS_API "), /* DS_PCS_EIOS_LOS_STATUS_API  */
    HILINK_REG_DEF(H25_DS_COARSETUNE_PIN_EXCEPTION_APIf,                  DSAPI_CSR11r, DSAPI_BASE + 0x2c,    0, 0, 17, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_COARSETUNE_PIN_EXCEPTION_API"), /* DS_COARSETUNE_PIN_EXCEPTION_API */
    HILINK_REG_DEF(H25_DS_FINETUNE_PIN_EXCEPTION_APIf,                    DSAPI_CSR11r, DSAPI_BASE + 0x2c,    0, 0, 16, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FINETUNE_PIN_EXCEPTION_API"), /* DS_FINETUNE_PIN_EXCEPTION_API */
    HILINK_REG_DEF(H25_DS_TX_TRAINING_SUCCESS_STATUS_APIf,                DSAPI_CSR11r, DSAPI_BASE + 0x2c,    0, 0, 15, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_TX_TRAINING_SUCCESS_STATUS_API"), /* DS_TX_TRAINING_SUCCESS_STATUS_API */
    HILINK_REG_DEF(H25_DS_CALIB_SUCCESS_STATUS_APIf,                      DSAPI_CSR11r, DSAPI_BASE + 0x2c,    0, 0, 14, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CALIB_SUCCESS_STATUS_API"), /* DS_CALIB_SUCCESS_STATUS_API */
    HILINK_REG_DEF(H25_DS_CONT_TEMP_RESTART_FINETUNE_DONE_STATUS_APIf,    DSAPI_CSR11r, DSAPI_BASE + 0x2c,    0, 0, 13, 1,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CONT_TEMP_RESTART_FINETUNE_DONE_STATUS_API"), /* DS_CONT_TEMP_RESTART_FINETUNE_DONE_STATUS_API */
    HILINK_REG_DEF(H25_DS_CSR11_SPARE12TO0f,                              DSAPI_CSR11r, DSAPI_BASE + 0x2c,    0, 0, 0,  13, -56,  0x0, HILINK_REG_VER_25BP, "DS_CSR11_SPARE12TO0"), /* DS_CSR11_SPARE12TO0 */
    HILINK_REG_DEF(H25_DSAPI_CSR12_ALLf,                                  DSAPI_CSR12r, DSAPI_BASE + 0x30,    1, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DSAPICSR12"), /* DSAPICSR12 */
    HILINK_REG_DEF(H25_DS_CSR12_SPARE31TO24f,                             DSAPI_CSR12r, DSAPI_BASE + 0x30,    0, 0, 24, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_CSR12_SPARE31TO24"), /* DS_CSR12_SPARE31TO24 */
    HILINK_REG_DEF(H25_DS_DLEV_REG_VAL_APIf,                              DSAPI_CSR12r, DSAPI_BASE + 0x30,    0, 0, 16, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_DLEV_REG_VAL_API"), /* DS_DLEV_REG_VAL_API */
    HILINK_REG_DEF(H25_DS_TAP1_REG_VAL_APIf,                              DSAPI_CSR12r, DSAPI_BASE + 0x30,    0, 0, 7,  9,  -56,  0x0, HILINK_REG_VER_25BP, "DS_TAP1_REG_VAL_API"), /* DS_TAP1_REG_VAL_API */
    HILINK_REG_DEF(H25_DS_TAP2_REG_VAL_APIf,                              DSAPI_CSR12r, DSAPI_BASE + 0x30,    0, 0, 0,  7,  -56,  0x0, HILINK_REG_VER_25BP, "DS_TAP2_REG_VAL_API"), /* DS_TAP2_REG_VAL_API */
    HILINK_REG_DEF(H25_DSAPI_CSR13_ALLf,                                  DSAPI_CSR13r, DSAPI_BASE + 0x34,    1, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DSAPICSR13"), /* DSAPICSR13 */
    HILINK_REG_DEF(H25_DS_ERR_MSG_APIf,                                   DSAPI_CSR13r, DSAPI_BASE + 0x34,    0, 0, 24, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_ERR_MSG_API"), /* DS_ERR_MSG_API */
    HILINK_REG_DEF(H25_DS_WARNING_MSG_APIf,                               DSAPI_CSR13r, DSAPI_BASE + 0x34,    0, 0, 16, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_WARNING_MSG_API"), /* DS_WARNING_MSG_API */
    HILINK_REG_DEF(H25_DS_WARNING_MSG_TOP_FSM_APIf,                       DSAPI_CSR13r, DSAPI_BASE + 0x34,    0, 0, 11, 5,  -56,  0x0, HILINK_REG_VER_25BP, "DS_WARNING_MSG_TOP_FSM_API"), /* DS_WARNING_MSG_TOP_FSM_API */
    HILINK_REG_DEF(H25_DS_CSR13_SPARE10TO0f,                              DSAPI_CSR13r, DSAPI_BASE + 0x34,    0, 0, 0,  11, -56,  0x0, HILINK_REG_VER_25BP, "DS_CSR13_SPARE10TO0"), /* DS_CSR13_SPARE10TO0 */
    HILINK_REG_DEF(H25_ABISTAPI_CSR0_ALLf,                                ABISTAPI_CSR0r, ABISTAPI_BASE + 0x0,  1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "ABISTAPICSR0"), /* ABISTAPICSR0 */
    HILINK_REG_DEF(H25_EN_TESTITEM_ABIST_APIf,                            ABISTAPI_CSR0r, ABISTAPI_BASE + 0x0,  0, 0, 16, 16, 0,    0x0, HILINK_REG_VER_25BP, "EN_TESTITEM_ABIST_API"), /* EN_TESTITEM_ABIST_API */
    HILINK_REG_DEF(H25_ABIST_MAX_DATARATE_APIf,                           ABISTAPI_CSR0r, ABISTAPI_BASE + 0x0,  0, 0, 12, 4,  0,    0x0, HILINK_REG_VER_25BP, "ABIST_MAX_DATARATE_API"), /* ABIST_MAX_DATARATE_API */
    HILINK_REG_DEF(H25_ABIST_CSR0_SPARE11TO0f,                            ABISTAPI_CSR0r, ABISTAPI_BASE + 0x0,  0, 0, 0,  12, 0,    0x0, HILINK_REG_VER_25BP, "ABIST_CSR0_SPARE11TO0"), /* ABIST_CSR0_SPARE11TO0 */
    HILINK_REG_DEF(H25_ABISTAPI_CSR1_ALLf,                                ABISTAPI_CSR1r, ABISTAPI_BASE + 0x4,  1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "ABISTAPICSR1"), /* ABISTAPICSR1 */
    HILINK_REG_DEF(H25_IS_TESTCHIP_ABIST_APIf,                            ABISTAPI_CSR1r, ABISTAPI_BASE + 0x4,  0, 0, 31, 1,  0,    0x0, HILINK_REG_VER_25BP, "IS_TESTCHIP_ABIST_API"), /* IS_TESTCHIP_ABIST_API */
    HILINK_REG_DEF(H25_ABIST_LPBK_MODE_APIf,                              ABISTAPI_CSR1r, ABISTAPI_BASE + 0x4,  0, 0, 28, 3,  0,    0x0, HILINK_REG_VER_25BP, "ABIST_LPBK_MODE_API"), /* ABIST_LPBK_MODE_API */
    HILINK_REG_DEF(H25_ABIST_TEST_MODE_APIf,                              ABISTAPI_CSR1r, ABISTAPI_BASE + 0x4,  0, 0, 27, 1,  0,    0x0, HILINK_REG_VER_25BP, "ABIST_TEST_MODE_API"), /* ABIST_TEST_MODE_API */
    HILINK_REG_DEF(H25_ABIST_HVCC_MODE_APIf,                              ABISTAPI_CSR1r, ABISTAPI_BASE + 0x4,  0, 0, 16, 11, 0,    0x0, HILINK_REG_VER_25BP, "ABIST_HVCC_MODE_API"), /* ABIST_HVCC_MODE_API */
    HILINK_REG_DEF(H25_DSTX_BYPASS_ABIST_APIf,                            ABISTAPI_CSR1r, ABISTAPI_BASE + 0x4,  0, 0, 8,  8,  0,    0x0, HILINK_REG_VER_25BP, "DSTX_BYPASS_ABIST_API"), /* DSTX_BYPASS_ABIST_API */
    HILINK_REG_DEF(H25_DSRX_BYPASS_ABIST_APIf,                            ABISTAPI_CSR1r, ABISTAPI_BASE + 0x4,  0, 0, 0,  8,  0,    0x0, HILINK_REG_VER_25BP, "DSRX_BYPASS_ABIST_API"), /* DSRX_BYPASS_ABIST_API */
    HILINK_REG_DEF(H25_ABISTAPI_CSR2_ALLf,                                ABISTAPI_CSR2r, ABISTAPI_BASE + 0x8,  1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "ABISTAPICSR2"), /* ABISTAPICSR2 */
    HILINK_REG_DEF(H25_ABIST_CSR2_SPARE31TO16f,                           ABISTAPI_CSR2r, ABISTAPI_BASE + 0x8,  0, 0, 24, 8,  0,    0x0, HILINK_REG_VER_25BP, "ABIST_CSR2_SPARE31TO16"), /* ABIST_CSR2_SPARE31TO16 */
    HILINK_REG_DEF(H25_ABIST_CS_TEST_RESULT_APIf,                         ABISTAPI_CSR2r, ABISTAPI_BASE + 0x8,  0, 0, 16, 8,  0,    0x0, HILINK_REG_VER_25BP, "ABIST_CS_TEST_RESULT_API"), /* ABIST_CS_TEST_RESULT_API */
    HILINK_REG_DEF(H25_ABIST_RESULT_LEN_APIf,                             ABISTAPI_CSR2r, ABISTAPI_BASE + 0x8,  0, 0, 0,  16, 0,    0x0, HILINK_REG_VER_25BP, "ABIST_RESULT_LEN_API"), /* ABIST_RESULT_LEN_API */
    HILINK_REG_DEF(H25_ABISTAPI_CSR3_ALLf,                                ABISTAPI_CSR3r, ABISTAPI_BASE + 0xc,  1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "ABISTAPICSR3"), /* ABISTAPICSR3 */
    HILINK_REG_DEF(H25_SS_IS_EXIST_ABIST_APIf,                            ABISTAPI_CSR3r, ABISTAPI_BASE + 0xc,  0, 0, 31, 1,  0,    0x0, HILINK_REG_VER_25BP, "SS_IS_EXIST_ABIST_API"), /* SS_IS_EXIST_ABIST_API */
    HILINK_REG_DEF(H25_ABIST_SUM_TEST_RESULT_APIf,                        ABISTAPI_CSR3r, ABISTAPI_BASE + 0xc,  0, 0, 29, 2,  0,    0x0, HILINK_REG_VER_25BP, "ABIST_SUM_TEST_RESULT_API"), /* ABIST_SUM_TEST_RESULT_API */
    HILINK_REG_DEF(H25_ABIST_CSR3_SPARE28TO24f,                           ABISTAPI_CSR3r, ABISTAPI_BASE + 0xc,  0, 0, 24, 5,  0,    0x0, HILINK_REG_VER_25BP, "ABIST_CSR3_SPARE28TO24"), /* ABIST_CSR3_SPARE28TO24 */
    HILINK_REG_DEF(H25_ABIST_DS_TEST_RESULT_APIf,                         ABISTAPI_CSR3r, ABISTAPI_BASE + 0xc,  0, 0, 16, 8,  0,    0x0, HILINK_REG_VER_25BP, "ABIST_DS_TEST_RESULT_API"), /* ABIST_DS_TEST_RESULT_API */
    HILINK_REG_DEF(H25_ABIST_HVCC_VOLT_STAT_APIf,                         ABISTAPI_CSR3r, ABISTAPI_BASE + 0xc,  0, 0, 0,  16, 0,    0x0, HILINK_REG_VER_25BP, "ABIST_HVCC_VOLT_STAT_API"), /* ABIST_HVCC_VOLT_STAT_API */
    HILINK_REG_DEF(H25_ABISTAPI_CSR4_ALLf,                                ABISTAPI_CSR4r, ABISTAPI_BASE + 0x10, 1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "ABISTAPICSR4"), /* ABISTAPICSR4 */
    HILINK_REG_DEF(H25_ABIST_DS_LANE_MAP_APIf,                            ABISTAPI_CSR4r, ABISTAPI_BASE + 0x10, 0, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "ABIST_DS_LANE_MAP_API"), /* ABIST_DS_LANE_MAP_API */
    HILINK_REG_DEF(H25_ABISTAPI_CSR5_ALLf,                                ABISTAPI_CSR5r, ABISTAPI_BASE + 0x14, 1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "ABISTAPICSR5"), /* ABISTAPICSR5 */
    HILINK_REG_DEF(H25_ABIST_CSR5_SPARE31TO0f,                            ABISTAPI_CSR5r, ABISTAPI_BASE + 0x14, 0, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "ABIST_CSR5_SPARE31TO0"), /* ABIST_CSR5_SPARE31TO0 */
    HILINK_REG_DEF(H25_ABISTAPI_CSR6_ALLf,                                ABISTAPI_CSR6r, ABISTAPI_BASE + 0x18, 1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "ABISTAPICSR6"), /* ABISTAPICSR6 */
    HILINK_REG_DEF(H25_ABIST_CSR6_SPARE31TO0f,                            ABISTAPI_CSR6r, ABISTAPI_BASE + 0x18, 0, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "ABIST_CSR6_SPARE31TO0"), /* ABIST_CSR6_SPARE31TO0 */
    HILINK_REG_DEF(H25_ROMAPI_CSR0_ALLf,                                  ROMAPI_CSR0r, ROMAPI_BASE + 0x0,    1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "ROMAPICSR0"), /* ROMAPICSR0 */
    HILINK_REG_DEF(H25_ROM_CS0_REFCLK_FREQ_SEL_APIf,                      ROMAPI_CSR0r, ROMAPI_BASE + 0x0,    0, 0, 28, 4,  0,    0x0, HILINK_REG_VER_25BP, "ROM_CS0_REFCLK_FREQ_SEL_API"), /* ROM_CS0_REFCLK_FREQ_SEL_API */
    HILINK_REG_DEF(H25_ROM_MPHY_RATE_SEL_APIf,                            ROMAPI_CSR0r, ROMAPI_BASE + 0x0,    0, 0, 27, 1,  0,    0x0, HILINK_REG_VER_25BP, "ROM_MPHY_RATE_SEL_API"), /* ROM_MPHY_RATE_SEL_API */
    HILINK_REG_DEF(H25_ROM_TOP_INIT_STATUS_APIf,                          ROMAPI_CSR0r, ROMAPI_BASE + 0x0,    0, 0, 23, 4,  0,    0x0, HILINK_REG_VER_25BP, "ROM_TOP_INIT_STATUS_API"), /* ROM_TOP_INIT_STATUS_API */
    HILINK_REG_DEF(H25_ROM_CSR0_SPARE26TO0f,                              ROMAPI_CSR0r, ROMAPI_BASE + 0x0,    0, 0, 0,  27, 0,    0x0, HILINK_REG_VER_25BP, "ROM_CSR0_SPARE26TO0"), /* ROM_CSR0_SPARE26TO0 */
    HILINK_REG_DEF(H25_ROMAPI_CSR1_ALLf,                                  ROMAPI_CSR1r, ROMAPI_BASE + 0x4,    1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "ROMAPICSR1"), /* ROMAPICSR1 */
    HILINK_REG_DEF(H25_ROM_CSR1_SPARE31TO0f,                              ROMAPI_CSR1r, ROMAPI_BASE + 0x4,    0, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "ROM_CSR1_SPARE31TO0"), /* ROM_CSR1_SPARE31TO0 */
    HILINK_REG_DEF(H25_ROMAPI_CSR2_ALLf,                                  ROMAPI_CSR2r, ROMAPI_BASE + 0x8,    1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "ROMAPICSR2"), /* ROMAPICSR2 */
    HILINK_REG_DEF(H25_ROM_CSR2_SPARE31TO0f,                              ROMAPI_CSR2r, ROMAPI_BASE + 0x8,    0, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "ROM_CSR2_SPARE31TO0"), /* ROM_CSR2_SPARE31TO0 */
    HILINK_REG_DEF(H25_ROMAPI_CSR3_ALLf,                                  ROMAPI_CSR3r, ROMAPI_BASE + 0xc,    1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "ROMAPICSR3"), /* ROMAPICSR3 */
    HILINK_REG_DEF(H25_ROM_CSR3_SPARE31TO0f,                              ROMAPI_CSR3r, ROMAPI_BASE + 0xc,    0, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "ROM_CSR3_SPARE31TO0"), /* ROM_CSR3_SPARE31TO0 */
    HILINK_REG_DEF(H25_ROMAPI_CSR4_ALLf,                                  ROMAPI_CSR4r, ROMAPI_BASE + 0x10,   1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "ROMAPICSR4"), /* ROMAPICSR4 */
    HILINK_REG_DEF(H25_ROM_CSR4_SPARE31TO0f,                              ROMAPI_CSR4r, ROMAPI_BASE + 0x10,   0, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "ROM_CSR4_SPARE31TO0"), /* ROM_CSR4_SPARE31TO0 */
    HILINK_REG_DEF(H25_ROMAPI_CSR5_ALLf,                                  ROMAPI_CSR5r, ROMAPI_BASE + 0x14,   1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "ROMAPICSR5"), /* ROMAPICSR5 */
    HILINK_REG_DEF(H25_ROM_CSR5_SPARE31TO0f,                              ROMAPI_CSR5r, ROMAPI_BASE + 0x14,   0, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "ROM_CSR5_SPARE31TO0"), /* ROM_CSR5_SPARE31TO0 */
    HILINK_REG_DEF(H25_ROMAPI_CSR6_ALLf,                                  ROMAPI_CSR6r, ROMAPI_BASE + 0x18,   1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "ROMAPICSR6"), /* ROMAPICSR6 */
    HILINK_REG_DEF(H25_ROM_CSR6_SPARE31TO0f,                              ROMAPI_CSR6r, ROMAPI_BASE + 0x18,   0, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "ROM_CSR6_SPARE31TO0"), /* ROM_CSR6_SPARE31TO0 */
    HILINK_REG_DEF(H25_ROMAPI_CSR7_ALLf,                                  ROMAPI_CSR7r, ROMAPI_BASE + 0x1c,   1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "ROMAPICSR7"), /* ROMAPICSR7 */
    HILINK_REG_DEF(H25_ROM_CSR7_SPARE31TO0f,                              ROMAPI_CSR7r, ROMAPI_BASE + 0x1c,   0, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "ROM_CSR7_SPARE31TO0"), /* ROM_CSR7_SPARE31TO0 */
    HILINK_REG_DEF(H25_MACROAPI_CSR0_ALLf,                                MACROAPI_CSR0r, MACROAPI_BASE + 0x0,  1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "MACROAPICSR0"), /* MACROAPICSR0 */
    HILINK_REG_DEF(H25_MACRO_TYPE_CONFIG_APIf,                            MACROAPI_CSR0r, MACROAPI_BASE + 0x0, 0, 0, 30, 2,  0,    0x0, HILINK_REG_VER_25BP, "MACRO_TYPE_CONFIG_API"), /* MACRO_TYPE_CONFIG_API */
    HILINK_REG_DEF(H25_MACRO_WITHOUT_EXTRESISTOR_APIf,                    MACROAPI_CSR0r, MACROAPI_BASE + 0x0, 0, 0, 29, 1,  0,    0x0, HILINK_REG_VER_25BP, "MACRO_WITHOUT_EXTRESISTOR_API"), /* MACRO_WITHOUT_EXTRESISTOR_API */
    HILINK_REG_DEF(H25_MACRO_PROT1_INIT_DATARATE_APIf,                    MACROAPI_CSR0r, MACROAPI_BASE + 0x0, 0, 0, 25, 4,  0,    0x0, HILINK_REG_VER_25BP, "MACRO_PROT1_INIT_DATARATE_API"), /* MACRO_PROT1_INIT_DATARATE_API */
    HILINK_REG_DEF(H25_MACRO_PROT1_INIT_PWRMODE_APIf,                     MACROAPI_CSR0r, MACROAPI_BASE + 0x0, 0, 0, 24, 1,  0,    0x0, HILINK_REG_VER_25BP, "MACRO_PROT1_INIT_PWRMODE_API"), /* MACRO_PROT1_INIT_PWRMODE_API */
    HILINK_REG_DEF(H25_MACRO_PROT1_INIT_DATAWIDTH_APIf,                   MACROAPI_CSR0r, MACROAPI_BASE + 0x0, 0, 0, 21, 3,  0,    0x0, HILINK_REG_VER_25BP, "MACRO_PROT1_INIT_DATAWIDTH_API"), /* MACRO_PROT1_INIT_DATAWIDTH_API */
    HILINK_REG_DEF(H25_MACRO_PROT2_INIT_DATARATE_APIf,                    MACROAPI_CSR0r, MACROAPI_BASE + 0x0, 0, 0, 17, 4,  0,    0x0, HILINK_REG_VER_25BP, "MACRO_PROT2_INIT_DATARATE_API"), /* MACRO_PROT2_INIT_DATARATE_API */
    HILINK_REG_DEF(H25_MACRO_PROT2_INIT_PWRMODE_APIf,                     MACROAPI_CSR0r, MACROAPI_BASE + 0x0, 0, 0, 16, 1,  0,    0x0, HILINK_REG_VER_25BP, "MACRO_PROT2_INIT_PWRMODE_API"), /* MACRO_PROT2_INIT_PWRMODE_API */
    HILINK_REG_DEF(H25_MACRO_PROT2_INIT_DATAWIDTH_APIf,                   MACROAPI_CSR0r, MACROAPI_BASE + 0x0, 0, 0, 13, 3,  0,    0x0, HILINK_REG_VER_25BP, "MACRO_PROT2_INIT_DATAWIDTH_API"), /* MACRO_PROT2_INIT_DATAWIDTH_API */
    HILINK_REG_DEF(H25_MACRO_INIT_LANE_DISABLE_APIf,                      MACROAPI_CSR0r, MACROAPI_BASE + 0x0, 0, 0, 5,  8,  0,    0x0, HILINK_REG_VER_25BP, "MACRO_INIT_LANE_DISABLE_API"), /* MACRO_INIT_LANE_DISABLE_API */
    HILINK_REG_DEF(H25_MACRO_INIT_TESTCHIP_EN_APIf,                       MACROAPI_CSR0r, MACROAPI_BASE + 0x0, 0, 0, 4,  1,  0,    0x0, HILINK_REG_VER_25BP, "MACRO_INIT_TESTCHIP_EN_API"), /* MACRO_INIT_TESTCHIP_EN_API */
    HILINK_REG_DEF(H25_MPHY_ENTERH8_TX_TERM_WAIT_TIME_APIf,               MACROAPI_CSR0r, MACROAPI_BASE + 0x0, 0, 0, 1,  3,  0,    0x0, HILINK_REG_VER_25BP, "MPHY_ENTERH8_TX_TERM_WAIT_TIME_API"), /* MPHY_ENTERH8_TX_TERM_WAIT_TIME_API */
    HILINK_REG_DEF(H25_MACRO_MCK_CRG_MODE_APIf,                           MACROAPI_CSR0r, MACROAPI_BASE + 0x0, 0, 0, 0,  1,  0,    0x0, HILINK_REG_VER_25BP, "MACRO_MCK_CRG_MODE_API"), /* MACRO_MCK_CRG_MODE_API */
    HILINK_REG_DEF(H25_MACROAPI_CSR1_ALLf,                                MACROAPI_CSR1r, MACROAPI_BASE + 0x4,  1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "MACROAPICSR1"), /* MACROAPICSR1 */
    HILINK_REG_DEF(H25_PCIE_DS_LINK_MODE_APIf,                            MACROAPI_CSR1r, MACROAPI_BASE + 0x4,  0, 0, 31, 1,  0,    0x0, HILINK_REG_VER_25BP, "PCIE_DS_LINK_MODE_API"), /* PCIE_DS_LINK_MODE_API */
    HILINK_REG_DEF(H25_MPHY_LOW_POWER_WAIT_TIME_APIf,                     MACROAPI_CSR1r, MACROAPI_BASE + 0x4,  0, 0, 27, 4,  0,    0x0, HILINK_REG_VER_25BP, "MPHY_LOW_POWER_WAIT_TIME_API"), /* MPHY_LOW_POWER_WAIT_TIME_API */
    HILINK_REG_DEF(H25_MPHY_RXWCLK_OFF_WAIT_TIME_APIf,                    MACROAPI_CSR1r, MACROAPI_BASE + 0x4,  0, 0, 24, 3,  0,    0x0, HILINK_REG_VER_25BP, "MPHY_RXWCLK_OFF_WAIT_TIME_API"), /* MPHY_RXWCLK_OFF_WAIT_TIME_API */
    HILINK_REG_DEF(H25_USB_DS_RATE_MODE_APIf,                             MACROAPI_CSR1r, MACROAPI_BASE + 0x4,  0, 0, 23, 1,  0,    0x0, HILINK_REG_VER_25BP, "USB_DS_RATE_MODE_API"), /* USB_DS_RATE_MODE_API */
    HILINK_REG_DEF(H25_TOP_INIT_STATUS_APIf,                              MACROAPI_CSR1r, MACROAPI_BASE + 0x4,  0, 0, 19, 4,  0,    0x0, HILINK_REG_VER_25BP, "TOP_INIT_STATUS_API"), /* TOP_INIT_STATUS_API */
    HILINK_REG_DEF(H25_CALIB_STATUS_APIf,                                 MACROAPI_CSR1r, MACROAPI_BASE + 0x4,  0, 0, 18, 1,  0,    0x0, HILINK_REG_VER_25BP, "CALIB_STATUS_API"), /* CALIB_STATUS_API */
    HILINK_REG_DEF(H25_MACRO_PROCESS_VERSION_APIf,                        MACROAPI_CSR1r, MACROAPI_BASE + 0x4,  0, 0, 14, 4,  0,    0x0, HILINK_REG_VER_25BP, "MACRO_PROCESS_VERSION_API"), /* MACRO_PROCESS_VERSION_API */
    HILINK_REG_DEF(H25_MACRO_MPHY_MODE_APIf,                              MACROAPI_CSR1r, MACROAPI_BASE + 0x4,  0, 0, 13, 1,  0,    0x0, HILINK_REG_VER_25BP, "MACRO_MPHY_MODE_API"), /* MACRO_MPHY_MODE_API */
    HILINK_REG_DEF(H25_MACRO_MPHY_RELOAD_TIME_APIf,                       MACROAPI_CSR1r, MACROAPI_BASE + 0x4,  0, 0, 10, 3,  0,    0x0, HILINK_REG_VER_25BP, "MACRO_MPHY_RELOAD_TIME_API"), /* MACRO_MPHY_RELOAD_TIME_API */
    HILINK_REG_DEF(H25_MACRO_MPHY_FT_LEAKAGE_APIf,                        MACROAPI_CSR1r, MACROAPI_BASE + 0x4,  0, 0, 9,  1,  0,    0x0, HILINK_REG_VER_25BP, "MACRO_MPHY_FT_LEAKAGE_API"), /* MACRO_MPHY_FT_LEAKAGE_API */
    HILINK_REG_DEF(H25_MACRO_CSR0_SPARE13TO0f,                            MACROAPI_CSR1r, MACROAPI_BASE + 0x4,  0, 0, 0,  9,  0,    0x0, HILINK_REG_VER_25BP, "MACRO_CSR0_SPARE13TO0"), /* MACRO_CSR0_SPARE13TO0 */
    HILINK_REG_DEF(H25_MACROAPI_CSR2_ALLf,                                MACROAPI_CSR2r, MACROAPI_BASE + 0x8,  1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "MACROAPICSR2"), /* MACROAPICSR2 */
    HILINK_REG_DEF(H25_MACRO_SW_INIT_BYPASS_APIf,                         MACROAPI_CSR2r, MACROAPI_BASE + 0x8,  0, 0, 31, 1,  0,    0x0, HILINK_REG_VER_25BP, "MACRO_SW_INIT_BYPASS_API"), /* MACRO_SW_INIT_BYPASS_API */
    HILINK_REG_DEF(H25_MACRO_CSR2_SPARE30TO10f,                           MACROAPI_CSR2r, MACROAPI_BASE + 0x8,  0, 0, 10, 21, 0,    0x0, HILINK_REG_VER_25BP, "MACRO_CSR2_SPARE30TO10"), /* MACRO_CSR2_SPARE30TO10 */
    HILINK_REG_DEF(H25_G_DPMSIGN_APIf,                                    MACROAPI_CSR2r, MACROAPI_BASE + 0x8,  0, 0, 9,  1,  0,    0x0, HILINK_REG_VER_25BP, "G_DPMSIGN_API"), /* G_DPMSIGN_API */
    HILINK_REG_DEF(H25_G_DPMVALUE_APIf,                                   MACROAPI_CSR2r, MACROAPI_BASE + 0x8,  0, 0, 0,  9,  0,    0x0, HILINK_REG_VER_25BP, "G_DPMVALUE_API"), /* G_DPMVALUE_API */
    HILINK_REG_DEF(H25_MACROAPI_CSR3_ALLf,                                MACROAPI_CSR3r, MACROAPI_BASE + 0xc,  1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "MACROAPICSR3"), /* MACROAPICSR3 */
    HILINK_REG_DEF(H25_MACRO_CSR3_SPARE31TO19f,                           MACROAPI_CSR3r, MACROAPI_BASE + 0xc,  0, 0, 19, 13, 0,    0x0, HILINK_REG_VER_25BP, "MACRO_CSR3_SPARE31TO19"), /* MACRO_CSR3_SPARE31TO19 */
    HILINK_REG_DEF(H25_MACRO_CS0_EFUSE_LCPLL_KP_FINEf,                    MACROAPI_CSR3r, MACROAPI_BASE + 0xc,  0, 0, 11, 8,  0,    0x0, HILINK_REG_VER_25BP, "MACRO_CS0_EFUSE_LCPLL_KP_FINE"), /* MACRO_CS0_EFUSE_LCPLL_KP_FINE */
    HILINK_REG_DEF(H25_MACRO_CS0_EFUSE_LCPLL_KTDCf,                       MACROAPI_CSR3r, MACROAPI_BASE + 0xc,  0, 0, 0,  11, 0,    0x0, HILINK_REG_VER_25BP, "MACRO_CS0_EFUSE_LCPLL_KTDC"), /* MACRO_CS0_EFUSE_LCPLL_KTDC */
    HILINK_REG_DEF(H25_MACROAPI_CSR4_ALLf,                                MACROAPI_CSR4r, MACROAPI_BASE + 0x10,  1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "MACROAPICSR4"), /* MACROAPICSR4 */
    HILINK_REG_DEF(H25_MACRO_CSR4_SPARE31TO19f,                           MACROAPI_CSR4r, MACROAPI_BASE + 0x10,  0, 0, 19, 13, 0,    0x0, HILINK_REG_VER_25BP, "MACRO_CSR4_SPARE31TO19"), /* MACRO_CSR4_SPARE31TO19 */
    HILINK_REG_DEF(H25_MACRO_CS1_EFUSE_LCPLL_KP_FINEf,                    MACROAPI_CSR4r, MACROAPI_BASE + 0x10,  0, 0, 11, 8,  0,    0x0, HILINK_REG_VER_25BP, "MACRO_CS1_EFUSE_LCPLL_KP_FINE"), /* MACRO_CS1_EFUSE_LCPLL_KP_FINE */
    HILINK_REG_DEF(H25_MACRO_CS1_EFUSE_LCPLL_KTDCf,                       MACROAPI_CSR4r, MACROAPI_BASE + 0x10,  0, 0, 0,  11, 0,    0x0, HILINK_REG_VER_25BP, "MACRO_CS1_EFUSE_LCPLL_KTDC"), /* MACRO_CS1_EFUSE_LCPLL_KTDC */
    HILINK_REG_DEF(H25_MACROAPI_CSR5_ALLf,                                MACROAPI_CSR5r, MACROAPI_BASE + 0x14, 1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "MACROAPICSR5"), /* MACROAPICSR5 */
    HILINK_REG_DEF(H25_MACRO_CSR5_SPARE31TO0f,                            MACROAPI_CSR5r, MACROAPI_BASE + 0x14, 0, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "MACRO_CSR5_SPARE31TO0"), /* MACRO_CSR5_SPARE31TO0 */
    HILINK_REG_DEF(H25_MACROAPI_CSR6_ALLf,                                MACROAPI_CSR6r, MACROAPI_BASE + 0x18, 1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "MACROAPICSR6"), /* MACROAPICSR6 */
    HILINK_REG_DEF(H25_MACRO_CSR6_SPARE31TO0f,                            MACROAPI_CSR6r, MACROAPI_BASE + 0x18, 0, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "MACRO_CSR6_SPARE31TO0"), /* MACRO_CSR6_SPARE31TO0 */
    HILINK_REG_DEF(H25_MACROAPI_CSR7_ALLf,                                MACROAPI_CSR7r, MACROAPI_BASE + 0x1c, 1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "MACROAPICSR7"), /* MACROAPICSR7 */
    HILINK_REG_DEF(H25_MACRO_FW_HEART_CNT_APIf,                           MACROAPI_CSR7r, MACROAPI_BASE + 0x1c, 0, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "MACRO_FW_HEART_CNT_API"), /* MACRO_FW_HEART_CNT_API */
    HILINK_REG_DEF(H25_TOPFSMAPI_CSR0_ALLf,                               TOPFSMAPI_CSR0r, TOPFSMAPI_BASE + 0x0, 1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "TOPFSMAPICSR0"), /* TOPFSM */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_32BIT0_APIf,                TOPFSMAPI_CSR0r, TOPFSMAPI_BASE + 0x0, 0, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_32BIT0_API"), /* TOP_FSM_FUN_INPUT_PARA_32BIT0_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_16BIT0_APIf,                TOPFSMAPI_CSR0r, TOPFSMAPI_BASE + 0x0, 0, 0, 16, 16, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_16BIT0_API"), /* TOP_FSM_FUN_INPUT_PARA_16BIT0_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_16BIT1_APIf,                TOPFSMAPI_CSR0r, TOPFSMAPI_BASE + 0x0, 0, 0, 0,  16, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_16BIT1_API"), /* TOP_FSM_FUN_INPUT_PARA_16BIT1_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_8BIT0_APIf,                 TOPFSMAPI_CSR0r, TOPFSMAPI_BASE + 0x0, 0, 0, 24, 8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_8BIT0_API"), /* TOP_FSM_FUN_INPUT_PARA_8BIT0_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_8BIT1_APIf,                 TOPFSMAPI_CSR0r, TOPFSMAPI_BASE + 0x0, 0, 0, 16, 8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_8BIT1_API"), /* TOP_FSM_FUN_INPUT_PARA_8BIT1_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_8BIT2_APIf,                 TOPFSMAPI_CSR0r, TOPFSMAPI_BASE + 0x0, 0, 0, 8,  8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_8BIT2_API"), /* TOP_FSM_FUN_INPUT_PARA_8BIT2_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_8BIT3_APIf,                 TOPFSMAPI_CSR0r, TOPFSMAPI_BASE + 0x0, 0, 0, 0,  8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_8BIT3_API"), /* TOP_FSM_FUN_INPUT_PARA_8BIT3_API */
    HILINK_REG_DEF(H25_TOPFSMAPI_CSR1_ALLf,                               TOPFSMAPI_CSR1r, TOPFSMAPI_BASE + 0x4, 1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "TOPFSMAPICSR1"), /* TOPFSM */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_32BIT1_APIf,                TOPFSMAPI_CSR1r, TOPFSMAPI_BASE + 0x4, 0, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_32BIT1_API"), /* TOP_FSM_FUN_INPUT_PARA_32BIT1_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_16BIT2_APIf,                TOPFSMAPI_CSR1r, TOPFSMAPI_BASE + 0x4, 0, 0, 16, 16, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_16BIT2_API"), /* TOP_FSM_FUN_INPUT_PARA_16BIT2_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_16BIT3_APIf,                TOPFSMAPI_CSR1r, TOPFSMAPI_BASE + 0x4, 0, 0, 0,  16, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_16BIT3_API"), /* TOP_FSM_FUN_INPUT_PARA_16BIT3_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_8BIT4_APIf,                 TOPFSMAPI_CSR1r, TOPFSMAPI_BASE + 0x4, 0, 0, 24, 8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_8BIT4_API"), /* TOP_FSM_FUN_INPUT_PARA_8BIT4_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_8BIT5_APIf,                 TOPFSMAPI_CSR1r, TOPFSMAPI_BASE + 0x4, 0, 0, 16, 8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_8BIT5_API"), /* TOP_FSM_FUN_INPUT_PARA_8BIT5_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_8BIT6_APIf,                 TOPFSMAPI_CSR1r, TOPFSMAPI_BASE + 0x4, 0, 0, 8,  8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_8BIT6_API"), /* TOP_FSM_FUN_INPUT_PARA_8BIT6_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_8BIT7_APIf,                 TOPFSMAPI_CSR1r, TOPFSMAPI_BASE + 0x4, 0, 0, 0,  8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_8BIT7_API"), /* TOP_FSM_FUN_INPUT_PARA_8BIT7_API */
    HILINK_REG_DEF(H25_TOPFSMAPI_CSR2_ALLf,                               TOPFSMAPI_CSR2r, TOPFSMAPI_BASE + 0x8, 1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "TOPFSMAPICSR2"), /* TOPFSM */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_32BIT2_APIf,                TOPFSMAPI_CSR2r, TOPFSMAPI_BASE + 0x8, 0, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_32BIT2_API"), /* TOP_FSM_FUN_INPUT_PARA_32BIT2_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_16BIT4_APIf,                TOPFSMAPI_CSR2r, TOPFSMAPI_BASE + 0x8, 0, 0, 16, 16, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_16BIT4_API"), /* TOP_FSM_FUN_INPUT_PARA_16BIT4_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_16BIT5_APIf,                TOPFSMAPI_CSR2r, TOPFSMAPI_BASE + 0x8, 0, 0, 0,  16, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_16BIT5_API"), /* TOP_FSM_FUN_INPUT_PARA_16BIT5_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_8BIT8_APIf,                 TOPFSMAPI_CSR2r, TOPFSMAPI_BASE + 0x8, 0, 0, 24, 8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_8BIT8_API"), /* TOP_FSM_FUN_INPUT_PARA_8BIT8_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_8BIT9_APIf,                 TOPFSMAPI_CSR2r, TOPFSMAPI_BASE + 0x8, 0, 0, 16, 8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_8BIT9_API"), /* TOP_FSM_FUN_INPUT_PARA_8BIT9_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_8BIT10_APIf,                TOPFSMAPI_CSR2r, TOPFSMAPI_BASE + 0x8, 0, 0, 8,  8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_8BIT10_API"), /* TOP_FSM_FUN_INPUT_PARA_8BIT10_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_8BIT11_APIf,                TOPFSMAPI_CSR2r, TOPFSMAPI_BASE + 0x8, 0, 0, 0,  8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_8BIT11_API"), /* TOP_FSM_FUN_INPUT_PARA_8BIT11_API */
    HILINK_REG_DEF(H25_TOPFSMAPI_CSR3_ALLf,                               TOPFSMAPI_CSR3r, TOPFSMAPI_BASE + 0xc, 1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "TOPFSMAPICSR3"), /* TOPFSM */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_32BIT3_APIf,                TOPFSMAPI_CSR3r, TOPFSMAPI_BASE + 0xc, 0, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_32BIT3_API"), /* TOP_FSM_FUN_INPUT_PARA_32BIT3_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_16BIT6_APIf,                TOPFSMAPI_CSR3r, TOPFSMAPI_BASE + 0xc, 0, 0, 16, 16, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_16BIT6_API"), /* TOP_FSM_FUN_INPUT_PARA_16BIT6_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_16BIT7_APIf,                TOPFSMAPI_CSR3r, TOPFSMAPI_BASE + 0xc, 0, 0, 0,  16, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_16BIT7_API"), /* TOP_FSM_FUN_INPUT_PARA_16BIT7_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_8BIT12_APIf,                TOPFSMAPI_CSR3r, TOPFSMAPI_BASE + 0xc, 0, 0, 24, 8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_8BIT12_API"), /* TOP_FSM_FUN_INPUT_PARA_8BIT12_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_8BIT13_APIf,                TOPFSMAPI_CSR3r, TOPFSMAPI_BASE + 0xc, 0, 0, 16, 8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_8BIT13_API"), /* TOP_FSM_FUN_INPUT_PARA_8BIT13_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_8BIT14_APIf,                TOPFSMAPI_CSR3r, TOPFSMAPI_BASE + 0xc, 0, 0, 8,  8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_8BIT14_API"), /* TOP_FSM_FUN_INPUT_PARA_8BIT14_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_8BIT15_APIf,                TOPFSMAPI_CSR3r, TOPFSMAPI_BASE + 0xc, 0, 0, 0,  8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_8BIT15_API"), /* TOP_FSM_FUN_INPUT_PARA_8BIT15_API */
    HILINK_REG_DEF(H25_TOPFSMAPI_CSR4_ALLf,                               TOPFSMAPI_CSR4r, TOPFSMAPI_BASE + 0x10, 1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "TOPFSMAPICSR4"), /* TOPFSM */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_32BIT4_APIf,                TOPFSMAPI_CSR4r, TOPFSMAPI_BASE + 0x10, 0, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_32BIT4_API"), /* TOP_FSM_FUN_INPUT_PARA_32BIT4_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_16BIT8_APIf,                TOPFSMAPI_CSR4r, TOPFSMAPI_BASE + 0x10, 0, 0, 16, 16, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_16BIT8_API"), /* TOP_FSM_FUN_INPUT_PARA_16BIT8_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_16BIT9_APIf,                TOPFSMAPI_CSR4r, TOPFSMAPI_BASE + 0x10, 0, 0, 0,  16, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_16BIT9_API"), /* TOP_FSM_FUN_INPUT_PARA_16BIT9_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_8BIT16_APIf,                TOPFSMAPI_CSR4r, TOPFSMAPI_BASE + 0x10, 0, 0, 24, 8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_8BIT16_API"), /* TOP_FSM_FUN_INPUT_PARA_8BIT16_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_8BIT17_APIf,                TOPFSMAPI_CSR4r, TOPFSMAPI_BASE + 0x10, 0, 0, 16, 8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_8BIT17_API"), /* TOP_FSM_FUN_INPUT_PARA_8BIT17_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_8BIT18_APIf,                TOPFSMAPI_CSR4r, TOPFSMAPI_BASE + 0x10, 0, 0, 8,  8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_8BIT18_API"), /* TOP_FSM_FUN_INPUT_PARA_8BIT18_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_INPUT_PARA_8BIT19_APIf,                TOPFSMAPI_CSR4r, TOPFSMAPI_BASE + 0x10, 0, 0, 0,  8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_INPUT_PARA_8BIT19_API"), /* TOP_FSM_FUN_INPUT_PARA_8BIT19_API */
    HILINK_REG_DEF(H25_TOPFSMAPI_CSR5_ALLf,                               TOPFSMAPI_CSR5r, TOPFSMAPI_BASE + 0x14, 1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "TOPFSMAPICSR5"), /* TOPFSM */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_32BIT0_APIf,               TOPFSMAPI_CSR5r, TOPFSMAPI_BASE + 0x14, 0, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_32BIT0_API"), /* TOP_FSM_FUN_OUTPUT_PARA_32BIT0_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_16BIT0_APIf,               TOPFSMAPI_CSR5r, TOPFSMAPI_BASE + 0x14, 0, 0, 16, 16, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_16BIT0_API"), /* TOP_FSM_FUN_OUTPUT_PARA_16BIT0_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_16BIT1_APIf,               TOPFSMAPI_CSR5r, TOPFSMAPI_BASE + 0x14, 0, 0, 0,  16, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_16BIT1_API"), /* TOP_FSM_FUN_OUTPUT_PARA_16BIT1_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT0_APIf,                TOPFSMAPI_CSR5r, TOPFSMAPI_BASE + 0x14, 0, 0, 24, 8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_8BIT0_API"), /* TOP_FSM_FUN_OUTPUT_PARA_8BIT0_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT1_APIf,                TOPFSMAPI_CSR5r, TOPFSMAPI_BASE + 0x14, 0, 0, 16, 8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_8BIT1_API"), /* TOP_FSM_FUN_OUTPUT_PARA_8BIT1_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT2_APIf,                TOPFSMAPI_CSR5r, TOPFSMAPI_BASE + 0x14, 0, 0, 8,  8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_8BIT2_API"), /* TOP_FSM_FUN_OUTPUT_PARA_8BIT2_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT3_APIf,                TOPFSMAPI_CSR5r, TOPFSMAPI_BASE + 0x14, 0, 0, 0,  8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_8BIT3_API"), /* TOP_FSM_FUN_OUTPUT_PARA_8BIT3_API */
    HILINK_REG_DEF(H25_TOPFSMAPI_CSR6_ALLf,                               TOPFSMAPI_CSR6r, TOPFSMAPI_BASE + 0x18, 1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "TOPFSMAPICSR6"), /* TOPFSM */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_32BIT1_APIf,               TOPFSMAPI_CSR6r, TOPFSMAPI_BASE + 0x18, 0, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_32BIT1_API"), /* TOP_FSM_FUN_OUTPUT_PARA_32BIT1_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_16BIT2_APIf,               TOPFSMAPI_CSR6r, TOPFSMAPI_BASE + 0x18, 0, 0, 16, 16, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_16BIT2_API"), /* TOP_FSM_FUN_OUTPUT_PARA_16BIT2_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_16BIT3_APIf,               TOPFSMAPI_CSR6r, TOPFSMAPI_BASE + 0x18, 0, 0, 0,  16, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_16BIT3_API"), /* TOP_FSM_FUN_OUTPUT_PARA_16BIT3_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT4_APIf,                TOPFSMAPI_CSR6r, TOPFSMAPI_BASE + 0x18, 0, 0, 24, 8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_8BIT4_API"), /* TOP_FSM_FUN_OUTPUT_PARA_8BIT4_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT5_APIf,                TOPFSMAPI_CSR6r, TOPFSMAPI_BASE + 0x18, 0, 0, 16, 8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_8BIT5_API"), /* TOP_FSM_FUN_OUTPUT_PARA_8BIT5_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT6_APIf,                TOPFSMAPI_CSR6r, TOPFSMAPI_BASE + 0x18, 0, 0, 8,  8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_8BIT6_API"), /* TOP_FSM_FUN_OUTPUT_PARA_8BIT6_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT7_APIf,                TOPFSMAPI_CSR6r, TOPFSMAPI_BASE + 0x18, 0, 0, 0,  8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_8BIT7_API"), /* TOP_FSM_FUN_OUTPUT_PARA_8BIT7_API */
    HILINK_REG_DEF(H25_TOPFSMAPI_CSR7_ALLf,                               TOPFSMAPI_CSR7r, TOPFSMAPI_BASE + 0x1c, 1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "TOPFSMAPICSR7"), /* TOPFSM */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_32BIT2_APIf,               TOPFSMAPI_CSR7r, TOPFSMAPI_BASE + 0x1c, 0, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_32BIT2_API"), /* TOP_FSM_FUN_OUTPUT_PARA_32BIT2_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_16BIT4_APIf,               TOPFSMAPI_CSR7r, TOPFSMAPI_BASE + 0x1c, 0, 0, 16, 16, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_16BIT4_API"), /* TOP_FSM_FUN_OUTPUT_PARA_16BIT4_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_16BIT5_APIf,               TOPFSMAPI_CSR7r, TOPFSMAPI_BASE + 0x1c, 0, 0, 0,  16, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_16BIT5_API"), /* TOP_FSM_FUN_OUTPUT_PARA_16BIT5_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT8_APIf,                TOPFSMAPI_CSR7r, TOPFSMAPI_BASE + 0x1c, 0, 0, 24, 8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_8BIT8_API"), /* TOP_FSM_FUN_OUTPUT_PARA_8BIT8_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT9_APIf,                TOPFSMAPI_CSR7r, TOPFSMAPI_BASE + 0x1c, 0, 0, 16, 8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_8BIT9_API"), /* TOP_FSM_FUN_OUTPUT_PARA_8BIT9_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT10_APIf,               TOPFSMAPI_CSR7r, TOPFSMAPI_BASE + 0x1c, 0, 0, 8,  8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_8BIT10_API"), /* TOP_FSM_FUN_OUTPUT_PARA_8BIT10_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT11_APIf,               TOPFSMAPI_CSR7r, TOPFSMAPI_BASE + 0x1c, 0, 0, 0,  8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_8BIT11_API"), /* TOP_FSM_FUN_OUTPUT_PARA_8BIT11_API */
    HILINK_REG_DEF(H25_TOPFSMAPI_CSR8_ALLf,                               TOPFSMAPI_CSR8r, TOPFSMAPI_BASE + 0x20, 1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "TOPFSMAPICSR8"), /* TOPFSM */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_32BIT3_APIf,               TOPFSMAPI_CSR8r, TOPFSMAPI_BASE + 0x20, 0, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_32BIT3_API"), /* TOP_FSM_FUN_OUTPUT_PARA_32BIT3_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_16BIT6_APIf,               TOPFSMAPI_CSR8r, TOPFSMAPI_BASE + 0x20, 0, 0, 16, 16, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_16BIT6_API"), /* TOP_FSM_FUN_OUTPUT_PARA_16BIT6_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_16BIT7_APIf,               TOPFSMAPI_CSR8r, TOPFSMAPI_BASE + 0x20, 0, 0, 0,  16, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_16BIT7_API"), /* TOP_FSM_FUN_OUTPUT_PARA_16BIT7_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT12_APIf,               TOPFSMAPI_CSR8r, TOPFSMAPI_BASE + 0x20, 0, 0, 24, 8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_8BIT12_API"), /* TOP_FSM_FUN_OUTPUT_PARA_8BIT12_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT13_APIf,               TOPFSMAPI_CSR8r, TOPFSMAPI_BASE + 0x20, 0, 0, 16, 8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_8BIT13_API"), /* TOP_FSM_FUN_OUTPUT_PARA_8BIT13_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT14_APIf,               TOPFSMAPI_CSR8r, TOPFSMAPI_BASE + 0x20, 0, 0, 8,  8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_8BIT14_API"), /* TOP_FSM_FUN_OUTPUT_PARA_8BIT14_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT15_APIf,               TOPFSMAPI_CSR8r, TOPFSMAPI_BASE + 0x20, 0, 0, 0,  8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_8BIT15_API"), /* TOP_FSM_FUN_OUTPUT_PARA_8BIT15_API */
    HILINK_REG_DEF(H25_TOPFSMAPI_CSR9_ALLf,                               TOPFSMAPI_CSR9r, TOPFSMAPI_BASE + 0x24, 1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "TOPFSMAPICSR9"), /* TOPFSM */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_32BIT4_APIf,               TOPFSMAPI_CSR9r, TOPFSMAPI_BASE + 0x24, 0, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_32BIT4_API"), /* TOP_FSM_FUN_OUTPUT_PARA_32BIT4_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_16BIT8_APIf,               TOPFSMAPI_CSR9r, TOPFSMAPI_BASE + 0x24, 0, 0, 16, 16, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_16BIT8_API"), /* TOP_FSM_FUN_OUTPUT_PARA_16BIT8_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_16BIT9_APIf,               TOPFSMAPI_CSR9r, TOPFSMAPI_BASE + 0x24, 0, 0, 0,  16, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_16BIT9_API"), /* TOP_FSM_FUN_OUTPUT_PARA_16BIT9_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT16_APIf,               TOPFSMAPI_CSR9r, TOPFSMAPI_BASE + 0x24, 0, 0, 24, 8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_8BIT16_API"), /* TOP_FSM_FUN_OUTPUT_PARA_8BIT16_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT17_APIf,               TOPFSMAPI_CSR9r, TOPFSMAPI_BASE + 0x24, 0, 0, 16, 8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_8BIT17_API"), /* TOP_FSM_FUN_OUTPUT_PARA_8BIT17_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT18_APIf,               TOPFSMAPI_CSR9r, TOPFSMAPI_BASE + 0x24, 0, 0, 8,  8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_8BIT18_API"), /* TOP_FSM_FUN_OUTPUT_PARA_8BIT18_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT19_APIf,               TOPFSMAPI_CSR9r, TOPFSMAPI_BASE + 0x24, 0, 0, 0,  8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_OUTPUT_PARA_8BIT19_API"), /* TOP_FSM_FUN_OUTPUT_PARA_8BIT19_API */
    HILINK_REG_DEF(H25_TOPFSMAPI_CSR10_ALLf,                              TOPFSMAPI_CSR10r, TOPFSMAPI_BASE + 0x28, 1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "TOPFSMAPICSR10"), /* TOPFSM */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_LOCAL_PARA_32BIT0_APIf,                TOPFSMAPI_CSR10r, TOPFSMAPI_BASE + 0x28, 0, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_LOCAL_PARA_32BIT0_API"), /* TOP_FSM_FUN_LOCAL_PARA_32BIT0_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_LOCAL_PARA_16BIT0_APIf,                TOPFSMAPI_CSR10r, TOPFSMAPI_BASE + 0x28, 0, 0, 16, 16, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_LOCAL_PARA_16BIT0_API"), /* TOP_FSM_FUN_LOCAL_PARA_16BIT0_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_LOCAL_PARA_16BIT1_APIf,                TOPFSMAPI_CSR10r, TOPFSMAPI_BASE + 0x28, 0, 0, 0,  16, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_LOCAL_PARA_16BIT1_API"), /* TOP_FSM_FUN_LOCAL_PARA_16BIT1_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_LOCAL_PARA_8BIT0_APIf,                 TOPFSMAPI_CSR10r, TOPFSMAPI_BASE + 0x28, 0, 0, 24, 8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_LOCAL_PARA_8BIT0_API"), /* TOP_FSM_FUN_LOCAL_PARA_8BIT0_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_LOCAL_PARA_8BIT1_APIf,                 TOPFSMAPI_CSR10r, TOPFSMAPI_BASE + 0x28, 0, 0, 16, 8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_LOCAL_PARA_8BIT1_API"), /* TOP_FSM_FUN_LOCAL_PARA_8BIT1_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_LOCAL_PARA_8BIT2_APIf,                 TOPFSMAPI_CSR10r, TOPFSMAPI_BASE + 0x28, 0, 0, 8,  8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_LOCAL_PARA_8BIT2_API"), /* TOP_FSM_FUN_LOCAL_PARA_8BIT2_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_LOCAL_PARA_8BIT3_APIf,                 TOPFSMAPI_CSR10r, TOPFSMAPI_BASE + 0x28, 0, 0, 0,  8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_LOCAL_PARA_8BIT3_API"), /* TOP_FSM_FUN_LOCAL_PARA_8BIT3_API */
    HILINK_REG_DEF(H25_TOPFSMAPI_CSR11_ALLf,                              TOPFSMAPI_CSR11r, TOPFSMAPI_BASE + 0x2c, 1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "TOPFSMAPICSR11"), /* TOPFSM */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_LOCAL_PARA_32BIT1_APIf,                TOPFSMAPI_CSR11r, TOPFSMAPI_BASE + 0x2c, 0, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_LOCAL_PARA_32BIT1_API"), /* TOP_FSM_FUN_LOCAL_PARA_32BIT1_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_LOCAL_PARA_16BIT2_APIf,                TOPFSMAPI_CSR11r, TOPFSMAPI_BASE + 0x2c, 0, 0, 16, 16, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_LOCAL_PARA_16BIT2_API"), /* TOP_FSM_FUN_LOCAL_PARA_16BIT2_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_LOCAL_PARA_16BIT3_APIf,                TOPFSMAPI_CSR11r, TOPFSMAPI_BASE + 0x2c, 0, 0, 0,  16, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_LOCAL_PARA_16BIT3_API"), /* TOP_FSM_FUN_LOCAL_PARA_16BIT3_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_LOCAL_PARA_8BIT4_APIf,                 TOPFSMAPI_CSR11r, TOPFSMAPI_BASE + 0x2c, 0, 0, 24, 8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_LOCAL_PARA_8BIT4_API"), /* TOP_FSM_FUN_LOCAL_PARA_8BIT4_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_LOCAL_PARA_8BIT5_APIf,                 TOPFSMAPI_CSR11r, TOPFSMAPI_BASE + 0x2c, 0, 0, 16, 8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_LOCAL_PARA_8BIT5_API"), /* TOP_FSM_FUN_LOCAL_PARA_8BIT5_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_LOCAL_PARA_8BIT6_APIf,                 TOPFSMAPI_CSR11r, TOPFSMAPI_BASE + 0x2c, 0, 0, 8,  8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_LOCAL_PARA_8BIT6_API"), /* TOP_FSM_FUN_LOCAL_PARA_8BIT6_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_LOCAL_PARA_8BIT7_APIf,                 TOPFSMAPI_CSR11r, TOPFSMAPI_BASE + 0x2c, 0, 0, 0,  8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_LOCAL_PARA_8BIT7_API"), /* TOP_FSM_FUN_LOCAL_PARA_8BIT7_API */
    HILINK_REG_DEF(H25_TOPFSMAPI_CSR12_ALLf,                              TOPFSMAPI_CSR12r, TOPFSMAPI_BASE + 0x30, 1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "TOPFSMAPICSR12"), /* TOPFSM */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_LOCAL_PARA_32BIT2_APIf,                TOPFSMAPI_CSR12r, TOPFSMAPI_BASE + 0x30, 0, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_LOCAL_PARA_32BIT2_API"), /* TOP_FSM_FUN_LOCAL_PARA_32BIT2_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_LOCAL_PARA_16BIT4_APIf,                TOPFSMAPI_CSR12r, TOPFSMAPI_BASE + 0x30, 0, 0, 16, 16, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_LOCAL_PARA_16BIT4_API"), /* TOP_FSM_FUN_LOCAL_PARA_16BIT4_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_LOCAL_PARA_16BIT5_APIf,                TOPFSMAPI_CSR12r, TOPFSMAPI_BASE + 0x30, 0, 0, 0,  16, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_LOCAL_PARA_16BIT5_API"), /* TOP_FSM_FUN_LOCAL_PARA_16BIT5_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_LOCAL_PARA_8BIT8_APIf,                 TOPFSMAPI_CSR12r, TOPFSMAPI_BASE + 0x30, 0, 0, 24, 8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_LOCAL_PARA_8BIT8_API"), /* TOP_FSM_FUN_LOCAL_PARA_8BIT8_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_LOCAL_PARA_8BIT9_APIf,                 TOPFSMAPI_CSR12r, TOPFSMAPI_BASE + 0x30, 0, 0, 16, 8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_LOCAL_PARA_8BIT9_API"), /* TOP_FSM_FUN_LOCAL_PARA_8BIT9_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_LOCAL_PARA_8BIT10_APIf,                TOPFSMAPI_CSR12r, TOPFSMAPI_BASE + 0x30, 0, 0, 8,  8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_LOCAL_PARA_8BIT10_API"), /* TOP_FSM_FUN_LOCAL_PARA_8BIT10_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_LOCAL_PARA_8BIT11_APIf,                TOPFSMAPI_CSR12r, TOPFSMAPI_BASE + 0x30, 0, 0, 0,  8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_LOCAL_PARA_8BIT11_API"), /* TOP_FSM_FUN_LOCAL_PARA_8BIT11_API */
    HILINK_REG_DEF(H25_TOPFSMAPI_CSR13_ALLf,                              TOPFSMAPI_CSR13r, TOPFSMAPI_BASE + 0x34, 1, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "TOPFSMAPICSR13"), /* TOPFSM */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_LOCAL_PARA_32BIT3_APIf,                TOPFSMAPI_CSR13r, TOPFSMAPI_BASE + 0x34, 0, 0, 0,  32, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_LOCAL_PARA_32BIT3_API"), /* TOP_FSM_FUN_LOCAL_PARA_32BIT3_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_LOCAL_PARA_16BIT6_APIf,                TOPFSMAPI_CSR13r, TOPFSMAPI_BASE + 0x34, 0, 0, 16, 16, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_LOCAL_PARA_16BIT6_API"), /* TOP_FSM_FUN_LOCAL_PARA_16BIT6_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_LOCAL_PARA_16BIT7_APIf,                TOPFSMAPI_CSR13r, TOPFSMAPI_BASE + 0x34, 0, 0, 0,  16, 0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_LOCAL_PARA_16BIT7_API"), /* TOP_FSM_FUN_LOCAL_PARA_16BIT7_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_LOCAL_PARA_8BIT12_APIf,                TOPFSMAPI_CSR13r, TOPFSMAPI_BASE + 0x34, 0, 0, 24, 8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_LOCAL_PARA_8BIT12_API"), /* TOP_FSM_FUN_LOCAL_PARA_8BIT12_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_LOCAL_PARA_8BIT13_APIf,                TOPFSMAPI_CSR13r, TOPFSMAPI_BASE + 0x34, 0, 0, 16, 8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_LOCAL_PARA_8BIT13_API"), /* TOP_FSM_FUN_LOCAL_PARA_8BIT13_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_LOCAL_PARA_8BIT14_APIf,                TOPFSMAPI_CSR13r, TOPFSMAPI_BASE + 0x34, 0, 0, 8,  8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_LOCAL_PARA_8BIT14_API"), /* TOP_FSM_FUN_LOCAL_PARA_8BIT14_API */
    HILINK_REG_DEF(H25_TOP_FSM_FUN_LOCAL_PARA_8BIT15_APIf,                TOPFSMAPI_CSR13r, TOPFSMAPI_BASE + 0x34, 0, 0, 0,  8,  0,    0x0, HILINK_REG_VER_25BP, "TOP_FSM_FUN_LOCAL_PARA_8BIT15_API"), /* TOP_FSM_FUN_LOCAL_PARA_8BIT15_API */
    HILINK_REG_DEF(H25_DSFSMAPI_CSR0_ALLf,                                DSFSMAPI_CSR0r, DSFSMAPI_BASE + 0x0,  1, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DSFSMAPICSR0"), /* DSFSM */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_32BIT0_APIf,                 DSFSMAPI_CSR0r, DSFSMAPI_BASE + 0x0,  0, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_32BIT0_API"), /* DS_FSM_FUN_INPUT_PARA_32BIT0_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_16BIT0_APIf,                 DSFSMAPI_CSR0r, DSFSMAPI_BASE + 0x0,  0, 0, 16, 16, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_16BIT0_API"), /* DS_FSM_FUN_INPUT_PARA_16BIT0_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_16BIT1_APIf,                 DSFSMAPI_CSR0r, DSFSMAPI_BASE + 0x0,  0, 0, 0,  16, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_16BIT1_API"), /* DS_FSM_FUN_INPUT_PARA_16BIT1_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_8BIT0_APIf,                  DSFSMAPI_CSR0r, DSFSMAPI_BASE + 0x0,  0, 0, 24, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_8BIT0_API"), /* DS_FSM_FUN_INPUT_PARA_8BIT0_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_8BIT1_APIf,                  DSFSMAPI_CSR0r, DSFSMAPI_BASE + 0x0,  0, 0, 16, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_8BIT1_API"), /* DS_FSM_FUN_INPUT_PARA_8BIT1_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_8BIT2_APIf,                  DSFSMAPI_CSR0r, DSFSMAPI_BASE + 0x0,  0, 0, 8,  8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_8BIT2_API"), /* DS_FSM_FUN_INPUT_PARA_8BIT2_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_8BIT3_APIf,                  DSFSMAPI_CSR0r, DSFSMAPI_BASE + 0x0,  0, 0, 0,  8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_8BIT3_API"), /* DS_FSM_FUN_INPUT_PARA_8BIT3_API */
    HILINK_REG_DEF(H25_DSFSMAPI_CSR1_ALLf,                                DSFSMAPI_CSR1r, DSFSMAPI_BASE + 0x4,  1, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DSFSMAPICSR1"), /* DSFSM */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_32BIT1_APIf,                 DSFSMAPI_CSR1r, DSFSMAPI_BASE + 0x4,  0, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_32BIT1_API"), /* DS_FSM_FUN_INPUT_PARA_32BIT1_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_16BIT2_APIf,                 DSFSMAPI_CSR1r, DSFSMAPI_BASE + 0x4,  0, 0, 16, 16, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_16BIT2_API"), /* DS_FSM_FUN_INPUT_PARA_16BIT2_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_16BIT3_APIf,                 DSFSMAPI_CSR1r, DSFSMAPI_BASE + 0x4,  0, 0, 0,  16, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_16BIT3_API"), /* DS_FSM_FUN_INPUT_PARA_16BIT3_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_8BIT4_APIf,                  DSFSMAPI_CSR1r, DSFSMAPI_BASE + 0x4,  0, 0, 24, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_8BIT4_API"), /* DS_FSM_FUN_INPUT_PARA_8BIT4_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_8BIT5_APIf,                  DSFSMAPI_CSR1r, DSFSMAPI_BASE + 0x4,  0, 0, 16, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_8BIT5_API"), /* DS_FSM_FUN_INPUT_PARA_8BIT5_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_8BIT6_APIf,                  DSFSMAPI_CSR1r, DSFSMAPI_BASE + 0x4,  0, 0, 8,  8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_8BIT6_API"), /* DS_FSM_FUN_INPUT_PARA_8BIT6_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_8BIT7_APIf,                  DSFSMAPI_CSR1r, DSFSMAPI_BASE + 0x4,  0, 0, 0,  8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_8BIT7_API"), /* DS_FSM_FUN_INPUT_PARA_8BIT7_API */
    HILINK_REG_DEF(H25_DSFSMAPI_CSR2_ALLf,                                DSFSMAPI_CSR2r, DSFSMAPI_BASE + 0x8,  1, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DSFSMAPICSR2"), /* DSFSM */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_32BIT2_APIf,                 DSFSMAPI_CSR2r, DSFSMAPI_BASE + 0x8,  0, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_32BIT2_API"), /* DS_FSM_FUN_INPUT_PARA_32BIT2_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_16BIT4_APIf,                 DSFSMAPI_CSR2r, DSFSMAPI_BASE + 0x8,  0, 0, 16, 16, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_16BIT4_API"), /* DS_FSM_FUN_INPUT_PARA_16BIT4_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_16BIT5_APIf,                 DSFSMAPI_CSR2r, DSFSMAPI_BASE + 0x8,  0, 0, 0,  16, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_16BIT5_API"), /* DS_FSM_FUN_INPUT_PARA_16BIT5_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_8BIT8_APIf,                  DSFSMAPI_CSR2r, DSFSMAPI_BASE + 0x8,  0, 0, 24, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_8BIT8_API"), /* DS_FSM_FUN_INPUT_PARA_8BIT8_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_8BIT9_APIf,                  DSFSMAPI_CSR2r, DSFSMAPI_BASE + 0x8,  0, 0, 16, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_8BIT9_API"), /* DS_FSM_FUN_INPUT_PARA_8BIT9_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_8BIT10_APIf,                 DSFSMAPI_CSR2r, DSFSMAPI_BASE + 0x8,  0, 0, 8,  8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_8BIT10_API"), /* DS_FSM_FUN_INPUT_PARA_8BIT10_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_8BIT11_APIf,                 DSFSMAPI_CSR2r, DSFSMAPI_BASE + 0x8,  0, 0, 0,  8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_8BIT11_API"), /* DS_FSM_FUN_INPUT_PARA_8BIT11_API */
    HILINK_REG_DEF(H25_DSFSMAPI_CSR3_ALLf,                                DSFSMAPI_CSR3r, DSFSMAPI_BASE + 0xc,  1, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DSFSMAPICSR3"), /* DSFSM */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_32BIT3_APIf,                 DSFSMAPI_CSR3r, DSFSMAPI_BASE + 0xc,  0, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_32BIT3_API"), /* DS_FSM_FUN_INPUT_PARA_32BIT3_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_16BIT6_APIf,                 DSFSMAPI_CSR3r, DSFSMAPI_BASE + 0xc,  0, 0, 16, 16, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_16BIT6_API"), /* DS_FSM_FUN_INPUT_PARA_16BIT6_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_16BIT7_APIf,                 DSFSMAPI_CSR3r, DSFSMAPI_BASE + 0xc,  0, 0, 0,  16, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_16BIT7_API"), /* DS_FSM_FUN_INPUT_PARA_16BIT7_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_8BIT12_APIf,                 DSFSMAPI_CSR3r, DSFSMAPI_BASE + 0xc,  0, 0, 24, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_8BIT12_API"), /* DS_FSM_FUN_INPUT_PARA_8BIT12_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_8BIT13_APIf,                 DSFSMAPI_CSR3r, DSFSMAPI_BASE + 0xc,  0, 0, 16, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_8BIT13_API"), /* DS_FSM_FUN_INPUT_PARA_8BIT13_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_8BIT14_APIf,                 DSFSMAPI_CSR3r, DSFSMAPI_BASE + 0xc,  0, 0, 8,  8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_8BIT14_API"), /* DS_FSM_FUN_INPUT_PARA_8BIT14_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_8BIT15_APIf,                 DSFSMAPI_CSR3r, DSFSMAPI_BASE + 0xc,  0, 0, 0,  8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_8BIT15_API"), /* DS_FSM_FUN_INPUT_PARA_8BIT15_API */
    HILINK_REG_DEF(H25_DSFSMAPI_CSR4_ALLf,                                DSFSMAPI_CSR4r, DSFSMAPI_BASE + 0x10, 1, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DSFSMAPICSR4"), /* DSFSM */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_32BIT4_APIf,                 DSFSMAPI_CSR4r, DSFSMAPI_BASE + 0x10, 0, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_32BIT4_API"), /* DS_FSM_FUN_INPUT_PARA_32BIT4_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_16BIT8_APIf,                 DSFSMAPI_CSR4r, DSFSMAPI_BASE + 0x10, 0, 0, 16, 16, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_16BIT8_API"), /* DS_FSM_FUN_INPUT_PARA_16BIT8_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_16BIT9_APIf,                 DSFSMAPI_CSR4r, DSFSMAPI_BASE + 0x10, 0, 0, 0,  16, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_16BIT9_API"), /* DS_FSM_FUN_INPUT_PARA_16BIT9_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_8BIT16_APIf,                 DSFSMAPI_CSR4r, DSFSMAPI_BASE + 0x10, 0, 0, 24, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_8BIT16_API"), /* DS_FSM_FUN_INPUT_PARA_8BIT16_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_8BIT17_APIf,                 DSFSMAPI_CSR4r, DSFSMAPI_BASE + 0x10, 0, 0, 16, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_8BIT17_API"), /* DS_FSM_FUN_INPUT_PARA_8BIT17_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_8BIT18_APIf,                 DSFSMAPI_CSR4r, DSFSMAPI_BASE + 0x10, 0, 0, 8,  8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_8BIT18_API"), /* DS_FSM_FUN_INPUT_PARA_8BIT18_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_INPUT_PARA_8BIT19_APIf,                 DSFSMAPI_CSR4r, DSFSMAPI_BASE + 0x10, 0, 0, 0,  8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_INPUT_PARA_8BIT19_API"), /* DS_FSM_FUN_INPUT_PARA_8BIT19_API */
    HILINK_REG_DEF(H25_DSFSMAPI_CSR5_ALLf,                                DSFSMAPI_CSR5r, DSFSMAPI_BASE + 0x14, 1, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DSFSMAPICSR5"), /* DSFSM */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_32BIT0_APIf,                DSFSMAPI_CSR5r, DSFSMAPI_BASE + 0x14, 0, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_32BIT0_API"), /* DS_FSM_FUN_OUTPUT_PARA_32BIT0_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_16BIT0_APIf,                DSFSMAPI_CSR5r, DSFSMAPI_BASE + 0x14, 0, 0, 16, 16, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_16BIT0_API"), /* DS_FSM_FUN_OUTPUT_PARA_16BIT0_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_16BIT1_APIf,                DSFSMAPI_CSR5r, DSFSMAPI_BASE + 0x14, 0, 0, 0,  16, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_16BIT1_API"), /* DS_FSM_FUN_OUTPUT_PARA_16BIT1_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_8BIT0_APIf,                 DSFSMAPI_CSR5r, DSFSMAPI_BASE + 0x14, 0, 0, 24, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_8BIT0_API"), /* DS_FSM_FUN_OUTPUT_PARA_8BIT0_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_8BIT1_APIf,                 DSFSMAPI_CSR5r, DSFSMAPI_BASE + 0x14, 0, 0, 16, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_8BIT1_API"), /* DS_FSM_FUN_OUTPUT_PARA_8BIT1_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_8BIT2_APIf,                 DSFSMAPI_CSR5r, DSFSMAPI_BASE + 0x14, 0, 0, 8,  8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_8BIT2_API"), /* DS_FSM_FUN_OUTPUT_PARA_8BIT2_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_8BIT3_APIf,                 DSFSMAPI_CSR5r, DSFSMAPI_BASE + 0x14, 0, 0, 0,  8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_8BIT3_API"), /* DS_FSM_FUN_OUTPUT_PARA_8BIT3_API */
    HILINK_REG_DEF(H25_DSFSMAPI_CSR6_ALLf,                                DSFSMAPI_CSR6r, DSFSMAPI_BASE + 0x18, 1, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DSFSMAPICSR6"), /* DSFSM */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_32BIT1_APIf,                DSFSMAPI_CSR6r, DSFSMAPI_BASE + 0x18, 0, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_32BIT1_API"), /* DS_FSM_FUN_OUTPUT_PARA_32BIT1_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_16BIT2_APIf,                DSFSMAPI_CSR6r, DSFSMAPI_BASE + 0x18, 0, 0, 16, 16, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_16BIT2_API"), /* DS_FSM_FUN_OUTPUT_PARA_16BIT2_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_16BIT3_APIf,                DSFSMAPI_CSR6r, DSFSMAPI_BASE + 0x18, 0, 0, 0,  16, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_16BIT3_API"), /* DS_FSM_FUN_OUTPUT_PARA_16BIT3_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_8BIT4_APIf,                 DSFSMAPI_CSR6r, DSFSMAPI_BASE + 0x18, 0, 0, 24, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_8BIT4_API"), /* DS_FSM_FUN_OUTPUT_PARA_8BIT4_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_8BIT5_APIf,                 DSFSMAPI_CSR6r, DSFSMAPI_BASE + 0x18, 0, 0, 16, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_8BIT5_API"), /* DS_FSM_FUN_OUTPUT_PARA_8BIT5_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_8BIT6_APIf,                 DSFSMAPI_CSR6r, DSFSMAPI_BASE + 0x18, 0, 0, 8,  8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_8BIT6_API"), /* DS_FSM_FUN_OUTPUT_PARA_8BIT6_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_8BIT7_APIf,                 DSFSMAPI_CSR6r, DSFSMAPI_BASE + 0x18, 0, 0, 0,  8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_8BIT7_API"), /* DS_FSM_FUN_OUTPUT_PARA_8BIT7_API */
    HILINK_REG_DEF(H25_DSFSMAPI_CSR7_ALLf,                                DSFSMAPI_CSR7r, DSFSMAPI_BASE + 0x1c, 1, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DSFSMAPICSR7"), /* DSFSM */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_32BIT2_APIf,                DSFSMAPI_CSR7r, DSFSMAPI_BASE + 0x1c, 0, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_32BIT2_API"), /* DS_FSM_FUN_OUTPUT_PARA_32BIT2_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_16BIT4_APIf,                DSFSMAPI_CSR7r, DSFSMAPI_BASE + 0x1c, 0, 0, 16, 16, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_16BIT4_API"), /* DS_FSM_FUN_OUTPUT_PARA_16BIT4_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_16BIT5_APIf,                DSFSMAPI_CSR7r, DSFSMAPI_BASE + 0x1c, 0, 0, 0,  16, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_16BIT5_API"), /* DS_FSM_FUN_OUTPUT_PARA_16BIT5_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_8BIT8_APIf,                 DSFSMAPI_CSR7r, DSFSMAPI_BASE + 0x1c, 0, 0, 24, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_8BIT8_API"), /* DS_FSM_FUN_OUTPUT_PARA_8BIT8_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_8BIT9_APIf,                 DSFSMAPI_CSR7r, DSFSMAPI_BASE + 0x1c, 0, 0, 16, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_8BIT9_API"), /* DS_FSM_FUN_OUTPUT_PARA_8BIT9_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_8BIT10_APIf,                DSFSMAPI_CSR7r, DSFSMAPI_BASE + 0x1c, 0, 0, 8,  8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_8BIT10_API"), /* DS_FSM_FUN_OUTPUT_PARA_8BIT10_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_8BIT11_APIf,                DSFSMAPI_CSR7r, DSFSMAPI_BASE + 0x1c, 0, 0, 0,  8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_8BIT11_API"), /* DS_FSM_FUN_OUTPUT_PARA_8BIT11_API */
    HILINK_REG_DEF(H25_DSFSMAPI_CSR8_ALLf,                                DSFSMAPI_CSR8r, DSFSMAPI_BASE + 0x20, 1, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DSFSMAPICSR8"), /* DSFSM */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_32BIT3_APIf,                DSFSMAPI_CSR8r, DSFSMAPI_BASE + 0x20, 0, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_32BIT3_API"), /* DS_FSM_FUN_OUTPUT_PARA_32BIT3_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_16BIT6_APIf,                DSFSMAPI_CSR8r, DSFSMAPI_BASE + 0x20, 0, 0, 16, 16, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_16BIT6_API"), /* DS_FSM_FUN_OUTPUT_PARA_16BIT6_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_16BIT7_APIf,                DSFSMAPI_CSR8r, DSFSMAPI_BASE + 0x20, 0, 0, 0,  16, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_16BIT7_API"), /* DS_FSM_FUN_OUTPUT_PARA_16BIT7_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_8BIT12_APIf,                DSFSMAPI_CSR8r, DSFSMAPI_BASE + 0x20, 0, 0, 24, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_8BIT12_API"), /* DS_FSM_FUN_OUTPUT_PARA_8BIT12_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_8BIT13_APIf,                DSFSMAPI_CSR8r, DSFSMAPI_BASE + 0x20, 0, 0, 16, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_8BIT13_API"), /* DS_FSM_FUN_OUTPUT_PARA_8BIT13_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_8BIT14_APIf,                DSFSMAPI_CSR8r, DSFSMAPI_BASE + 0x20, 0, 0, 8,  8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_8BIT14_API"), /* DS_FSM_FUN_OUTPUT_PARA_8BIT14_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_8BIT15_APIf,                DSFSMAPI_CSR8r, DSFSMAPI_BASE + 0x20, 0, 0, 0,  8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_8BIT15_API"), /* DS_FSM_FUN_OUTPUT_PARA_8BIT15_API */
    HILINK_REG_DEF(H25_DSFSMAPI_CSR9_ALLf,                                DSFSMAPI_CSR9r, DSFSMAPI_BASE + 0x24, 1, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DSFSMAPICSR9"), /* DSFSM */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_32BIT4_APIf,                DSFSMAPI_CSR9r, DSFSMAPI_BASE + 0x24, 0, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_32BIT4_API"), /* DS_FSM_FUN_OUTPUT_PARA_32BIT4_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_16BIT8_APIf,                DSFSMAPI_CSR9r, DSFSMAPI_BASE + 0x24, 0, 0, 16, 16, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_16BIT8_API"), /* DS_FSM_FUN_OUTPUT_PARA_16BIT8_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_16BIT9_APIf,                DSFSMAPI_CSR9r, DSFSMAPI_BASE + 0x24, 0, 0, 0,  16, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_16BIT9_API"), /* DS_FSM_FUN_OUTPUT_PARA_16BIT9_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_8BIT16_APIf,                DSFSMAPI_CSR9r, DSFSMAPI_BASE + 0x24, 0, 0, 24, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_8BIT16_API"), /* DS_FSM_FUN_OUTPUT_PARA_8BIT16_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_8BIT17_APIf,                DSFSMAPI_CSR9r, DSFSMAPI_BASE + 0x24, 0, 0, 16, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_8BIT17_API"), /* DS_FSM_FUN_OUTPUT_PARA_8BIT17_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_8BIT18_APIf,                DSFSMAPI_CSR9r, DSFSMAPI_BASE + 0x24, 0, 0, 8,  8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_8BIT18_API"), /* DS_FSM_FUN_OUTPUT_PARA_8BIT18_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_OUTPUT_PARA_8BIT19_APIf,                DSFSMAPI_CSR9r, DSFSMAPI_BASE + 0x24, 0, 0, 0,  8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_OUTPUT_PARA_8BIT19_API"), /* DS_FSM_FUN_OUTPUT_PARA_8BIT19_API */
    HILINK_REG_DEF(H25_DSFSMAPI_CSR10_ALLf,                               DSFSMAPI_CSR10r, DSFSMAPI_BASE + 0x28, 1, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DSFSMAPICSR10"), /* DSFSM */
    HILINK_REG_DEF(H25_DS_FSM_FUN_LOCAL_PARA_32BIT0_APIf,                 DSFSMAPI_CSR10r, DSFSMAPI_BASE + 0x28, 0, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_LOCAL_PARA_32BIT0_API"), /* DS_FSM_FUN_LOCAL_PARA_32BIT0_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_LOCAL_PARA_16BIT0_APIf,                 DSFSMAPI_CSR10r, DSFSMAPI_BASE + 0x28, 0, 0, 16, 16, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_LOCAL_PARA_16BIT0_API"), /* DS_FSM_FUN_LOCAL_PARA_16BIT0_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_LOCAL_PARA_16BIT1_APIf,                 DSFSMAPI_CSR10r, DSFSMAPI_BASE + 0x28, 0, 0, 0,  16, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_LOCAL_PARA_16BIT1_API"), /* DS_FSM_FUN_LOCAL_PARA_16BIT1_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_LOCAL_PARA_8BIT0_APIf,                  DSFSMAPI_CSR10r, DSFSMAPI_BASE + 0x28, 0, 0, 24, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_LOCAL_PARA_8BIT0_API"), /* DS_FSM_FUN_LOCAL_PARA_8BIT0_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_LOCAL_PARA_8BIT1_APIf,                  DSFSMAPI_CSR10r, DSFSMAPI_BASE + 0x28, 0, 0, 16, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_LOCAL_PARA_8BIT1_API"), /* DS_FSM_FUN_LOCAL_PARA_8BIT1_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_LOCAL_PARA_8BIT2_APIf,                  DSFSMAPI_CSR10r, DSFSMAPI_BASE + 0x28, 0, 0, 8,  8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_LOCAL_PARA_8BIT2_API"), /* DS_FSM_FUN_LOCAL_PARA_8BIT2_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_LOCAL_PARA_8BIT3_APIf,                  DSFSMAPI_CSR10r, DSFSMAPI_BASE + 0x28, 0, 0, 0,  8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_LOCAL_PARA_8BIT3_API"), /* DS_FSM_FUN_LOCAL_PARA_8BIT3_API */
    HILINK_REG_DEF(H25_DSFSMAPI_CSR11_ALLf,                               DSFSMAPI_CSR11r, DSFSMAPI_BASE + 0x2c, 1, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DSFSMAPICSR11"), /* DSFSM */
    HILINK_REG_DEF(H25_DS_FSM_FUN_LOCAL_PARA_32BIT1_APIf,                 DSFSMAPI_CSR11r, DSFSMAPI_BASE + 0x2c, 0, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_LOCAL_PARA_32BIT1_API"), /* DS_FSM_FUN_LOCAL_PARA_32BIT1_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_LOCAL_PARA_16BIT2_APIf,                 DSFSMAPI_CSR11r, DSFSMAPI_BASE + 0x2c, 0, 0, 16, 16, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_LOCAL_PARA_16BIT2_API"), /* DS_FSM_FUN_LOCAL_PARA_16BIT2_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_LOCAL_PARA_16BIT3_APIf,                 DSFSMAPI_CSR11r, DSFSMAPI_BASE + 0x2c, 0, 0, 0,  16, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_LOCAL_PARA_16BIT3_API"), /* DS_FSM_FUN_LOCAL_PARA_16BIT3_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_LOCAL_PARA_8BIT4_APIf,                  DSFSMAPI_CSR11r, DSFSMAPI_BASE + 0x2c, 0, 0, 24, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_LOCAL_PARA_8BIT4_API"), /* DS_FSM_FUN_LOCAL_PARA_8BIT4_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_LOCAL_PARA_8BIT5_APIf,                  DSFSMAPI_CSR11r, DSFSMAPI_BASE + 0x2c, 0, 0, 16, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_LOCAL_PARA_8BIT5_API"), /* DS_FSM_FUN_LOCAL_PARA_8BIT5_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_LOCAL_PARA_8BIT6_APIf,                  DSFSMAPI_CSR11r, DSFSMAPI_BASE + 0x2c, 0, 0, 8,  8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_LOCAL_PARA_8BIT6_API"), /* DS_FSM_FUN_LOCAL_PARA_8BIT6_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_LOCAL_PARA_8BIT7_APIf,                  DSFSMAPI_CSR11r, DSFSMAPI_BASE + 0x2c, 0, 0, 0,  8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_LOCAL_PARA_8BIT7_API"), /* DS_FSM_FUN_LOCAL_PARA_8BIT7_API */
    HILINK_REG_DEF(H25_DSFSMAPI_CSR12_ALLf,                               DSFSMAPI_CSR12r, DSFSMAPI_BASE + 0x30, 1, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DSFSMAPICSR12"), /* DSFSM */
    HILINK_REG_DEF(H25_DS_FSM_FUN_LOCAL_PARA_32BIT2_APIf,                 DSFSMAPI_CSR12r, DSFSMAPI_BASE + 0x30, 0, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_LOCAL_PARA_32BIT2_API"), /* DS_FSM_FUN_LOCAL_PARA_32BIT2_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_LOCAL_PARA_16BIT4_APIf,                 DSFSMAPI_CSR12r, DSFSMAPI_BASE + 0x30, 0, 0, 16, 16, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_LOCAL_PARA_16BIT4_API"), /* DS_FSM_FUN_LOCAL_PARA_16BIT4_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_LOCAL_PARA_16BIT5_APIf,                 DSFSMAPI_CSR12r, DSFSMAPI_BASE + 0x30, 0, 0, 0,  16, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_LOCAL_PARA_16BIT5_API"), /* DS_FSM_FUN_LOCAL_PARA_16BIT5_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_LOCAL_PARA_8BIT8_APIf,                  DSFSMAPI_CSR12r, DSFSMAPI_BASE + 0x30, 0, 0, 24, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_LOCAL_PARA_8BIT8_API"), /* DS_FSM_FUN_LOCAL_PARA_8BIT8_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_LOCAL_PARA_8BIT9_APIf,                  DSFSMAPI_CSR12r, DSFSMAPI_BASE + 0x30, 0, 0, 16, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_LOCAL_PARA_8BIT9_API"), /* DS_FSM_FUN_LOCAL_PARA_8BIT9_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_LOCAL_PARA_8BIT10_APIf,                 DSFSMAPI_CSR12r, DSFSMAPI_BASE + 0x30, 0, 0, 8,  8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_LOCAL_PARA_8BIT10_API"), /* DS_FSM_FUN_LOCAL_PARA_8BIT10_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_LOCAL_PARA_8BIT11_APIf,                 DSFSMAPI_CSR12r, DSFSMAPI_BASE + 0x30, 0, 0, 0,  8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_LOCAL_PARA_8BIT11_API"), /* DS_FSM_FUN_LOCAL_PARA_8BIT11_API */
    HILINK_REG_DEF(H25_DSFSMAPI_CSR13_ALLf,                               DSFSMAPI_CSR13r, DSFSMAPI_BASE + 0x34, 1, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DSFSMAPICSR13"), /* DSFSM */
    HILINK_REG_DEF(H25_DS_FSM_FUN_LOCAL_PARA_32BIT3_APIf,                 DSFSMAPI_CSR13r, DSFSMAPI_BASE + 0x34, 0, 0, 0,  32, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_LOCAL_PARA_32BIT3_API"), /* DS_FSM_FUN_LOCAL_PARA_32BIT3_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_LOCAL_PARA_16BIT6_APIf,                 DSFSMAPI_CSR13r, DSFSMAPI_BASE + 0x34, 0, 0, 16, 16, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_LOCAL_PARA_16BIT6_API"), /* DS_FSM_FUN_LOCAL_PARA_16BIT6_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_LOCAL_PARA_16BIT7_APIf,                 DSFSMAPI_CSR13r, DSFSMAPI_BASE + 0x34, 0, 0, 0,  16, -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_LOCAL_PARA_16BIT7_API"), /* DS_FSM_FUN_LOCAL_PARA_16BIT7_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_LOCAL_PARA_8BIT12_APIf,                 DSFSMAPI_CSR13r, DSFSMAPI_BASE + 0x34, 0, 0, 24, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_LOCAL_PARA_8BIT12_API"), /* DS_FSM_FUN_LOCAL_PARA_8BIT12_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_LOCAL_PARA_8BIT13_APIf,                 DSFSMAPI_CSR13r, DSFSMAPI_BASE + 0x34, 0, 0, 16, 8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_LOCAL_PARA_8BIT13_API"), /* DS_FSM_FUN_LOCAL_PARA_8BIT13_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_LOCAL_PARA_8BIT14_APIf,                 DSFSMAPI_CSR13r, DSFSMAPI_BASE + 0x34, 0, 0, 8,  8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_LOCAL_PARA_8BIT14_API"), /* DS_FSM_FUN_LOCAL_PARA_8BIT14_API */
    HILINK_REG_DEF(H25_DS_FSM_FUN_LOCAL_PARA_8BIT15_APIf,                 DSFSMAPI_CSR13r, DSFSMAPI_BASE + 0x34, 0, 0, 0,  8,  -56,  0x0, HILINK_REG_VER_25BP, "DS_FSM_FUN_LOCAL_PARA_8BIT15_API"), /* DS_FSM_FUN_LOCAL_PARA_8BIT15_API */
};

#endif
