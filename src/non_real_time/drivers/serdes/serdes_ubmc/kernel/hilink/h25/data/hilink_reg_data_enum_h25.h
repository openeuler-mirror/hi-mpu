// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: This file contain all reg param.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#ifndef HILINK_REG_DATA_ENUM_H25_H
#define HILINK_REG_DATA_ENUM_H25_H

#include "hilink_reg_data_comm_h25.h"

typedef enum {
    CP_CSR0r = 0,
    CP_CSR1r,
    CP_CSR2r,
    CP_CSR3r,
    CP_CSR4r,
    CP_CSR5r,
    CP_CSR6r,
    CP_CSR7r,
    CP_CSR8r,
    CP_CSR9r,
    CP_CSR10r,
    CP_CSR11r,
    CP_CSR12r,
    CP_CSR13r,
    CP_CSR14r,
    CP_CSR15r,
    CP_CSR16r,
    CP_CSR17r,
    CP_CSR18r,
    CP_CSR19r,
    CP_CSR20r,
    CP_CSR21r,
    CP_CSR22r,
    CP_CSR23r,
    CP_CSR24r,
    CP_CSR25r,
    CP_CSR26r,
    CP_CSR27r,
    CP_CSR28r,
    CP_CSR29r,
    CP_CSR30r,
    CP_CSR31r,
    CP_CSR32r,
    CP_CSR33r,
    CP_CSR34r,
    CP_CSR35r,
    CP_CSR36r,
    CP_CSR37r,
    CP_CSR38r,
    CP_CSR39r,
    CP_CSR40r,

    CS_CSR0r,
    CS_CSR1r,
    CS_CSR2r,
    CS_CSR3r,
    CS_CSR4r,
    CS_CSR5r,
    CS_CSR6r,
    CS_CSR7r,
    CS_CSR8r,
    CS_CSR9r,
    CS_CSR10r,
    CS_CSR11r,
    CS_CSR12r,
    CS_CSR13r,
    CS_CSR14r,
    CS_CSR15r,
    CS_CSR16r,
    CS_CSR17r,
    CS_CSR18r,
    CS_CSR19r,
    CS_CSR20r,
    CS_CSR21r,
    CS_CSR22r,
    CS_CSR23r,
    CS_CSR24r,
    CS_CSR25r,
    CS_CSR26r,
    CS_CSR27r,
    CS_CSR28r,
    CS_CSR29r,
    CS_CSR30r,
    CS_CSR31r,
    CS_CSR32r,
    CS_CSR33r,
    CS_CSR34r,
    CS_CSR35r,
    CS_CSR36r,
    CS_CSR37r,
    CS_CSR38r,
    CS_CSR39r,
    CS_CSR40r,
    CS_CSR41r,
    CS_CSR42r,
    CS_CSR43r,
    CS_CSR44r,
    CS_CSR45r,
    CS_CSR46r,
    CS_CSR47r,
    CS_CSR48r,
    CS_CSR49r,
    CS_CSR50r,
    CS_CSR51r,
    CS_CSR52r,
    CS_CSR53r,
    CS_CSR54r,
    CS_CSR55r,
    CS_CSR56r,
    CS_CSR57r,
    CS_CSR58r,
    CS_CSR59r,
    CS_CSR60r,
    CS_CSR61r,
    CS_CSR62r,
    CS_CSR63r,
    CS_CSR64r,
    CS_CSR65r,
    CS_CSR66r,

    TX_CSR0r,
    TX_CSR1r,
    TX_CSR2r,
    TX_CSR3r,
    TX_CSR4r,
    TX_CSR5r,
    TX_CSR6r,
    TX_CSR7r,
    TX_CSR8r,
    TX_CSR9r,
    TX_CSR10r,
    TX_CSR11r,
    TX_CSR12r,
    TX_CSR13r,
    TX_CSR14r,
    TX_CSR15r,
    TX_CSR16r,
    TX_CSR17r,
    TX_CSR18r,
    TX_CSR19r,
    TX_CSR20r,
    TX_CSR21r,
    TX_CSR22r,
    TX_CSR23r,
    TX_CSR24r,
    TX_CSR25r,
    TX_CSR26r,
    TX_CSR27r,
    TX_CSR28r,
    TX_CSR29r,
    TX_CSR30r,
    TX_CSR31r,
    TX_CSR32r,
    TX_CSR33r,
    TX_CSR34r,
    TX_CSR35r,
    TX_CSR36r,
    TX_CSR37r,
    TX_CSR38r,
    TX_CSR39r,
    TX_CSR40r,
    TX_CSR41r,
    TX_CSR42r,
    TX_CSR43r,
    TX_CSR44r,
    TX_CSR45r,
    TX_CSR46r,
    TX_CSR47r,
    TX_CSR48r,
    TX_CSR49r,
    TX_CSR50r,
    TX_CSR51r,
    TX_CSR52r,
    TX_CSR53r,
    TX_CSR54r,
    TX_CSR55r,
    TX_CSR56r,
    TX_CSR57r,
    TX_CSR58r,
    TX_CSR59r,
    TX_CSR60r,
    TX_CSR61r,
    TX_CSR62r,
    TX_CSR63r,

    RX_CSR0r,
    RX_CSR1r,
    RX_CSR2r,
    RX_CSR3r,
    RX_CSR4r,
    RX_CSR5r,
    RX_CSR6r,
    RX_CSR7r,
    RX_CSR8r,
    RX_CSR9r,
    RX_CSR10r,
    RX_CSR11r,
    RX_CSR12r,
    RX_CSR13r,
    RX_CSR14r,
    RX_CSR15r,
    RX_CSR16r,
    RX_CSR17r,
    RX_CSR18r,
    RX_CSR19r,
    RX_CSR20r,
    RX_CSR21r,
    RX_CSR22r,
    RX_CSR23r,
    RX_CSR24r,
    RX_CSR25r,
    RX_CSR26r,
    RX_CSR27r,
    RX_CSR28r,
    RX_CSR29r,
    RX_CSR30r,
    RX_CSR31r,
    RX_CSR32r,
    RX_CSR33r,
    RX_CSR34r,
    RX_CSR35r,
    RX_CSR36r,
    RX_CSR37r,
    RX_CSR38r,
    RX_CSR39r,
    RX_CSR40r,
    RX_CSR41r,
    RX_CSR42r,
    RX_CSR43r,
    RX_CSR44r,
    RX_CSR45r,
    RX_CSR46r,
    RX_CSR47r,
    RX_CSR48r,
    RX_CSR49r,
    RX_CSR50r,
    RX_CSR51r,
    RX_CSR52r,
    RX_CSR53r,
    RX_CSR54r,
    RX_CSR55r,
    RX_CSR56r,
    RX_CSR57r,
    RX_CSR58r,
    RX_CSR59r,
    RX_CSR60r,
    RX_CSR61r,
    RX_CSR62r,
    RX_CSR63r,
    RX_CSR64r,
    RX_CSR65r,
    RX_CSR66r,
    RX_CSR67r,
    RX_CSR68r,
    RX_CSR69r,
    RX_CSR70r,
    RX_CSR71r,
    RX_CSR72r,
    RX_CSR73r,
    RX_CSR74r,
    RX_CSR75r,
    RX_CSR76r,
    RX_CSR77r,
    RX_CSR78r,
    RX_CSR79r,
    RX_CSR80r,
    RX_CSR81r,
    RX_CSR82r,
    RX_CSR83r,
    RX_CSR84r,
    RX_CSR85r,
    RX_CSR86r,
    RX_CSR87r,
    RX_CSR88r,
    RX_CSR89r,
    RX_CSR90r,
    RX_CSR91r,
    RX_CSR92r,
    RX_CSR93r,
    RX_CSR94r,
    RX_CSR95r,
    RX_CSR96r,
    RX_CSR97r,
    RX_CSR98r,
    RX_CSR99r,
    RX_CSR100r,
    RX_CSR101r,
    RX_CSR102r,
    RX_CSR103r,
    RX_CSR104r,
    RX_CSR105r,
    RX_CSR106r,
    RX_CSR107r,

    ADAP_CSR0r,
    ADAP_CSR1r,
    ADAP_CSR2r,
    ADAP_CSR3r,
    ADAP_CSR4r,
    ADAP_CSR5r,
    ADAP_CSR6r,
    ADAP_CSR7r,
    ADAP_CSR8r,
    ADAP_CSR9r,
    ADAP_CSR10r,
    ADAP_CSR11r,
    ADAP_CSR12r,
    ADAP_CSR13r,
    ADAP_CSR14r,
    ADAP_CSR15r,

    /* API */
    TOPAPI_CSR0r,
    TOPAPI_CSR1r,

    CSAPI_CSR0r,
    CSAPI_CSR1r,
    CSAPI_CSR2r,
    CSAPI_CSR3r,
    CSAPI_CSR4r,
    CSAPI_CSR5r,
    CSAPI_CSR6r,

    DSAPI_CSR0r,
    DSAPI_CSR1r,
    DSAPI_CSR2r,
    DSAPI_CSR3r,
    DSAPI_CSR4r,
    DSAPI_CSR5r,
    DSAPI_CSR6r,
    DSAPI_CSR7r,
    DSAPI_CSR8r,
    DSAPI_CSR9r,
    DSAPI_CSR10r,
    DSAPI_CSR11r,
    DSAPI_CSR12r,
    DSAPI_CSR13r,

    ABISTAPI_CSR0r,
    ABISTAPI_CSR1r,
    ABISTAPI_CSR2r,
    ABISTAPI_CSR3r,
    ABISTAPI_CSR4r,
    ABISTAPI_CSR5r,
    ABISTAPI_CSR6r,

    ROMAPI_CSR0r,
    ROMAPI_CSR1r,
    ROMAPI_CSR2r,
    ROMAPI_CSR3r,
    ROMAPI_CSR4r,
    ROMAPI_CSR5r,
    ROMAPI_CSR6r,
    ROMAPI_CSR7r,

    MACROAPI_CSR0r,
    MACROAPI_CSR1r,
    MACROAPI_CSR2r,
    MACROAPI_CSR3r,
    MACROAPI_CSR4r,
    MACROAPI_CSR5r,
    MACROAPI_CSR6r,
    MACROAPI_CSR7r,

    TOPFSMAPI_CSR0r,
    TOPFSMAPI_CSR1r,
    TOPFSMAPI_CSR2r,
    TOPFSMAPI_CSR3r,
    TOPFSMAPI_CSR4r,
    TOPFSMAPI_CSR5r,
    TOPFSMAPI_CSR6r,
    TOPFSMAPI_CSR7r,
    TOPFSMAPI_CSR8r,
    TOPFSMAPI_CSR9r,
    TOPFSMAPI_CSR10r,
    TOPFSMAPI_CSR11r,
    TOPFSMAPI_CSR12r,
    TOPFSMAPI_CSR13r,

    DSFSMAPI_CSR0r,
    DSFSMAPI_CSR1r,
    DSFSMAPI_CSR2r,
    DSFSMAPI_CSR3r,
    DSFSMAPI_CSR4r,
    DSFSMAPI_CSR5r,
    DSFSMAPI_CSR6r,
    DSFSMAPI_CSR7r,
    DSFSMAPI_CSR8r,
    DSFSMAPI_CSR9r,
    DSFSMAPI_CSR10r,
    DSFSMAPI_CSR11r,
    DSFSMAPI_CSR12r,
    DSFSMAPI_CSR13r,

    HILINK_REG_END
} HILINK_REG_E;

typedef enum {
H25_CP_CSR0_ALLf,                        /* reg,default=0x00210101 */
    H25_CS_NUMf,                             /* field,bit[26:25],RO,default=0x0, */
    H25_DDS_NUMf,                            /* field,bit[24:22],RO,default=0x0, */
    H25_SERDES_TYPEf,                        /* field,bit[21:19],RO,default=0x4, */
    H25_MACRO_RATEf,                         /* field,bit[18:16],RO,default=0x1, */
    H25_MACRO_TYPEf,                         /* field,bit[15:10],RO,default=0x00, */
    H25_MACRO_FOUNDRYf,                      /* field,bit[9:8],RO,default=0x1, */
    H25_MACRO_TECHNODEf,                     /* field,bit[7:5],RO,default=0x0, */
    H25_MACRO_CPDIGREVf,                     /* field,bit[4:0],RO,default=0x01, */
H25_CP_CSR1_ALLf,                        /* reg,default=0x00000000 */
    H25_TOP_FSM_OPERAND_Lf,                  /* field,bit[31:16],RWW,default=0x0000, */
    H25_TOP_FSM_OPERAND_Rf,                  /* field,bit[15:0],RWW,default=0x0000, */
H25_CP_CSR2_ALLf,                        /* reg,default=0x40000000 */
    H25_TOP_FSM_PAGE_SELf,                   /* field,bit[30:28],RO,default=0x4, */
    H25_TOP_FSM_SRAM_OFST_ADDRf,             /* field,bit[27:14],RW,default=0x0000, */
    H25_TOP_FSM_CSR_OFST_ADDRf,              /* field,bit[13:0],RO,default=0x0000, */
H25_CP_CSR3_ALLf,                        /* reg,default=0x00000000 */
    H25_TOP_FSM_STARTf,                      /* field,bit[14:14],RWW,default=0x0, */
    H25_TOP_FSM_START_ADDRf,                 /* field,bit[13:0],RW,default=0x0000, */
H25_CP_CSR4_ALLf,                        /* reg,default=0x00000000 */
    H25_TOP_FSM_CALC_RESULTf,                /* field,bit[31:0],RO,default=0x00000000, */
H25_CP_CSR5_ALLf,                        /* reg,default=0x00000000 */
    H25_TOP_FSM_OPERATE_DATAf,               /* field,bit[31:0],RO,default=0x00000000, */
H25_CP_CSR6_ALLf,                        /* reg,default=0x00000000 */
    H25_TOP_FSM_OPERATE_ADDRf,               /* field,bit[31:15],RO,default=0x00000, */
    H25_TOP_FSM_CMD_POINTERf,                /* field,bit[13:0],RO,default=0x0000, */
H25_CP_CSR7_ALLf,                        /* reg,default=0x00010000 */
    H25_TOP_FSM_OPERATE_MASKf,               /* field,bit[31:22],RO,default=0x000, */
    H25_TOP_FSM_OPERATORf,                   /* field,bit[20:17],RO,default=0x0, */
    H25_TOP_FSM_DONEf,                       /* field,bit[16:16],RO,default=0x1, */
    H25_TOP_FSM_CMDf,                        /* field,bit[15:8],RO,default=0x00, */
    H25_TOP_FSM_STATUSf,                     /* field,bit[1:0],RO,default=0x0, */
H25_CP_CSR8_ALLf,                        /* reg,default=0x00000000 */
    H25_TOP_FSM_STACK_ADDR1f,                /* field,bit[27:14],RO,default=0x0000, */
    H25_TOP_FSM_STACK_ADDR0f,                /* field,bit[13:0],RO ,default=0x0000, */
H25_CP_CSR9_ALLf,                        /* reg,default=0x00000000 */
    H25_TOP_FSM_STACK_ADDR3f,                /* field,bit[27:14],RO,default=0x0000, */
    H25_TOP_FSM_STACK_ADDR2f,                /* field,bit[13:0],RO ,default=0x0000, */
H25_CP_CSR10_ALLf,                       /* reg,default=0x00000000 */
    H25_TOP_FSM_VARIABLE_Af,                 /* field,bit[31:0],RW,default=0x00000000, */
H25_CP_CSR11_ALLf,                       /* reg,default=0x00000000 */
    H25_TOP_FSM_VARIABLE_Bf,                 /* field,bit[31:0],RW,default=0x00000000, */
H25_CP_CSR12_ALLf,                       /* reg,default=0x00100000 */
    H25_TOP_FSM_HOLD_ENf,                    /* field,bit[20:20],RWW,default=0x1, */
    H25_TOP_FSM_STEP_DEBUGf,                 /* field,bit[19:19],RW,default=0x0, */
    H25_TOP_FSM_CLRf,                        /* field,bit[18:18],RW,default=0x0, */
    H25_TOP_FSM_TIMER_EXPf,                  /* field,bit[17:14],RW,default=0x0, */
    H25_TOP_FSM_TIMER_BASEf,                 /* field,bit[13:0],RW,default=0x0000, */
H25_CP_CSR13_ALLf,                       /* reg,default=0x0003FFF0 */
    H25_SRAM_MAX_ADDRf,                      /* field,bit[17:4],RW,default=0x3FFF, */
    H25_CORE_FREQf,                          /* field,bit[3:0],RW,default=0x0, */
H25_CP_CSR14_ALLf,                       /* reg,default=0x00000016 */
    H25_TOP_FSM_CLR_ENf,                     /* field,bit[23],RWW,default=0x0, */
    H25_TOP_FSM_WAIT_FLAG_CTRLf,             /* field,bit[22:20],RW,default=0x0, */
    H25_INIT_REQ_ENf,                        /* field,bit[19:18],RW,default=0x0, */
    H25_PLL1_REQ_ENf,                        /* field,bit[17:16],RW,default=0x0, */
    H25_PLL0_REQ_ENf,                        /* field,bit[15:14],RW,default=0x0, */
    H25_TOP_FSM_REQ_START_ADDRf,             /* field,bit[13:0],RW,default=0x0016, */
H25_CP_CSR15_ALLf,                       /* reg,default=0x00000000 */
    H25_RV_INIT_REQ_INTf,                    /* field,bit[19],RWW,default=0x0, */
    H25_RV_PLL1_REQ_INTf,                    /* field,bit[18],RWW,default=0x0, */
    H25_RV_PLL0_REQ_INTf,                    /* field,bit[17],RWW,default=0x0, */
    H25_ALL_SLICE_INIT_REQf,                 /* field,bit[16:16],RO,default=0x0, */
    H25_ALL_SLICE_PLL1_REQf,                 /* field,bit[15:15],RO,default=0x0, */
    H25_ALL_SLICE_PLL0_REQf,                 /* field,bit[14:14],RO,default=0x0, */
    H25_TOP_CURR_RXX_FSM_INT1f,              /* field,bit[13:10],RO,default=0x0, */
    H25_TOP_CURR_TXX_FSM_INT0f,              /* field,bit[9:6],RO,default=0x0, */
    H25_TOP_FSM_CURR_FWf,                    /* field,bit[5:0],RO,default=0x00, */
H25_CP_CSR16_ALLf,                       /* reg,default=0x00108B80 */
    H25_CP_DTB_SELf,                         /* field,bit[25:22],RW,default=0x0, */
    H25_CP_CS_CALIB_SELf,                    /* field,bit[21],RW,default=0x0, */
    H25_CPDFX_CLK_SOFT_RSTNf,                /* field,bit[20],RW,default=0x1, */
    H25_CPDFX_CLK_ENf,                       /* field,bit[19],RW,default=0x0, */
    H25_CPDFX_LFDATA_TEST_ENf,               /* field,bit[18],RW,default=0x0, */
    H25_CPDFX_HIGH_LENGTHf,                  /* field,bit[17:14],RW,default=0x2, */
    H25_CPDFX_LOW_LENGTHf,                   /* field,bit[13:10],RW,default=0x2, */
    H25_PCS_WAIT_TIME_THf,                   /* field,bit[9:7],RW,default=0x7, */
    H25_WSRAM_BYTE_MASK_ENABLEf,             /* field,bit[6],RW,default=0x0, */
    H25_CP_SRAM1_RETURN_CNTf,                /* field,bit[5:3],RW,default=0x0, */
    H25_CP_SRAM0_RETURN_CNTf,                /* field,bit[2:0],RW,default=0x0, */
H25_CP_CSR17_ALLf,                       /* reg,default=0x00000098 */
    H25_RV_CP_FSM_INTf,                      /* field,bit[12:9],RW,default=0x0, */
    H25_RV_TIMER_INT_REQf,                   /* field,bit[8:8],RWW,default=0x0, */
    H25_RV_TIMER_INT_REQ_MASKf,              /* field,bit[7:7],RW,default=0x1, */
    H25_RV_WDOG_RST_BYPASSf,                 /* field,bit[4:4],RW,default=0x1, */
    H25_RV_INT_MODEf,                        /* field,bit[3:3],RW,default=0x1, */
H25_CP_CSR18_ALLf,                       /* reg,default=0x00000000 */
    H25_CP_SPARE0f,                          /* field,bit[0:0],RW,default=0x00000000, */
H25_CP_CSR19_ALLf,                       /* reg,default=0x00000000 */
    H25_CP_SPARE1f,                          /* field,bit[31:28],RW,default=0x00000000, */
H25_CP_CSR20_ALLf,                       /* reg,default=0x00000000 */
    H25_CP_SPARE2f,                          /* field,bit[31:0],RW,default=0x00000000, */
H25_CP_CSR21_ALLf,                       /* reg,default=0x0EF00008 */
    H25_RV_CLK_ENf,                          /* field,bit[31],RW,default=0x0, */
    H25_RV_TIMER_CLK_ENf,                    /* field,bit[30],RW,default=0x0, */
    H25_RV_WDOG_CLK_ENf,                     /* field,bit[29],RW,default=0x0, */
    H25_RV_CLK_SOFT_RSTNf,                   /* field,bit[28],RW,default=0x0, */
    H25_RV_TIMER_CLK_SOFT_RSTNf,             /* field,bit[27],RW,default=0x1, */
    H25_RV_WDOG_CLK_SOFT_RSTNf,              /* field,bit[26],RW,default=0x1, */
    H25_TOP_FSM_SOFT_RSTNf,                  /* field,bit[25],RW,default=0x1, */
    H25_TOP_FSM_CLK_ENf,                     /* field,bit[24],RW,default=0x0, */
    H25_PHY_MCLK_ENf,                        /* field,bit[23:22],RW,default=0x3, */
    H25_PHY_SYS_CLK_ENf,                     /* field,bit[21:20],RW,default=0x3, */
    H25_CORE_CLK_DIVf,                       /* field,bit[19:19],RW,default=0x0, */
    H25_PHY_MCLK_DIVf,                       /* field,bit[18:15],RW,default=0x0, */
    H25_RV_TIMER_CLK_DIVf,                   /* field,bit[9:6],RW,default=0x0, */
    H25_MCLK_CLK_SELf,                       /* field,bit[5:4],RW,default=0x0, */
    H25_MCLK_SOURCE_SELf,                    /* field,bit[3:2],RW,default=0x2, */
    H25_CORE_CLK_SELf,                       /* field,bit[1:0],RW,default=0x0, */
H25_CP_CSR22_ALLf,                       /* reg,default=0x00000000 */
    H25_ITCM_RGN_START_ADDRf,                /* field,bit[19:0],RW,default=0x00000, */
H25_CP_CSR23_ALLf,                       /* reg,default=0x0000001F */
    H25_ITCM_RGN_END_ADDRf,                  /* field,bit[19:0],RW,default=0x0001F, */
H25_CP_CSR24_ALLf,                       /* reg,default=0x00000020 */
    H25_DTCM_RGN_START_ADDRf,                /* field,bit[19:0],RW,default=0x00020, */
H25_CP_CSR25_ALLf,                       /* reg,default=0x0000003F */
    H25_DTCM_RGN_END_ADDRf,                  /* field,bit[19:0],RW,default=0x0003F, */
H25_CP_CSR26_ALLf,                       /* reg,default=0x00010000 */
    H25_AHB_RGN_START_ADDRf,                 /* field,bit[19:0],RW,default=0x10000, */
H25_CP_CSR27_ALLf,                       /* reg,default=0x00013FFF */
    H25_AHB_RGN_END_ADDRf,                   /* field,bit[19:0],RW,default=0x13FFF, */
H25_CP_CSR28_ALLf,                       /* reg,default=0x00000000 */
    H25_POR_RST_PCf,                         /* field,bit[31:0],RW,default=0x00000000, */
H25_CP_CSR29_ALLf,                       /* reg,default=0xFFFFFFFF */
    H25_TIMER_THRf,                          /* field,bit[31:0],RW,default=0xFFFFFFFF, */
H25_CP_CSR30_ALLf,                       /* reg,default=0x00000000 */
    H25_TIMER_CNTf,                          /* field,bit[31:0],RO,default=0x00000000, */
H25_CP_CSR31_ALLf,                       /* reg,default=0x00000000 */
    H25_CORE_IRF_STACK_POINTERf,             /* field,bit[31:0],RO,default=0x00000000, */
H25_CP_CSR32_ALLf,                       /* reg,default=0x00000000 */
    H25_CORE_PCf,                            /* field,bit[31:0],RO,default=0x00000000, */
H25_CP_CSR33_ALLf,                       /* reg,default=0x407FFFFF */
    H25_CORE_WAITf,                          /* field,bit[30:30],RW,default=0x1, */
    H25_TIMER_STARTf,                        /* field,bit[29:29],RW,default=0x0, */
    H25_TIMER_STOPf,                         /* field,bit[28:28],RW,default=0x0, */
    H25_WDOG_ENAf,                           /* field,bit[27:27],RW,default=0x0, */
    H25_WDOG_LOADf,                          /* field,bit[26:26],RW,default=0x0, */
    H25_CORE_SLEEP_MODEf,                    /* field,bit[25:25],RO,default=0x0, */
    H25_CORE_DEBUG_MODEf,                    /* field,bit[24:24],RO,default=0x0, */
    H25_CODE_HARD_FAULT_MODEf,               /* field,bit[23:23],RO,default=0x0, */
    H25_WDOG_LOAD_DATAf,                     /* field,bit[22:0],RW,default=0x7FFFFF, */
H25_CP_CSR34_ALLf,                       /* reg,default=0x00002008 */
    H25_HVCC_VOLTAGE_SEL_FROMCPf,            /* field,bit[20],RW,default=0x0, */
    H25_CS1_RCD_CLK_SOURCE_SEL_FROMCPf,      /* field,bit[19],RW,default=0x0, */
    H25_CS1_RCVLDO_VREF_SOURCE_SEL_FROMCPf,  /* field,bit[18],RW,default=0x0, */
    H25_CS1_RCD_X2N_FROMCPf,                 /* field,bit[17:16],RW,default=0x0, */
    H25_CS1_RCD_X2S_FROMCPf,                 /* field,bit[15:14],RW,default=0x0, */
    H25_CS1_REFCLK_PWRDNB_FROMCPf,           /* field,bit[13],RW,default=0x1, */
    H25_CS1_REFCLK_SEL_FROMCPf,              /* field,bit[12:10],RW,default=0x0, */
    H25_CS0_RCD_CLK_SOURCE_SEL_FROMCPf,      /* field,bit[9],RW,default=0x0, */
    H25_CS0_RCVLDO_VREF_SOURCE_SEL_FROMCPf,  /* field,bit[8],RW,default=0x0, */
    H25_CS0_RCD_X2N_FROMCPf,                 /* field,bit[7:6],RW,default=0x0, */
    H25_CS0_RCD_X2S_FROMCPf,                 /* field,bit[5:4],RW,default=0x0, */
    H25_CS0_REFCLK_PWRDNB_FROMCPf,           /* field,bit[3],RW,default=0x1, */
    H25_CS0_REFCLK_SEL_FROMCPf,              /* field,bit[2:0],RW,default=0x0, */
H25_CP_CSR35_ALLf,                       /* reg,default=0x00000000 */
    H25_RX5_SPARE_IN_FROMCPf,                /* field,bit[31:30],RW,default=0x0, */
    H25_RX4_SPARE_IN_FROMCPf,                /* field,bit[29:28],RW,default=0x0, */
    H25_RX3_SPARE_IN_FROMCPf,                /* field,bit[27:26],RW,default=0x0, */
    H25_RX2_SPARE_IN_FROMCPf,                /* field,bit[25:24],RW,default=0x0, */
    H25_RX1_SPARE_IN_FROMCPf,                /* field,bit[23:22],RW,default=0x0, */
    H25_RX0_SPARE_IN_FROMCPf,                /* field,bit[21:20],RW,default=0x0, */
    H25_TX7_SPARE_IN_FROMCPf,                /* field,bit[19:18],RW,default=0x0, */
    H25_TX6_SPARE_IN_FROMCPf,                /* field,bit[17:16],RW,default=0x0, */
    H25_TX5_SPARE_IN_FROMCPf,                /* field,bit[15:14],RW,default=0x0, */
    H25_TX4_SPARE_IN_FROMCPf,                /* field,bit[13:12],RW,default=0x0, */
    H25_TX3_SPARE_IN_FROMCPf,                /* field,bit[11:10],RW,default=0x0, */
    H25_TX2_SPARE_IN_FROMCPf,                /* field,bit[9:8],RW,default=0x0, */
    H25_TX1_SPARE_IN_FROMCPf,                /* field,bit[7:6],RW,default=0x0, */
    H25_TX0_SPARE_IN_FROMCPf,                /* field,bit[5:4],RW,default=0x0, */
    H25_CS1_SPARE_IN_FROMCPf,                /* field,bit[3:2],RW,default=0x0, */
    H25_CS0_SPARE_IN_FROMCPf,                /* field,bit[1:0],RW,default=0x0, */
H25_CP_CSR36_ALLf,                       /* reg,default=0x00000000 */
    H25_RX3_SPARE_OUT_FROMCPf,               /* field,bit[31:30],RO,default=0x0, */
    H25_RX2_SPARE_OUT_FROMCPf,               /* field,bit[29:28],RO,default=0x0, */
    H25_RX1_SPARE_OUT_FROMCPf,               /* field,bit[27:26],RO,default=0x0, */
    H25_RX0_SPARE_OUT_FROMCPf,               /* field,bit[25:24],RO,default=0x0, */
    H25_TX7_SPARE_OUT_FROMCPf,               /* field,bit[23:22],RO,default=0x0, */
    H25_TX6_SPARE_OUT_FROMCPf,               /* field,bit[21:20],RO,default=0x0, */
    H25_TX5_SPARE_OUT_FROMCPf,               /* field,bit[19:18],RO,default=0x0, */
    H25_TX4_SPARE_OUT_FROMCPf,               /* field,bit[17:16],RO,default=0x0, */
    H25_TX3_SPARE_OUT_FROMCPf,               /* field,bit[15:14],RO,default=0x0, */
    H25_TX2_SPARE_OUT_FROMCPf,               /* field,bit[13:12],RO,default=0x0, */
    H25_TX1_SPARE_OUT_FROMCPf,               /* field,bit[11:10],RO,default=0x0, */
    H25_TX0_SPARE_OUT_FROMCPf,               /* field,bit[9:8],RO,default=0x0, */
    H25_CS1_SPARE_OUT_FROMCPf,               /* field,bit[7:6],RO,default=0x0, */
    H25_CS0_SPARE_OUT_FROMCPf,               /* field,bit[5:4],RO,default=0x0, */
    H25_RX7_SPARE_IN_FROMCPf,                /* field,bit[3:2],RW,default=0x0, */
    H25_RX6_SPARE_IN_FROMCPf,                /* field,bit[1:0],RW,default=0x0, */
H25_CP_CSR37_ALLf,                       /* reg,default=0x00000000 */
    H25_RX7_SPARE_OUT_FROMCPf,               /* field,bit[7:6],RO,default=0x0, */
    H25_RX6_SPARE_OUT_FROMCPf,               /* field,bit[5:4],RO,default=0x0, */
    H25_RX5_SPARE_OUT_FROMCPf,               /* field,bit[3:2],RO,default=0x0, */
    H25_RX4_SPARE_OUT_FROMCPf,               /* field,bit[1:0],RO,default=0x0, */
H25_CP_CSR38_ALLf,                       /* reg,default=0x00000000 */
    H25_CP_CS_INT_SOURCEf,                   /* field,bit[12:11],RO,default=0x0, */
    H25_CP_DDS_INT_SOURCEf,                  /* field,bit[10:7],RO,default=0x0, */
    H25_CP_SOFT_INT_SOURCEf,                 /* field,bit[6],RW,default=0x0, */
    H25_TOP_FSM_POINTER_ERROR_INT_SOURCEf,   /* field,bit[5],RWW,default=0x0, */
    H25_TOP_FSM_CMD_ERROR_INT_SOURCEf,       /* field,bit[4],RWW,default=0x0, */
    H25_TOP_FSM_WAIT_OUT_FLAG_INT_SOURCEf,   /* field,bit[3],RWW,default=0x0, */
    H25_TOP_FSM_APB_SLVERR_INT_SOURCEf,      /* field,bit[2],RWW,default=0x0, */
    H25_RV_APB_SLVERR_INT_SOURCEf,           /* field,bit[1],RWW,default=0x0, */
    H25_RV_WDOG_INT_SOURCEf,                 /* field,bit[0],RWW,default=0x0, */
H25_CP_CSR39_ALLf,                       /* reg,default=0x00001FFF */
    H25_CP_CS_INT_MASKf,                     /* field,bit[12:11],RW,default=0x3, */
    H25_CP_DDS_INT_MASKf,                    /* field,bit[10:7],RW,default=0xF, */
    H25_CP_SOFT_INT_MASKf,                   /* field,bit[6],RW,default=0x1, */
    H25_TOP_FSM_POINTER_ERROR_INT_MASKf,     /* field,bit[5],RW,default=0x1, */
    H25_TOP_FSM_CMD_ERROR_INT_MASKf,         /* field,bit[4],RW,default=0x1, */
    H25_TOP_FSM_WAIT_OUT_FLAG_INT_MASKf,     /* field,bit[3],RW,default=0x1, */
    H25_TOP_FSM_APB_SLVERR_INT_MASKf,        /* field,bit[2],RW,default=0x1, */
    H25_RV_APB_SLVERR_INT_MASKf,             /* field,bit[1],RW,default=0x1, */
    H25_RV_WDOG_INT_MASKf,                   /* field,bit[0],RW,default=0x1, */
H25_CP_CSR40_ALLf,                       /* reg,default=0x00000000 */
    H25_SDS_INTf,                            /* field,bit[13],RO,default=0x0, */
    H25_CP_CS_INTf,                          /* field,bit[12:11],RO,default=0x0, */
    H25_CP_DDS_INTf,                         /* field,bit[10:7],RO,default=0x0, */
    H25_CP_SOFT_INTf,                        /* field,bit[6],RO,default=0x0, */
    H25_TOP_FSM_POINTER_ERROR_INTf,          /* field,bit[5],RO,default=0x0, */
    H25_TOP_FSM_CMD_ERROR_INTf,              /* field,bit[4],RO,default=0x0, */
    H25_TOP_FSM_WAIT_OUT_FLAG_INTf,          /* field,bit[3],RO,default=0x0, */
    H25_TOP_FSM_APB_SLVERR_INTf,             /* field,bit[2],RO,default=0x0, */
    H25_RV_APB_SLVERR_INTf,                  /* field,bit[1],RO,default=0x0, */
    H25_RV_WDOG_INTf,                        /* field,bit[0],RO,default=0x0, */
H25_CS_CSR0_ALLf,                        /* reg,default=0x00000000 */
    H25_CS_ANA_IDf,                          /* field,bit[5:0],RO,default=0x00, */
H25_CS_CSR1_ALLf,                        /* reg,default=0x0000001F */
    H25_CS_RWREG_CLK_ONLINE_ENf,             /* field,bit[20:20],RWW,default=0x0, */
    H25_LCPLL_REFCLK_REQ_Nf,                 /* field,bit[19:19],RW,default=0x0, */
    H25_LCPLL_REFCLKD_ENf,                   /* field,bit[18:18],RW,default=0x0, */
    H25_LCPLL_REFCLKD_GATEf,                 /* field,bit[17:17],RW,default=0x0, */
    H25_LCPLL_MCLK_ENf,                      /* field,bit[16:16],RW,default=0x0, */
    H25_LCPLL_MCLK_GATEf,                    /* field,bit[15:15],RW,default=0x0, */
    H25_LCPLL_LIFECLK_ENf,                   /* field,bit[14:14],RW,default=0x0, */
    H25_LCPLL_LIFECLK_GATEf,                 /* field,bit[13:13],RW,default=0x0, */
    H25_LCPLL_SSC_CLK_ENf,                   /* field,bit[12:12],RW,default=0x0, */
    H25_LCPLL_OLT_CLK_ENf,                   /* field,bit[11:11],RW,default=0x0, */
    H25_LCPLL_AFC_CLK_ENf,                   /* field,bit[10:10],RW,default=0x0, */
    H25_LCPLL_CKV_ENf,                       /* field,bit[9:9],RW,default=0x0, */
    H25_LCPLL_CKV_GATEf,                     /* field,bit[8:8],RW,default=0x0, */
    H25_LCPLL_KCKD_HS_PRE_DIVf,              /* field,bit[7:7],RW,default=0x0, */
    H25_LCPLL_KCKD_HS_DIVf,                  /* field,bit[6:6],RW,default=0x0, */
    H25_LCPLL_KREF_DIVf,                     /* field,bit[5:4],RW,default=0x1, */
    H25_LCPLL_SOFT_RSTNf,                    /* field,bit[3:3],RW,default=0x1, */
    H25_CS_SOFT_RSTNf,                       /* field,bit[2:2],RW,default=0x1, */
    H25_CS_LLD_SOFT_RSTNf,                   /* field,bit[1:1],RW,default=0x1, */
    H25_CS_CALIB_SOFT_RSTNf,                 /* field,bit[0:0],RW,default=0x1, */
H25_CS_CSR2_ALLf,                        /* reg,default=0x0001069E */
    H25_CS_ADC_CLK_ENf,                      /* field,bit[16:16],RW,default=0x1, */
    H25_CS_LLD_CLK_SELf,                     /* field,bit[15:15],RW,default=0x0, */
    H25_CS_LLD_CLK_ENf,                      /* field,bit[14:14],RW,default=0x0, */
    H25_CS_BOOSTOSC_DIVOUT_CLK_ENf,          /* field,bit[13:13],RW,default=0x0, */
    H25_CS_BOOSTOSC_DIVOUT_CLK_GATEf,        /* field,bit[12:12],RW,default=0x0, */
    H25_CS_BOOSTOSC_CAL_AFC_SELf,            /* field,bit[11:11],RW,default=0x0, */
    H25_CS_BOOSTOSC_CAL_AFC_DIVf,            /* field,bit[10:9],RW,default=0x3, */
    H25_CS_LIFE_CLK_DIVf,                    /* field,bit[8:8],RW,default=0x0, */
    H25_CS_ADC_CLK_DIV_RATIOf,               /* field,bit[7:1],RW,default=0x4F, */
    H25_CS_CALIB_CLK_ENf,                    /* field,bit[0:0],RW,default=0x0, */
H25_CS_CSR3_ALLf,                        /* reg,default=0x0002C000 */
    H25_LCPLL_ADPLL_LOCK_FLAGf,              /* field,bit[20:20],RO,default=0x0, */
    H25_LCPLL_ADPLL_ENf,                     /* field,bit[19:19],RW,default=0x0, */
    H25_LCPLL_FAST_LOCK_MODEf,               /* field,bit[18:18],RW,default=0x0, */
    H25_LCPLL_PHS_ERR_FLAG_GEN_MODEf,        /* field,bit[17:17],RW,default=0x1, */
    H25_LCPLL_UNLOCK2INIT_FLAG_GEN_SRCf,     /* field,bit[16:16],RW,default=0x0, */
    H25_LCPLL_PACQ_ENf,                      /* field,bit[15:15],RW,default=0x1, */
    H25_LCPLL_SSC4KCAL_ENf,                  /* field,bit[14:14],RW,default=0x1, */
    H25_LCPLL_ACQ2INIT_ENf,                  /* field,bit[13:13],RW,default=0x0, */
    H25_LCPLL_UNLOCK2ACQ_ENf,                /* field,bit[12:12],RW,default=0x0, */
    H25_LCPLL_UNLOCK2INIT_ENf,               /* field,bit[11:11],RW,default=0x0, */
    H25_LCPLL_LOCK2UNLOCK_CNT_ENf,           /* field,bit[10:10],RW,default=0x0, */
    H25_LCPLL_UNLOCK2INIT_CNT_ENf,           /* field,bit[9:9],RW,default=0x0, */
    H25_LCPLL_UNLOCK2ACQ_CNT_ENf,            /* field,bit[8:8],RW,default=0x0, */
    H25_LCPLL_ACQ2INIT_CNT_ENf,              /* field,bit[7:7],RW,default=0x0, */
    H25_LCPLL_LOCK2UNLOCK_CNT_CLRf,          /* field,bit[6:6],RW,default=0x0, */
    H25_LCPLL_UNLOCK2INIT_CNT_CLRf,          /* field,bit[5:5],RW,default=0x0, */
    H25_LCPLL_UNLOCK2ACQ_CNT_CLRf,           /* field,bit[4:4],RW,default=0x0, */
    H25_LCPLL_ACQ2INIT_CNT_CLRf,             /* field,bit[3:3],RW,default=0x0, */
    H25_LCPLL_ADPLL_LOCK_SOURCE_SELf,        /* field,bit[2:2],RW,default=0x0, */
    H25_LCPLL_ADPLL_RO_REFRESHf,             /* field,bit[0:0],RW,default=0x0, */
H25_CS_CSR4_ALLf,                        /* reg,default=0x0FF10204 */
    H25_LCPLL_LOCK_PHE_THf,                  /* field,bit[27:20],RW,default=0xFF, */
    H25_LCPLL_PACQ_CNT_THf,                  /* field,bit[19:13],RW,default=0x08, */
    H25_LCPLL_KCAL_CNT_THf,                  /* field,bit[12:6],RW,default=0x08, */
    H25_LCPLL_ACQ_LOCK_CNT_THf,              /* field,bit[5:0],RW,default=0x04, */
H25_CS_CSR5_ALLf,                        /* reg,default=0x00000000 */
    H25_LCPLL_LOCK2UNLOCK_CNTf,              /* field,bit[31:27],RO,default=0x00, */
    H25_LCPLL_UNLOCK2INIT_CNTf,              /* field,bit[26:22],RO,default=0x00, */
    H25_LCPLL_UNLOCK2ACQ_CNTf,               /* field,bit[21:17],RO,default=0x00, */
    H25_LCPLL_ACQ2INIT_CNTf,                 /* field,bit[16:12],RO,default=0x00, */
    H25_LCPLL_CURR_STATEf,                   /* field,bit[11:8],RO,default=0x0, */
    H25_LCPLL_UNLOCK_FLAGf,                  /* field,bit[7:7],RO,default=0x0, */
    H25_LCPLL_UNLOCK2INIT_FLAGf,             /* field,bit[6:6],RO,default=0x0, */
    H25_LCPLL_START_LOCKf,                   /* field,bit[5:5],RO,default=0x0, */
    H25_LCPLL_ACQ_LOCKf,                     /* field,bit[4:4],RO,default=0x0, */
    H25_LCPLL_SSC_GEN_STATEf,                /* field,bit[3:3],RO,default=0x0, */
    H25_LCPLL_AFC_FAILf,                     /* field,bit[2:2],RO,default=0x0, */
    H25_LCPLL_AFC_DONEf,                     /* field,bit[1:1],RO,default=0x0, */
    H25_LCPLL_ADPLL_FSM_LOCK_FLAGf,          /* field,bit[0:0],RO,default=0x0, */
H25_CS_CSR6_ALLf,                        /* reg,default=0x0003FA80 */
    H25_LCPLL_DTC_TEST_MODEf,                /* field,bit[26:26],RW,default=0x0, */
    H25_LCPLL_DTC_TEST_CODEf,                /* field,bit[25:18],RW,default=0x00, */
    H25_LCPLL_KDTC_UPDATE_SRC_FINEf,         /* field,bit[17:17],RW,default=0x1, */
    H25_LCPLL_KDTC_UPDATE_SRC_KCALf,         /* field,bit[16:16],RW,default=0x1, */
    H25_LCPLL_KDTC_UPDATE_MU_KCALf,          /* field,bit[15:8],RW,default=0xFA, */
    H25_LCPLL_KDTC_UPDATE_MU_FINEf,          /* field,bit[7:0],RW,default=0x80, */
H25_CS_CSR7_ALLf,                        /* reg,default=0x01C00410 */
    H25_LCPLL_TDEV_COMPENSATE_ENf,           /* field,bit[24:24],RW,default=0x1, */
    H25_LCPLL_TDEV_COMPENSATE_K_UPDATE_SRCf, /* field,bit[23:23],RW,default=0x1, */
    H25_LCPLL_TDEV_COMPENSATE_K_UPDATE_MU_COARSEf, /* field,bit[22:15],RW,default=0x80, */
    H25_LCPLL_TDEV_COMPENSATE_K_UPDATE_MU_FINEf, /* field,bit[14:7],RW,default=0x08, */
    H25_LCPLL_TDEV_COMPENSATE_K_UPDATE_COARSE_CNT_THf, /* field,bit[6:0],RW,default=0x10, */
H25_CS_CSR8_ALLf,                        /* reg,default=0x00C00410 */
    H25_LCPLL_VCOK_LMS_ENf,                  /* field,bit[23:23],RW,default=0x1, */
    H25_LCPLL_VCO_K_UPDATE_MU_COARSEf,       /* field,bit[22:15],RW,default=0x80, */
    H25_LCPLL_VCO_K_UPDATE_MU_FINEf,         /* field,bit[14:7],RW,default=0x08, */
    H25_LCPLL_VCO_K_UPDATE_COARSE_CNT_THf,   /* field,bit[6:0],RW,default=0x10, */
H25_CS_CSR9_ALLf,                        /* reg,default=0x00000000 */
    H25_LCPLL_DTC_K_UPDATE_ENf,              /* field,bit[19:19],RO,default=0x0, */
    H25_LCPLL_DTC_DECODER_ENf,               /* field,bit[18:18],RO,default=0x0, */
    H25_LCPLL_TDEV_COMPENSATE_K_UPDATE_ENf,  /* field,bit[17:17],RO,default=0x0, */
    H25_LCPLL_VCO_K_UPDATE_ENf,              /* field,bit[16:16],RO,default=0x0, */
    H25_LCPLL_TDEV_COMPENSATEf,              /* field,bit[14:0],RO,default=0x0000, */
H25_CS_CSR10_ALLf,                       /* reg,default=0x00000000 */
    H25_LCPLL_TDEV_COMPENSATE_K_2PFDf,       /* field,bit[27:16],RO,default=0x000, */
    H25_LCPLL_DTC_K_2DECODERf,               /* field,bit[15:0],RO,default=0x0000, */
H25_CS_CSR11_ALLf,                       /* reg,default=0x00000000 */
    H25_LCPLL_DTC_CODE_INTf,                 /* field,bit[17:10],RO,default=0x00, */
    H25_LCPLL_DTC_CODE_Ff,                   /* field,bit[9:0],RO,default=0x000, */
H25_CS_CSR12_ALLf,                       /* reg,default=0x00000000 */
    H25_LCPLL_TDC_Kf,                        /* field,bit[25:10],RO,default=0x0000, */
    H25_LCPLL_VCO_Kf,                        /* field,bit[9:0],RO,default=0x000, */
H25_CS_CSR13_ALLf,                       /* reg,default=0x001F43E8 */
    H25_LCPLL_KTDCf,                         /* field,bit[21:11],RW,default=0x3E8, */
    H25_LCPLL_KTDC_SSCf,                     /* field,bit[10:0],RW,default=0x3E8, */
H25_CS_CSR14_ALLf,                       /* reg,default=0x0FF0F081 */
    H25_LCPLL_LARGE_TDEV_THf,                /* field,bit[27:20],RW,default=0xFF, */
    H25_LCPLL_LARGE_FERR_THf,                /* field,bit[19:14],RW,default=0x03, */
    H25_LCPLL_PHE_OVERBOUND_CNT_ENf,         /* field,bit[13:13],RW,default=0x1, */
    H25_LCPLL_PHE_UNDERBOUND_CNT_ENf,        /* field,bit[12:12],RW,default=0x1, */
    H25_LCPLL_PHE_OVERBOUND_CNT_CLRf,        /* field,bit[11:11],RW,default=0x0, */
    H25_LCPLL_PHE_UNDERBOUND_CNT_CLRf,       /* field,bit[10:10],RW,default=0x0, */
    H25_LCPLL_PHE_OVERBOUND_THf,             /* field,bit[9:5],RW,default=0x04, */
    H25_LCPLL_PHE_UNDERBOUND_THf,            /* field,bit[4:0],RW,default=0x01, */
H25_CS_CSR15_ALLf,                       /* reg,default=0x00000000 */
    H25_LCPLL_KEEP_LOOP_INITf,               /* field,bit[29:29],RO,default=0x0, */
    H25_LCPLL_PHE_OVERBOUNDf,                /* field,bit[28:28],RO,default=0x0, */
    H25_LCPLL_PHE_UNDERBOUNDf,               /* field,bit[27:27],RO,default=0x0, */
    H25_LCPLL_LARGE_TDEVf,                   /* field,bit[26:26],RO,default=0x0, */
    H25_LCPLL_LARGE_FERRf,                   /* field,bit[25:25],RO,default=0x0, */
    H25_LCPLL_PFD_TDEV_OUT_DISABLEf,         /* field,bit[24:24],RO,default=0x0, */
    H25_LCPLL_TDEV_If,                       /* field,bit[23:16],RO,default=0x00, */
    H25_LCPLL_TDEV_Ff,                       /* field,bit[15:0],RO,default=0x0000, */
H25_CS_CSR16_ALLf,                       /* reg,default=0x31000000 */
    H25_LCPLL_PHE_OFSTf,                     /* field,bit[30:24],RW,default=0x31, */
    H25_LCPLL_REG_FDWf,                      /* field,bit[23:16],RO,default=0x00, */
    H25_LCPLL_REG_PHEf,                      /* field,bit[15:10],RO,default=0x00, */
    H25_LCPLL_PHE_OVERBOUND_CNTf,            /* field,bit[9:5],RO,default=0x00, */
    H25_LCPLL_PHE_UNDERBOUND_CNTf,           /* field,bit[4:0],RO,default=0x00, */
H25_CS_CSR17_ALLf,                       /* reg,default=0x000C186A */
    H25_LCPLL_MASH_DITHER_BYPASSf,           /* field,bit[29:29],RW,default=0x0, */
    H25_LCPLL_TMODEf,                        /* field,bit[28:26],RW,default=0x0, */
    H25_LCPLL_ABANK_STEP_SIZEf,              /* field,bit[25:24],RW,default=0x0, */
    H25_LCPLL_KP_FINEf,                      /* field,bit[23:16],RW,default=0x0C, */
    H25_LCPLL_KP_FINE_SSCf,                  /* field,bit[15:8],RW,default=0x18, */
    H25_LCPLL_KI_FINE_SSCf,                  /* field,bit[7:4],RW,default=0x6, */
    H25_LCPLL_KI_FINEf,                      /* field,bit[3:0],RW,default=0xA, */
H25_CS_CSR18_ALLf,                       /* reg,default=0x000004B2 */
    H25_LCPLL_KP_COARSEf,                    /* field,bit[11:4],RW,default=0x4B, */
    H25_LCPLL_KI_COARSEf,                    /* field,bit[3:0],RW,default=0x2, */
H25_CS_CSR19_ALLf,                       /* reg,default=0x00000000 */
    H25_LCPLL_PBANK_CODEf,                   /* field,bit[24:18],RO,default=0x00, */
    H25_LCPLL_ABANK_CODEf,                   /* field,bit[17:9],RO,default=0x000, */
    H25_LCPLL_TCAL_ABANK_CODEf,              /* field,bit[8:0],RO,default=0x000, */
H25_CS_CSR20_ALLf,                       /* reg,default=0x003C0402 */
    H25_LCPLL_TMODE_LPF_INT_CODE_0f,         /* field,bit[26:18],RW,default=0x00F, */
    H25_LCPLL_TMODE_LPF_FRAC_CODE_0f,        /* field,bit[17:9],RW,default=0x002, */
    H25_LCPLL_TMODE_RC_CODE_0f,              /* field,bit[8:0],RW,default=0x002, */
H25_CS_CSR21_ALLf,                       /* reg,default=0x00081E02 */
    H25_LCPLL_TMODE_LPF_INT_CODE_1f,         /* field,bit[26:18],RW,default=0x002, */
    H25_LCPLL_TMODE_LPF_FRAC_CODE_1f,        /* field,bit[17:9],RW,default=0x00F, */
    H25_LCPLL_TMODE_RC_CODE_1f,              /* field,bit[8:0],RW,default=0x002, */
H25_CS_CSR22_ALLf,                       /* reg,default=0x00004034 */
    H25_LCPLL_TSEN_BYPASSf,                  /* field,bit[17:17],RW,default=0x0, */
    H25_LCPLL_TSEN_PARA_Kf,                  /* field,bit[16:10],RW,default=0x10, */
    H25_LCPLL_TSEN_PARA_Bf,                  /* field,bit[9:0],RW,default=0x034, */
H25_CS_CSR23_ALLf,                       /* reg,default=0x0000AA74 */
    H25_LCPLL_TSEN_PARA_OFFSETf,             /* field,bit[18:10],RW,default=0x02A, */
    H25_LCPLL_TSEN_TEMP_INf,                 /* field,bit[9:0],RW,default=0x274, */
H25_CS_CSR24_ALLf,                       /* reg,default=0x00140BF8 */
    H25_LCPLL_AFC_CNT_MODEf,                 /* field,bit[21:20],RW,default=0x1, */
    H25_LCPLL_AFC_DIFF_THf,                  /* field,bit[19:17],RW,default=0x2, */
    H25_LCPLL_AFC_WAIT_TIMEf,                /* field,bit[16:10],RW,default=0x02, */
    H25_LCPLL_MAX_PBANK_CODEf,               /* field,bit[9:3],RW,default=0x7F, */
    H25_LCPLL_OBSV_PBANK_SELf,               /* field,bit[2:0],RW,default=0x0, */
H25_CS_CSR25_ALLf,                       /* reg,default=0x00000000 */
    H25_LCPLL_OBSV_PBANKf,                   /* field,bit[18:12],RO,default=0x00, */
    H25_LCPLL_OBSV_PBANK_TRANSITION_CNTf,    /* field,bit[11:8],RO,default=0x0, */
    H25_LCPLL_OBSV_DIFF_ABS_FIRST_S1f,       /* field,bit[7:4],RO,default=0x0, */
    H25_LCPLL_OBSV_DIFF_ABS_FIRST_S2f,       /* field,bit[3:0],RO,default=0x0, */
H25_CS_CSR26_ALLf,                       /* reg,default=0x84800000 */
    H25_LCPLL_DTC_BYPASSf,                   /* field,bit[31:31],RW,default=0x1, */
    H25_LCPLL_SSC_ENf,                       /* field,bit[30:30],RW,default=0x0, */
    H25_LCPLL_SSC_STARTf,                    /* field,bit[29:29],RW,default=0x0, */
    H25_LCPLL_SSC_START_SOURCE_SELf,         /* field,bit[28:28],RW,default=0x0, */
    H25_LCPLL_SSC_MODEf,                     /* field,bit[27:26],RW,default=0x1, */
    H25_LCPLL_SSC_DYNAMIC_SHUTOFF_MODEf,     /* field,bit[25:24],RW,default=0x0, */
    H25_LCPLL_SSC_PPM_OFST_GEN_STEPSIZE_CFGf, /* field,bit[23:22],RW,default=0x2, */
    H25_LCPLL_SSC_PPM_OFST_CFGf,             /* field,bit[21:12],RW,default=0x000, */
    H25_LCPLL_SSC_QRT_PERD_NCYCLE_CFGf,      /* field,bit[11:0],RW,default=0x000, */
H25_CS_CSR27_ALLf,                       /* reg,default=0x00000000 */
    H25_LCPLL_SSC_EN_PIN_STf,                /* field,bit[24:24],RO,default=0x0, */
    H25_LCPLL_SSC_STEP_SIZE_CFGf,            /* field,bit[23:0],RW,default=0x000000, */
H25_CS_CSR28_ALLf,                       /* reg,default=0x00000000 */
    H25_LCPLL_FCW_CFGf,                      /* field,bit[31:0],RW,default=0x00000000, */
H25_CS_CSR29_ALLf,                       /* reg,default=0x00000000 */
    H25_LCPLL_FCW_RECIPROCAL_CFGf,           /* field,bit[24:11],RW,default=0x0000, */
    H25_LCPLL_KA_SELf,                       /* field,bit[8:7],RW,default=0x0, */
    H25_LCPLL_KA_DIV1P5_DCD_THMf,            /* field,bit[2:0],RW,default=0x0, */
H25_CS_CSR30_ALLf,                       /* reg,default=0x00008040 */
    H25_LCPLL_ABANK_CODE_CFGf,               /* field,bit[15:7],RWW,default=0x100, */
    H25_LCPLL_PBANK_CODE_CFGf,               /* field,bit[6:0],RWW,default=0x40, */
H25_CS_CSR31_ALLf,                       /* reg,default=0x0177012C */
    H25_LCPLL_DTC_K2DECODER_CFGf,            /* field,bit[27:12],RWW,default=0x1770, */
    H25_LCPLL_TDEV_COMPENSATE_K_CFGf,        /* field,bit[11:0],RWW,default=0x12C, */
H25_CS_CSR32_ALLf,                       /* reg,default=0x00008200 */
    H25_CS_LLD_LCK_THRESHOLDf,               /* field,bit[18:13],RW,default=0x04, */
    H25_CS_LLD_WAIT_THRESHOLDf,              /* field,bit[12:3],RW,default=0x040, */
    H25_CS_LLD_STARTf,                       /* field,bit[2:2],RW,default=0x0, */
    H25_CS_LLD_ONCEf,                        /* field,bit[1:1],RW,default=0x0, */
    H25_CS_LLD_CLRf,                         /* field,bit[0:0],RW,default=0x0, */
H25_CS_CSR33_ALLf,                       /* reg,default=0x03E81388 */
    H25_CS_LLD_REF_CNT_LVf,                  /* field,bit[31:16],RW,default=0x03E8, */
    H25_CS_LLD_FB_CNT_LVf,                   /* field,bit[15:0],RW,default=0x1388, */
H25_CS_CSR34_ALLf,                       /* reg,default=0x00200002 */
    H25_CS_LLD_HISTORY_CLRf,                 /* field,bit[22:22],RW,default=0x0, */
    H25_CS_LLD_HISTORY_STATUSf,              /* field,bit[21:21],RO,default=0x1, */
    H25_CS_LLD_FB_FREQf,                     /* field,bit[20:5],RO,default=0x0000, */
    H25_CS_LLD_FD_STATEf,                    /* field,bit[4:3],RO,default=0x0, */
    H25_CS_LLD_CMP_STATUSf,                  /* field,bit[2:2],RO,default=0x0, */
    H25_CS_LLD_LCK_STATUSf,                  /* field,bit[1:1],RO,default=0x1, */
    H25_CS_LLD_DONEf,                        /* field,bit[0:0],RO,default=0x0, */
H25_CS_CSR35_ALLf,                       /* reg,default=0x00000000 */
    H25_CS_LLD_DIFF_FREQf,                   /* field,bit[31:16],RO,default=0x0000, */
    H25_CS_LLD_REF_FREQf,                    /* field,bit[15:0],RO,default=0x0000, */
H25_CS_CSR36_ALLf,                       /* reg,default=0x00000000 */
H25_CS_CSR37_ALLf,                       /* reg,default=0x0F000000 */
    H25_CS_BOOSTOSC_FCWf,                    /* field,bit[31:0],RW,default=0x0F000000, */
H25_CS_CSR38_ALLf,                       /* reg,default=0x000A04F8 */
    H25_CS_BOOSTOSC_AFC_WORK_ENf,            /* field,bit[21:21],RW,default=0x0, */
    H25_CS_BOOSTOSC_AFC_CNT_MODEf,           /* field,bit[20:19],RW,default=0x1, */
    H25_CS_BOOSTOSC_AFC_DIFF_THf,            /* field,bit[18:16],RW,default=0x2, */
    H25_CS_BOOSTOSC_AFC_WAIT_TIMEf,          /* field,bit[15:9],RW,default=0x02, */
    H25_CS_BOOSTOSC_MAX_IDAC_CALf,           /* field,bit[8:3],RW,default=0x1F, */
    H25_CS_BOOSTOSC_OBSV_IDAC_CAL_SELf,      /* field,bit[2:0],RW,default=0x0, */
H25_CS_CSR39_ALLf,                       /* reg,default=0x00400000 */
    H25_CS_BOOSTOSC_IDAC_CAL_SELf,           /* field,bit[25:25],RW,default=0x0, */
    H25_CS_BOOSTOSC_INIT_IDAC_CALf,          /* field,bit[24:19],RW,default=0x08, */
    H25_CS_BOOSTOSC_AFC_DONEf,               /* field,bit[18:18],RO,default=0x0, */
    H25_CS_BOOSTOSC_OBSV_IDAC_CALf,          /* field,bit[17:12],RO,default=0x00, */
    H25_CS_BOOSTOSC_OBSV_IDAC_CAL_TRANSITION_CNTf, /* field,bit[11:8],RO,default=0x0, */
    H25_CS_BOOSTOSC_OBSV_DIFF_ABS_FIRST_S1f, /* field,bit[7:4],RO,default=0x0, */
    H25_CS_BOOSTOSC_OBSV_DIFF_ABS_FIRST_S2f, /* field,bit[3:0],RO,default=0x0, */
H25_CS_CSR40_ALLf,                       /* reg,default=0x04207F00 */
    H25_CS_CALIB_TRIGGER_SELf,               /* field,bit[31:30],RW,default=0x0, */
    H25_CS_GCALIB_CODE_FORMATf,              /* field,bit[29:29],RW,default=0x0, */
    H25_CS_GCALIB_DIRECTIONf,                /* field,bit[28:28],RW,default=0x0, */
    H25_CS_GCALIB_TRANS_MAXf,                /* field,bit[27:24],RW,default=0x4, */
    H25_CS_GCALIB_INIT_CTRL_CODEf,           /* field,bit[23:16],RWW,default=0x20, */
    H25_CS_GCALIB_CTRL_CODE_MAXf,            /* field,bit[15:8],RW,default=0x7F, */
    H25_CS_GCALIB_CTRL_CODE_MINf,            /* field,bit[7:0],RW,default=0x00, */
H25_CS_CSR41_ALLf,                       /* reg,default=0x00000000 */
    H25_CS_GCALIB_CLRf,                      /* field,bit[23:23],RW,default=0x0, */
    H25_CS_GCALIB_TRANS_CNTf,                /* field,bit[22:19],RO,default=0x0, */
    H25_CS_GCALIB_DONEf,                     /* field,bit[18:18],RO,default=0x0, */
    H25_CS_CALIB_STARTf,                     /* field,bit[17:17],RWW,default=0x0, */
    H25_CS_CTRL_CODE_GET_TYPEf,              /* field,bit[15:13],RW,default=0x0, */
    H25_CS_DECIMATION_READYf,                /* field,bit[12:12],RO,default=0x0, */
    H25_CS_DECIMATION_DATAf,                 /* field,bit[11:0],RO,default=0x000, */
H25_CS_CSR42_ALLf,                       /* reg,default=0x00000200 */
    H25_CS_ADC_COMPARE_STATUSf,              /* field,bit[21:21],RO,default=0x0, */
    H25_CS_ADC_COMPSTATUS_DEADBAND_Pf,       /* field,bit[20:20],RO,default=0x0, */
    H25_CS_ADC_COMPSTATUS_DEADBAND_Mf,       /* field,bit[19:19],RO,default=0x0, */
    H25_CS_ADC_CONVERSION_MODEf,             /* field,bit[18:18],RW,default=0x0, */
    H25_CS_ADC_DEADBAND_SELf,                /* field,bit[17:16],RW,default=0x0, */
    H25_CS_ADC_FILTER_ORDERf,                /* field,bit[15:15],RW,default=0x0, */
    H25_CS_DECIMATION_FACTOR_SELf,           /* field,bit[14:13],RW,default=0x0, */
    H25_CS_ADC_REFERENCE_VALUEf,             /* field,bit[12:1],RW,default=0x100, */
    H25_CS_ADC_START_MEASUREMENTf,           /* field,bit[0:0],RWW,default=0x0, */
H25_CS_CSR43_ALLf,                       /* reg,default=0x00640000 */
    H25_CS_TIMER_EXPf,                       /* field,bit[30:30],RW,default=0x0, */
    H25_CS_TIMER_BASEf,                      /* field,bit[29:16],RW,default=0x0064, */
    H25_CS_TIMER_STARTf,                     /* field,bit[1:1],RWW,default=0x0, */
    H25_CS_TIMER_CLRf,                       /* field,bit[0:0],RW,default=0x0, */
H25_CS_CSR44_ALLf,                       /* reg,default=0x00000050 */
    H25_CS_COMPARE_OUTf,                     /* field,bit[17:17],RO,default=0x0, */
    H25_CS_RD_REFRESHf,                      /* field,bit[16:16],RW,default=0x0, */
    H25_CS_ADC_TIMER_CLRf,                   /* field,bit[15:15],RW,default=0x0, */
    H25_CS_ADC_TIMER_EXPf,                   /* field,bit[14:14],RW,default=0x0, */
    H25_CS_ADC_TIMER_BASEf,                  /* field,bit[13:0],RW,default=0x0050, */
H25_CS_CSR45_ALLf,                       /* reg,default=0x00000000 */
H25_CS_CSR46_ALLf,                       /* reg,default=0x00000000 */
H25_CS_CSR47_ALLf,                       /* reg,default=0x00000000 */
    H25_LCPLL_LOCK2UNLOCK_INTf,              /* field,bit[4:4],RO,default=0x0, */
    H25_LCPLL_AFC_FAIL_INTf,                 /* field,bit[3:3],RO,default=0x0, */
    H25_CS_CALIB_GCAL_INTf,                  /* field,bit[2:2],RO,default=0x0, */
    H25_CS_BOOSTOSC_AFC_FAIL_INTf,           /* field,bit[1:1],RO,default=0x0, */
    H25_CS_SOFT_INTf,                        /* field,bit[0:0],RO,default=0x0, */
H25_CS_CSR48_ALLf,                       /* reg,default=0x00000000 */
    H25_LCPLL_LOCK2UNLOCK_INT_SOURCEf,       /* field,bit[4:4],RWW,default=0x0, */
    H25_LCPLL_AFC_FAIL_INT_SOURCEf,          /* field,bit[3:3],RWW,default=0x0, */
    H25_CS_CALIB_GCAL_INT_SOURCEf,           /* field,bit[2:2],RWW,default=0x0, */
    H25_CS_BOOSTOSC_AFC_FAIL_INT_SOURCEf,    /* field,bit[1:1],RWW,default=0x0, */
    H25_CS_SOFT_INT_SOURCEf,                 /* field,bit[0:0],RW,default=0x0, */
H25_CS_CSR49_ALLf,                       /* reg,default=0x0000001F */
    H25_CS_DTB_OUT_SELf,                     /* field,bit[8:5],RW,default=0x0, */
    H25_LCPLL_LOCK2UNLOCK_INT_MASKf,         /* field,bit[4:4],RW,default=0x1, */
    H25_LCPLL_AFC_FAIL_INT_MASKf,            /* field,bit[3:3],RW,default=0x1, */
    H25_CS_CALIB_GCAL_INT_MASKf,             /* field,bit[2:2],RW,default=0x1, */
    H25_CS_BOOSTOSC_AFC_FAIL_INT_MASKf,      /* field,bit[1:1],RW,default=0x1, */
    H25_CS_SOFT_INT_MASKf,                   /* field,bit[0:0],RW,default=0x1, */
H25_CS_CSR50_ALLf,                       /* reg,default=0x00000000 */
    H25_CS_SPARE_OUTf,                       /* field,bit[3:2],RW,default=0x0, */
    H25_CS_SPARE_INf,                        /* field,bit[1:0],RO,default=0x0, */
H25_CS_CSR51_ALLf,                       /* reg,default=0x00000000 */
    H25_CS_DIG_SPARE0f,                      /* field,bit[31:0],RW,default=0x00000000, */
H25_CS_CSR52_ALLf,                       /* reg,default=0x00000000 */
    H25_CS_DIG_SPARE1f,                      /* field,bit[31:0],RW,default=0x00000000, */
H25_CS_CSR53_ALLf,                       /* reg,default=0x00000000 */
H25_CS_CSR54_ALLf,                       /* reg,default=0x00001000 */
    H25_CS_VBG_PWRDNBf,                      /* field,bit[23:23],RW,default=0x0, */
    H25_CS_BIASMST_TEST_ENf,                 /* field,bit[22:22],RW,default=0x0, */
    H25_CS_RCVLDO_BLEED_ENf,                 /* field,bit[21:21],RW,default=0x0, */
    H25_CS_BIASMST_ICC_PWRDNBf,              /* field,bit[20:20],RW,default=0x0, */
    H25_CS_BIASMST_ICV_PWRDNBf,              /* field,bit[19:19],RW,default=0x0, */
    H25_CS_BOOSTOSC_CAL_ENf,                 /* field,bit[18:18],RW,default=0x0, */
    H25_CS_BOOSTOSC_PWRDNBf,                 /* field,bit[17:17],RW,default=0x0, */
    H25_CS_BOOSTOSC_RPLL_PWRDNBf,            /* field,bit[16:16],RW,default=0x0, */
    H25_CS_BOOSTOSC_LCPLL_PWRDNBf,           /* field,bit[15:15],RW,default=0x0, */
    H25_CS_BOOSTOSC_CLKNORTH_PWRDNBf,        /* field,bit[14:14],RW,default=0x0, */
    H25_CS_BOOSTOSC_CLKSOUTH_PWRDNBf,        /* field,bit[13:13],RW,default=0x0, */
    H25_CS_HSCLK_SUPPLY_SELf,                /* field,bit[12:12],RW,default=0x1, */
    H25_CS_HSCLK_NORTH_PWRDNBf,              /* field,bit[11:11],RW,default=0x0, */
    H25_CS_HSCLK_SOUTH_PWRDNBf,              /* field,bit[10:10],RW,default=0x0, */
    H25_CS_HSCLKLDO_PGATE_PWRDNBf,           /* field,bit[9:9],RW,default=0x0, */
    H25_CS_HSCLK_STG1_PWRDNBf,               /* field,bit[8:8],RW,default=0x0, */
    H25_CS_HSCLK_STG2_PWRDNBf,               /* field,bit[7:7],RW,default=0x0, */
    H25_CS_HSCLK_STG3_PWRDNBf,               /* field,bit[6:6],RW,default=0x0, */
    H25_CS_SPINECLK_HSCLK_SOUTH_DRVSELf,     /* field,bit[5:3],RW,default=0x0, */
    H25_CS_SPINECLK_HSCLK_NORTH_DRVSELf,     /* field,bit[2:0],RW,default=0x0, */
H25_CS_CSR55_ALLf,                       /* reg,default=0x0A800002 */
    H25_LCPLL_KM_SELf,                       /* field,bit[28:25],RW,default=0x5, */
    H25_LCPLL_KS_SELf,                       /* field,bit[24:23],RW,default=0x1, */
    H25_LCPLL_LDOBST_BLEED_ENf,              /* field,bit[22:22],RW,default=0x0, */
    H25_LCPLL_LDOBST_PREOPAMP_PWRDNBf,       /* field,bit[21:21],RW,default=0x0, */
    H25_LCPLL_CPUMP_PWRDNBf,                 /* field,bit[20:20],RW,default=0x0, */
    H25_LCPLL_DCOLDO_VREF_PWRDNBf,           /* field,bit[18:18],RW,default=0x0, */
    H25_LCPLL_DTCLDO_VREF_PWRDNBf,           /* field,bit[17:17],RW,default=0x0, */
    H25_LCPLL_PFDLDO_VREF_PWRDNBf,           /* field,bit[16:16],RW,default=0x0, */
    H25_CS_HSCLKLDO_VREF_PWRDNBf,            /* field,bit[15:15],RW,default=0x0, */
    H25_LCPLL_DTCLDO_BLEED_ENf,              /* field,bit[14:14],RW,default=0x0, */
    H25_LCPLL_PFDLDO_BLEED_ENf,              /* field,bit[13:13],RW,default=0x0, */
    H25_LCPLL_DCOLDO_BLEED_ENf,              /* field,bit[12:12],RW,default=0x0, */
    H25_CS_HSCLKLDO_BLEED_ENf,               /* field,bit[11:11],RW,default=0x0, */
    H25_LCPLL_DCOLDO_PGATE_PWRDNBf,          /* field,bit[10:10],RW,default=0x0, */
    H25_LCPLL_DTCLDO_PGATE_PWRDNBf,          /* field,bit[9:9],RW,default=0x0, */
    H25_LCPLL_PFDLDO_PGATE_PWRDNBf,          /* field,bit[8:8],RW,default=0x0, */
    H25_LCPLL_DCOLDO_PWRDNBf,                /* field,bit[7:7],RW,default=0x0, */
    H25_LCPLL_DTCLDO_PWRDNBf,                /* field,bit[6:6],RW,default=0x0, */
    H25_LCPLL_PFDLDO_PWRDNBf,                /* field,bit[5:5],RW,default=0x0, */
    H25_CS_HSCLKLDO_PWRDNBf,                 /* field,bit[4:4],RW,default=0x0, */
    H25_LCPLL_KA_PWRDNBf,                    /* field,bit[3:3],RW,default=0x0, */
    H25_LCPLL_KF_SELf,                       /* field,bit[2:1],RW,default=0x1, */
    H25_LCPLL_KM_PWRDNBf,                    /* field,bit[0:0],RW,default=0x0, */
H25_CS_CSR56_ALLf,                       /* reg,default=0x00000000 */
H25_CS_CSR57_ALLf,                       /* reg,default=0x06306000 */
    H25_CS_VBG_STARTUP_BYPASSf,              /* field,bit[28:28],RW,default=0x0, */
    H25_CS_VBG_FORCE_STARTUPf,               /* field,bit[27:27],RW,default=0x0, */
    H25_CS_VBG_CHOP_ENf,                     /* field,bit[26:26],RW,default=0x1, */
    H25_CS_VBG_DEM_ENf,                      /* field,bit[25:25],RW,default=0x1, */
    H25_CS_VBG_RSTf,                         /* field,bit[24:24],RW,default=0x0, */
    H25_CS_VBG_BYPASSf,                      /* field,bit[23:23],RW,default=0x0, */
    H25_CS_VBG_LEVEL_SELf,                   /* field,bit[22:20],RW,default=0x3, */
    H25_CS_VBG_CLKFREQ_SELf,                 /* field,bit[19:18],RW,default=0x0, */
    H25_CS_VBG_DEMCLK_SELf,                  /* field,bit[17:17],RW,default=0x0, */
    H25_CS_VBG_CHOPCLK_SELf,                 /* field,bit[16:16],RW,default=0x0, */
    H25_CS_VBG_TEMPCOEFf,                    /* field,bit[15:13],RW,default=0x3, */
    H25_CS_BIASMST_VREF_BYPSELf,             /* field,bit[12:11],RW,default=0x0, */
    H25_CS_BIASMST_BG_SPAREf,                /* field,bit[9:7],RW,default=0x0, */
    H25_CS_BIASMST_BGBUF_OFST_GRAYf,         /* field,bit[6:2],RW,default=0x00, */
    H25_CS_BIASMST_BGBUF_PWRDNBf,            /* field,bit[1:1],RW,default=0x0, */
    H25_CS_BIASMST_BGBUF_CAL_ENf,            /* field,bit[0:0],RW,default=0x0, */
H25_CS_CSR58_ALLf,                       /* reg,default=0x0020300F */
    H25_CS_BIASMST_ICC_STARTUP_BYPASSf,      /* field,bit[26:26],RW,default=0x0, */
    H25_CS_BIASMST_ICV_STARTUP_BYPASSf,      /* field,bit[25:25],RW,default=0x0, */
    H25_CS_BIASMST_ICC_FORCE_STARTUPf,       /* field,bit[24:24],RW,default=0x0, */
    H25_CS_BIASMST_ICV_FORCE_STARTUPf,       /* field,bit[23:23],RW,default=0x0, */
    H25_CS_VBGBUF_CALIB_OUTf,                /* field,bit[22:22],RO,default=0x0, */
    H25_CS_LVRf,                             /* field,bit[21:21],RO,default=0x1, */
    H25_CS_RCVLDO_HTOL_ENf,                  /* field,bit[17:17],RW,default=0x0, */
    H25_CS_RCVLDO_PGATE_PWRDNBf,             /* field,bit[16:16],RW,default=0x0, */
    H25_CS_RCVLDO_FAST_STUPf,                /* field,bit[15:15],RW,default=0x0, */
    H25_CS_RCVLDO_VREF_SELf,                 /* field,bit[14:10],RW,default=0x0C, */
    H25_CS_REFCLK2LCPLL_SELf,                /* field,bit[9:7],RW,default=0x0, */
    H25_CS_REFCLK2RPLL_SELf,                 /* field,bit[6:4],RW,default=0x0, */
    H25_CS_CRYSTAL_DRV_THMf,                 /* field,bit[3:0],RW,default=0xF, */
H25_CS_CSR59_ALLf,                       /* reg,default=0x0058C640 */
    H25_LCPLL_LDO_HTOL_ENf,                  /* field,bit[25:25],RW,default=0x0, */
    H25_LCPLL_DCO_LDOVREF_SOURCE_SELf,       /* field,bit[24:24],RW,default=0x0, */
    H25_LCPLL_DCOLDO_FAST_STUPf,             /* field,bit[23:23],RW,default=0x0, */
    H25_LCPLL_LDOBST_CLKDIV2_SELf,           /* field,bit[22:22],RW,default=0x1, */
    H25_LCPLL_DCOLDO_VREF_SELf,              /* field,bit[21:17],RW,default=0x0C, */
    H25_LCPLL_PFDLDO_VREF_SELf,              /* field,bit[16:12],RW,default=0x0C, */
    H25_LCPLL_DTCLDO_VREF_SELf,              /* field,bit[11:7],RW,default=0x0C, */
    H25_LCPLL_LDOBST_VREF_SELf,              /* field,bit[6:2],RW,default=0x10, */
    H25_LCPLL_LDOBST_BYPASSf,                /* field,bit[1:1],RW,default=0x0, */
    H25_LCPLL_PFDLDO_FAST_STUPf,             /* field,bit[0:0],RW,default=0x0, */
H25_CS_CSR60_ALLf,                       /* reg,default=0x00000040 */
    H25_LCPLL_K160_PWRDNBf,                  /* field,bit[16:16],RW,default=0x0, */
    H25_LCPLL_K160_SELf,                     /* field,bit[15:14],RW,default=0x0, */
    H25_LCPLL_SPAREf,                        /* field,bit[13:8],RW,default=0x00, */
    H25_LCPLL_TDC_DELAY_SELf,                /* field,bit[7:6],RW,default=0x1, */
    H25_LCPLL_TDC_TEST_ENf,                  /* field,bit[5:5],RW,default=0x0, */
    H25_LCPLL_TDC_TEST_ALLHIf,               /* field,bit[4:4],RW,default=0x0, */
    H25_LCPLL_CTB_ENf,                       /* field,bit[3:3],RW,default=0x0, */
    H25_LCPLL_DCO_LDOVREF_HVCC_SELf,         /* field,bit[2:0],RW,default=0x0, */
H25_CS_CSR61_ALLf,                       /* reg,default=0x0000C000 */
    H25_CS_HSCLKLDO_HTOL_ENf,                /* field,bit[18:18],RW,default=0x0, */
    H25_CS_HSCLKLDO_FAST_STUPf,              /* field,bit[17:17],RW,default=0x0, */
    H25_CS_HSCLKLDO_VREF_SELf,               /* field,bit[16:12],RW,default=0x0C, */
    H25_CS_REPEATER_N2S_DRVSELf,             /* field,bit[11:9],RW,default=0x0, */
    H25_CS_REPEATER_S2N_DRVSELf,             /* field,bit[8:6],RW,default=0x0, */
    H25_CS_REPEATER_N2S_TERMf,               /* field,bit[5:3],RW,default=0x0, */
    H25_CS_REPEATER_S2N_TERMf,               /* field,bit[2:0],RW,default=0x0, */
H25_CS_CSR62_ALLf,                       /* reg,default=0x00002A00 */
    H25_CS_ADC_PWRDNBf,                      /* field,bit[15:15],RW,default=0x0, */
    H25_CS_TSENSOR_ENf,                      /* field,bit[14:14],RW,default=0x0, */
    H25_CS_ADC_VREF_SELf,                    /* field,bit[13:13],RW,default=0x1, */
    H25_CS_ADC_RSTf,                         /* field,bit[11:11],RO,default=0x1, */
    H25_CS_ADC_TEST_ENf,                     /* field,bit[10:10],RW,default=0x0, */
    H25_CS_ADC_VCM_SELf,                     /* field,bit[9:8],RW,default=0x2, */
    H25_CS_ADC_BITSTREAMOUTf,                /* field,bit[7:7],RO,default=0x0, */
    H25_CS_TXTERM_CAL_ICCN_PWRDNBf,          /* field,bit[1:1],RW,default=0x0, */
    H25_CS_TXTERM_CAL_ICCP_PWRDNBf,          /* field,bit[0:0],RW,default=0x0, */
H25_CS_CSR63_ALLf,                       /* reg,default=0x001F0000 */
    H25_CS_RXTERM_CAL_ENf,                   /* field,bit[30:30],RW,default=0x0, */
    H25_CS_TXDRV_UP_OCBf,                    /* field,bit[29:29],RW,default=0x0, */
    H25_CS_TXDRV_UP_SCf,                     /* field,bit[28:28],RW,default=0x0, */
    H25_CS_TXDRV_DN_OCf,                     /* field,bit[27:27],RW,default=0x0, */
    H25_CS_TXDRV_DN_SCBf,                    /* field,bit[26:26],RW,default=0x0, */
    H25_CS_TXDRV_DN_CALf,                    /* field,bit[25:21],RW,default=0x00, */
    H25_CS_TXDRV_UPB_CALf,                   /* field,bit[20:16],RW,default=0x1F, */
    H25_CS_REFCLK_COM_SPAREf,                /* field,bit[15:8],RW,default=0x00, */
    H25_CS_SS_SPAREf,                        /* field,bit[7:0],RW,default=0x00, */
H25_CS_CSR64_ALLf,                       /* reg,default=0x00F00008 */
    H25_CS_RCD2RCV_PWRDNBf,                  /* field,bit[27:27],RO,default=0x0, */
    H25_CS_RCD_X_BUF_PWRDNBf,                /* field,bit[26:26],RO,default=0x0, */
    H25_CS_RCD_NORTH_BUF_PWRDNBf,            /* field,bit[25:25],RO,default=0x0, */
    H25_CS_RCD_SOUTH_BUF_PWRDNBf,            /* field,bit[24:24],RO,default=0x0, */
    H25_CS_RCD_NORTH_BIAS_SELf,              /* field,bit[23:22],RW,default=0x3, */
    H25_CS_RCD_SOUTH_BIAS_SELf,              /* field,bit[21:20],RW,default=0x3, */
    H25_CS_SEL_N2Xf,                         /* field,bit[19:19],RO,default=0x0, */
    H25_CS_SEL_S2Xf,                         /* field,bit[18:18],RO,default=0x0, */
    H25_CS_SEL_X2Nf,                         /* field,bit[17:17],RO,default=0x0, */
    H25_CS_SEL_X2Sf,                         /* field,bit[16:16],RO,default=0x0, */
    H25_CS_BOOSTOSC_DIV2SELf,                /* field,bit[7:7],RW,default=0x0, */
    H25_CS_BOOSTOSC_IDAC_CALf,               /* field,bit[5:0],RW,default=0x08, */
H25_CS_CSR65_ALLf,                       /* reg,default=0x00000000 */
    H25_CS_BANDGAP_ATB_SELf,                 /* field,bit[31:29],RW,default=0x0, */
    H25_CS_TSENSOR_ATB_SELf,                 /* field,bit[28:27],RW,default=0x0, */
    H25_CS_SUPPLYHALF_ATB_SELf,              /* field,bit[26:25],RW,default=0x0, */
    H25_CS_BIASMST_ATB_SELf,                 /* field,bit[24:22],RW,default=0x0, */
    H25_CS_REFCLK_COM_ATB_SELf,              /* field,bit[21:20],RW,default=0x0, */
    H25_CS_RCVLDO_ATB_SELf,                  /* field,bit[19:17],RW,default=0x0, */
    H25_LCPLL_LDOBST_ATB_SELf,               /* field,bit[16:14],RW,default=0x0, */
    H25_LCPLL_LDO_ATB_SELf,                  /* field,bit[13:11],RW,default=0x0, */
    H25_CS_BOOSTOSC_ATB_SELf,                /* field,bit[10:9],RW,default=0x0, */
    H25_CS_SPINECLK_ATB_SELf,                /* field,bit[8:6],RW,default=0x0, */
    H25_CS_ATB_SELf,                         /* field,bit[5:3],RW,default=0x0, */
    H25_CS_ADC_ATB_SELf,                     /* field,bit[2:0],RW,default=0x0, */
H25_CS_CSR66_ALLf,                       /* reg,default=0x00000000 */
    H25_CS_PIN_ATB_SELf,                     /* field,bit[22:20],RW,default=0x0, */
    H25_CS_BIASMST_VGS_SENSOR_ATB_SELf,      /* field,bit[19:16],RW,default=0x0, */
    H25_CS_CTB_ENf,                          /* field,bit[7:7],RW,default=0x0, */
    H25_CS_CTB_LOCALSELf,                    /* field,bit[6:6],RW,default=0x0, */
    H25_CS_CTB_SELf,                         /* field,bit[5:2],RW,default=0x0, */
    H25_CS_DFX_ENf,                          /* field,bit[1:1],RW,default=0x0, */
    H25_CS_DFX_OUTf,                         /* field,bit[0:0],RO,default=0x0, */
H25_TX_CSR0_ALLf,                        /* reg,default=0x00000008 */
    H25_TX_DIG_IDf,                          /* field,bit[6:6],RO,default=0x0, */
    H25_DDS_ANA_IDf,                         /* field,bit[5:0],RO,default=0x08, */
H25_TX_CSR1_ALLf,                        /* reg,default=0x00000000 */
    H25_TX_FSM_OPERAND_Lf,                   /* field,bit[31:16],RWW,default=0x0000, */
    H25_TX_FSM_OPERAND_Rf,                   /* field,bit[15:0],RWW,default=0x0000, */
H25_TX_CSR2_ALLf,                        /* reg,default=0x40000000 */
    H25_TX_FSM_PAGE_SELf,                    /* field,bit[30:28],RO,default=0x4, */
    H25_TX_FSM_SRAM_OFST_ADDRf,              /* field,bit[27:14],RW,default=0x0000, */
    H25_TX_FSM_OFST_ADDRf,                   /* field,bit[13:0],RO,default=0x0000, */
H25_TX_CSR3_ALLf,                        /* reg,default=0x00000000 */
    H25_TX_FSM_STARTf,                       /* field,bit[14:14],RWW,default=0x0, */
    H25_TX_FSM_START_ADDRf,                  /* field,bit[13:0],RW,default=0x0000, */
H25_TX_CSR4_ALLf,                        /* reg,default=0x00000000 */
    H25_TX_FSM_CALC_RESULTf,                 /* field,bit[31:0],RO,default=0x00000000, */
H25_TX_CSR5_ALLf,                        /* reg,default=0x00000000 */
    H25_TX_FSM_OPERATE_DATAf,                /* field,bit[31:0],RO,default=0x00000000, */
H25_TX_CSR6_ALLf,                        /* reg,default=0x00000000 */
    H25_TX_FSM_OPERATE_ADDRf,                /* field,bit[31:15],RO,default=0x00000, */
    H25_TX_FSM_CMD_POINTERf,                 /* field,bit[13:0],RO,default=0x0000, */
H25_TX_CSR7_ALLf,                        /* reg,default=0x00010000 */
    H25_TX_FSM_OPERATE_MASKf,                /* field,bit[31:22],RO,default=0x000, */
    H25_TX_FSM_OPERATORf,                    /* field,bit[20:17],RO,default=0x0, */
    H25_TX_FSM_DONEf,                        /* field,bit[16:16],RO,default=0x1, */
    H25_TX_FSM_CMDf,                         /* field,bit[15:8],RO,default=0x00, */
    H25_TX_FSM_STATUSf,                      /* field,bit[1:0],RO,default=0x0, */
H25_TX_CSR8_ALLf,                        /* reg,default=0x00000000 */
    H25_TX_FSM_STACK_ADDR1f,                 /* field,bit[27:14],RO,default=0x0000, */
    H25_TX_FSM_STACK_ADDR0f,                 /* field,bit[13:0],RO ,default=0x0000, */
H25_TX_CSR9_ALLf,                        /* reg,default=0x00000000 */
    H25_TX_FSM_STACK_ADDR3f,                 /* field,bit[27:14],RO,default=0x0000, */
    H25_TX_FSM_STACK_ADDR2f,                 /* field,bit[13:0],RO ,default=0x0000, */
H25_TX_CSR10_ALLf,                       /* reg,default=0x00000000 */
    H25_TX_FSM_VARIABLE_Af,                  /* field,bit[31:0],RW,default=0x00000000, */
H25_TX_CSR11_ALLf,                       /* reg,default=0x00000000 */
    H25_TX_FSM_VARIABLE_Bf,                  /* field,bit[31:0],RW,default=0x00000000, */
H25_TX_CSR12_ALLf,                       /* reg,default=0x00100000 */
    H25_TX_FSM_HOLD_ENf,                     /* field,bit[20:20],RWW,default=0x1, */
    H25_TX_FSM_STEP_DEBUGf,                  /* field,bit[19:19],RW,default=0x0, */
    H25_TX_FSM_CLRf,                         /* field,bit[18:18],RW,default=0x0, */
    H25_TX_FSM_TIMER_EXPf,                   /* field,bit[17:14],RW,default=0x0, */
    H25_TX_FSM_TIMER_BASEf,                  /* field,bit[13:0],RW,default=0x0000, */
H25_TX_CSR13_ALLf,                       /* reg,default=0x00000000 */
    H25_TX_INIT_STATUSf,                     /* field,bit[20:20],RW,default=0x0, */
    H25_TX_PLL1_STATUSf,                     /* field,bit[19:19],RW,default=0x0, */
    H25_TX_PLL0_STATUSf,                     /* field,bit[18:18],RW,default=0x0, */
    H25_TX_ALL_SLICE_INIT_REQf,              /* field,bit[17:17],RO,default=0x0, */
    H25_TX_ALL_SLICE_PLL1_REQf,              /* field,bit[16:16],RO,default=0x0, */
    H25_TX_ALL_SLICE_PLL0_REQf,              /* field,bit[15:15],RO,default=0x0, */
    H25_TX_INIT_REQf,                        /* field,bit[14:14],RW,default=0x0, */
    H25_TX_PLL1_REQf,                        /* field,bit[13:13],RW,default=0x0, */
    H25_TX_PLL0_REQf,                        /* field,bit[12:12],RW,default=0x0, */
    H25_TX_FSM_INT2f,                        /* field,bit[11:8],RWW,default=0x0, */
    H25_TX_FSM_INT1f,                        /* field,bit[7:4],RWW,default=0x0, */
    H25_TX_FSM_INT0f,                        /* field,bit[3:0],RWW,default=0x0, */
H25_TX_CSR14_ALLf,                       /* reg,default=0x00000000 */
H25_TX_CSR15_ALLf,                       /* reg,default=0x00000000 */
    H25_TX_FSM_WAIT_FLAG_CTRLf,              /* field,bit[30:29],RW,default=0x0, */
    H25_TX_FSM_CLR_ENf,                      /* field,bit[28],RWW,default=0x0, */
    H25_TX_FSM_TRX_INT_ADDRf,                /* field,bit[27:14],RW,default=0x0000, */
    H25_TX_FSM_SDPI_START_ADDRf,             /* field,bit[13:0],RW,default=0x0000, */
H25_TX_CSR16_ALLf,                       /* reg,default=0x00000000 */
    H25_TX_FSM_CURR_FWf,                     /* field,bit[23:18],RO,default=0x00, */
    H25_TX_SDPI_EVENT_ACKf,                  /* field,bit[17:17],RW,default=0x0, */
    H25_TX_SDPI_READYf,                      /* field,bit[16:16],RW,default=0x0, */
    H25_TX_SDPI_EVENT_STATUSf,               /* field,bit[15:0],RW,default=0x0000, */
H25_TX_CSR17_ALLf,                       /* reg,default=0x00000000 */
    H25_TX_SDPI_EVENT_CMD_PINf,              /* field,bit[31:0],RO,default=0x00000000, */
H25_TX_CSR18_ALLf,                       /* reg,default=0x00000000 */
H25_TX_CSR19_ALLf,                       /* reg,default=0x00000000 */
    H25_TX_SDPI_EVENT_CMDf,                  /* field,bit[31:0],RWW,default=0x00000000, */
H25_TX_CSR20_ALLf,                       /* reg,default=0x09000000 */
    H25_TX_SDPI_PHY_MODE_PIN_ENf,            /* field,bit[29:29],RW,default=0x0, */
    H25_TX_SDPI_RESET_PIN_ENf,               /* field,bit[28:28],RW,default=0x0, */
    H25_TX_SDPI_EVENT_PIN_ENf,               /* field,bit[27:27],RW,default=0x1, */
    H25_TX_SDPI_RESET_FSM_ENf,               /* field,bit[26:26],RW,default=0x0, */
    H25_TX_SDPI_EVENT_FSM_ENf,               /* field,bit[25:18],RW,default=0x40, */
    H25_TX_SDPI_MODEf,                       /* field,bit[17:14],RW,default=0x0, */
    H25_TX_SDPI_RESETf,                      /* field,bit[13:13],RW,default=0x0, */
    H25_TX_SDPI_EVENT_REQf,                  /* field,bit[12:12],RWW,default=0x0, */
    H25_TX_SDPI_MODE_STATUSf,                /* field,bit[11:8],RO,default=0x0, */
    H25_TX_SDPI_RESET_STATUSf,               /* field,bit[7:7],RO,default=0x0, */
    H25_TX_SDPI_EVENT_ENABLE_STATUSf,        /* field,bit[6:6],RO,default=0x0, */
    H25_TX_SDPI_MODE_PINf,                   /* field,bit[5:2],RO,default=0x0, */
    H25_TX_SDPI_RESET_PINf,                  /* field,bit[1:1],RO,default=0x0, */
    H25_TX_SDPI_EVENT_ENABLE_PINf,           /* field,bit[0:0],RO,default=0x0, */
H25_TX_CSR21_ALLf,                       /* reg,default=0x00000000 */
    H25_TX_CURR_RATE_STATUSf,                /* field,bit[21:16],RW,default=0x00, */
    H25_TX_CURR_POWER_STATUSf,               /* field,bit[15:12],RW,default=0x0, */
    H25_TX_LOCAL_LFf,                        /* field,bit[11:6],RW,default=0x00, */
    H25_TX_LOCAL_FSf,                        /* field,bit[5:0],RW,default=0x00, */
H25_TX_CSR22_ALLf,                       /* reg,default=0x0000007F */
    H25_TX_RWREG_CLK_ONLINE_ENf,             /* field,bit[16],RWW,default=0x0, */
    H25_TX_WCLK_ENf,                         /* field,bit[15:15],RW,default=0x0, */
    H25_TX_WCLK_GATEf,                       /* field,bit[14:14],RW,default=0x0, */
    H25_TX_PRBS_CLK_ENf,                     /* field,bit[13:13],RW,default=0x0, */
    H25_TX_PA_CLK_ENf,                       /* field,bit[12:12],RW,default=0x0, */
    H25_TX_DETECTRX_CLK_ENf,                 /* field,bit[11:11],RW,default=0x0, */
    H25_TX_FFE_MAPPING_DGf,                  /* field,bit[10:10],RO,default=0x0, */
    H25_TX_FFE_MAPPING_CLK_ENf,              /* field,bit[9:9],RW,default=0x0, */
    H25_TX_FSM_CLK_ENf,                      /* field,bit[8:8],RW,default=0x0, */
    H25_TX_TXO_CLK_ENf,                      /* field,bit[7:7],RW,default=0x0, */
    H25_TX_CALIB_SOFT_RSTNf,                 /* field,bit[6:6],RW,default=0x1, */
    H25_TX_PRBS_SOFT_RSTNf,                  /* field,bit[5:5],RW,default=0x1, */
    H25_TX_SOFT_RSTNf,                       /* field,bit[4:4],RW,default=0x1, */
    H25_TX_PA_GRBX_SOFT_RSTNf,               /* field,bit[3:3],RW,default=0x1, */
    H25_TX_FFE_SOFT_RSTNf,                   /* field,bit[2:2],RW,default=0x1, */
    H25_TX_FSM_SOFT_RSTNf,                   /* field,bit[1:1],RW,default=0x1, */
    H25_TX_DETECTRX_SOFT_RSTNf,              /* field,bit[0:0],RW,default=0x1, */
H25_TX_CSR23_ALLf,                       /* reg,default=0x00004F9E */
    H25_TX_ADC_CLK_DIV_RATIOf,               /* field,bit[14:8],RW,default=0x4F, */
    H25_TX_COMP_CLK_DIV_RATIOf,              /* field,bit[7:1],RW,default=0x4F, */
    H25_TX_CALIB_CLK_ENf,                    /* field,bit[0:0],RW,default=0x0, */
H25_TX_CSR24_ALLf,                       /* reg,default=0x00000019 */
    H25_TX_IDLE_EN_POSEDGE_DLYf,             /* field,bit[5:3],RW,default=0x3, */
    H25_TX_IDLE_EN_NEGEDGE_DLYf,             /* field,bit[2:0],RW,default=0x1, */
H25_TX_CSR25_ALLf,                       /* reg,default=0x1C000000 */
    H25_TX_LFDATA_ENABLE_PIN_ENf,            /* field,bit[29:29],RW,default=0x0, */
    H25_TX_CTB_DRV_PWRDNB_CTRL_MODEf,        /* field,bit[28:28],RW,default=0x1, */
    H25_TXCP_SOURCE_SEL_CTRL_MODEf,          /* field,bit[27:27],RW,default=0x1, */
    H25_TX_LFDATA_PIN_ENf,                   /* field,bit[26:26],RW,default=0x1, */
    H25_TX_ELECIDLE_PIN_ENf,                 /* field,bit[25:25],RW,default=0x0, */
    H25_TX_LFDATA_ENABLEf,                   /* field,bit[24:24],RW,default=0x0, */
    H25_TX_ELECIDLEf,                        /* field,bit[16],RW,default=0x0, */
    H25_TX_CTB_DRV_PWRDNBf,                  /* field,bit[15:15],RW,default=0x0, */
    H25_TXCP_SOURCE_SELf,                    /* field,bit[14:13],RW,default=0x0, */
    H25_TX_LFDATA_ENABLE_PIN_STf,            /* field,bit[12:12],RO,default=0x0, */
    H25_TX_ELECIDLE_PIN_STf,                 /* field,bit[11:4],RO,default=0x00, */
    H25_TX_CTB_DRV_PWRDNB_CURR_STf,          /* field,bit[3:3],RO,default=0x0, */
    H25_TXCP_SOURCE_SEL_CURR_STf,            /* field,bit[2:1],RO,default=0x0, */
    H25_TX_TXDRV_IDLE_EN_CURR_STf,           /* field,bit[0:0],RO,default=0x0, */
H25_TX_CSR26_ALLf,                       /* reg,default=0x007D03E8 */
    H25_TX_DETECTRX_ENABLEf,                 /* field,bit[26:26],RWW,default=0x0, */
    H25_TX_DETECTRX_WAIT1_TIMEf,             /* field,bit[25:13],RW,default=0x03E8, */
    H25_TX_DETECTRX_WAIT2_TIMEf,             /* field,bit[12:0],RW,default=0x03E8, */
H25_TX_CSR27_ALLf,                       /* reg,default=0x00258FA0 */
    H25_TX_DETECTRX_CHARGE_TIMEf,            /* field,bit[23:13],RW,default=0x12C, */
    H25_TX_DETECTRX_DISCHARGE_TIMEf,         /* field,bit[12:2],RW,default=0x3E8, */
    H25_TX_DETECTRX_READYf,                  /* field,bit[1:1],RWW,default=0x0, */
    H25_TX_DETECTRX_RESULTf,                 /* field,bit[0:0],RWW,default=0x0, */
H25_TX_CSR28_ALLf,                       /* reg,default=0x00E00040 */
    H25_TX_DEEMPHf,                          /* field,bit[30:13],RWW,default=0x00700, */
    H25_TX_MARGINf,                          /* field,bit[12:9],RWW,default=0x0, */
    H25_TX_TERMINATION_CTRLf,                /* field,bit[8:8],RWW,default=0x0, */
    H25_TX_FFE_MODEf,                        /* field,bit[6],RW,default=0x1, */
    H25_TX_FFE_ENABLE_NEG_DLYf,              /* field,bit[5:4],RW,default=0x0, */
    H25_TX_FFE_ENABLEf,                      /* field,bit[3:3],RW,default=0x0, */
    H25_TX_FFE_ENABLE_PIN_ENf,               /* field,bit[2:2],RW,default=0x0, */
    H25_TX_FFE_ENABLE_PIN_STf,               /* field,bit[1:1],RO,default=0x0, */
    H25_TX_FFE_ENABLE_CURR_STf,              /* field,bit[0:0],RO,default=0x0, */
H25_TX_CSR29_ALLf,                       /* reg,default=0x00000000 */
    H25_TXDRV_PRE1TAP_PWRDNB_CURR_STf,       /* field,bit[21],RO,default=0x0, */
    H25_TXDRV_POST1TAP_PWRDNB_CURR_STf,      /* field,bit[20],RO,default=0x0, */
    H25_TXDRV_POST1XTAP_PWRDNB_CURR_STf,     /* field,bit[19],RO,default=0x0, */
    H25_TXDRV_PRE1_SEL_CURR_STf,             /* field,bit[18:12],RO,default=0x00, */
    H25_TXDRV_POST1_SEL_CURR_STf,            /* field,bit[11:6],RO,default=0x00, */
    H25_TXDRV_POST1X_SEL_CURR_STf,           /* field,bit[5:0],RO,default=0x00, */
H25_TX_CSR30_ALLf,                       /* reg,default=0x0FFFFFFF */
    H25_TXDRV_DN_SCB_CURR_STf,               /* field,bit[27:0],RO,default=0xFFFFFFF, */
H25_TX_CSR31_ALLf,                       /* reg,default=0x00000820 */
    H25_TX_DATA_VALID_PIN_ENf,               /* field,bit[20:20],RW,default=0x0, */
    H25_TX_POLARITY_ENf,                     /* field,bit[19:19],RW,default=0x0, */
    H25_TX_TX2RX_PARLPBK_ENf,                /* field,bit[18:18],RW,default=0x0, */
    H25_TX_RX2TX_PARLPBK_ENf,                /* field,bit[17:17],RW,default=0x0, */
    H25_TXCP_CLKSLIP_SELf,                   /* field,bit[15:15],RW,default=0x0, */
    H25_TX_PA_TEST_ENf,                      /* field,bit[13:13],RW,default=0x0, */
    H25_TX_PA_LOCK_SUCCESSf,                 /* field,bit[12:12],RO,default=0x0, */
    H25_TX_PA_COMPARE_COUNT_THf,             /* field,bit[11:8],RW,default=0x8, */
    H25_TX_PA_STARTf,                        /* field,bit[7:7],RWW,default=0x0, */
    H25_TX_PA_WAIT_TIMEf,                    /* field,bit[6:5],RW,default=0x1, */
    H25_TX_PA_ADJ_TIMESf,                    /* field,bit[4:0],RW,default=0x00, */
H25_TX_CSR32_ALLf,                       /* reg,default=0x00000000 */
    H25_TX_PRBS_WIDTH_SELf,                  /* field,bit[19:18],RW,default=0x0, */
    H25_TX_PRBS_ENf,                         /* field,bit[17:17],RW,default=0x0, */
    H25_TX_PRBS_PATT_SELf,                   /* field,bit[16:12],RW,default=0x00, */
    H25_TX_PRBS_ERR_INJ_ENf,                 /* field,bit[11:11],RW,default=0x0, */
    H25_TX_PRBS_ERR_INJ_ONCEf,               /* field,bit[10:10],RW,default=0x0, */
    H25_TX_PRBS_ERR_INJ_POSITIONf,           /* field,bit[9:4],RW,default=0x00, */
    H25_TX_PRBS_ERR_INJ_INTVLf,              /* field,bit[3:0],RW,default=0x0, */
H25_TX_CSR33_ALLf,                       /* reg,default=0x00000000 */
    H25_TX_PRBS_CUST_PATT_0f,                /* field,bit[31:0],RW,default=0x00000000, */
H25_TX_CSR34_ALLf,                       /* reg,default=0x00000000 */
    H25_TX_PRBS_CUST_PATT_1f,                /* field,bit[31:0],RW,default=0x00000000, */
H25_TX_CSR35_ALLf,                       /* reg,default=0x00000000 */
    H25_TX_PRBS_CUST_PATT_2f,                /* field,bit[31:0],RW,default=0x00000000, */
H25_TX_CSR36_ALLf,                       /* reg,default=0x00000000 */
    H25_TX_PRBS_CUST_PATT_3f,                /* field,bit[31:0],RW,default=0x00000000, */
H25_TX_CSR37_ALLf,                       /* reg,default=0x04207F00 */
    H25_DDS_CALIB_TRIGGER_SELf,              /* field,bit[31:30],RW,default=0x0, */
    H25_DDS_GCALIB_CODE_FORMATf,             /* field,bit[29:29],RW,default=0x0, */
    H25_DDS_GCALIB_DIRECTIONf,               /* field,bit[28:28],RW,default=0x0, */
    H25_DDS_GCALIB_TRANS_MAXf,               /* field,bit[27:24],RW,default=0x4, */
    H25_DDS_GCALIB_INIT_CTRL_CODEf,          /* field,bit[23:16],RWW,default=0x20, */
    H25_DDS_GCALIB_CTRL_CODE_MAXf,           /* field,bit[15:8],RW,default=0x7F, */
    H25_DDS_GCALIB_CTRL_CODE_MINf,           /* field,bit[7:0],RW,default=0x00, */
H25_TX_CSR38_ALLf,                       /* reg,default=0x00000000 */
    H25_DDS_GCALIB_CLRf,                     /* field,bit[23:23],RW,default=0x0, */
    H25_DDS_GCALIB_TRANS_CNTf,               /* field,bit[22:19],RO,default=0x0, */
    H25_DDS_GCALIB_DONEf,                    /* field,bit[18:18],RO,default=0x0, */
    H25_DDS_CALIB_STARTf,                    /* field,bit[17:17],RWW,default=0x0, */
    H25_DDS_CTRL_CODE_GET_TYPEf,             /* field,bit[15:13],RW,default=0x0, */
    H25_DDS_DECIMATION_READYf,               /* field,bit[12:12],RO,default=0x0, */
    H25_DDS_DECIMATION_DATAf,                /* field,bit[11:0],RO,default=0x000, */
H25_TX_CSR39_ALLf,                       /* reg,default=0x00000200 */
    H25_DDS_ADC_COMPARE_STATUSf,             /* field,bit[21:21],RO,default=0x0, */
    H25_DDS_ADC_COMPSTATUS_DEADBAND_Pf,      /* field,bit[20:20],RO,default=0x0, */
    H25_DDS_ADC_COMPSTATUS_DEADBAND_Mf,      /* field,bit[19:19],RO,default=0x0, */
    H25_DDS_ADC_CONVERSION_MODEf,            /* field,bit[18:18],RW,default=0x0, */
    H25_DDS_ADC_DEADBAND_SELf,               /* field,bit[17:16],RW,default=0x0, */
    H25_DDS_ADC_FILTER_ORDERf,               /* field,bit[15:15],RW,default=0x0, */
    H25_DDS_DECIMATION_FACTOR_SELf,          /* field,bit[14:13],RW,default=0x0, */
    H25_DDS_ADC_REFERENCE_VALUEf,            /* field,bit[12:1],RW,default=0x100, */
    H25_DDS_ADC_START_MEASUREMENTf,          /* field,bit[0:0],RWW,default=0x0, */
H25_TX_CSR40_ALLf,                       /* reg,default=0x00640000 */
    H25_DDS_TIMER_EXPf,                      /* field,bit[30:30],RW,default=0x0, */
    H25_DDS_TIMER_BASEf,                     /* field,bit[29:16],RW,default=0x0064, */
    H25_DDS_TIMER_STARTf,                    /* field,bit[1:1],RWW,default=0x0, */
    H25_DDS_TIMER_CLRf,                      /* field,bit[0:0],RW,default=0x0, */
H25_TX_CSR41_ALLf,                       /* reg,default=0x00200050 */
    H25_DDS_RXSUMMER_OFST_CALIBf,            /* field,bit[23:23],RW,default=0x0, */
    H25_DDS_RX_CALIB_PWM_HSDECT_WINDOWf,     /* field,bit[22:21],RW,default=0x1, */
    H25_DDS_RX_CALIB_PWM_HSDECT_SELf,        /* field,bit[20:20],RW,default=0x0, */
    H25_DDS_RX1_CALIB_PWM_HSDECT_DETE_STARTf, /* field,bit[19:19],RWW,default=0x0, */
    H25_DDS_RX0_CALIB_PWM_HSDECT_DETE_STARTf, /* field,bit[18:18],RWW,default=0x0, */
    H25_DDS_COMPARE_OUTf,                    /* field,bit[17:17],RO,default=0x0, */
    H25_DDS_RD_REFRESHf,                     /* field,bit[16:16],RW,default=0x0, */
    H25_DDS_ADC_TIMER_CLRf,                  /* field,bit[15:15],RW,default=0x0, */
    H25_DDS_ADC_TIMER_EXPf,                  /* field,bit[14:14],RW,default=0x0, */
    H25_DDS_ADC_TIMER_BASEf,                 /* field,bit[13:0],RW,default=0x0050, */
H25_TX_CSR42_ALLf,                       /* reg,default=0x00000000 */
    H25_TXDRV_DN_OC_CURR_STf,                /* field,bit[27:0],RO,default=0x0000000, */
H25_TX_CSR43_ALLf,                       /* reg,default=0x00000000 */
    H25_TX_MARGIN_ERR_INTf,                  /* field,bit[10:10],RO,default=0x0, */
    H25_TX_FFE_C_MIN1_ERR_INTf,              /* field,bit[9:9],RO,default=0x0, */
    H25_TX_FFE_C_PLUS1_ERR_INTf,             /* field,bit[8:8],RO,default=0x0, */
    H25_TX_FFE_C_0_ERR_INTf,                 /* field,bit[7:7],RO,default=0x0, */
    H25_TX_FSM_POINT_ERROR_INTf,             /* field,bit[6:6],RO,default=0x0, */
    H25_TX_FSM_CMD_ERROR_INTf,               /* field,bit[5:5],RO,default=0x0, */
    H25_TX_FSM_APB_SLVERR_INTf,              /* field,bit[4:4],RO,default=0x0, */
    H25_TX_FSM_WAIT_OUT_FLAG_INTf,           /* field,bit[3:3],RO,default=0x0, */
    H25_TX_SDPI_ERROR_INTf,                  /* field,bit[2:2],RO,default=0x0, */
    H25_DDS_CALIB_GCAL_INTf,                 /* field,bit[1:1],RO,default=0x0, */
    H25_TX_SOFT_INTf,                        /* field,bit[0:0],RO,default=0x0, */
H25_TX_CSR44_ALLf,                       /* reg,default=0x00000000 */
    H25_TX_MARGIN_ERR_INT_SOURCEf,           /* field,bit[10:10],RWW,default=0x0, */
    H25_TX_FFE_C_MIN1_ERR_INT_SOURCEf,       /* field,bit[9:9],RWW,default=0x0, */
    H25_TX_FFE_C_PLUS1_ERR_INT_SOURCEf,      /* field,bit[8:8],RWW,default=0x0, */
    H25_TX_FFE_C_0_ERR_INT_SOURCEf,          /* field,bit[7:7],RWW,default=0x0, */
    H25_TX_FSM_POINT_ERROR_INT_SOURCEf,      /* field,bit[6:6],RWW,default=0x0, */
    H25_TX_FSM_CMD_ERROR_INT_SOURCEf,        /* field,bit[5:5],RWW,default=0x0, */
    H25_TX_FSM_APB_SLVERR_INT_SOURCEf,       /* field,bit[4:4],RWW,default=0x0, */
    H25_TX_FSM_WAIT_OUT_FLAG_INT_SOURCEf,    /* field,bit[3:3],RWW,default=0x0, */
    H25_TX_SDPI_ERROR_INT_SOURCEf,           /* field,bit[2:2],RWW,default=0x0, */
    H25_DDS_CALIB_GCAL_INT_SOURCEf,          /* field,bit[1:1],RWW,default=0x0, */
    H25_TX_SOFT_INT_SOURCEf,                 /* field,bit[0:0],RW,default=0x0, */
H25_TX_CSR45_ALLf,                       /* reg,default=0x000007FF */
    H25_DDS_DTB_OUT_SELf,                    /* field,bit[17:15],RW,default=0x0, */
    H25_TX_DTB_OUT_SELf,                     /* field,bit[14:11],RW,default=0x0, */
    H25_TX_MARGIN_ERR_INT_MASKf,             /* field,bit[10:10],RW,default=0x1, */
    H25_TX_FFE_C_MIN1_ERR_INT_MASKf,         /* field,bit[9:9],RW,default=0x1, */
    H25_TX_FFE_C_PLUS1_ERR_INT_MASKf,        /* field,bit[8:8],RW,default=0x1, */
    H25_TX_FFE_C_0_ERR_INT_MASKf,            /* field,bit[7:7],RW,default=0x1, */
    H25_TX_FSM_POINT_ERROR_INT_MASKf,        /* field,bit[6:6],RW,default=0x1, */
    H25_TX_FSM_CMD_ERROR_INT_MASKf,          /* field,bit[5:5],RW,default=0x1, */
    H25_TX_FSM_APB_SLVERR_INT_MASKf,         /* field,bit[4:4],RW,default=0x1, */
    H25_TX_FSM_WAIT_OUT_FLAG_INT_MASKf,      /* field,bit[3:3],RW,default=0x1, */
    H25_TX_SDPI_ERROR_INT_MASKf,             /* field,bit[2:2],RW,default=0x1, */
    H25_DDS_CALIB_GCAL_INT_MASKf,            /* field,bit[1:1],RW,default=0x1, */
    H25_TX_SOFT_INT_MASKf,                   /* field,bit[0:0],RW,default=0x1, */
H25_TX_CSR46_ALLf,                       /* reg,default=0x00000000 */
    H25_TX_BSEf,                             /* field,bit[12:12],RW,default=0x0, */
    H25_TX_SPARE_OUTf,                       /* field,bit[11:10],RW,default=0x0, */
    H25_TX_SPARE_INf,                        /* field,bit[9:8],RO,default=0x0, */
    H25_TX_SPAREf,                           /* field,bit[7:0],RW,default=0x00, */
H25_TX_CSR47_ALLf,                       /* reg,default=0x00000000 */
    H25_TX_DIG_SPARE0f,                      /* field,bit[31:0],RW,default=0x00000000, */
H25_TX_CSR48_ALLf,                       /* reg,default=0x00000000 */
    H25_TX_DIG_SPARE1f,                      /* field,bit[31:0],RW,default=0x00000000, */
H25_TX_CSR49_ALLf,                       /* reg,default=0x00000000 */
H25_TX_CSR50_ALLf,                       /* reg,default=0x00000000 */
    H25_DDS_BIASRCV_ICC_TESTMODEf,           /* field,bit[28],RW,default=0x0, */
    H25_DDS_BIASRCV_ICV_TESTMODEf,           /* field,bit[27],RW,default=0x0, */
    H25_TXDRV_MAINTAP_PWRDNBf,               /* field,bit[26:23],RW,default=0x0, */
    H25_TXDP_P2S_PWRDNBf,                    /* field,bit[22],RW,default=0x0, */
    H25_TXCP_CKTREE_PWRDNBf,                 /* field,bit[21],RW,default=0x0, */
    H25_TXCP_QDIV_PWRDNBf,                   /* field,bit[20],RW,default=0x0, */
    H25_TXCP_PDIV_HALF_PWRDNBf,              /* field,bit[19],RW,default=0x0, */
    H25_TXCP_PDIV_PWRDNBf,                   /* field,bit[18],RW,default=0x0, */
    H25_TXDRVLDO_PWRDNBf,                    /* field,bit[17],RW,default=0x0, */
    H25_TXDRVLDO_PGATE_PWRDNBf,              /* field,bit[16],RW,default=0x0, */
    H25_TXDRVLDO_BLEED_ENf,                  /* field,bit[15],RW,default=0x0, */
    H25_TXDRV_LVCCPGATE_PWRDNBf,             /* field,bit[14],RW,default=0x0, */
    H25_TXCP_LVCCPGATE_PWRDNBf,              /* field,bit[13],RW,default=0x0, */
    H25_DSCP_HSCLK1RCV_1STAGE_PWRDNBf,       /* field,bit[12],RW,default=0x0, */
    H25_DSCP_HSCLK1RCV_2NDSTAGE_PWRDNBf,     /* field,bit[11],RW,default=0x0, */
    H25_DSCP_HSCLK0RCV_1STAGE_PWRDNBf,       /* field,bit[10],RW,default=0x0, */
    H25_DSCP_HSCLK0RCV_2NDSTAGE_PWRDNBf,     /* field,bit[9],RW,default=0x0, */
    H25_TXCLKLDO_PWRDNBf,                    /* field,bit[8],RW,default=0x0, */
    H25_TXCLKLDO_PGATE_PWRDNBf,              /* field,bit[7],RW,default=0x0, */
    H25_TXCLKLDO_BLEED_ENf,                  /* field,bit[6],RW,default=0x0, */
    H25_DDS_CPUMP_PWRDNBf,                   /* field,bit[5],RW,default=0x0, */
    H25_DDS_LDOBST_PREOPAMP_PWRDNBf,         /* field,bit[4],RW,default=0x0, */
    H25_DDS_LDOBST_BLEED_ENf,                /* field,bit[3],RW,default=0x0, */
    H25_DS_LDO_VREF_PWRDNBf,                 /* field,bit[2],RW,default=0x0, */
    H25_DDS_BIASRCV_ICV_PWRDNBf,             /* field,bit[1],RW,default=0x0, */
    H25_DDS_BIASRCV_ICC_PWRDNBf,             /* field,bit[0],RW,default=0x0, */
H25_TX_CSR51_ALLf,                       /* reg,default=0x00000000 */
    H25_TXCP_DCD_ADJ_CODEf,                  /* field,bit[21:17],RW,default=0x00, */
    H25_TXCP_CKTREE_AC_BYPASSf,              /* field,bit[12:12],RW,default=0x0, */
    H25_TXCP_SUPPLY_SELf,                    /* field,bit[11:11],RW,default=0x0, */
    H25_TX_WIDTHf,                           /* field,bit[10:8],RW,default=0x0, */
    H25_TXDP_WDIV_SELf,                      /* field,bit[7:6],RW,default=0x0, */
    H25_TXCP_PREDIV_SELf,                    /* field,bit[5:3],RW,default=0x0, */
    H25_DSCP_RCV_HSCLK0_AC_BYPASSf,          /* field,bit[2:2],RW,default=0x0, */
    H25_DSCP_RCV_HSCLK1_AC_BYPASSf,          /* field,bit[1:1],RW,default=0x0, */
    H25_DSCP_SPINECLK_SELf,                  /* field,bit[0:0],RW,default=0x0, */
H25_TX_CSR52_ALLf,                       /* reg,default=0x22000000 */
    H25_TX_SPINECLK_TERM_HSf,                /* field,bit[30:27],RW,default=0x4, */
    H25_TX_SPINECLK_TERM_LSf,                /* field,bit[26:23],RW,default=0x4, */
    H25_TXDRV_SUPPLY_SELf,                   /* field,bit[22:21],RW,default=0x0, */
    H25_TXDRV_IBST_ENf,                      /* field,bit[17:17],RW,default=0x0, */
    H25_TXDRV_IBST_ICCN_SELf,                /* field,bit[16:15],RW,default=0x0, */
    H25_TXDRV_IBST_ICCP_SELf,                /* field,bit[14:13],RW,default=0x0, */
    H25_TXDRV_IBST_NEXTf,                    /* field,bit[12:11],RW,default=0x0, */
    H25_TXDRV_IBST_PEXTf,                    /* field,bit[10:9],RW,default=0x0, */
    H25_TXCP_CLKSLIP_1UI_ENf,                /* field,bit[5:5],RW,default=0x0, */
    H25_TXCP_CLKSLIP_2UI_ENf,                /* field,bit[4:4],RW,default=0x0, */
    H25_TXCP_WCLK_SLIP_TRIGGERf,             /* field,bit[3:3],RW,default=0x0, */
    H25_TXCP_WCLK_TIMINGWINDOW_SELf,         /* field,bit[2:2],RW,default=0x0, */
    H25_TXDRVLDO_PGATE_BULK_SELf,            /* field,bit[1:1],RW,default=0x0, */
    H25_TXCLKLDO_PGATE_BULK_SELf,            /* field,bit[0:0],RW,default=0x0, */
H25_TX_CSR53_ALLf,                       /* reg,default=0x00000000 */
H25_TX_CSR54_ALLf,                       /* reg,default=0x00801740 */
    H25_TXCP_DCD_ADJ_SIGNf,                  /* field,bit[23:23],RO,default=0x1, */
    H25_TXCP_DCD_ADJ_ENf,                    /* field,bit[22:19],RO,default=0x0, */
    H25_DS_CTBSPINE_PWRDNBf,                 /* field,bit[18:18],RW,default=0x0, */
    H25_DS_CTB_SOURCE_SELf,                  /* field,bit[17:17],RW,default=0x0, */
    H25_DS_CTB_TXRX_SELf,                    /* field,bit[16:16],RW,default=0x0, */
    H25_TXCP_CTB_AC_BYPASSf,                 /* field,bit[15:15],RW,default=0x0, */
    H25_TXDRV_UPB_CALf,                      /* field,bit[12:8],RW,default=0x17, */
    H25_TXDRV_DN_CALf,                       /* field,bit[7:3],RW,default=0x08, */
    H25_TX_PWM_ENf,                          /* field,bit[2:2],RW,default=0x0, */
    H25_TX_DIFFN_DRV_PULL_ENf,               /* field,bit[1:1],RW,default=0x0, */
    H25_TX_DIFFN_2TO1_PULL_ENf,              /* field,bit[0:0],RW,default=0x0, */
H25_TX_CSR55_ALLf,                       /* reg,default=0x0FFFFFFF */
    H25_TXDRV_DN_SCBf,                       /* field,bit[27:0],RWW,default=0xFFFFFFF, */
H25_TX_CSR56_ALLf,                       /* reg,default=0x00000000 */
    H25_TXDRV_PRE1TAP_PWRDNBf,               /* field,bit[28],RWW,default=0x0, */
    H25_TXDRV_POST1TAP_PWRDNBf,              /* field,bit[27],RWW,default=0x0, */
    H25_TXDRV_POST1XTAP_PWRDNBf,             /* field,bit[26],RWW,default=0x0, */
    H25_TXDRV_POST2TAP_PWRDNBf,              /* field,bit[25],RW,default=0x0, */
    H25_TXDRV_PRE1_SELf,                     /* field,bit[24:18],RWW,default=0x00, */
    H25_TXDRV_POST1_SELf,                    /* field,bit[17:12],RWW,default=0x00, */
    H25_TXDRV_POST1X_SELf,                   /* field,bit[11:6],RWW,default=0x00, */
    H25_TXDRV_POST2_SELf,                    /* field,bit[5:0],RW,default=0x00, */
H25_TX_CSR57_ALLf,                       /* reg,default=0x3E500088 */
    H25_TXDRV_AMP_CTRLf,                     /* field,bit[29:25],RWW,default=0x1F, */
    H25_TXDRV_DETRX_VREFf,                   /* field,bit[24:22],RW,default=0x1, */
    H25_TXDRV_DETRX_PWRDNBf,                 /* field,bit[21:21],RWW,default=0x0, */
    H25_TXDRV_DETRX_DETTYPE_SELf,            /* field,bit[20:20],RW,default=0x1, */
    H25_TXDRV_DETRX_CTRLf,                   /* field,bit[19:17],RWW,default=0x0, */
    H25_TXDRV_DETRX_OUTf,                    /* field,bit[16:16],RO,default=0x0, */
    H25_TXDRV_IDLE_ENf,                      /* field,bit[11:11],RO,default=0x0, */
    H25_TXDRV_IDLE_UP_SELf,                  /* field,bit[10:7],RW,default=0x1, */
    H25_TXDRV_IDLE_DN_SELf,                  /* field,bit[6:3],RW,default=0x1, */
    H25_TXDRV_IDLE_DLYf,                     /* field,bit[2:0],RW,default=0x0, */
H25_TX_CSR58_ALLf,                       /* reg,default=0x00000000 */
    H25_TXDP_LPBK_PATH_PWRDNBf,              /* field,bit[15:15],RW,default=0x0, */
    H25_TX2RX_LPBK_LOCAL_PWRDNBf,            /* field,bit[14:14],RW,default=0x0, */
    H25_TXDP_LPBK_SELf,                      /* field,bit[13:13],RW,default=0x0, */
    H25_TXDRV_ATB_SELf,                      /* field,bit[10:8],RW,default=0x0, */
    H25_TXTOP_ATB_SELf,                      /* field,bit[7:6],RW,default=0x0, */
    H25_TXDRVLDO_ATB_SELf,                   /* field,bit[5:3],RW,default=0x0, */
    H25_TXCLKLDO_ATB_SELf,                   /* field,bit[2:0],RW,default=0x0, */
H25_TX_CSR59_ALLf,                       /* reg,default=0x00000000 */
    H25_TXDRV_DN_OCf,                        /* field,bit[27:0],RWW,default=0x0000000, */
H25_TX_CSR60_ALLf,                       /* reg,default=0x00004400 */
    H25_LVCCLDO_TX_VREF_SELf,                /* field,bit[15:12],RW,default=0x4, */
    H25_LVCCLDO_RX_VREF_SELf,                /* field,bit[11:8],RW,default=0x4, */
    H25_LVCCLDO_TX_BLEED_ENf,                /* field,bit[7:7],RW,default=0x0, */
    H25_LVCCLDO_RX_BLEED_ENf,                /* field,bit[6:6],RW,default=0x0, */
    H25_LVCCLDO_TX_ATB_SELf,                 /* field,bit[5:3],RW,default=0x0, */
    H25_LVCCLDO_RX_ATB_SELf,                 /* field,bit[2:0],RW,default=0x0, */
H25_TX_CSR61_ALLf,                       /* reg,default=0x00063230 */
    H25_DS_TX_DRVLDO_VREF_SELf,              /* field,bit[19:15],RW,default=0x0C, */
    H25_DS_TX_CLKLDO_VREF_SELf,              /* field,bit[14:10],RW,default=0x0C, */
    H25_DS_RX_CLKLDO_VREF_SELf,              /* field,bit[9:5],RW,default=0x11, */
    H25_DS_LDOBST_VREF_SELf,                 /* field,bit[4:0],RW,default=0x10, */
H25_TX_CSR62_ALLf,                       /* reg,default=0x00012A00 */
    H25_DDS_LDOBST_BYPASSf,                  /* field,bit[17:17],RW,default=0x0, */
    H25_DDS_CPUMP_CLKDIV2_SELf,              /* field,bit[16:16],RW,default=0x1, */
    H25_DDS_LDO_HTOL_ENf,                    /* field,bit[15:15],RW,default=0x0, */
    H25_DDS_ADC_PWRDNBf,                     /* field,bit[14:14],RW,default=0x0, */
    H25_DDS_ADC_RSTf,                        /* field,bit[13:13],RO,default=0x1, */
    H25_DDS_ADC_VREF_SELf,                   /* field,bit[11:11],RW,default=0x1, */
    H25_DDS_ADC_TEST_ENf,                    /* field,bit[10:10],RW,default=0x0, */
    H25_DDS_ADC_VCM_SELf,                    /* field,bit[9:8],RW,default=0x2, */
    H25_DDS_ADC_BITSTREAMOUTf,               /* field,bit[7:7],RO,default=0x0, */
    H25_DDS_COMP_PWRDNBf,                    /* field,bit[6:6],RW,default=0x0, */
    H25_DDS_COMP_MODE_SELf,                  /* field,bit[5:5],RW,default=0x0, */
    H25_DDS_COMP_OTB_SELf,                   /* field,bit[3:1],RW,default=0x0, */
    H25_DDS_COMP_OUTf,                       /* field,bit[0:0],RO,default=0x0, */
H25_TX_CSR63_ALLf,                       /* reg,default=0x00000000 */
    H25_DDS_BIASRCV_ICC_ATB_SELf,            /* field,bit[19:17],RW,default=0x0, */
    H25_DDS_BIASRCV_ICV_ATB_SELf,            /* field,bit[16:14],RW,default=0x0, */
    H25_DDS_LDOBST_ATB_SELf,                 /* field,bit[13:11],RW,default=0x0, */
    H25_DDS_SUPPLYHALF_ATB_SELf,             /* field,bit[10:9],RW,default=0x0, */
    H25_DDS_COMP_ATB_SELf,                   /* field,bit[8:6],RW,default=0x0, */
    H25_DDS_ATB_SELf,                        /* field,bit[5:3],RW,default=0x0, */
    H25_DDS_ADC_ATB_SELf,                    /* field,bit[2:0],RW,default=0x0, */
H25_RX_CSR0_ALLf,                        /* reg,default=0x00000000 */
    H25_RX_DIG_SLICE_IDf,                    /* field,bit[5:3],RO,default=0x0, */
    H25_RX_ANA_SLICE_IDf,                    /* field,bit[2:0],RO,default=0x0, */
H25_RX_CSR1_ALLf,                        /* reg,default=0x00000000 */
    H25_RX_FSM_OPERAND_Lf,                   /* field,bit[31:16],RWW,default=0x0000, */
    H25_RX_FSM_OPERAND_Rf,                   /* field,bit[15:0],RWW,default=0x0000, */
H25_RX_CSR2_ALLf,                        /* reg,default=0x40000000 */
    H25_RX_FSM_PAGE_SELf,                    /* field,bit[30:28],RO,default=0x4, */
    H25_RX_FSM_SRAM_OFST_ADDRf,              /* field,bit[27:14],RW,default=0x0000, */
    H25_RX_FSM_CSR_OFST_ADDRf,               /* field,bit[13:0],RO,default=0x0000, */
H25_RX_CSR3_ALLf,                        /* reg,default=0x00000000 */
    H25_RX_FSM_STARTf,                       /* field,bit[14:14],RWW,default=0x0, */
    H25_RX_FSM_START_ADDRf,                  /* field,bit[13:0],RW,default=0x0000, */
H25_RX_CSR4_ALLf,                        /* reg,default=0x00000000 */
    H25_RX_FSM_CALC_RESULTf,                 /* field,bit[31:0],RO,default=0x00000000, */
H25_RX_CSR5_ALLf,                        /* reg,default=0x00000000 */
    H25_RX_FSM_OPERATE_DATAf,                /* field,bit[31:0],RO,default=0x00000000, */
H25_RX_CSR6_ALLf,                        /* reg,default=0x00000000 */
    H25_RX_FSM_OPERATE_ADDRf,                /* field,bit[31:15],RO,default=0x00000, */
    H25_RX_FSM_CMD_POINTERf,                 /* field,bit[13:0],RO,default=0x0000, */
H25_RX_CSR7_ALLf,                        /* reg,default=0x00010000 */
    H25_RX_FSM_OPERATE_MASKf,                /* field,bit[31:22],RO,default=0x000, */
    H25_RX_FSM_OPERATORf,                    /* field,bit[20:17],RO,default=0x0, */
    H25_RX_FSM_DONEf,                        /* field,bit[16:16],RO,default=0x1, */
    H25_RX_FSM_CMDf,                         /* field,bit[15:8],RO,default=0x00, */
    H25_RX_FSM_STATUSf,                      /* field,bit[1:0],RO,default=0x0, */
H25_RX_CSR8_ALLf,                        /* reg,default=0x00000000 */
    H25_RX_FSM_STACK_ADDR1f,                 /* field,bit[27:14],RO,default=0x0000, */
    H25_RX_FSM_STACK_ADDR0f,                 /* field,bit[13:0],RO ,default=0x0000, */
H25_RX_CSR9_ALLf,                        /* reg,default=0x00000000 */
    H25_RX_FSM_STACK_ADDR3f,                 /* field,bit[27:14],RO,default=0x0000, */
    H25_RX_FSM_STACK_ADDR2f,                 /* field,bit[13:0],RO ,default=0x0000, */
H25_RX_CSR10_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_FSM_VARIABLE_Af,                  /* field,bit[31:0],RW,default=0x00000000, */
H25_RX_CSR11_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_FSM_VARIABLE_Bf,                  /* field,bit[31:0],RW,default=0x00000000, */
H25_RX_CSR12_ALLf,                       /* reg,default=0x00100000 */
    H25_RX_FSM_HOLD_ENf,                     /* field,bit[20:20],RWW,default=0x1, */
    H25_RX_FSM_STEP_DEBUGf,                  /* field,bit[19:19],RW,default=0x0, */
    H25_RX_FSM_CLRf,                         /* field,bit[18:18],RW,default=0x0, */
    H25_RX_FSM_TIMER_EXPf,                   /* field,bit[17:14],RW,default=0x0, */
    H25_RX_FSM_TIMER_BASEf,                  /* field,bit[13:0],RW,default=0x0000, */
H25_RX_CSR13_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_INIT_STATUSf,                     /* field,bit[24],RW,default=0x0, */
    H25_RX_PLL1_STATUSf,                     /* field,bit[23],RW,default=0x0, */
    H25_RX_PLL0_STATUSf,                     /* field,bit[22],RW,default=0x0, */
    H25_RX_ALL_SLICE_INIT_REQf,              /* field,bit[21],RO,default=0x0, */
    H25_RX_ALL_SLICE_PLL1_REQf,              /* field,bit[20],RO,default=0x0, */
    H25_RX_ALL_SLICE_PLL0_REQf,              /* field,bit[19],RO,default=0x0, */
    H25_RX_INIT_REQf,                        /* field,bit[18],RW,default=0x0, */
    H25_RX_PLL1_REQf,                        /* field,bit[17],RW,default=0x0, */
    H25_RX_PLL0_REQf,                        /* field,bit[16],RW,default=0x0, */
    H25_RX_FSM_INT3f,                        /* field,bit[15:12],RWW,default=0x0, */
    H25_RX_FSM_INT2f,                        /* field,bit[11:8],RWW,default=0x0, */
    H25_RX_FSM_INT1f,                        /* field,bit[7:4],RWW,default=0x0, */
    H25_RX_FSM_INT0f,                        /* field,bit[3:0],RWW,default=0x0, */
H25_RX_CSR14_ALLf,                       /* reg,default=0x0000000A */
    H25_RX_FSM_WAIT_FLAG_CTRLf,              /* field,bit[18:16],RW,default=0x0, */
    H25_RX_MARGIN_CNT_READYf,                /* field,bit[15],RWW,default=0x0, */
    H25_RX_FSM_CLR_ENf,                      /* field,bit[14:14],RWW,default=0x0, */
    H25_RX_FSM_SDPI_START_ADDRf,             /* field,bit[13:0],RW,default=0x000A, */
H25_RX_CSR15_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_FSM_CURR_FWf,                     /* field,bit[30:28],RO,default=0x0, */
    H25_RX_CURR_RATE_STATUSf,                /* field,bit[27:22],RW,default=0x00, */
    H25_RX_CURR_POWER_STATUSf,               /* field,bit[21:18],RW,default=0x0, */
    H25_RX_SDPI_READYf,                      /* field,bit[17],RW,default=0x0, */
    H25_RX_SDPI_EVENT_STATUSf,               /* field,bit[16:1],RW,default=0x0000, */
    H25_RX_SDPI_EVENT_ACKf,                  /* field,bit[0:0],RW,default=0x0, */
H25_RX_CSR16_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_SDPI_EVENT_CMD_PINf,              /* field,bit[31:0],RO,default=0x00000000, */
H25_RX_CSR17_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_SDPI_EVENT_CMDf,                  /* field,bit[31:0],RWW,default=0x00000000, */
H25_RX_CSR18_ALLf,                       /* reg,default=0x12000000 */
    H25_RX_SDPI_PHY_MODE_PIN_ENf,            /* field,bit[30],RW,default=0x0, */
    H25_RX_SDPI_RESET_PIN_ENf,               /* field,bit[29],RW,default=0x0, */
    H25_RX_SDPI_EVENT_PIN_ENf,               /* field,bit[28],RW,default=0x1, */
    H25_RX_SDPI_RESET_FSM_ENf,               /* field,bit[27],RW,default=0x0, */
    H25_RX_SDPI_EVENT_FSM_ENf,               /* field,bit[26:18],RW,default=0x080, */
    H25_RX_SDPI_MODEf,                       /* field,bit[17:14],RW,default=0x0, */
    H25_RX_SDPI_RESETf,                      /* field,bit[13:13],RW,default=0x0, */
    H25_RX_SDPI_EVENT_REQf,                  /* field,bit[12:12],RWW,default=0x0, */
    H25_RX_SDPI_MODE_STATUSf,                /* field,bit[11:8],RO,default=0x0, */
    H25_RX_SDPI_RESET_STATUSf,               /* field,bit[7:7],RO,default=0x0, */
    H25_RX_SDPI_EVENT_ENABLE_STATUSf,        /* field,bit[6:6],RO,default=0x0, */
    H25_RX_SDPI_MODE_PINf,                   /* field,bit[5:2],RO,default=0x0, */
    H25_RX_SDPI_RESET_PINf,                  /* field,bit[1:1],RO,default=0x0, */
    H25_RX_SDPI_EVENT_ENABLE_PINf,           /* field,bit[0:0],RO,default=0x0, */
H25_RX_CSR19_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_SPARE_INf,                        /* field,bit[3:2],RO,default=0x0, */
    H25_RX_SPARE_OUTf,                       /* field,bit[1:0],RW,default=0x0, */
H25_RX_CSR20_ALLf,                       /* reg,default=0x00000000 */
H25_RX_CSR21_ALLf,                       /* reg,default=0x00003800 */
    H25_RX_RWREG_CLK_ONLINE_ENf,             /* field,bit[18],RWW,default=0x0, */
    H25_RX_SPINECLK_SELf,                    /* field,bit[17],RO,default=0x0, */
    H25_RX_CM_COARSE_ALIGN_CLK_ENf,          /* field,bit[16],RW,default=0x0, */
    H25_RX_RX2TX_PARLPBK_CLK_ENf,            /* field,bit[15],RW,default=0x0, */
    H25_RX_PRBS_CLK_ENf,                     /* field,bit[14],RW,default=0x0, */
    H25_RX_ICLK_ENf,                         /* field,bit[13],RW,default=0x1, */
    H25_RX_DCLK_ENf,                         /* field,bit[12],RW,default=0x1, */
    H25_RX_REFCLK_ENf,                       /* field,bit[11],RW,default=0x1, */
    H25_RX_LFSIGDET_CLK_ENf,                 /* field,bit[10],RW,default=0x0, */
    H25_RX_DLOS_CLK_ENf,                     /* field,bit[9],RW,default=0x0, */
    H25_RX_EYEMONITOR_CLK_ENf,               /* field,bit[8],RW,default=0x0, */
    H25_RX_LATCH_START_ENf,                  /* field,bit[7],RW,default=0x0, */
    H25_RX_OCLK_ENf,                         /* field,bit[6],RW,default=0x0, */
    H25_RX_PCLK_GATEf,                       /* field,bit[5],RW,default=0x0, */
    H25_RX_PCLK_ENf,                         /* field,bit[4],RW,default=0x0, */
    H25_RX_HFSIGDET_CLK_ENf,                 /* field,bit[3],RW,default=0x0, */
    H25_RX_HFSIGDET_CLK_GATEf,               /* field,bit[2],RW,default=0x0, */
    H25_RX_WCLK_ENf,                         /* field,bit[1],RW,default=0x0, */
    H25_RX_WCLK_GATEf,                       /* field,bit[0],RW,default=0x0, */
H25_RX_CSR22_ALLf,                       /* reg,default=0x000000FF */
    H25_RX_EYEMONITOR_SOFT_RSTNf,            /* field,bit[7:7],RW,default=0x1, */
    H25_RX_CALIB_SOFT_RSTNf,                 /* field,bit[6:6],RW,default=0x1, */
    H25_RX_FSM_SOFT_RSTNf,                   /* field,bit[5:5],RW,default=0x1, */
    H25_RX_PRBS_SOFT_RSTNf,                  /* field,bit[4:4],RW,default=0x1, */
    H25_RX_SOFT_RSTNf,                       /* field,bit[3:3],RW,default=0x1, */
    H25_RX_CDR_SOFT_RSTNf,                   /* field,bit[2:2],RW,default=0x1, */
    H25_RX_LOS_SOFT_RSTNf,                   /* field,bit[1:1],RW,default=0x1, */
    H25_RX_GRBX_SOFT_RSTNf,                  /* field,bit[0:0],RW,default=0x1, */
H25_RX_CSR23_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_PRBS_ENf,                         /* field,bit[23:23],RW,default=0x0, */
    H25_RX_PRBS_CHK_MODEf,                   /* field,bit[22:22],RW,default=0x0, */
    H25_RX_PRBS_ERROR_READ_CLEARf,           /* field,bit[21:21],RW,default=0x0, */
    H25_RX_PRBS_PATT_SELf,                   /* field,bit[20:16],RW,default=0x00, */
    H25_RX_PRBS_ERRCNT_EXPf,                 /* field,bit[15:12],RO,default=0x0, */
    H25_RX_PRBS_ERRCNT_MTSf,                 /* field,bit[11:1],RO,default=0x000, */
    H25_RX_PRBS_ERROR_STATUSf,               /* field,bit[0:0],RO,default=0x0, */
H25_RX_CSR24_ALLf,                       /* reg,default=0x01818000 */
    H25_RX_DLOS_DETf,                        /* field,bit[31],RO,default=0x0, */
    H25_RX_LFLOS_DETf,                       /* field,bit[30],RO,default=0x0, */
    H25_RX_HFLOS_DETf,                       /* field,bit[29],RO,default=0x0, */
    H25_RX_OOBLOS_DETf,                      /* field,bit[28],RO,default=0x0, */
    H25_RX_LOS_DETf,                         /* field,bit[27],RO,default=0x0, */
    H25_RX_LOS_OOB_WINf,                     /* field,bit[26:23],RW,default=0x3, */
    H25_RX_LOS_OOB_WIN_THRf,                 /* field,bit[22:14],RW,default=0x006, */
    H25_RX_LOS_ENf,                          /* field,bit[13],RW,default=0x0, */
    H25_RX_LOS_HFSIG_ENf,                    /* field,bit[12],RW,default=0x0, */
    H25_RX_LOS_DLOS_ENf,                     /* field,bit[11],RW,default=0x0, */
    H25_RX_LOS_OOB_ENf,                      /* field,bit[10],RW,default=0x0, */
    H25_RX_LOS_EIOS_ENDf,                    /* field,bit[9],RW,default=0x0, */
    H25_RX_LFLOS_HISTORYf,                   /* field,bit[8],RO,default=0x0, */
    H25_RX_LOS_MODEf,                        /* field,bit[7:6],RW,default=0x0, */
    H25_RX_LOS_DLOS_WINf,                    /* field,bit[5:3],RW,default=0x0, */
    H25_RX_LOS_DLOS_THRf,                    /* field,bit[2:0],RW,default=0x0, */
H25_RX_CSR25_ALLf,                       /* reg,default=0x08002606 */
    H25_RX_LOS_HFSIGDET_WIN1f,               /* field,bit[27:24],RW,default=0x8, */
    H25_RX_LOS_HFSIGDET_WIN1_THRf,           /* field,bit[23:13],RW,default=0x001, */
    H25_RX_LOS_HFSIGDET_WIN2f,               /* field,bit[12:9],RW,default=0x3, */
    H25_RX_LOS_HFSIGDET_WIN2_THRf,           /* field,bit[8:0],RW,default=0x006, */
H25_RX_CSR26_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_GRBX_MPHYG1G2_ENf,                /* field,bit[3],RW,default=0x0, */
    H25_RX_GRBX_POLARITY_PIN_ENf,            /* field,bit[2],RW,default=0x0, */
    H25_RX_GRBX_POLARITYf,                   /* field,bit[1],RW,default=0x0, */
    H25_RX_GRBX_TX2RX_PARALPBK_ENf,          /* field,bit[0],RW,default=0x0, */
H25_RX_CSR27_ALLf,                       /* reg,default=0x00000011 */
    H25_RX_POLARITY_STATUSf,                 /* field,bit[13],RO,default=0x0, */
    H25_RX_POLARITY_FROMPINf,                /* field,bit[12],RO,default=0x0, */
    H25_RX_PCS_RCV_EIOS_HISTORYf,            /* field,bit[11],RWW,default=0x0, */
    H25_RX_PCS_SYMBOL_UNLOCK_HISTORYf,       /* field,bit[10],RWW,default=0x0, */
    H25_RX_DC_AC_SELf,                       /* field,bit[9],RW,default=0x0, */
    H25_RX_DC_AC_SEL_FROMPINf,               /* field,bit[8],RO,default=0x0, */
    H25_RX_TERM_CTRL_50OHM_FROMPINf,         /* field,bit[7],RO,default=0x0, */
    H25_RX_PCS_SYMBOL_LOCKf,                 /* field,bit[6],RO,default=0x0, */
    H25_RX_PCS_RCV_EIOSf,                    /* field,bit[5],RO,default=0x0, */
    H25_RX_TERM_FLOATING_EN_50OHMf,          /* field,bit[4],RW,default=0x1, */
    H25_RX_TERM_CTRL_50OHM_PIN_ENf,          /* field,bit[3],RW,default=0x0, */
    H25_RX_DC_AC_SEL_PIN_ENf,                /* field,bit[2],RW,default=0x0, */
    H25_RX_TERM_CTRLf,                       /* field,bit[1:0],RWW,default=0x1, */
H25_RX_CSR28_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_WIDTHf,                           /* field,bit[21:19],RW,default=0x0, */
    H25_RX_SDPI_DATA_VALIDf,                 /* field,bit[18:11],RW,default=0x00, */
    H25_RX_CDR_CE_PHS_OFSTf,                 /* field,bit[10:4],RW,default=0x00, */
    H25_RX_LFDATA_ENABLEf,                   /* field,bit[3],RW,default=0x0, */
    H25_RX_CDR_CE_PHS_ADJUST_REQf,           /* field,bit[2],RWW,default=0x0, */
    H25_RX_CDR_DCLK_DIV_COEFFf,              /* field,bit[1:0],RW,default=0x0, */
H25_RX_CSR29_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_CDR_PPM_DET_UNLOCK_THf,           /* field,bit[31:20],RW,default=0x000, */
    H25_RX_CDR_PPM_DET_TARGET_VALUEf,        /* field,bit[19:0],RW,default=0x00000, */
H25_RX_CSR30_ALLf,                       /* reg,default=0x00007E08 */
    H25_RX_CDR_PPM_DET_REF_TIMERf,           /* field,bit[30:15],RW,default=0x0000, */
    H25_RX_CDR_F_INTG_SAT_ENf,               /* field,bit[14],RW,default=0x1, */
    H25_RX_CDR_F_INTG_SAT_HIGH_THf,          /* field,bit[13:9],RW,default=0x1F, */
    H25_RX_CDR_F_INTG_SAT_LOW_THf,           /* field,bit[8:4],RW,default=0x00, */
    H25_RX_CDR_SSC_CANCEL_ENf,               /* field,bit[3],RW,default=0x1, */
    H25_RX_CDR_SSC_CANCEL_Kf,                /* field,bit[2:0],RW,default=0x0, */
H25_RX_CSR31_ALLf,                       /* reg,default=0x0000000C */
    H25_RX_CDR_F_INTG_MSB_6BITf,             /* field,bit[27:22],RO,default=0x00, */
    H25_RX_CDR_F_INTG_PRESET_CODEf,          /* field,bit[21:10],RW,default=0x000, */
    H25_RX_CDR_TEST_MODE_ENf,                /* field,bit[9],RW,default=0x0, */
    H25_RX_CDR_CLOSED_LOOP_EN_IN_TEST_MODEf, /* field,bit[8],RW,default=0x0, */
    H25_RX_CDR_PD_ON_IN_TEST_MODEf,          /* field,bit[7],RW,default=0x0, */
    H25_RX_CDR_F_INTG_CFG_IN_TEST_MODEf,     /* field,bit[6],RW,default=0x0, */
    H25_RX_CDR_KI_FINEf,                     /* field,bit[5:3],RW,default=0x1, */
    H25_RX_CDR_KI_COARSEf,                   /* field,bit[2:0],RW,default=0x4, */
H25_RX_CSR32_ALLf,                       /* reg,default=0x040401CE */
    H25_RX_CDR_HARD_ENf,                     /* field,bit[30],RO,default=0x0, */
    H25_RX_CDR_HARD_EN_SELf,                 /* field,bit[29],RW,default=0x0, */
    H25_RX_CDR_HARD_EN_MASKf,                /* field,bit[28],RW,default=0x0, */
    H25_RX_CDR_SOFT_ENf,                     /* field,bit[27],RW,default=0x0, */
    H25_RX_CDR_AUTO_RELOCK_ENf,              /* field,bit[26],RW,default=0x1, */
    H25_RX_CDR_DYNAMIC_CTRL_STEP_TIMEf,      /* field,bit[25:18],RW,default=0x01, */
    H25_RX_CDR_COARSE_LOCK_TIMEf,            /* field,bit[17:6],RW,default=0x007, */
    H25_RX_CDR_KP_FINEf,                     /* field,bit[5:3],RW,default=0x1, */
    H25_RX_CDR_KP_COARSEf,                   /* field,bit[2:0],RW,default=0x6, */
H25_RX_CSR33_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_CDR_CM_PHS_ADJUST_DONEf,          /* field,bit[17],RO,default=0x0, */
    H25_RX_CDR_COMMON_PHS_ADJUST_REQf,       /* field,bit[16],RWW,default=0x0, */
    H25_RX_CDR_COMMON_PHS_OFSTf,             /* field,bit[15:9],RW,default=0x00, */
    H25_RX_CDR_CM_PHS_ADJUST_REQf,           /* field,bit[8],RWW,default=0x0, */
    H25_RX_CDR_CM_PHS_OFSTf,                 /* field,bit[7:0],RWW,default=0x00, */
H25_RX_CSR34_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_CDR_RO_REFRESH_ENf,               /* field,bit[24],RW,default=0x0, */
    H25_RX_CDR_FSM_CURR_STATUSf,             /* field,bit[23:21],RO,default=0x0, */
    H25_RX_CDR_MON_PHASE_CODE_BINf,          /* field,bit[20:14],RO,default=0x00, */
    H25_RX_CDR_EDG_PHASE_CODE_BINf,          /* field,bit[13:7],RO,default=0x00, */
    H25_RX_CDR_CEN_PHASE_CODE_BINf,          /* field,bit[6:0],RO,default=0x00, */
H25_RX_CSR35_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_CDR_STUCK_DET_HIGH_THf,           /* field,bit[27:22],RW,default=0x00, */
    H25_RX_CDR_STUCK_DET_LOW_THf,            /* field,bit[21:16],RW,default=0x00, */
    H25_RX_CDR_STUCK_DET_PERD_THf,           /* field,bit[15:10],RW,default=0x00, */
    H25_RX_CDR_STUCK_DET_PERDf,              /* field,bit[9:2],RW,default=0x00, */
    H25_RX_CDR_STUCK_DET_MODEf,              /* field,bit[1],RW,default=0x0, */
    H25_RX_CDR_STUCK_DET_ENf,                /* field,bit[0],RW,default=0x0, */
H25_RX_CSR36_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_CDR_PPM_DET_UNLOCK_CNT_READ_CLEARf, /* field,bit[31],RW,default=0x0, */
    H25_RX_CDR_PPM_DET_UNLOCK_CNTf,          /* field,bit[30:27],RO,default=0x0, */
    H25_RX_CDR_PPM_DET_UNLOCK_FLAG_MASKf,    /* field,bit[26],RW,default=0x0, */
    H25_RX_CDR_PPM_DET_ENf,                  /* field,bit[25],RW,default=0x0, */
    H25_RX_CDR_PPM_DET_RESULTf,              /* field,bit[24:5],RO,default=0x00000, */
    H25_RX_CDR_STUCK_DET_UNLOCK_CNT_READ_CLEARf, /* field,bit[4],RW,default=0x0, */
    H25_RX_CDR_STUCK_DET_UNLOCK_CNTf,        /* field,bit[3:0],RO,default=0x0, */
H25_RX_CSR37_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_CDR_SJ_INJ_FREQ_CFGf,             /* field,bit[28:13],RW,default=0x0000, */
    H25_RX_CDR_SJ_INJ_AMP_CFGf,              /* field,bit[12:8],RW,default=0x00, */
    H25_RX_CDR_SJ_INJ_ENf,                   /* field,bit[7],RW,default=0x0, */
    H25_RX_CDR_PPM_INJ_ENf,                  /* field,bit[6],RW,default=0x0, */
    H25_RX_CDR_PPM_INJ_AMP_CFGf,             /* field,bit[5:0],RW,default=0x00, */
H25_RX_CSR38_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_WCLK_C2M_EARLYf,                  /* field,bit[11],RO,default=0x0, */
    H25_RX_WCLK_C2M_LATEf,                   /* field,bit[10],RO,default=0x0, */
    H25_RX_CM_COARSE_ALIGN_DONEf,            /* field,bit[9],RO,default=0x0, */
    H25_RX_CM_COARSE_ALIGN_MODEf,            /* field,bit[8],RW,default=0x0, */
    H25_RX_CM_POLARITYf,                     /* field,bit[7],RW,default=0x0, */
    H25_RX_CM_COARSE_ALIGN_STEPf,            /* field,bit[6:5],RW,default=0x0, */
    H25_RX_CM_COARSE_ALIGN_WAIT_TIMEf,       /* field,bit[4:1],RW,default=0x0, */
    H25_RX_CM_COARSE_ALIGN_ENf,              /* field,bit[0],RW,default=0x0, */
H25_RX_CSR39_ALLf,                       /* reg,default=0x00000012 */
    H25_RX_TRP_DET_STATUSf,                  /* field,bit[6],RWW,default=0x0, */
    H25_RX_TRP_DET_THRf,                     /* field,bit[5:3],RW,default=0x2, */
    H25_RX_TRP_DET_WINf,                     /* field,bit[2:1],RW,default=0x1, */
    H25_RX_TRP_DET_ENf,                      /* field,bit[0],RW,default=0x0, */
H25_RX_CSR40_ALLf,                       /* reg,default=0x00000000 */
H25_RX_CSR41_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_LMS_TAP1_POLARITYf,               /* field,bit[31],RW,default=0x0, */
    H25_RX_LMS_TAP2_POLARITYf,               /* field,bit[30],RW,default=0x0, */
    H25_RX_LMS_DLEV_POLARITYf,               /* field,bit[29],RW,default=0x0, */
    H25_RX_LMS_DLEV_LIMITf,                  /* field,bit[28:21],RW,default=0x00, */
    H25_RX_LMS_TAP1_LIMITf,                  /* field,bit[20:13],RW,default=0x00, */
    H25_RX_LMS_TAP2_LIMITf,                  /* field,bit[12:7],RW,default=0x00, */
    H25_RX_LMS_MUf,                          /* field,bit[6:3],RW,default=0x0, */
    H25_RX_LMS_ENf,                          /* field,bit[2:0],RW,default=0x0, */
H25_RX_CSR42_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_LMS_EN_MODEf,                     /* field,bit[18],RW,default=0x0, */
    H25_RX_LMS_DLEV_TAP1_UPDATE_MODEf,       /* field,bit[17],RW,default=0x0, */
    H25_RX_DLEV_CLRf,                        /* field,bit[16],RW,default=0x0, */
    H25_RX_LMS_CONV_VTH0f,                   /* field,bit[15:12],RW,default=0x0, */
    H25_RX_LMS_CONV_VTH1f,                   /* field,bit[11:8],RW,default=0x0, */
    H25_RX_LMS_CONV_VTH2f,                   /* field,bit[7:4],RW,default=0x0, */
    H25_RX_LMS_CONV_WINf,                    /* field,bit[3:0],RW,default=0x0, */
H25_RX_CSR43_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_LMS_DONEf,                        /* field,bit[27],RWW,default=0x0, */
    H25_RX_DLEV_CONV_DONEf,                  /* field,bit[26],RO,default=0x0, */
    H25_RX_TAP1_CONV_DONEf,                  /* field,bit[25],RO,default=0x0, */
    H25_RX_TAP2_CONV_DONEf,                  /* field,bit[24],RO,default=0x0, */
    H25_RX_CEN_DLEVf,                        /* field,bit[23:16],RWW,default=0x00, */
    H25_RX_CEN_TAP1f,                        /* field,bit[15:7],RWW,default=0x000, */
    H25_RX_CEN_TAP2f,                        /* field,bit[6:0],RWW,default=0x00, */
H25_RX_CSR44_ALLf,                       /* reg,default=0x000000A8 */
    H25_RX_EYESCAN_INIT_PHASE_OFFSETf,       /* field,bit[31:25],RW,default=0x00, */
    H25_RX_EYESCAN_INIT_VOLTAGE_OFFSETf,     /* field,bit[24:16],RW,default=0x000, */
    H25_RX_EYESCAN_BITMASK_SELf,             /* field,bit[15:12],RW,default=0x0, */
    H25_RX_EYESCAN_PATTERN0f,                /* field,bit[11:9],RW,default=0x0, */
    H25_RX_EYESCAN_PATTERN1f,                /* field,bit[8:6],RW,default=0x2, */
    H25_RX_EYESCAN_MASKf,                    /* field,bit[5:3],RW,default=0x5, */
    H25_RX_EYESCAN_MODEf,                    /* field,bit[2:1],RW,default=0x0, */
    H25_RX_EYESCAN_STARTf,                   /* field,bit[0],RWW,default=0x0, */
H25_RX_CSR45_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_EYESCAN_WINf,                     /* field,bit[27:23],RW,default=0x00, */
    H25_RX_EYESCAN_THRf,                     /* field,bit[22:0],RW,default=0x000000, */
H25_RX_CSR46_ALLf,                       /* reg,default=0x05400000 */
    H25_RX_EYESCAN_MVISI_SELf,               /* field,bit[31:27],RW,default=0x00, */
    H25_RX_EYESCAN_PATH_SELECTf,             /* field,bit[26:23],RW,default=0xA, */
    H25_RX_EYESCAN_PHASE_AUTO_ENf,           /* field,bit[22],RW,default=0x1, */
    H25_RX_EYESCAN_CONTINE_ENf,              /* field,bit[21],RW,default=0x0, */
    H25_RX_EYESCAN_WAIT_MON_TIMERf,          /* field,bit[20:17],RW,default=0x0, */
    H25_RX_EYESCAN_PATH_UPDATE_ENf,          /* field,bit[16],RW,default=0x0, */
    H25_RX_EYESCAN_PATTERN_UPDATE_ENf,       /* field,bit[15],RW,default=0x0, */
    H25_RX_EYESCAN_RECOVER_ENf,              /* field,bit[14],RW,default=0x0, */
    H25_RX_EYESCAN_LOS_THRf,                 /* field,bit[13:5],RW,default=0x000, */
    H25_RX_EYESCAN_CORNERGRDENf,             /* field,bit[4],RW,default=0x0, */
    H25_RX_EYESCAN_H0_POLARITYf,             /* field,bit[3],RW,default=0x0, */
    H25_RX_EYESCAN_H1_POLARITYf,             /* field,bit[2],RW,default=0x0, */
    H25_RX_EYESCAN_LOS_ENf,                  /* field,bit[1],RW,default=0x0, */
    H25_RX_EYESCAN_CLRf,                     /* field,bit[0],RWW,default=0x0, */
H25_RX_CSR47_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_EYESCAN_PATTERN_UPDATE_MODEf,     /* field,bit[24],RW,default=0x0, */
    H25_RX_EYESCAN_FSM_CLR_ENf,              /* field,bit[23],RW,default=0x0, */
    H25_RX_EYESCAN_INIT_STEPf,               /* field,bit[22:20],RW,default=0x0, */
    H25_RX_EYESCAN_INIT_BYPASSf,             /* field,bit[19],RW,default=0x0, */
    H25_RX_EYESCAN_INIT_DIRf,                /* field,bit[18],RW,default=0x0, */
    H25_RX_EYESCAN_MAXf,                     /* field,bit[17:9],RW,default=0x000, */
    H25_RX_EYESCAN_MINf,                     /* field,bit[8:0],RW,default=0x000, */
H25_RX_CSR48_ALLf,                       /* reg,default=0x80000000 */
    H25_RX_EYESCAN_DONEf,                    /* field,bit[31],RO,default=0x1, */
    H25_RX_EYESCAN_ERR_RATEf,                /* field,bit[30:0],RO,default=0x00000000, */
H25_RX_CSR49_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_EYESCAN_CORNER0f,                 /* field,bit[17:9],RO,default=0x000, */
    H25_RX_EYESCAN_CORNER1f,                 /* field,bit[8:0],RO,default=0x000, */
H25_RX_CSR50_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_EYESCAN_ISIM3f,                   /* field,bit[31:16],RO,default=0x0000, */
    H25_RX_EYESCAN_ISIM2f,                   /* field,bit[15:0],RO,default=0x0000, */
H25_RX_CSR51_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_EYESCAN_ISIM1f,                   /* field,bit[31:16],RO,default=0x0000, */
    H25_RX_EYESCAN_ISI0f,                    /* field,bit[15:0],RO,default=0x0000, */
H25_RX_CSR52_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_EYESCAN_ISI1f,                    /* field,bit[31:16],RO,default=0x0000, */
    H25_RX_EYESCAN_ISI2f,                    /* field,bit[15:0],RO,default=0x0000, */
H25_RX_CSR53_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_EYESCAN_ISI3f,                    /* field,bit[31:16],RO,default=0x0000, */
    H25_RX_EYESCAN_ISI4f,                    /* field,bit[15:0],RO,default=0x0000, */
H25_RX_CSR54_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_EYESCAN_ISI5f,                    /* field,bit[31:16],RO,default=0x0000, */
    H25_RX_EYESCAN_ISI6f,                    /* field,bit[15:0],RO,default=0x0000, */
H25_RX_CSR55_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_EYESCAN_ISI7f,                    /* field,bit[31:16],RO,default=0x0000, */
    H25_RX_EYESCAN_ISI8f,                    /* field,bit[15:0],RO,default=0x0000, */
H25_RX_CSR56_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_EMCTRL_CURR_STf,                  /* field,bit[18:16],RO,default=0x0, */
    H25_RX_EYESCAN_MVISIf,                   /* field,bit[15:0],RO,default=0x0000, */
H25_RX_CSR57_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_EYESCAN_DFE_VTH_OFFSET_2f,        /* field,bit[17:9],RWW,default=0x000, */
    H25_RX_EYESCAN_DFE_VTH_OFFSET_1f,        /* field,bit[8:0],RWW,default=0x000, */
H25_RX_CSR58_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_CALIB_PWM_HSDECT_DETE_BIT1_NUMf,  /* field,bit[31:16],RO,default=0x0000, */
    H25_RX_CALIB_DETE_BIT1_NUMf,             /* field,bit[15:0],RO,default=0x0000, */
H25_RX_CSR59_ALLf,                       /* reg,default=0x0007F000 */
    H25_RX_CALIB_WARNINGf,                   /* field,bit[31:31],RO,default=0x0, */
    H25_RX_CALIB_DONEf,                      /* field,bit[30:30],RO,default=0x0, */
    H25_RX_CALIB_STATUSf,                    /* field,bit[29:27],RO,default=0x0, */
    H25_RX_CALIB_CODE_MINf,                  /* field,bit[26:19],RW,default=0x00, */
    H25_RX_CALIB_CODE_MAXf,                  /* field,bit[18:11],RW,default=0xFE, */
    H25_RX_CALIB_MAX_MIN_CODE_SELf,          /* field,bit[10:10],RW,default=0x0, */
    H25_RX_CALIB_SELf,                       /* field,bit[9:6],RWW,default=0x0, */
    H25_RX_CALIB_WINDOWf,                    /* field,bit[5:4],RW,default=0x0, */
    H25_RX_CALIB_DIRECTIONf,                 /* field,bit[3:3],RW,default=0x0, */
    H25_RX_CALIB_MODEf,                      /* field,bit[2:2],RW,default=0x0, */
    H25_RX_CALIB_DETE_STARTf,                /* field,bit[1:1],RWW,default=0x0, */
    H25_RX_CALIB_STARTf,                     /* field,bit[0:0],RW,default=0x0, */
H25_RX_CSR60_ALLf,                       /* reg,default=0x0000000A */
    H25_RX_DFE_CEN_WAIT_TIMEf,               /* field,bit[17:16],RW,default=0x0, */
    H25_RX_CALIB_TIMER_EXPf,                 /* field,bit[14:14],RW,default=0x0, */
    H25_RX_CALIB_TIMERf,                     /* field,bit[13:0],RW,default=0x000A, */
H25_RX_CSR61_ALLf,                       /* reg,default=0x00000000 */
    H25_RXDFE_CEN_I_PLUS_LAT_OFST_DACf,      /* field,bit[15:8],RWW,default=0x00, */
    H25_RXDFE_CEN_I_MINUS_LAT_OFST_DACf,     /* field,bit[7:0],RWW,default=0x00, */
H25_RX_CSR62_ALLf,                       /* reg,default=0x00000000 */
    H25_RXDFE_CEN_IB_PLUS_LAT_OFST_DACf,     /* field,bit[31:24],RWW,default=0x00, */
    H25_RXDFE_CEN_IB_MINUS_LAT_OFST_DACf,    /* field,bit[23:16],RWW,default=0x00, */
    H25_RXDFE_CEN_Q_PLUS_LAT_OFST_DACf,      /* field,bit[15:8],RWW,default=0x00, */
    H25_RXDFE_CEN_Q_MINUS_LAT_OFST_DACf,     /* field,bit[7:0],RWW,default=0x00, */
H25_RX_CSR63_ALLf,                       /* reg,default=0x00000000 */
    H25_RXDFE_CEN_QB_PLUS_LAT_OFST_DACf,     /* field,bit[31:24],RWW,default=0x00, */
    H25_RXDFE_CEN_QB_MINUS_LAT_OFST_DACf,    /* field,bit[23:16],RWW,default=0x00, */
    H25_RXDFE_EDG_I_LAT_OFST_DACf,           /* field,bit[15:8],RWW,default=0x00, */
    H25_RXDFE_EDG_IB_LAT_OFST_DACf,          /* field,bit[7:0],RWW,default=0x00, */
H25_RX_CSR64_ALLf,                       /* reg,default=0x00000000 */
    H25_RXDFE_EDG_Q_LAT_OFST_DACf,           /* field,bit[31:24],RWW,default=0x00, */
    H25_RXDFE_EDG_QB_LAT_OFST_DACf,          /* field,bit[23:16],RWW,default=0x00, */
    H25_RXDFE_MON_I_LAT_OFST_DACf,           /* field,bit[15:8],RWW,default=0x00, */
    H25_RXDFE_MON_IB_LAT_OFST_DACf,          /* field,bit[7:0],RWW,default=0x00, */
H25_RX_CSR65_ALLf,                       /* reg,default=0x0000152A */
    H25_RXDFE_CEN_I_PLUS_LAT_OFST_DAC_CM_CODEf, /* field,bit[13:7],RW,default=0x2A, */
    H25_RXDFE_CEN_I_MINUS_LAT_OFST_DAC_CM_CODEf, /* field,bit[6:0],RW,default=0x2A, */
H25_RX_CSR66_ALLf,                       /* reg,default=0x054A952A */
    H25_RXDFE_CEN_IB_PLUS_LAT_OFST_DAC_CM_CODEf, /* field,bit[27:21],RW,default=0x2A, */
    H25_RXDFE_CEN_IB_MINUS_LAT_OFST_DAC_CM_CODEf, /* field,bit[20:14],RW,default=0x2A, */
    H25_RXDFE_CEN_Q_PLUS_LAT_OFST_DAC_CM_CODEf, /* field,bit[13:7],RW,default=0x2A, */
    H25_RXDFE_CEN_Q_MINUS_LAT_OFST_DAC_CM_CODEf, /* field,bit[6:0],RW,default=0x2A, */
H25_RX_CSR67_ALLf,                       /* reg,default=0x054A952A */
    H25_RXDFE_CEN_QB_PLUS_LAT_OFST_DAC_CM_CODEf, /* field,bit[27:21],RW,default=0x2A, */
    H25_RXDFE_CEN_QB_MINUS_LAT_OFST_DAC_CM_CODEf, /* field,bit[20:14],RW,default=0x2A, */
    H25_RXDFE_EDG_I_LAT_OFST_DAC_CM_CODEf,   /* field,bit[13:7],RW,default=0x2A, */
    H25_RXDFE_EDG_IB_LAT_OFST_DAC_CM_CODEf,  /* field,bit[6:0],RW,default=0x2A, */
H25_RX_CSR68_ALLf,                       /* reg,default=0x054A952A */
    H25_RXDFE_EGE_Q_LAT_OFST_DAC_CM_CODEf,   /* field,bit[27:21],RW,default=0x2A, */
    H25_RXDFE_DGE_QB_LAT_OFST_DAC_CM_CODEf,  /* field,bit[20:14],RW,default=0x2A, */
    H25_RXDFE_MON_I_LAT_OFST_DAC_CM_CODEf,   /* field,bit[13:7],RW,default=0x2A, */
    H25_RXDFE_MON_IB_LAT_OFST_DAC_CM_CODEf,  /* field,bit[6:0],RW,default=0x2A, */
H25_RX_CSR69_ALLf,                       /* reg,default=0x00005555 */
    H25_RXDFE_CEN_VTHMf,                     /* field,bit[15:8],RW,default=0x55, */
    H25_RXDFE_CEN_VTHPf,                     /* field,bit[7:0],RW,default=0x55, */
H25_RX_CSR70_ALLf,                       /* reg,default=0x55555555 */
    H25_RXDFE_MON_I_VTHP_CODEf,              /* field,bit[31:24],RW,default=0x55, */
    H25_RXDFE_MON_I_VTHM_CODEf,              /* field,bit[23:16],RW,default=0x55, */
    H25_RXDFE_MON_Q_VTHP_CODEf,              /* field,bit[15:8],RW,default=0x55, */
    H25_RXDFE_MON_Q_VTHM_CODEf,              /* field,bit[7:0],RW,default=0x55, */
H25_RX_CSR71_ALLf,                       /* reg,default=0x00000000 */
H25_RX_CSR72_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_SOFT_INT_SOURCEf,                 /* field,bit[9],RW,default=0x0, */
    H25_RX_SDPI_ERROR_INT_SOURCEf,           /* field,bit[8],RWW,default=0x0, */
    H25_RX_EYESCAN_LOS_INT_SOURCEf,          /* field,bit[7],RWW,default=0x0, */
    H25_RX_FSM_WAIT_OUT_FLAG_INT_SOURCEf,    /* field,bit[6],RWW,default=0x0, */
    H25_RX_FSM_APB_SLVERR_INT_SOURCEf,       /* field,bit[5],RWW,default=0x0, */
    H25_RX_FSM_POINTER_ERROR_INT_SOURCEf,    /* field,bit[4],RWW,default=0x0, */
    H25_RX_FSM_CMD_ERROR_INT_SOURCEf,        /* field,bit[3],RWW,default=0x0, */
    H25_RX_CALIB_INT_SOURCEf,                /* field,bit[2],RWW,default=0x0, */
    H25_RX_CDR_STUCK_DET_UNLOCK_INT_SOURCEf, /* field,bit[1],RWW,default=0x0, */
    H25_RX_CDR_PPM_DET_UNLOCK_INT_SOURCEf,   /* field,bit[0],RWW,default=0x0, */
H25_RX_CSR73_ALLf,                       /* reg,default=0x000003FF */
    H25_RX_DTB_SELf,                         /* field,bit[13:10],RW,default=0x0, */
    H25_RX_SOFT_INT_MASKf,                   /* field,bit[9],RW,default=0x1, */
    H25_RX_SDPI_ERROR_INT_MASKf,             /* field,bit[8],RW,default=0x1, */
    H25_RX_EYESCAN_LOS_INT_MASKf,            /* field,bit[7],RW,default=0x1, */
    H25_RX_FSM_WAIT_OUT_FLAG_INT_MASKf,      /* field,bit[6],RW,default=0x1, */
    H25_RX_FSM_APB_SLVERR_INT_MASKf,         /* field,bit[5],RW,default=0x1, */
    H25_RX_FSM_POINTER_ERROR_INT_MASKf,      /* field,bit[4],RW,default=0x1, */
    H25_RX_FSM_CMD_ERROR_INT_MASKf,          /* field,bit[3],RW,default=0x1, */
    H25_RX_CALIB_INT_MASKf,                  /* field,bit[2],RW,default=0x1, */
    H25_RX_CDR_STUCK_DET_UNLOCK_INT_MASKf,   /* field,bit[1],RW,default=0x1, */
    H25_RX_CDR_PPM_DET_UNLOCK_INT_MASKf,     /* field,bit[0],RW,default=0x1, */
H25_RX_CSR74_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_SOFT_INTf,                        /* field,bit[9],RO,default=0x0, */
    H25_RX_SDPI_ERROR_INTf,                  /* field,bit[8],RO,default=0x0, */
    H25_RX_EYESCAN_LOS_INTf,                 /* field,bit[7],RO,default=0x0, */
    H25_RX_FSM_WAIT_OUT_FLAG_INTf,           /* field,bit[6],RO,default=0x0, */
    H25_RX_FSM_APB_SLVERR_INTf,              /* field,bit[5],RO,default=0x0, */
    H25_RX_FSM_POINTER_ERROR_INTf,           /* field,bit[4],RO,default=0x0, */
    H25_RX_FSM_CMD_ERROR_INTf,               /* field,bit[3],RO,default=0x0, */
    H25_RX_CALIB_INTf,                       /* field,bit[2],RO,default=0x0, */
    H25_RX_CDR_STUCK_DET_UNLOCK_INTf,        /* field,bit[1],RO,default=0x0, */
    H25_RX_CDR_PPM_DET_UNLOCK_INTf,          /* field,bit[0],RO,default=0x0, */
H25_RX_CSR75_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_DIG_SPARE0f,                      /* field,bit[31:0],RW,default=0x00000000, */
H25_RX_CSR76_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_DIG_SPARE1f,                      /* field,bit[31:0],RW,default=0x00000000, */
H25_RX_CSR77_ALLf,                       /* reg,default=0x00000000 */
H25_RX_CSR78_ALLf,                       /* reg,default=0x00000000 */
H25_RX_CSR79_ALLf,                       /* reg,default=0x00000000 */
H25_RX_CSR80_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_SPAREf,                           /* field,bit[7:0],RW,default=0x00, */
H25_RX_CSR81_ALLf,                       /* reg,default=0x0000A800 */
    H25_RXCTLE_BYPASS_ENf,                   /* field,bit[27],RW,default=0x0, */
    H25_RXDFE_TAP2_PWRDNBf,                  /* field,bit[26],RW,default=0x0, */
    H25_RXDFE_MON_VTH_PWRDNBf,               /* field,bit[25],RW,default=0x0, */
    H25_RXDFE_CEN_TAP1_PWRDNBf,              /* field,bit[24],RW,default=0x0, */
    H25_RXDFE_CM_COARSEALIGN_ENf,            /* field,bit[23],RW,default=0x0, */
    H25_RXCLKLDO_BLEED_ENf,                  /* field,bit[22],RW,default=0x0, */
    H25_RXCLKLDO_PGATE_PWRDNBf,              /* field,bit[21],RW,default=0x0, */
    H25_RXCLKLDO_PWRDNBf,                    /* field,bit[20],RW,default=0x0, */
    H25_RXATT_VCM_PWRDNBf,                   /* field,bit[19],RW,default=0x0, */
    H25_RXCTLE_ICONSTGM_PWRDNBf,             /* field,bit[18],RW,default=0x0, */
    H25_RXCTLE_PWRDNBf,                      /* field,bit[17],RW,default=0x0, */
    H25_RXCTLE_EQ1_PWRDNBf,                  /* field,bit[16],RW,default=0x0, */
    H25_RXCTLE_EQ1_NEGC_ENf,                 /* field,bit[15],RW,default=0x1, */
    H25_RXCTLE_EQ2_PWRDNBf,                  /* field,bit[14],RW,default=0x0, */
    H25_RXCTLE_EQ2_NEGC_ENf,                 /* field,bit[13],RW,default=0x1, */
    H25_RXCTLE_VGA1_PWRDNBf,                 /* field,bit[12],RW,default=0x0, */
    H25_RXCTLE_VGA1_NEGC_ENf,                /* field,bit[11],RW,default=0x1, */
    H25_RXCTLE_MIDBAND_PWRDNBf,              /* field,bit[10],RW,default=0x0, */
    H25_RXSUMMER_PWRDNBf,                    /* field,bit[9],RW,default=0x0, */
    H25_RXSUMMER_CM_COMP_PWRDNBf,            /* field,bit[8],RW,default=0x0, */
    H25_RXSUMMER_I_PWRDNBf,                  /* field,bit[7],RW,default=0x0, */
    H25_RXSUMMER_Q_PWRDNBf,                  /* field,bit[6],RW,default=0x0, */
    H25_RXDFE_LAT_OFST_DAC_PWRDNBf,          /* field,bit[5],RW,default=0x0, */
    H25_RXDFE_I_TAP_PWRDNBf,                 /* field,bit[4],RW,default=0x0, */
    H25_RXDFE_Q_TAP_PWRDNBf,                 /* field,bit[3],RW,default=0x0, */
    H25_RXCP_DIV_PWRDNBf,                    /* field,bit[2],RW,default=0x0, */
    H25_RXCP_QDIV_PWRDNBf,                   /* field,bit[1],RW,default=0x0, */
    H25_RXCP_QDIV_CEN_PWRDNBf,               /* field,bit[0],RW,default=0x0, */
H25_RX_CSR82_ALLf,                       /* reg,default=0x00000000 */
    H25_RXPI_CEN_PI_I_PWRDNBf,               /* field,bit[20],RW,default=0x0, */
    H25_RXPI_CEN_PREDRV_I_PWRDNBf,           /* field,bit[19],RW,default=0x0, */
    H25_RXPI_CEN_PICORE_I_PWRDNBf,           /* field,bit[18],RW,default=0x0, */
    H25_RXPI_CEN_CML2CMOS_I_PWRDNBf,         /* field,bit[17],RW,default=0x0, */
    H25_RXPI_CEN_PI_Q_PWRDNBf,               /* field,bit[16],RW,default=0x0, */
    H25_RXPI_CEN_PREDRV_Q_PWRDNBf,           /* field,bit[15],RW,default=0x0, */
    H25_RXPI_CEN_PICORE_Q_PWRDNBf,           /* field,bit[14],RW,default=0x0, */
    H25_RXPI_CEN_CML2CMOS_Q_PWRDNBf,         /* field,bit[13],RW,default=0x0, */
    H25_RXCP_QDIV_EDG_I_PWRDNBf,             /* field,bit[12],RW,default=0x0, */
    H25_RXPI_EDG_PI_I_PWRDNBf,               /* field,bit[11],RW,default=0x0, */
    H25_RXPI_EDG_PREDRV_I_PWRDNBf,           /* field,bit[10],RW,default=0x0, */
    H25_RXPI_EDG_PREDRV_HALF_I_PWRDNBf,      /* field,bit[9],RW,default=0x0, */
    H25_RXPI_EDG_PICORE_I_PWRDNBf,           /* field,bit[8],RW,default=0x0, */
    H25_RXPI_EDG_PICORE_HALF_I_PWRDNBf,      /* field,bit[7],RW,default=0x0, */
    H25_RXPI_EDG_CML2CMOS_I_PWRDNBf,         /* field,bit[6],RW,default=0x0, */
    H25_RXPI_EDG_CML2CMOS_HALF_I_PWRDNBf,    /* field,bit[5],RW,default=0x0, */
    H25_RXDFE_CEN_MINUS_LAT_CLKI_PWRDNBf,    /* field,bit[4],RWW,default=0x0, */
    H25_RXDFE_CEN_PLUS_LAT_CLKI_PWRDNBf,     /* field,bit[3],RWW,default=0x0, */
    H25_RXDFE_CEN_MINUS_LAT_CLKQ_PWRDNBf,    /* field,bit[2],RWW,default=0x0, */
    H25_RXDFE_CEN_PLUS_LAT_CLKQ_PWRDNBf,     /* field,bit[1],RWW,default=0x0, */
    H25_RXCDR_PDIV_PWRDNBf,                  /* field,bit[0],RW,default=0x0, */
H25_RX_CSR83_ALLf,                       /* reg,default=0x00000000 */
    H25_RXCP_QDIV_EDG_Q_PWRDNBf,             /* field,bit[23],RW,default=0x0, */
    H25_RXCP_QDIV_EDG_THREE_QUARTERS_Q_PWRDNBf, /* field,bit[22],RW,default=0x0, */
    H25_RXCP_QDIV_EDG_HALF_Q_PWRDNBf,        /* field,bit[21],RW,default=0x0, */
    H25_RXCP_QDIV_EDG_QUARTER_Q_PWRDNBf,     /* field,bit[20],RW,default=0x0, */
    H25_RXPI_EDG_PI_Q_PWRDNBf,               /* field,bit[19],RW,default=0x0, */
    H25_RXPI_EDG_PREDRV_Q_PWRDNBf,           /* field,bit[18],RW,default=0x0, */
    H25_RXPI_EDG_PREDRV_S5_Q_PWRDNBf,        /* field,bit[17],RW,default=0x0, */
    H25_RXPI_EDG_PREDRV_S4_Q_PWRDNBf,        /* field,bit[16],RW,default=0x0, */
    H25_RXPI_EDG_PREDRV_S3_Q_PWRDNBf,        /* field,bit[15],RW,default=0x0, */
    H25_RXPI_EDG_PREDRV_HALF_Q_PWRDNBf,      /* field,bit[14],RW,default=0x0, */
    H25_RXPI_EDG_PREDRV_S2_Q_PWRDNBf,        /* field,bit[13],RW,default=0x0, */
    H25_RXPI_EDG_PREDRV_S1_Q_PWRDNBf,        /* field,bit[12],RW,default=0x0, */
    H25_RXPI_EDG_PICORE_Q_PWRDNBf,           /* field,bit[11],RW,default=0x0, */
    H25_RXPI_EDG_PICORE_THREE_QUARTERS_Q_PWRDNBf, /* field,bit[10],RW,default=0x0, */
    H25_RXPI_EDG_PICORE_HALF_Q_PWRDNBf,      /* field,bit[9],RW,default=0x0, */
    H25_RXPI_EDG_CML2CMOS_Q_PWRDNBf,         /* field,bit[8],RW,default=0x0, */
    H25_RXPI_EDG_CML2CMOS_HALF_Q_PWRDNBf,    /* field,bit[7],RW,default=0x0, */
    H25_RXPI_EDG_CML2CMOS_QUARTER_Q_PWRDNBf, /* field,bit[6],RW,default=0x0, */
    H25_RX_EDG_Q_PWRDNBf,                    /* field,bit[5],RWW,default=0x0, */
    H25_RX_EDG_QB_PWRDNBf,                   /* field,bit[4],RWW,default=0x0, */
    H25_RXDFE_EDG_LAT_CLKQ_PWRDNBf,          /* field,bit[3],RW,default=0x0, */
    H25_RXDEMUX_EDG_DIV_CLKQ_PWRDNBf,        /* field,bit[2],RW,default=0x0, */
    H25_RXDEMUX_EDG_Q_PWRDNBf,               /* field,bit[1],RWW,default=0x0, */
    H25_RXCDR_PD_EDG_Q_PWRDNBf,              /* field,bit[0],RW,default=0x0, */
H25_RX_CSR84_ALLf,                       /* reg,default=0x00000000 */
    H25_RX_CEN_I_PWRDNBf,                    /* field,bit[13],RWW,default=0x0, */
    H25_RX_CEN_IB_PWRDNBf,                   /* field,bit[12],RWW,default=0x0, */
    H25_RXDEMUX_CEN_DIV_CLKI_PWRDNBf,        /* field,bit[11],RW,default=0x0, */
    H25_RXDEMUX_CEN_I_PWRDNBf,               /* field,bit[10],RW,default=0x0, */
    H25_RX_CEN_Q_PWRDNBf,                    /* field,bit[9],RWW,default=0x0, */
    H25_RX_CEN_QB_PWRDNBf,                   /* field,bit[8],RWW,default=0x0, */
    H25_RXDEMUX_CEN_DIV_CLKQ_PWRDNBf,        /* field,bit[7],RW,default=0x0, */
    H25_RXDEMUX_CEN_Q_PWRDNBf,               /* field,bit[6],RWW,default=0x0, */
    H25_RX_EDG_I_PWRDNBf,                    /* field,bit[5],RWW,default=0x0, */
    H25_RX_EDG_IB_PWRDNBf,                   /* field,bit[4],RWW,default=0x0, */
    H25_RXDFE_EDG_LAT_CLKI_PWRDNBf,          /* field,bit[3],RW,default=0x0, */
    H25_RXDEMUX_EDG_DIV_CLKI_PWRDNBf,        /* field,bit[2],RW,default=0x0, */
    H25_RXDEMUX_EDG_I_PWRDNBf,               /* field,bit[1],RWW,default=0x0, */
    H25_RXCDR_PD_PWRDNBf,                    /* field,bit[0],RW,default=0x0, */
H25_RX_CSR85_ALLf,                       /* reg,default=0x00000000 */
    H25_RXDFE_CEN_LAT_PLUS_SELf,             /* field,bit[23],RWW,default=0x0, */
    H25_RXCP_QDIV_MON_PWRDNBf,               /* field,bit[22],RW,default=0x0, */
    H25_RXCP_QDIV_MON_THREE_QUARTERS_PWRDNBf, /* field,bit[21],RW,default=0x0, */
    H25_RXCP_QDIV_MON_HALF_PWRDNBf,          /* field,bit[20],RW,default=0x0, */
    H25_RXCP_QDIV_MON_QUARTER_PWRDNBf,       /* field,bit[19],RW,default=0x0, */
    H25_RXPI_MON_PI_I_PWRDNBf,               /* field,bit[18],RW,default=0x0, */
    H25_RXPI_MON_PREDRV_I_PWRDNBf,           /* field,bit[17],RW,default=0x0, */
    H25_RXPI_MON_PREDRV_S5_I_PWRDNBf,        /* field,bit[16],RW,default=0x0, */
    H25_RXPI_MON_PREDRV_S4_I_PWRDNBf,        /* field,bit[15],RW,default=0x0, */
    H25_RXPI_MON_PREDRV_S3_I_PWRDNBf,        /* field,bit[14],RW,default=0x0, */
    H25_RXPI_MON_PREDRV_HALF_I_PWRDNBf,      /* field,bit[13],RW,default=0x0, */
    H25_RXPI_MON_PREDRV_S2_I_PWRDNBf,        /* field,bit[12],RW,default=0x0, */
    H25_RXPI_MON_PREDRV_S1_I_PWRDNBf,        /* field,bit[11],RW,default=0x0, */
    H25_RXPI_MON_PICORE_I_PWRDNBf,           /* field,bit[10],RW,default=0x0, */
    H25_RXPI_MON_PICORE_THREE_QUARTERS_I_PWRDNBf, /* field,bit[9],RW,default=0x0, */
    H25_RXPI_MON_PICORE_HALF_I_PWRDNBf,      /* field,bit[8],RW,default=0x0, */
    H25_RXPI_MON_CML2CMOS_I_PWRDNBf,         /* field,bit[7],RW,default=0x0, */
    H25_RXPI_MON_CML2CMOS_HALF_I_PWRDNBf,    /* field,bit[6],RW,default=0x0, */
    H25_RXPI_MON_CML2CMOS_QUARTER_I_PWRDNBf, /* field,bit[5],RW,default=0x0, */
    H25_RX_MON_I_PWRDNBf,                    /* field,bit[4],RWW,default=0x0, */
    H25_RX_MON_IB_PWRDNBf,                   /* field,bit[3],RWW,default=0x0, */
    H25_RXDFE_MON_LAT_CLKI_PWRDNBf,          /* field,bit[2],RW,default=0x0, */
    H25_RXDEMUX_MON_DIV_CLKI_PWRDNBf,        /* field,bit[1],RW,default=0x0, */
    H25_RXDEMUX_MON_I_PWRDNBf,               /* field,bit[0],RWW,default=0x0, */
H25_RX_CSR86_ALLf,                       /* reg,default=0x001BA38F */
    H25_RXPI_INL_ADJUST_ENf,                 /* field,bit[31:27],RW,default=0x00, */
    H25_RX_MODEf,                            /* field,bit[26:25],RW,default=0x0, */
    H25_RXCP_DIV_SELf,                       /* field,bit[24:22],RW,default=0x0, */
    H25_RXCDR_PD_TYPEf,                      /* field,bit[21],RW,default=0x0, */
    H25_RXDEMUX_WORD_WIDTH_SELf,             /* field,bit[20:19],RW,default=0x3, */
    H25_RXHFSIGDET_LOW_VTH_SELf,             /* field,bit[18:18],RW,default=0x0, */
    H25_RXLFSIGDET_TYPE_SELf,                /* field,bit[17:16],RW,default=0x3, */
    H25_RXLFSIGDET_THR_Hf,                   /* field,bit[15:14],RW,default=0x2, */
    H25_RXLFSIGDET_THR_Lf,                   /* field,bit[13:11],RW,default=0x4, */
    H25_RXPI_PREDRV_CTRLf,                   /* field,bit[10:6],RW,default=0x0E, */
    H25_RXPI_PREDRV_CAP_SELf,                /* field,bit[5:4],RW,default=0x0, */
    H25_RXPI_CORE_CTRLf,                     /* field,bit[3:0],RW,default=0xF, */
H25_RX_CSR87_ALLf,                       /* reg,default=0x02C00000 */
    H25_RX_CDR_ICLK_DIV_COEFFf,              /* field,bit[25],RW,default=0x1, */
    H25_RXPI_ACMODE_SELf,                    /* field,bit[24],RW,default=0x0, */
    H25_RXPI_BUF_RES_CTRLf,                  /* field,bit[23:22],RW,default=0x3, */
    H25_RXPI_TGATE_CTRLf,                    /* field,bit[21:20],RW,default=0x0, */
    H25_RXPI_TAP_WEIGHT_CTRLf,               /* field,bit[19:18],RW,default=0x0, */
    H25_RXDFE_CEN_CLKI_SKEWf,                /* field,bit[17:14],RW,default=0x0, */
    H25_RXDFE_CEN_CLKQ_SKEWf,                /* field,bit[13:10],RW,default=0x0, */
    H25_RXDFE_EDGE_CLKI_SKEWf,               /* field,bit[9:6],RW,default=0x0, */
    H25_RXDFE_EDGE_CLKQ_SKEWf,               /* field,bit[5:2],RW,default=0x0, */
    H25_RXCTLE_LOWPWR_ENf,                   /* field,bit[1],RW,default=0x0, */
    H25_RXSUMMER_LOWPWR_ENf,                 /* field,bit[0],RW,default=0x0, */
H25_RX_CSR88_ALLf,                       /* reg,default=0x00000000 */
    H25_RXCLKLDO_PGATE_BULK_SELf,            /* field,bit[22],RW,default=0x0, */
    H25_RX_CTB_MUX_PWRDNBf,                  /* field,bit[21],RW,default=0x0, */
    H25_RXCP_CLK_CTB_SELf,                   /* field,bit[20:17],RW,default=0x0, */
    H25_RXCP_HSCLK_CTB_SELf,                 /* field,bit[16:15],RW,default=0x0, */
    H25_RXTOP_CTB_SELf,                      /* field,bit[14:12],RW,default=0x0, */
    H25_RX_JTAG_DMf,                         /* field,bit[4],RO,default=0x0, */
    H25_RX_JTAG_DPf,                         /* field,bit[3],RO,default=0x0, */
    H25_RX_LINESTATUS_DETf,                  /* field,bit[2],RO,default=0x0, */
    H25_RX_PWMDf,                            /* field,bit[1],RO,default=0x0, */
    H25_RX_PWMD_ENf,                         /* field,bit[0],RW,default=0x0, */
H25_RX_CSR89_ALLf,                       /* reg,default=0x04027702 */
    H25_RXATT_BWC_ENf,                       /* field,bit[27],RW,default=0x0, */
    H25_RXATT_BWC_SELf,                      /* field,bit[26:24],RW,default=0x4, */
    H25_RXATT_GAIN_GRAYf,                    /* field,bit[23:20],RW,default=0x0, */
    H25_RXATT_MUTE_ENf,                      /* field,bit[19],RW,default=0x0, */
    H25_RXATT_VCM_REF_SHORT_ENf,             /* field,bit[18],RW,default=0x0, */
    H25_RXATT_VCM_VREF_SELf,                 /* field,bit[17],RW,default=0x1, */
    H25_RXATT_VCM_VREF_STEP_SIZEf,           /* field,bit[16],RW,default=0x0, */
    H25_RXATT_VCM_VREFMf,                    /* field,bit[15:12],RW,default=0x7, */
    H25_RXATT_VCM_VREFPf,                    /* field,bit[11:8],RW,default=0x7, */
    H25_RXCLK2CS_ENf,                        /* field,bit[5],RW,default=0x0, */
    H25_RXCP_DIV_KJ_PWRDNBf,                 /* field,bit[4],RW,default=0x0, */
    H25_RXCP_IQDET_CLKI_PWRDNBf,             /* field,bit[3],RW,default=0x0, */
    H25_RXCP_IQDET_CLKQ_PWRDNBf,             /* field,bit[2],RW,default=0x0, */
    H25_RXCP_PWR_SELf,                       /* field,bit[1],RW,default=0x1, */
    H25_RXCP_RCV_AC_BYPASSf,                 /* field,bit[0],RW,default=0x0, */
H25_RX_CSR90_ALLf,                       /* reg,default=0x0F5100CC */
    H25_RXCTLE_CONSTGM_BIAS_RTRIMf,          /* field,bit[28:25],RW,default=0x7, */
    H25_RXCTLE_EQ1_HFBOOST_GRAYf,            /* field,bit[24:22],RW,default=0x5, */
    H25_RXCTLE_EQ1_IND_BYPASSf,              /* field,bit[21],RW,default=0x0, */
    H25_RXCTLE_EQ1_LFBOOST_GRAYf,            /* field,bit[20:17],RW,default=0x8, */
    H25_RXCTLE_EQ1_NEGC_GRAYf,               /* field,bit[16:14],RW,default=0x4, */
    H25_RXCTLE_EQ1_OFST_GRAYf,               /* field,bit[13:9],RW,default=0x00, */
    H25_RXCTLE_EQ1_RTRIMf,                   /* field,bit[8:5],RW,default=0x6, */
    H25_RXCTLE_EQ1_SQUELCH_GRAYf,            /* field,bit[4:1],RW,default=0x6, */
    H25_RXCTLE_EQ2_IND_BYPASSf,              /* field,bit[0],RW,default=0x0, */
H25_RX_CSR91_ALLf,                       /* reg,default=0x1620199D */
    H25_RXCTLE_EQ2_HFBOOST_GRAYf,            /* field,bit[28:26],RW,default=0x5, */
    H25_RXCTLE_EQ2_LFBOOST_GRAYf,            /* field,bit[25:22],RW,default=0x8, */
    H25_RXCTLE_EQ2_NEGC_GRAYf,               /* field,bit[21:19],RW,default=0x4, */
    H25_RXCTLE_EQ2_OFST_GRAYf,               /* field,bit[18:14],RW,default=0x00, */
    H25_RXCTLE_EQ2_RTRIMf,                   /* field,bit[13:10],RW,default=0x6, */
    H25_RXCTLE_EQ2_SQUELCH_GRAYf,            /* field,bit[9:6],RW,default=0x6, */
    H25_RXCTLE_IBIAS_SELf,                   /* field,bit[5:3],RW,default=0x3, */
    H25_RXCTLE_IBIAS_TC_SELf,                /* field,bit[2:0],RW,default=0x5, */
H25_RX_CSR92_ALLf,                       /* reg,default=0x0192BE80 */
    H25_RXCLK2EXTPLL_ENf,                    /* field,bit[27:27],RW,default=0x0, */
    H25_RXDFE_CEN_LAT_MINUS_SELf,            /* field,bit[26:26],RW,default=0x0, */
    H25_RXCTLE_VGA1_RTRIMf,                  /* field,bit[25:22],RW,default=0x6, */
    H25_RXCTLE_LPBK_BUF_GAINf,               /* field,bit[21:19],RW,default=0x2, */
    H25_RXCTLE_LPBK_ENf,                     /* field,bit[18],RW,default=0x0, */
    H25_RXCTLE_MIDBAND_FREQ_GRAYf,           /* field,bit[17:15],RW,default=0x5, */
    H25_RXCTLE_MIDBAND_MFBOOST_GRAYf,        /* field,bit[14:12],RW,default=0x3, */
    H25_RXCTLE_VGA1_GAIN_GRAYf,              /* field,bit[11:9],RW,default=0x7, */
    H25_RXCTLE_VGA1_IND_BYPASSf,             /* field,bit[8],RW,default=0x0, */
    H25_RXCTLE_VGA1_NEGC_GRAYf,              /* field,bit[7:5],RW,default=0x4, */
    H25_RXCTLE_VGA1_OFST_GRAYf,              /* field,bit[4:0],RW,default=0x00, */
H25_RX_CSR93_ALLf,                       /* reg,default=0x152A152A */
    H25_RXDFE_CEN_I_PLUS_LAT_OFST_DACPf,     /* field,bit[29:23],RO,default=0x2A, */
    H25_RXDFE_CEN_I_PLUS_LAT_OFST_DACMf,     /* field,bit[22:16],RO,default=0x2A, */
    H25_RXDFE_CEN_I_MINUS_LAT_OFST_DACPf,    /* field,bit[13:7],RO,default=0x2A, */
    H25_RXDFE_CEN_I_MINUS_LAT_OFST_DACMf,    /* field,bit[6:0],RO,default=0x2A, */
H25_RX_CSR94_ALLf,                       /* reg,default=0x152A152A */
    H25_RXDFE_CEN_IB_PLUS_LAT_OFST_DACPf,    /* field,bit[29:23],RO,default=0x2A, */
    H25_RXDFE_CEN_IB_PLUS_LAT_OFST_DACMf,    /* field,bit[22:16],RO,default=0x2A, */
    H25_RXDFE_CEN_IB_MINUS_LAT_OFST_DACPf,   /* field,bit[13:7],RO,default=0x2A, */
    H25_RXDFE_CEN_IB_MINUS_LAT_OFST_DACMf,   /* field,bit[6:0],RO,default=0x2A, */
H25_RX_CSR95_ALLf,                       /* reg,default=0x152A152A */
    H25_RXDFE_CEN_Q_PLUS_LAT_OFST_DACPf,     /* field,bit[29:23],RO,default=0x2A, */
    H25_RXDFE_CEN_Q_PLUS_LAT_OFST_DACMf,     /* field,bit[22:16],RO,default=0x2A, */
    H25_RXDFE_CEN_Q_MINUS_LAT_OFST_DACPf,    /* field,bit[13:7],RO,default=0x2A, */
    H25_RXDFE_CEN_Q_MINUS_LAT_OFST_DACMf,    /* field,bit[6:0],RO,default=0x2A, */
H25_RX_CSR96_ALLf,                       /* reg,default=0x152A152A */
    H25_RXDFE_CEN_QB_PLUS_LAT_OFST_DACPf,    /* field,bit[29:23],RO,default=0x2A, */
    H25_RXDFE_CEN_QB_PLUS_LAT_OFST_DACMf,    /* field,bit[22:16],RO,default=0x2A, */
    H25_RXDFE_CEN_QB_MINUS_LAT_OFST_DACPf,   /* field,bit[13:7],RO,default=0x2A, */
    H25_RXDFE_CEN_QB_MINUS_LAT_OFST_DACMf,   /* field,bit[6:0],RO,default=0x2A, */
H25_RX_CSR97_ALLf,                       /* reg,default=0x152A152A */
    H25_RXDFE_EDG_I_LAT_OFST_DACPf,          /* field,bit[29:23],RO,default=0x2A, */
    H25_RXDFE_EDG_I_LAT_OFST_DACMf,          /* field,bit[22:16],RO,default=0x2A, */
    H25_RXDFE_EDG_IB_LAT_OFST_DACMf,         /* field,bit[13:7],RO,default=0x2A, */
    H25_RXDFE_EDG_IB_LAT_OFST_DACPf,         /* field,bit[6:0],RO,default=0x2A, */
H25_RX_CSR98_ALLf,                       /* reg,default=0x152A152A */
    H25_RXDFE_EDG_Q_LAT_OFST_DACMf,          /* field,bit[29:23],RO,default=0x2A, */
    H25_RXDFE_EDG_Q_LAT_OFST_DACPf,          /* field,bit[22:16],RO,default=0x2A, */
    H25_RXDFE_EDG_QB_LAT_OFST_DACMf,         /* field,bit[13:7],RO,default=0x2A, */
    H25_RXDFE_EDG_QB_LAT_OFST_DACPf,         /* field,bit[6:0],RO,default=0x2A, */
H25_RX_CSR99_ALLf,                       /* reg,default=0x152A152A */
    H25_RXDFE_MON_I_LAT_OFST_DACMf,          /* field,bit[29:23],RO,default=0x2A, */
    H25_RXDFE_MON_I_LAT_OFST_DACPf,          /* field,bit[22:16],RO,default=0x2A, */
    H25_RXDFE_MON_IB_LAT_OFST_DACMf,         /* field,bit[13:7],RO,default=0x2A, */
    H25_RXDFE_MON_IB_LAT_OFST_DACPf,         /* field,bit[6:0],RO,default=0x2A, */
H25_RX_CSR100_ALLf,                      /* reg,default=0x55555555 */
    H25_RXDFE_CEN_VTHP1f,                    /* field,bit[31:24],RO,default=0x55, */
    H25_RXDFE_CEN_VTHM1f,                    /* field,bit[23:16],RO,default=0x55, */
    H25_RXDFE_CEN_VTHP2f,                    /* field,bit[15:8],RO,default=0x55, */
    H25_RXDFE_CEN_VTHM2f,                    /* field,bit[7:0],RO,default=0x55, */
H25_RX_CSR101_ALLf,                      /* reg,default=0x55555555 */
    H25_RXDFE_MON_I_VTHPf,                   /* field,bit[31:24],RO,default=0x55, */
    H25_RXDFE_MON_I_VTHMf,                   /* field,bit[23:16],RO,default=0x55, */
    H25_RXDFE_MON_Q_VTHPf,                   /* field,bit[15:8],RO,default=0x55, */
    H25_RXDFE_MON_Q_VTHMf,                   /* field,bit[7:0],RO,default=0x55, */
H25_RX_CSR102_ALLf,                      /* reg,default=0x00C00000 */
    H25_RXDFE_CEN_VTH_SW1f,                  /* field,bit[23:23],RO,default=0x1, */
    H25_RXDFE_CEN_VTH_SW2f,                  /* field,bit[22:22],RO,default=0x1, */
    H25_RXDFE_SALATCH_DPMf,                  /* field,bit[21:20],RW,default=0x0, */
    H25_RXCLKLDO_ATB_SELf,                   /* field,bit[12:10],RW,default=0x0, */
    H25_RXDP_VSD_ATB_SELf,                   /* field,bit[9:7],RW,default=0x0, */
    H25_RXDP_VDIFF_ATB_SELf,                 /* field,bit[6:4],RW,default=0x0, */
    H25_RXCTLE_ATB_SELf,                     /* field,bit[3:1],RW,default=0x0, */
    H25_RXCP_IQDET_ATB_SELf,                 /* field,bit[0],RW,default=0x0, */
H25_RX_CSR103_ALLf,                      /* reg,default=0x00000000 */
    H25_RXDFE_ATB_SELf,                      /* field,bit[31:27],RW,default=0x00, */
    H25_RXDFE_OFST_DAC_ATB_SELf,             /* field,bit[26:22],RW,default=0x00, */
    H25_RXSUMMER_ATB_SELf,                   /* field,bit[21:18],RW,default=0x0, */
    H25_RXHFSIGDET_ATB_SELf,                 /* field,bit[17:15],RW,default=0x0, */
    H25_RXPI_ATB_SELf,                       /* field,bit[14:12],RW,default=0x0, */
    H25_RXTOP_ATB_SELf,                      /* field,bit[11:9],RW,default=0x0, */
    H25_RXDP_OTBM_SELf,                      /* field,bit[8:6],RW,default=0x0, */
    H25_RXDP_OTBP_SELf,                      /* field,bit[5:3],RW,default=0x0, */
    H25_RXCP_VGS_SENSOR_ATB_SELf,            /* field,bit[2:0],RW,default=0x0, */
H25_RX_CSR104_ALLf,                      /* reg,default=0x0008E3C0 */
    H25_RXDFE_TAPINJ_TUNEf,                  /* field,bit[19:18],RW,default=0x2, */
    H25_RXFDCLK_PWRDNBf,                     /* field,bit[17:17],RW,default=0x0, */
    H25_RXHFSIGDET_BUF_GAIN_GRAYf,           /* field,bit[16:13],RW,default=0x7, */
    H25_RXHFSIGDET_BUF_MUTE_ENf,             /* field,bit[12:12],RW,default=0x0, */
    H25_RXHFSIGDET_LAT_CLK_ENf,              /* field,bit[11:11],RW,default=0x0, */
    H25_RXHFSIGDET_VTH_GRAYf,                /* field,bit[10:7],RW,default=0x7, */
    H25_RXHFSIGDET_VTH_HYS_ENf,              /* field,bit[6:6],RW,default=0x1, */
    H25_RXHFSIGDET_BUF_OFST_GRAYf,           /* field,bit[5:1],RW,default=0x00, */
    H25_RXHFSIGDET_DIV_PWRDNBf,              /* field,bit[0],RW,default=0x0, */
H25_RX_CSR105_ALLf,                      /* reg,default=0x00000010 */
    H25_RXHFSIGDET_LAT_M0_OFST_GRAYf,        /* field,bit[30:27],RW,default=0x0, */
    H25_RXHFSIGDET_LAT_M180_OFST_GRAYf,      /* field,bit[26:23],RW,default=0x0, */
    H25_RXHFSIGDET_LAT_P0_OFST_GRAYf,        /* field,bit[22:19],RW,default=0x0, */
    H25_RXHFSIGDET_LAT_P180_OFST_GRAYf,      /* field,bit[18:15],RW,default=0x0, */
    H25_RXHFSIGDET_LAT_OFST_CAL_ENf,         /* field,bit[14:14],RW,default=0x0, */
    H25_RXHFSIGDET_LAT_OFST_CAL_SELf,        /* field,bit[13:12],RW,default=0x0, */
    H25_RXHFSIGDET_PWRDNBf,                  /* field,bit[11],RW,default=0x0, */
    H25_RXHFSIGDET_VTH_PWRDNBf,              /* field,bit[5],RW,default=0x0, */
    H25_RXJTAG_DET_TYPE_SELf,                /* field,bit[4],RW,default=0x1, */
    H25_RXJTAG_INITCLKf,                     /* field,bit[3],RW,default=0x0, */
    H25_RXJTAG_INITMf,                       /* field,bit[2],RW,default=0x0, */
    H25_RXJTAG_INITPf,                       /* field,bit[1],RW,default=0x0, */
    H25_RXLFSIGDET_PWRDNBf,                  /* field,bit[0],RW,default=0x0, */
H25_RX_CSR106_ALLf,                      /* reg,default=0x00022180 */
    H25_RXSUMMER_AUX_OFST_ENf,               /* field,bit[21],RW,default=0x0, */
    H25_RXSUMMER_AUX_OFST_SELf,              /* field,bit[20],RW,default=0x0, */
    H25_RXSUMMER_AUX_OFST_SIGNf,             /* field,bit[19],RW,default=0x0, */
    H25_RXSUMMER_BIAS_SELf,                  /* field,bit[18:17],RW,default=0x1, */
    H25_RXSUMMER_BOOSTf,                     /* field,bit[16:15],RW,default=0x0, */
    H25_RXSUMMER_CM_COMP_SEL_GRAYf,          /* field,bit[14:10],RW,default=0x08, */
    H25_RXSUMMER_GAINf,                      /* field,bit[9:7],RW,default=0x3, */
    H25_RXSUMMER_I_MUTE_ENf,                 /* field,bit[6:6],RW,default=0x0, */
    H25_RXSUMMER_I_OFST_GRAYf,               /* field,bit[5:0],RW,default=0x00, */
H25_RX_CSR107_ALLf,                      /* reg,default=0x00011000 */
    H25_RXSUMMER_Q_MUTE_ENf,                 /* field,bit[23],RW,default=0x0, */
    H25_RXSUMMER_Q_OFST_GRAYf,               /* field,bit[22:17],RW,default=0x00, */
    H25_RXSUMMER_RTRIMf,                     /* field,bit[16:13],RW,default=0x8, */
    H25_RXTERM_CALf,                         /* field,bit[12:9],RW,default=0x8, */
    H25_RXTERM_SELf,                         /* field,bit[8:7],RW,default=0x0, */
    H25_RX_FSM_CLK_ENf,                      /* field,bit[6],RW,default=0x0, */
    H25_RXCP_DIV_KJ_SELf,                    /* field,bit[5],RW,default=0x0, */
    H25_RXLFSIGDET_COMP_MUTE_ENf,            /* field,bit[4],RW,default=0x0, */
    H25_RXDFE_CEN_TAP1_ENf,                  /* field,bit[3],RW,default=0x0, */
    H25_RXJTAG_BYPASS_ENf,                   /* field,bit[2],RW,default=0x0, */
    H25_DFX_ENf,                             /* field,bit[1],RW,default=0x0, */
    H25_DFX_OUTf,                            /* field,bit[0],RO,default=0x0, */

H25_ADAP_CSR0_ALLf,                      /* reg,default=0x00000408 */
    H25_BEACON_STATUS_LENf,                  /* field,bit[13:10],RW,default=0x1, */
    H25_BEACON_SHT_LENf,                     /* field,bit[9:3],RW,default=0x01, */
    H25_LANE_CS_SELf,                        /* field,bit[2],RW,default=0x0, */
    H25_ADAP_SDPI_ENf,                       /* field,bit[1],RW,default=0x0, */
    H25_LANE_MODEf,                          /* field,bit[0],RW,default=0x0, */
H25_ADAP_CSR1_ALLf,                      /* reg,default=0x00000000 */
    H25_MUBS_CLR_ENf,                        /* field,bit[3],RW,default=0x0, */
    H25_TX_MARGIN_MBUS_ENf,                  /* field,bit[2],RW,default=0x0, */
    H25_TX_DEEMPH_MBUS_ENf,                  /* field,bit[1],RW,default=0x0, */
    H25_RX_LINK_TRAIN_MBUS_ENf,              /* field,bit[0],RW,default=0x0, */
H25_ADAP_CSR2_ALLf,                      /* reg,default=0x00000000 */
    H25_MBUS_RXEQVALf,                       /* field,bit[30:30],RWW,default=0x0, */
    H25_MBUS_LT_FBTYPSELf,                   /* field,bit[29:28],RWW,default=0x0, */
    H25_MBUS_LT_REMOTE_REJECTf,              /* field,bit[27:27],RWW,default=0x0, */
    H25_MBUS_TX_MARGINf,                     /* field,bit[26:24],RWW,default=0x0, */
    H25_MBUS_LT_REMOTE_POST1_INITf,          /* field,bit[23:18],RWW,default=0x00, */
    H25_MBUS_LT_REMOTE_PRE1_INITf,           /* field,bit[17:12],RWW,default=0x00, */
    H25_MBUS_RX_MARGIN_SAMPCNT_RESETf,       /* field,bit[11:11],RWW,default=0x0, */
    H25_MBUS_RX_MARGIN_ERRCNT_RESETf,        /* field,bit[10:10],RWW,default=0x0, */
    H25_MBUS_RX_MARGIN_TYPEf,                /* field,bit[9:9],RWW,default=0x0, */
    H25_MBUS_RX_MARGIN_STARTf,               /* field,bit[8:8],RWW,default=0x0, */
    H25_MBUS_RX_MARGIN_DIRf,                 /* field,bit[7:7],RWW,default=0x0, */
    H25_MBUS_RX_MARGIN_OFFSETf,              /* field,bit[6:0],RWW,default=0x00, */
H25_ADAP_CSR3_ALLf,                      /* reg,default=0x00000000 */
    H25_MBUS_INVALID_REQUESTf,               /* field,bit[31:31],RWW,default=0x0, */
    H25_MBUS_RXEQ_IN_PROGRESSf,              /* field,bit[30:30],RWW,default=0x0, */
    H25_MBUS_REMOTE_LFf,                     /* field,bit[29:24],RWW,default=0x00, */
    H25_MBUS_REMOTE_FSf,                     /* field,bit[23:18],RWW,default=0x00, */
    H25_MBUS_TX_DEEMPHf,                     /* field,bit[17:0],RWW,default=0x00000, */
H25_ADAP_CSR4_ALLf,                      /* reg,default=0x00000000 */
    H25_RXEYEDIAG_STAT_MBUSf,                /* field,bit[31:16],RWW,default=0x0000, */
    H25_RX_MARGIN_ERRCNT_MBUSf,              /* field,bit[14:9],RWW,default=0x00, */
    H25_RX_MARGIN_SAMPCNT_MBUSf,             /* field,bit[8:2],RWW,default=0x00, */
    H25_RX_MARGIN_STATUS_MBUSf,              /* field,bit[1:1],RWW,default=0x0, */
    H25_RX_MARGIN_NAK_MBUSf,                 /* field,bit[0:0],RWW,default=0x0, */
H25_ADAP_CSR5_ALLf,                      /* reg,default=0x00000000 */
    H25_MSG_CPU_OP_ENf,                      /* field,bit[31:31],RW,default=0x0, */
    H25_MSG_OP_STARTf,                       /* field,bit[30:30],RW,default=0x0, */
    H25_MSG_OP_CODEf,                        /* field,bit[29:28],RW,default=0x0, */
    H25_MSG_OP_ADDRf,                        /* field,bit[27:16],RW,default=0x000, */
    H25_MSG_RD_DATAf,                        /* field,bit[15:8],RO,default=0x00, */
    H25_MSG_WR_DATAf,                        /* field,bit[7:0],RW,default=0x00, */
H25_ADAP_CSR6_ALLf,                      /* reg,default=0x00000000 */
    H25_MBUS_TIMEOUTf,                       /* field,bit[8],WC,default=0x0, */
    H25_MBUS_STATUSf,                        /* field,bit[7:0],RO,default=0x00, */
H25_ADAP_CSR7_ALLf,                      /* reg,default=0x00000000 */
    H25_ADAP_TX_DETECTRX_RESULTf,            /* field,bit[27],RO,default=0x0, */
    H25_TX_MARGIN_PIN_STATUSf,               /* field,bit[26:24],RO,default=0x0, */
    H25_TX_DEEMPH_PIN_STATUSf,               /* field,bit[23:6],RO,default=0x00000, */
    H25_TX_DETECTRX_EN_PIN_STATUSf,          /* field,bit[5],RO,default=0x0, */
    H25_TX_CURR_SDPI_EVENT_IDf,              /* field,bit[4:0],RO,default=0x00, */
H25_ADAP_CSR8_ALLf,                      /* reg,default=0x00000000 */
    H25_ADAP_TX_SDPI_EVENT_CMDf,             /* field,bit[31:0],RO,default=0x00000000, */
H25_ADAP_CSR9_ALLf,                      /* reg,default=0x00000000 */
    H25_ADAP_RX_SDPI_EVENT_STATUSf,          /* field,bit[30:15],RO,default=0x0000, */
    H25_RXEQ_COARSETUNE_START_PIN_STATUSf,   /* field,bit[14],RO,default=0x0, */
    H25_RXEQ_FINETUNE_START_PIN_STATUSf,     /* field,bit[13],RO,default=0x0, */
    H25_RX_TERM_FLOATING_PIN_STATUSf,        /* field,bit[12],RO,default=0x0, */
    H25_RX_LT_REMOTE_REJECTf,                /* field,bit[11],RO,default=0x0, */
    H25_RX_LT_FBTYPESELf,                    /* field,bit[10:9],RO,default=0x0, */
    H25_RXEYEDIAG_START_PIN_STATUSf,         /* field,bit[8],RO,default=0x0, */
    H25_RX_CURR_SDPI_EVENT_IDf,              /* field,bit[7:0],RO,default=0x00, */
H25_ADAP_CSR10_ALLf,                     /* reg,default=0x00000000 */
    H25_ADAP_RX_SDPI_EVENT_CMDf,             /* field,bit[31:0],RO,default=0x00000000, */
H25_ADAP_CSR11_ALLf,                     /* reg,default=0x00000000 */
    H25_SDS_RELOAD_OP_PINf,                  /* field,bit[25],RO,default=0x0, */
    H25_LANE_REFCLK_ACKf,                    /* field,bit[24],RO,default=0x0, */
    H25_RXTX_STATUSf,                        /* field,bit[23],RO,default=0x0, */
    H25_LANE_POWER_STATUSf,                  /* field,bit[22:20],RO,default=0x0, */
    H25_LANE_WIDTH_STATUSf,                  /* field,bit[19:17],RO,default=0x0, */
    H25_LANE_RATE_STATUSf,                   /* field,bit[16:14],RO,default=0x0, */
    H25_LOAD_REQ_PIN_STATUSf,                /* field,bit[13],RO,default=0x0, */
    H25_STORE_REQ_PIN_STATUSf,               /* field,bit[12],RO,default=0x0, */
    H25_PWR_L12_PIN_STATUSf,                 /* field,bit[11],RO,default=0x0, */
    H25_RX_EIDETECT_DISABLE_PIN_STATUSf,     /* field,bit[10],RO,default=0x0, */
    H25_L1SS_ACTIVE_PIN_STATUSf,             /* field,bit[9],RO,default=0x0, */
    H25_RXL0S_ENABLE_PIN_STATUSf,            /* field,bit[8],RO,default=0x0, */
    H25_POWERSTATUS_PIN_STATUSf,             /* field,bit[7:5],RO,default=0x0, */
    H25_DATAWIDTH_PIN_STATUSf,               /* field,bit[4:3],RO,default=0x0, */
    H25_DATARATE_PIN_STATUSf,                /* field,bit[2:0],RO,default=0x0, */
H25_ADAP_CSR12_ALLf,                     /* reg,default=0x00707540 */
    H25_TX_FSf,                              /* field,bit[23:18],RW,default=0x1C, */
    H25_TX_FFE_6DBf,                         /* field,bit[17:0],RW,default=0x07540, */
H25_ADAP_CSR13_ALLf,                     /* reg,default=0x003055C0 */
    H25_TX_LFf,                              /* field,bit[23:18],RW,default=0x0C, */
    H25_TX_FFE_3P5DBf,                       /* field,bit[17:0],RW,default=0x055C0, */
H25_ADAP_CSR14_ALLf,                     /* reg,default=0x00000700 */
    H25_TX_FFE_0DBf,                         /* field,bit[17:0],RW,default=0x00700, */
H25_ADAP_CSR15_ALLf,                     /* reg,default=0x00000000 */
    H25_TX_SDPI_CURR_REQf,                   /* field,bit[12:8],RO,default=0x00, */
    H25_RX_SDPI_CURR_REQf,                   /* field,bit[7:0],RO,default=0x00, */

/* API */
H25_TOPAPI_CSR0_ALLf,                /* TOPAPICSR0(TOP */
    H25_TOP_HALTSINGLESTEP_APIf,             /* TOP_HALTSINGLESTEP_API */
    H25_TOP_HALTSTATECHANGE_APIf,            /* TOP_HALTSTATECHANGE_API */
    H25_TOP_HALTIMMEDIATELY_APIf,            /* TOP_HALTIMMEDIATELY_API */
    H25_TOP_HALT_ID_APIf,                    /* TOP_HALT_ID_API */
    H25_TOP_CSR1_SPARE20TO1f,                /* TOP_CSR1_SPARE20TO1 */
    H25_CODE_CRC_EN_APIf,                    /* CODE_CRC_EN_API */
H25_TOPAPI_CSR1_ALLf,                    /* TOPAPICSR1 */
    H25_TOP_CSR0_SPARE31TO14f,               /* TOP_CSR0_SPARE31TO14 */
    H25_TOP_ERR_MSG_APIf,                    /* TOP_ERR_MSG_API */
    H25_TOP_WARNING_MSG_APIf,                /* TOP_WARNING_MSG_API */
    H25_CODE_CRC_STATUS_APIf,                /* CODE_CRC_STATUS_API */
    H25_TOP_FSM_DONE_APIf,                   /* TOP_FSM_DONE_API */
    H25_DS_SLICE_COUNT_APIf,                 /* DS_SLICE_COUNT_API */
H25_CSAPI_CSR0_ALLf,                     /* CSAPICSR0 */
    H25_CS_HALTSINGLESTEP_APIf,              /* CS_HALTSINGLESTEP_API */
    H25_CS_HALTSTATECHANGE_APIf,             /* CS_HALTSTATECHANGE_API */
    H25_CS_HALTIMMEDIATELY_APIf,             /* CS_HALTIMMEDIATELY_API */
    H25_CS0_CALIB_EN_APIf,                   /* CS0_CALIB_EN_API */
    H25_CS1_CALIB_EN_APIf,                   /* CS1_CALIB_EN_API */
    H25_CS_TEMPERATURE_UPDATE_EN_APIf,       /* CS_TEMPERATURE_UPDATE_EN_API */
    H25_CS_CSR0_SPARE25TO0f,                 /* CS_CSR0_SPARE25TO0 */
H25_CSAPI_CSR1_ALLf,                     /* CSAPICSR1 */
    H25_CS0_MCLK_SYS_DIV_APIf,               /* CS0_MCLK_SYS_DIV_API */
    H25_CS0_HSCLK_DIRECTION_APIf,            /* CS0_HSCLK_DIRECTION_API */
    H25_CS0_SSC_TYPE_APIf,                   /* CS0_SSC_TYPE_API */
    H25_CS0_REFCLK_FREQ_SEL_APIf,            /* CS0_REFCLK_FREQ_SEL_API */
    H25_CS0_COMMON_REFCLK_MODE_EN_APIf,      /* CS0_COMMON_REFCLK_MODE_EN_API */
    H25_CS0_MCLK_DIV_APIf,                   /* CS0_MCLK_DIV_API */
    H25_CS_CSR1_SPARE17TO0f,                 /* CS_CSR1_SPARE17TO0 */
H25_CSAPI_CSR2_ALLf,                     /* CSAPICSR2 */
    H25_CS_CSR2_SPARE31TO24f,                /* CS_CSR2_SPARE31TO24 */
    H25_CS0_CALIB_BOOSTOSC_BYPASS_APIf,      /* CS0_CALIB_BOOSTOSC_BYPASS_API */
    H25_CS0_CALIB_BOOSTLDO_BYPASS_APIf,      /* CS0_CALIB_BOOSTLDO_BYPASS_API */
    H25_CS0_CALIB_RCVLDO_BYPASS_APIf,        /* CS0_CALIB_RCVLDO_BYPASS_API */
    H25_CS0_CALIB_PFDLDO_BYPASS_APIf,        /* CS0_CALIB_PFDLDO_BYPASS_API */
    H25_CS0_CALIB_DCOLDO_BYPASS_APIf,        /* CS0_CALIB_DCOLDO_BYPASS_API */
    H25_CS0_CALIB_HSCLKLDO_BYPASS_APIf,      /* CS0_CALIB_HSCLKLDO_BYPASS_API */
    H25_CS0_CALIB_TSENSOR_BYPASS_APIf,       /* CS0_CALIB_TSENSOR_BYPASS_API */
    H25_CS0_CALIB_DCO_BYPASS_APIf,           /* CS0_CALIB_DCO_BYPASS_API */
    H25_CS0_CALIB_TXTERM_BYPASS_APIf,        /* CS0_CALIB_TXTERM_BYPASS_API */
    H25_CS0_CALIB_RXTERM_BYPASS_APIf,        /* CS0_CALIB_RXTERM_BYPASS_API */
    H25_CS0_CALIB_BANDGAP_BYPASS_APIf,       /* CS0_CALIB_BANDGAP_BYPASS_API */
    H25_CS0_CALIB_LPF_BYPASS_APIf,           /* CS0_CALIB_LPF_BYPASS_API */
    H25_CS0_CALIB_GEN3PLL_BYPASS_APIf,       /* CS0_CALIB_GEN3PLL_BYPASS_API */
    H25_CS_CSR2_SPARE10TO0f,                 /* CS_CSR2_SPARE10TO0 */
H25_CSAPI_CSR3_ALLf,                     /* CSAPICSR3 */
    H25_CS1_MCLK_SYS_DIV_APIf,               /* CS1_MCLK_SYS_DIV_API */
    H25_CS1_HSCLK_DIRECTION_APIf,            /* CS1_HSCLK_DIRECTION_API */
    H25_CS1_SSC_TYPE_APIf,                   /* CS1_SSC_TYPE_API */
    H25_CS1_REFCLK_FREQ_SEL_APIf,            /* CS1_REFCLK_FREQ_SEL_API */
    H25_CS1_COMMON_REFCLK_MODE_EN_APIf,      /* CS1_COMMON_REFCLK_MODE_EN_API */
    H25_CS1_MCLK_DIV_APIf,                   /* CS1_MCLK_DIV_API */
    H25_CS_CSR3_SPARE17TO0f,                 /* CS_CSR3_SPARE17TO0 */
H25_CSAPI_CSR4_ALLf,                     /* CSAPICSR4 */
    H25_CS_CSR4_SPARE31TO24f,                /* CS_CSR4_SPARE31TO24 */
    H25_CS1_CALIB_BOOSTOSC_BYPASS_APIf,      /* CS1_CALIB_BOOSTOSC_BYPASS_API */
    H25_CS1_CALIB_BOOSTLDO_BYPASS_APIf,      /* CS1_CALIB_BOOSTLDO_BYPASS_API */
    H25_CS1_CALIB_RCVLDO_BYPASS_APIf,        /* CS1_CALIB_RCVLDO_BYPASS_API */
    H25_CS1_CALIB_PFDLDO_BYPASS_APIf,        /* CS1_CALIB_PFDLDO_BYPASS_API */
    H25_CS1_CALIB_DCOLDO_BYPASS_APIf,        /* CS1_CALIB_DCOLDO_BYPASS_API */
    H25_CS1_CALIB_HSCLKLDO_BYPASS_APIf,      /* CS1_CALIB_HSCLKLDO_BYPASS_API */
    H25_CS1_CALIB_TSENSOR_BYPASS_APIf,       /* CS1_CALIB_TSENSOR_BYPASS_API */
    H25_CS1_CALIB_DCO_BYPASS_APIf,           /* CS1_CALIB_DCO_BYPASS_API */
    H25_CS_CSR4_SPARE15TO13f,                /* CS_CSR4_SPARE15TO13 */
    H25_CS1_CALIB_LPF_BYPASS_APIf,           /* CS1_CALIB_LPF_BYPASS_API */
    H25_CS1_CALIB_GEN3PLL_BYPASS_APIf,       /* CS1_CALIB_GEN3PLL_BYPASS_API */
    H25_CS_CSR4_SPARE10TO0f,                 /* CS_CSR4_SPARE10TO0 */
H25_CSAPI_CSR5_ALLf,                     /* CSAPICSR5 */
    H25_CS_TOP_FSM_APIf,                     /* CS_TOP_FSM_API */
    H25_CS_SUB0_FSM_APIf,                    /* CS_SUB0_FSM_API */
    H25_CS_SUB1_FSM_APIf,                    /* CS_SUB1_FSM_API */
    H25_CS_TOP_PLL0_FSM_APIf,                /* CS_TOP_PLL0_FSM_API */
    H25_CS_TOP_PLL1_FSM_APIf,                /* CS_TOP_PLL1_FSM_API */
    H25_CS_SUB0_PLL0_FSM_APIf,               /* CS_SUB0_PLL0_FSM_API */
    H25_CS_SUB0_PLL1_FSM_APIf,               /* CS_SUB0_PLL1_FSM_API */
    H25_CS_CSR5_SPARE5TO1f,                  /* CS_CSR5_SPARE5TO1 */
    H25_CS_DONE_STATUS_APIf,                 /* CS_DONE_STATUS_API */
H25_CSAPI_CSR6_ALLf,                     /* CSAPICSR6 */
    H25_CS_CSR6_SPARE31TO24f,                /* CS_CSR6_SPARE31TO24 */
    H25_CS_WARNING_MSG_APIf,                 /* CS_WARNING_MSG_API */
    H25_CS_ERR_MSG_APIf,                     /* CS_ERR_MSG_API */
    H25_CS_DEAD_LOOP_COUNTER_APIf,           /* CS_DEAD_LOOP_COUNTER_API */
H25_DSAPI_CSR0_ALLf,                     /* DSAPICSR0 */
    H25_DS_HALTSINGLESTEP_APIf,              /* DS_HALTSINGLESTEP_API */
    H25_DS_HALTSTATECHANGE_APIf,             /* DS_HALTSTATECHANGE_API */
    H25_DS_HALTIMMEDIATELY_APIf,             /* DS_HALTIMMEDIATELY_API */
    H25_DS_SOFT_RESET_EN_APIf,               /* DS_SOFT_RESET_EN_API */
    H25_DS_DFX_EN_APIf,                      /* DS_DFX_EN_API */
    H25_DS_INIT_ADAPT_EN_APIf,               /* DS_INIT_ADAPT_EN_API */
    H25_DS_CONT_ADAPT_EN_APIf,               /* DS_CONT_ADAPT_EN_API */
    H25_DS_TX_TRAINING_EN_APIf,              /* DS_TX_TRAINING_EN_API */
    H25_DS_DYN_DETECT_EN_APIf,               /* DS_DYN_DETECT_EN_API */
    H25_DS_CALIB_EN_APIf,                    /* DS_CALIB_EN_API */
    H25_DS_DPM_EN_APIf,                      /* DS_DPM_EN_API */
    H25_DS_CSR0_SPARE20TO0_APIf,             /* DS_CSR0_SPARE20TO0_API */
H25_DSAPI_CSR1_ALLf,                     /* DSAPICSR1 */
    H25_DS_POWER_MODE_APIf,                  /* DS_POWER_MODE_API */
    H25_DS_PIN_CTRL_ENB_APIf,                /* DS_PIN_CTRL_ENB_API */
    H25_DS_PCIE_LINK_MAPPING_APIf,           /* DS_PCIE_LINK_MAPPING_API */
    H25_DS_FSM_SIGNAL_APIf,                  /* DS_FSM_SIGNAL_API */
    H25_DS_RX_CDR_RELOCK_EN_APIf,            /* DS_RX_CDR_RELOCK_EN_API */
    H25_DS_CSR1_SPARE21TO0_APIf,             /* DS_CSR1_SPARE21TO0_API */
H25_DSAPI_CSR2_ALLf,                     /* DSAPICSR2 */
    H25_DS_CSR2_SPARE31TO29_APIf,            /* DS_CSR2_SPARE31TO29_API */
    H25_DSCALIB_TXLVCC_LDO_BYPASS_APIf,      /* DSCALIB_TXLVCC_LDO_BYPASS_API */
    H25_DSCALIB_RXLVCC_LDO_BYPASS_APIf,      /* DSCALIB_RXLVCC_LDO_BYPASS_API */
    H25_DSCALIB_DSBOOST_LDO_BYPASS_APIf,     /* DSCALIB_DSBOOST_LDO_BYPASS_API */
    H25_DSCALIB_TXCLOCK_LDO_BYPASS_APIf,     /* DSCALIB_TXCLOCK_LDO_BYPASS_API */
    H25_DSCALIB_TXDRIVE_LDO_BYPASS_APIf,     /* DSCALIB_TXDRIVE_LDO_BYPASS_API */
    H25_DSCALIB_RXCLOCK_LDO_BYPASS_APIf,     /* DSCALIB_RXCLOCK_LDO_BYPASS_API */
    H25_DSCALIB_RXCTLE_INPUT_CM_BYPASS_APIf, /* DSCALIB_RXCTLE_INPUT_CM_BYPASS_API */
    H25_DSCALIB_RXCTLE_CONST_GM_BYPASS_APIf, /* DSCALIB_RXCTLE_CONST_GM_BYPASS_API */
    H25_DSCALIB_RXCTLE1_CM_BYPASS_APIf,      /* DSCALIB_RXCTLE1_CM_BYPASS_API */
    H25_DSCALIB_RXCTLE1_OFFSET_BYPASS_APIf,  /* DSCALIB_RXCTLE1_OFFSET_BYPASS_API */
    H25_DSCALIB_RXCTLE2_CM_BYPASS_APIf,      /* DSCALIB_RXCTLE2_CM_BYPASS_API */
    H25_DSCALIB_RXCTLE2_OFFSET_BYPASS_APIf,  /* DSCALIB_RXCTLE2_OFFSET_BYPASS_API */
    H25_DSCALIB_RXAGC1_CM_BYPASS_APIf,       /* DSCALIB_RXAGC1_CM_BYPASS_API */
    H25_DSCALIB_RXAGC1_OFFSET_BYPASS_APIf,   /* DSCALIB_RXAGC1_OFFSET_BYPASS_API */
    H25_DSCALIB_RXSUMMER_RLOAD_CM_BYPASS_APIf, /* DSCALIB_RXSUMMER_RLOAD_CM_BYPASS_API */
    H25_DSCALIB_RXSUMMER_TAP_CM_BYPASS_APIf, /* DSCALIB_RXSUMMER_TAP_CM_BYPASS_API */
    H25_DSCALIB_RXISUMMER_OFFSET_BYPASS_APIf, /* DSCALIB_RXISUMMER_OFFSET_BYPASS_API */
    H25_DSCALIB_RXQSUMMER_OFFSET_BYPASS_APIf, /* DSCALIB_RXQSUMMER_OFFSET_BYPASS_API */
    H25_DSCALIB_RXCEN_LAT_CM_BYPASS_APIf,    /* DSCALIB_RXCEN_LAT_CM_BYPASS_API */
    H25_DSCALIB_RXMON_LAT_CM_BYPASS_APIf,    /* DSCALIB_RXMON_LAT_CM_BYPASS_API */
    H25_DSCALIB_RXLATCH_CM_BYPASS_APIf,      /* DSCALIB_RXLATCH_CM_BYPASS_API */
    H25_DSCALIB_RXLATCH_OFFSET_BYPASS_APIf,  /* DSCALIB_RXLATCH_OFFSET_BYPASS_API */
    H25_DSCALIB_RXIQ_OFFSET_BYPASS_APIf,     /* DSCALIB_RXIQ_OFFSET_BYPASS_API */
    H25_DSCALIB_TXDCD_BYPASS_APIf,           /* DSCALIB_TXDCD_BYPASS_API */
    H25_DSCALIB_LSDETECTOR_VREFGEN_BYPASS_APIf, /* DSCALIB_LSDETECTOR_VREFGEN_BYPASS_API */
    H25_DSCALIB_HSDETECTOR_OFFSET_BYPASS_APIf, /* DSCALIB_HSDETECTOR_OFFSET_BYPASS_API */
    H25_DSCALIB_HSDETECTOR_GAIN_BYPASS_APIf, /* DSCALIB_HSDETECTOR_GAIN_BYPASS_API */
    H25_DSCALIB_HSDETECTOR_LAT_OFFSET_BYPASS_APIf, /* DSCALIB_HSDETECTOR_LAT_OFFSET_BYPASS_API */
    H25_DS_CSR2_SPARE0TO0_APIf,              /* DS_CSR2_SPARE0TO0_API */
H25_DSAPI_CSR3_ALLf,                     /* DSAPICSR3 */
    H25_DS_CSR3_SPARE31TO12_APIf,            /* DS_CSR3_SPARE31TO12_API */
    H25_DS_INIT_ADAPT_MODE_APIf,             /* DS_INIT_ADAPT_MODE_API */
    H25_DS_SIMU_INTERRUPT_TYPE_APIf,         /* DS_SIMU_INTERRUPT_TYPE_API */
    H25_DS_ADAPT_START_METHOD_APIf,          /* DS_ADAPT_START_METHOD_API */
    H25_DS_RXMARGIN_WIN_APIf,                /* DS_RXMARGIN_WIN_API */
    H25_DS_CSR3_SPARE31TO25_APIf,            /* DS_CSR3_SPARE31TO25_API */
    H25_DS_RX_BW_CFG_G1_APIf,                /* DS_RX_BW_CFG_G1_API */
    H25_DS_RX_ZERO_G1_APIf,                  /* DS_RX_ZERO_G1_API */
    H25_DS_RX_BOOST_G1_APIf,                 /* DS_RX_BOOST_G1_API */
    H25_DS_TX_DEEMPH_G1_APIf,                /* DS_TX_DEEMPH_G1_API */
H25_DSAPI_CSR4_ALLf,                     /* DSAPICSR4 */
    H25_DS_ADAPT_LOS_THR_EN_APIf,            /* DS_ADAPT_LOS_THR_EN_API */
    H25_DS_ADAPT_HFLOS_PROT_EN_APIf,         /* DS_ADAPT_HFLOS_PROT_EN_API */
    H25_DS_ADAPT_DLOS_PROT_EN_APIf,          /* DS_ADAPT_DLOS_PROT_EN_API */
    H25_DS_ADAPT_EYELOS_PROT_EN_APIf,        /* DS_ADAPT_EYELOS_PROT_EN_API */
    H25_DS_ADAPT_PPLOS_PROT_EN_APIf,         /* DS_ADAPT_PPLOS_PROT_EN_API */
    H25_DS_ADAPT_LFLOS_PROT_EN_APIf,         /* DS_ADAPT_LFLOS_PROT_EN_API */
    H25_DS_ADAPT_PCS_SYMBOL_PROT_EN_APIf,    /* DS_ADAPT_PCS_SYMBOL_PROT_EN_API */
    H25_DS_ADAPT_PCS_EIOS_PROT_EN_APIf,      /* DS_ADAPT_PCS_EIOS_PROT_EN_API */
    H25_DS_ADAPT_CM_LATOFST_APIf,            /* DS_ADAPT_CM_LATOFST_API */
    H25_DS_ADAPT_CM_SKEW_APIf,               /* DS_ADAPT_CM_SKEW_API */
    H25_DS_ADAPT_CE_SKEW_APIf,               /* DS_ADAPT_CE_SKEW_API */
    H25_DS_ADAPT_DLEV_LMS_CONV_VTH_APIf,     /* DS_ADAPT_DLEV_LMS_CONV_VTH_API */
    H25_DS_ADAPT_DLEV_TARGET_APIf,           /* DS_ADAPT_DLEV_TARGET_API */
    H25_DS_ADAPT_TAP_LMS_CONV_VTH_APIf,      /* DS_ADAPT_TAP_LMS_CONV_VTH_API */
    H25_DS_ADAPT_FORCE_STOP_APIf,            /* DS_ADAPT_FORCE_STOP_API */
    H25_DS_CSR4_SPARE1TO0_APIf,              /* DS_CSR4_SPARE1TO0_API */
    H25_DS_CSR4_SPARE31TO25_APIf,            /* DS_CSR4_SPARE31TO25_API */
    H25_DS_RX_BW_CFG_G2_APIf,                /* DS_RX_BW_CFG_G2_API */
    H25_DS_RX_ZERO_G2_APIf,                  /* DS_RX_ZERO_G2_API */
    H25_DS_RX_BOOST_G2_APIf,                 /* DS_RX_BOOST_G2_API */
    H25_DS_TX_DEEMPH_G2_APIf,                /* DS_TX_DEEMPH_G2_API */
H25_DSAPI_CSR5_ALLf,                     /* DSAPICSR5 */
    H25_DS_INIT_ALGORITHM_SEL_APIf,          /* DS_INIT_ALGORITHM_SEL_API */
    H25_DS_INIT_EYE_SCAN_TYPE_APIf,          /* DS_INIT_EYE_SCAN_TYPE_API */
    H25_DS_CSR5_SPARE29TO29_APIf,            /* DS_CSR5_SPARE29TO29_API */
    H25_DS_INIT_EYE_WINDOW_APIf,             /* DS_INIT_EYE_WINDOW_API */
    H25_DS_INIT_EYE_AVG_NUM_APIf,            /* DS_INIT_EYE_AVG_NUM_API */
    H25_DS_INIT_LMS_WINDOW_APIf,             /* DS_INIT_LMS_WINDOW_API */
    H25_DS_INIT_CTLEOFST_BYPASS_APIf,        /* DS_INIT_CTLEOFST_BYPASS_API */
    H25_DS_INIT_MIDBAND_BYPASS_APIf,         /* DS_INIT_MIDBAND_BYPASS_API */
    H25_DS_INIT_SQUELCH_BYPASS_APIf,         /* DS_INIT_SQUELCH_BYPASS_API */
    H25_DS_INIT_ADAPT_ZERO_BYPASS_APIf,      /* DS_INIT_ADAPT_ZERO_BYPASS_API */
    H25_DS_INIT_DFE_TAP5_BYPASS_APIf,        /* DS_INIT_DFE_TAP5_BYPASS_API */
    H25_DS_INIT_DFE_TAP4_BYPASS_APIf,        /* DS_INIT_DFE_TAP4_BYPASS_API */
    H25_DS_INIT_DFE_TAP3_BYPASS_APIf,        /* DS_INIT_DFE_TAP3_BYPASS_API */
    H25_DS_INIT_DFE_TAP2_BYPASS_APIf,        /* DS_INIT_DFE_TAP2_BYPASS_API */
    H25_DS_INIT_DFE_TAP1_BYPASS_APIf,        /* DS_INIT_DFE_TAP1_BYPASS_API */
    H25_DS_INIT_CENTERING_COARSETUNE_BYPASS_APIf, /* DS_INIT_CENTERING_COARSETUNE_BYPASS_API */
    H25_DS_INIT_ADAPT_MON_LATCH_BYPASS_APIf, /* DS_INIT_ADAPT_MON_LATCH_BYPASS_API */
    H25_DS_INIT_ADAPT_CEN_LATCH_BYPASS_APIf, /* DS_INIT_ADAPT_CEN_LATCH_BYPASS_API */
    H25_DS_INIT_SAS_6G_ADAPT_BYPASS_APIf,    /* DS_INIT_SAS_6G_ADAPT_BYPASS_API */
    H25_DS_INIT_CENTERING_RATIO_APIf,        /* DS_INIT_CENTERING_RATIO_API */
    H25_DS_INIT_CENTERING_FINETUNE_BYPASS_APIf, /* DS_INIT_CENTERING_FINETUNE_BYPASS_API */
    H25_DS_INIT_WINDOW_EN_APIf,              /* DS_INIT_WINDOW_EN_API */
    H25_DS_CSR5_SPARE31TO25_APIf,            /* DS_CSR5_SPARE31TO25_API */
    H25_DS_RX_BW_CFG_G3_APIf,                /* DS_RX_BW_CFG_G3_API */
    H25_DS_RX_ZERO_G3_APIf,                  /* DS_RX_ZERO_G3_API */
    H25_DS_RX_BOOST_G3_APIf,                 /* DS_RX_BOOST_G3_API */
    H25_DS_TX_DEEMPH_G3_APIf,                /* DS_TX_DEEMPH_G3_API */
H25_DSAPI_CSR6_ALLf,                     /* DSAPICSR6 */
    H25_DS_INIT_GAIN_BYPASS_APIf,            /* DS_INIT_GAIN_BYPASS_API */
    H25_DS_INIT_COARSE_TBL_SEL_APIf,         /* DS_INIT_COARSE_TBL_SEL_API */
    H25_DS_INIT_FINE_TBL_SEL_APIf,           /* DS_INIT_FINE_TBL_SEL_API */
    H25_DS_INIT_BOOST_ALGORITHM_SEL_APIf,    /* DS_INIT_BOOST_ALGORITHM_SEL_API */
    H25_DS_INIT_CHANNEL_NUM_SEL_APIf,        /* DS_INIT_CHANNEL_NUM_SEL_API */
    H25_DS_INIT_SQH_ADJ_BY_TEMP_APIf,        /* DS_INIT_SQH_ADJ_BY_TEMP_API */
    H25_DS_CONT_ADAPT_TRIGGER_BOOST_TH1_APIf, /* DS_CONT_ADAPT_TRIGGER_BOOST_TH1_API */
    H25_DS_CONT_ADAPT_TRIGGER_BOOST_TH2_APIf, /* DS_CONT_ADAPT_TRIGGER_BOOST_TH2_API */
    H25_DS_CONT_ADAPT_TRIGGER_BOOST_TH3_APIf, /* DS_CONT_ADAPT_TRIGGER_BOOST_TH3_API */
    H25_DS_CONT_ADAPT_TRIGGER_BOOST_TH4_APIf, /* DS_CONT_ADAPT_TRIGGER_BOOST_TH4_API */
    H25_DS_INIT_EXCEPTION_RESTART_EN_APIf,   /* DS_INIT_EXCEPTION_RESTART_EN_API */
    H25_DS_CSR6_SPARE31TO25_APIf,            /* DS_CSR6_SPARE31TO25_API */
    H25_DS_RX_BW_CFG_G4_APIf,                /* DS_RX_BW_CFG_G4_API */
    H25_DS_RX_ZERO_G4_APIf,                  /* DS_RX_ZERO_G4_API */
    H25_DS_RX_BOOST_G4_APIf,                 /* DS_RX_BOOST_G4_API */
    H25_DS_TX_DEEMPH_G4_APIf,                /* DS_TX_DEEMPH_G4_API */
H25_DSAPI_CSR7_ALLf,                     /* DSAPICSR7 */
    H25_DS_CONT_RESTART_INIT_ADAPT_EN_APIf,  /* DS_CONT_RESTART_INIT_ADAPT_EN_API */
    H25_DS_CONT_ALGORITHM_SEL_APIf,          /* DS_CONT_ALGORITHM_SEL_API */
    H25_DS_CONT_EYE_WINDOW_APIf,             /* DS_CONT_EYE_WINDOW_API */
    H25_DS_CONT_EYE_AVG_NUM_APIf,            /* DS_CONT_EYE_AVG_NUM_API */
    H25_DS_CONT_LMS_WINDOW_APIf,             /* DS_CONT_LMS_WINDOW_API */
    H25_DS_CONT_EXIT_LOWPWR_EQ_EN_APIf,      /* DS_CONT_EXIT_LOWPWR_EQ_EN_API */
    H25_DS_CONT_LOS_PROT_CDR_BYPASS_APIf,    /* DS_CONT_LOS_PROT_CDR_BYPASS_API */
    H25_DS_CONT_GAIN_EN_APIf,                /* DS_CONT_GAIN_EN_API */
    H25_DS_CONT_SQH_ADJ_BY_TEMP_APIf,        /* DS_CONT_SQH_ADJ_BY_TEMP_API */
    H25_DS_CONT_SQH_ADJ_BY_TAP_APIf,         /* DS_CONT_SQH_ADJ_BY_TAP_API */
    H25_DS_CONT_CTLEVCM_BYPASS_APIf,         /* DS_CONT_CTLEVCM_BYPASS_API */
    H25_DS_CONT_TAP4_BYPASS_APIf,            /* DS_CONT_TAP4_BYPASS_API */
    H25_DS_CONT_TAP3_BYPASS_APIf,            /* DS_CONT_TAP3_BYPASS_API */
    H25_DS_CONT_TAP2_BYPASS_APIf,            /* DS_CONT_TAP2_BYPASS_API */
    H25_DS_CONT_TAP1_BYPASS_APIf,            /* DS_CONT_TAP1_BYPASS_API */
    H25_DS_CONT_CENTERING_BYPASS_APIf,       /* DS_CONT_CENTERING_BYPASS_API */
    H25_DS_CONT_CTLEOFST_BYPASS_APIf,        /* DS_CONT_CTLEOFST_BYPASS_API */
    H25_DS_CONT_TEMP_DIF_SEL_APIf,           /* DS_CONT_TEMP_DIF_SEL_API */
    H25_DS_CONT_BST_ADJ_BY_TAP_APIf,         /* DS_CONT_BST_ADJ_BY_TAP_API */
    H25_DS_CONT_BST_ADJ_BY_TEMP_APIf,        /* DS_CONT_BST_ADJ_BY_TEMP_API */
    H25_DS_CONT_RUN_INTERVAL_APIf,           /* DS_CONT_RUN_INTERVAL_API */
    H25_DS_CSR7_SPARE31TO25_APIf,            /* DS_CSR7_SPARE31TO25_API */
    H25_DS_RX_BW_CFG_G5_APIf,                /* DS_RX_BW_CFG_G5_API */
    H25_DS_RX_ZERO_G5_APIf,                  /* DS_RX_ZERO_G5_API */
    H25_DS_RX_BOOST_G5_APIf,                 /* DS_RX_BOOST_G5_API */
    H25_DS_TX_DEEMPH_G5_APIf,                /* DS_TX_DEEMPH_G5_API */
H25_DSAPI_CSR8_ALLf,                     /* DSAPICSR8 */
    H25_DS_LT_FOM_ALGORITHM_SEL_APIf,        /* DS_LT_FOM_ALGORITHM_SEL_API */
    H25_DS_LT_CTLEOFST_EN_APIf,              /* DS_LT_CTLEOFST_EN_API */
    H25_DS_LT_GAIN_BYPASS_APIf,              /* DS_LT_GAIN_BYPASS_API */
    H25_DS_LT_CENTERING_EN_APIf,             /* DS_LT_CENTERING_EN_API  */
    H25_DS_LT_FOM_TYPE_APIf,                 /* DS_LT_FOM_TYPE_API */
    H25_DS_LT_DIR_ALGORITHM_SEL_APIf,        /* DS_LT_DIR_ALGORITHM_SEL_API */
    H25_DS_LT_DIR_PRE1_PRESET_APIf,          /* DS_LT_DIR_PRE1_PRESET_API */
    H25_DS_LT_DIR_POST1_PRESET_APIf,         /* DS_LT_DIR_POST1_PRESET_API */
    H25_DS_LT_DIR_PRE1_TH1_APIf,             /* DS_LT_DIR_PRE1_TH1_API */
    H25_DS_LT_DIR_PRE1_TH2_APIf,             /* DS_LT_DIR_PRE1_TH2_API */
    H25_DS_LT_CHANNEL_NUM_SEL_APIf,          /* DS_LT_CHANNEL_NUM_SEL_API */
    H25_DS_LT_DFE_TAP1_BYPASS_APIf,          /* DS_LT_DFE_TAP1_BYPASS_API */
    H25_DS_CSR8_SPARE8TO0f,                  /* DS_CSR8_SPARE8TO0 */
H25_DSAPI_CSR9_ALLf,                     /* DSAPICSR9 */
    H25_DS_LT_DIR_PRE2_TH1_APIf,             /* DS_LT_DIR_PRE2_TH1_API */
    H25_DS_LT_DIR_PRE2_TH2_APIf,             /* DS_LT_DIR_PRE2_TH2_API */
    H25_DS_LT_DIR_POST1_TH1_APIf,            /* DS_LT_DIR_POST1_TH1_API */
    H25_DS_LT_DIR_POST1_TH2_APIf,            /* DS_LT_DIR_POST1_TH2_API */
    H25_DS_LT_DIR_POST2_TH1_APIf,            /* DS_LT_DIR_POST2_TH1_API */
    H25_DS_LT_DIR_POST2_TH2_APIf,            /* DS_LT_DIR_POST2_TH2_API */
    H25_DS_DFX_MODE_APIf,                    /* DS_DFX_MODE_API */
    H25_DS_CSR9_SPARE9TO0f,                  /* DS_CSR9_SPARE9TO0 */
H25_DSAPI_CSR10_ALLf,                    /* DSAPICSR10 */
    H25_DS_TOP_FSM_APIf,                     /* DS_TOP_FSM_API */
    H25_DS_SUB0_FSM_APIf,                    /* DS_SUB0_FSM_API */
    H25_DS_SUB1_FSM_APIf,                    /* DS_SUB1_FSM_API */
    H25_DS_SUB2_FSM_APIf,                    /* DS_SUB2_FSM_API */
    H25_DS_SUB3_FSM_APIf,                    /* DS_SUB3_FSM_API */
    H25_DS_CSR10_SPARE7TO0f,                 /* DS_CSR10_SPARE7TO0 */
H25_DSAPI_CSR11_ALLf,                    /* DSAPICSR11 */
    H25_DS_DONE_STATUS_APIf,                 /* DS_DONE_STATUS_API */
    H25_DS_SOFT_RESET_STATUS_APIf,           /* DS_SOFT_RESET_STATUS_API */
    H25_DS_INIT_ADAPT_SUCCESS_STATUS_APIf,   /* DS_INIT_ADAPT_SUCCESS_STATUS_API */
    H25_DS_DFX_SUCCESS_STATUS_APIf,          /* DS_DFX_SUCCESS_STATUS_API */
    H25_DS_COARSETUNE_DONE_STATUS_APIf,      /* DS_COARSETUNE_DONE_STATUS_API */
    H25_DS_FINETUNE_DONE_STATUS_APIf,        /* DS_FINETUNE_DONE_STATUS_API */
    H25_DS_LOS_DET_STATUS_APIf,              /* DS_LOS_DET_STATUS_API */
    H25_DS_HFLOS_STATUS_APIf,                /* DS_HFLOS_STATUS_API */
    H25_DS_DLOS_STATUS_APIf,                 /* DS_DLOS_STATUS_API */
    H25_DS_EYELOS_STATUS_APIf,               /* DS_EYELOS_STATUS_API */
    H25_DS_PPLOS_STATUS_APIf,                /* DS_PPLOS_STATUS_API */
    H25_DS_LFLOS_STATUS_APIf,                /* DS_LFLOS_STATUS_API */
    H25_DS_PCS_SYMBOL_LOS_STATUS_APIf,       /* DS_PCS_SYMBOL_LOS_STATUS_API  */
    H25_DS_PCS_EIOS_LOS_STATUS_APIf,         /* DS_PCS_EIOS_LOS_STATUS_API  */
    H25_DS_COARSETUNE_PIN_EXCEPTION_APIf,    /* DS_COARSETUNE_PIN_EXCEPTION_API */
    H25_DS_FINETUNE_PIN_EXCEPTION_APIf,      /* DS_FINETUNE_PIN_EXCEPTION_API */
    H25_DS_TX_TRAINING_SUCCESS_STATUS_APIf,  /* DS_TX_TRAINING_SUCCESS_STATUS_API */
    H25_DS_CALIB_SUCCESS_STATUS_APIf,        /* DS_CALIB_SUCCESS_STATUS_API */
    H25_DS_CONT_TEMP_RESTART_FINETUNE_DONE_STATUS_APIf, /* DS_CONT_TEMP_RESTART_FINETUNE_DONE_STATUS_API */
    H25_DS_CSR11_SPARE12TO0f,                /* DS_CSR11_SPARE12TO0 */
H25_DSAPI_CSR12_ALLf,                    /* DSAPICSR12 */
    H25_DS_CSR12_SPARE31TO24f,               /* DS_CSR12_SPARE31TO24 */
    H25_DS_DLEV_REG_VAL_APIf,                /* DS_DLEV_REG_VAL_API */
    H25_DS_TAP1_REG_VAL_APIf,                /* DS_TAP1_REG_VAL_API */
    H25_DS_TAP2_REG_VAL_APIf,                /* DS_TAP2_REG_VAL_API */
H25_DSAPI_CSR13_ALLf,                    /* DSAPICSR13 */
    H25_DS_ERR_MSG_APIf,                     /* DS_ERR_MSG_API */
    H25_DS_WARNING_MSG_APIf,                 /* DS_WARNING_MSG_API */
    H25_DS_WARNING_MSG_TOP_FSM_APIf,         /* DS_WARNING_MSG_TOP_FSM_API */
    H25_DS_CSR13_SPARE10TO0f,                /* DS_CSR13_SPARE10TO0 */
H25_ABISTAPI_CSR0_ALLf,                  /* ABISTAPICSR0 */
    H25_EN_TESTITEM_ABIST_APIf,              /* EN_TESTITEM_ABIST_API */
    H25_ABIST_MAX_DATARATE_APIf,             /* ABIST_MAX_DATARATE_API */
    H25_ABIST_CSR0_SPARE11TO0f,              /* ABIST_CSR0_SPARE11TO0 */
H25_ABISTAPI_CSR1_ALLf,                  /* ABISTAPICSR1 */
    H25_IS_TESTCHIP_ABIST_APIf,              /* IS_TESTCHIP_ABIST_API */
    H25_ABIST_LPBK_MODE_APIf,                /* ABIST_LPBK_MODE_API */
    H25_ABIST_TEST_MODE_APIf,                /* ABIST_TEST_MODE_API */
    H25_ABIST_HVCC_MODE_APIf,                /* ABIST_HVCC_MODE_API */
    H25_DSTX_BYPASS_ABIST_APIf,              /* DSTX_BYPASS_ABIST_API */
    H25_DSRX_BYPASS_ABIST_APIf,              /* DSRX_BYPASS_ABIST_API */
H25_ABISTAPI_CSR2_ALLf,                  /* ABISTAPICSR2 */
    H25_ABIST_CSR2_SPARE31TO16f,             /* ABIST_CSR2_SPARE31TO16 */
    H25_ABIST_CS_TEST_RESULT_APIf,           /* ABIST_CS_TEST_RESULT_API */
    H25_ABIST_RESULT_LEN_APIf,               /* ABIST_RESULT_LEN_API */
H25_ABISTAPI_CSR3_ALLf,                  /* ABISTAPICSR3 */
    H25_SS_IS_EXIST_ABIST_APIf,              /* SS_IS_EXIST_ABIST_API */
    H25_ABIST_SUM_TEST_RESULT_APIf,          /* ABIST_SUM_TEST_RESULT_API */
    H25_ABIST_CSR3_SPARE28TO24f,             /* ABIST_CSR3_SPARE28TO24 */
    H25_ABIST_DS_TEST_RESULT_APIf,           /* ABIST_DS_TEST_RESULT_API */
    H25_ABIST_HVCC_VOLT_STAT_APIf,           /* ABIST_HVCC_VOLT_STAT_API */
H25_ABISTAPI_CSR4_ALLf,                  /* ABISTAPICSR4 */
    H25_ABIST_DS_LANE_MAP_APIf,              /* ABIST_DS_LANE_MAP_API */
H25_ABISTAPI_CSR5_ALLf,                  /* ABISTAPICSR5 */
    H25_ABIST_CSR5_SPARE31TO0f,              /* ABIST_CSR5_SPARE31TO0 */
H25_ABISTAPI_CSR6_ALLf,                  /* ABISTAPICSR6 */
    H25_ABIST_CSR6_SPARE31TO0f,              /* ABIST_CSR6_SPARE31TO0 */
H25_ROMAPI_CSR0_ALLf,                /* ROMAPICSR0 */
    H25_ROM_CS0_REFCLK_FREQ_SEL_APIf,        /* ROM_CS0_REFCLK_FREQ_SEL_API */
    H25_ROM_MPHY_RATE_SEL_APIf,              /* ROM_MPHY_RATE_SEL_API */
    H25_ROM_TOP_INIT_STATUS_APIf,            /* ROM_TOP_INIT_STATUS_API */
    H25_ROM_CSR0_SPARE26TO0f,                /* ROM_CSR0_SPARE26TO0 */
H25_ROMAPI_CSR1_ALLf,                /* ROMAPICSR1 */
    H25_ROM_CSR1_SPARE31TO0f,                /* ROM_CSR1_SPARE31TO0 */
H25_ROMAPI_CSR2_ALLf,                /* ROMAPICSR2 */
    H25_ROM_CSR2_SPARE31TO0f,                /* ROM_CSR2_SPARE31TO0 */
H25_ROMAPI_CSR3_ALLf,                /* ROMAPICSR3 */
    H25_ROM_CSR3_SPARE31TO0f,                /* ROM_CSR3_SPARE31TO0 */
H25_ROMAPI_CSR4_ALLf,                /* ROMAPICSR4 */
    H25_ROM_CSR4_SPARE31TO0f,                /* ROM_CSR4_SPARE31TO0 */
H25_ROMAPI_CSR5_ALLf,                /* ROMAPICSR5 */
    H25_ROM_CSR5_SPARE31TO0f,                /* ROM_CSR5_SPARE31TO0 */
H25_ROMAPI_CSR6_ALLf,                /* ROMAPICSR6 */
    H25_ROM_CSR6_SPARE31TO0f,                /* ROM_CSR6_SPARE31TO0 */
H25_ROMAPI_CSR7_ALLf,                /* ROMAPICSR7 */
    H25_ROM_CSR7_SPARE31TO0f,                /* ROM_CSR7_SPARE31TO0 */
H25_MACROAPI_CSR0_ALLf,            /* MACROAPICSR0 */
    H25_MACRO_TYPE_CONFIG_APIf,              /* MACRO_TYPE_CONFIG_API */
    H25_MACRO_WITHOUT_EXTRESISTOR_APIf,      /* MACRO_WITHOUT_EXTRESISTOR_API */
    H25_MACRO_PROT1_INIT_DATARATE_APIf,      /* MACRO_PROT1_INIT_DATARATE_API */
    H25_MACRO_PROT1_INIT_PWRMODE_APIf,       /* MACRO_PROT1_INIT_PWRMODE_API */
    H25_MACRO_PROT1_INIT_DATAWIDTH_APIf,     /* MACRO_PROT1_INIT_DATAWIDTH_API */
    H25_MACRO_PROT2_INIT_DATARATE_APIf,      /* MACRO_PROT2_INIT_DATARATE_API */
    H25_MACRO_PROT2_INIT_PWRMODE_APIf,       /* MACRO_PROT2_INIT_PWRMODE_API */
    H25_MACRO_PROT2_INIT_DATAWIDTH_APIf,     /* MACRO_PROT2_INIT_DATAWIDTH_API */
    H25_MACRO_INIT_LANE_DISABLE_APIf,        /* MACRO_INIT_LANE_DISABLE_API */
    H25_MACRO_INIT_TESTCHIP_EN_APIf,         /* MACRO_INIT_TESTCHIP_EN_API */
    H25_MPHY_ENTERH8_TX_TERM_WAIT_TIME_APIf, /* MPHY_ENTERH8_TX_TERM_WAIT_TIME_API */
    H25_MACRO_MCK_CRG_MODE_APIf,             /* MACRO_MCK_CRG_MODE_API */
H25_MACROAPI_CSR1_ALLf,            /* MACROAPICSR1 */
    H25_PCIE_DS_LINK_MODE_APIf,              /* PCIE_DS_LINK_MODE_API */
    H25_MPHY_LOW_POWER_WAIT_TIME_APIf,       /* MPHY_LOW_POWER_WAIT_TIME_API */
    H25_MPHY_RXWCLK_OFF_WAIT_TIME_APIf,      /* MPHY_RXWCLK_OFF_WAIT_TIME_API */
    H25_USB_DS_RATE_MODE_APIf,               /* USB_DS_RATE_MODE_API */
    H25_TOP_INIT_STATUS_APIf,                /* TOP_INIT_STATUS_API */
    H25_CALIB_STATUS_APIf,                   /* CALIB_STATUS_API */
    H25_MACRO_PROCESS_VERSION_APIf,          /* MACRO_PROCESS_VERSION_API */
    H25_MACRO_MPHY_MODE_APIf,                /* MACRO_MPHY_MODE_API */
    H25_MACRO_MPHY_RELOAD_TIME_APIf,         /* MACRO_MPHY_RELOAD_TIME_API */
    H25_MACRO_MPHY_FT_LEAKAGE_APIf,          /* MACRO_MPHY_FT_LEAKAGE_API */
    H25_MACRO_CSR0_SPARE13TO0f,              /* MACRO_CSR0_SPARE13TO0 */
H25_MACROAPI_CSR2_ALLf,                  /* MACROAPICSR2 */
    H25_MACRO_SW_INIT_BYPASS_APIf,           /* MACRO_SW_INIT_BYPASS_API */
    H25_MACRO_CSR2_SPARE30TO10f,             /* MACRO_CSR2_SPARE30TO10 */
    H25_G_DPMSIGN_APIf,                      /* G_DPMSIGN_API */
    H25_G_DPMVALUE_APIf,                     /* G_DPMVALUE_API */
H25_MACROAPI_CSR3_ALLf,                  /* MACROAPICSR3 */
    H25_MACRO_CSR3_SPARE31TO19f,             /* MACRO_CSR3_SPARE31TO19 */
    H25_MACRO_CS0_EFUSE_LCPLL_KP_FINEf,      /* MACRO_CS0_EFUSE_LCPLL_KP_FINE */
    H25_MACRO_CS0_EFUSE_LCPLL_KTDCf,         /* MACRO_CS0_EFUSE_LCPLL_KTDC */
H25_MACROAPI_CSR4_ALLf,                  /* MACROAPICSR4 */
    H25_MACRO_CSR4_SPARE31TO19f,             /* MACRO_CSR4_SPARE31TO19 */
    H25_MACRO_CS1_EFUSE_LCPLL_KP_FINEf,      /* MACRO_CS1_EFUSE_LCPLL_KP_FINE */
    H25_MACRO_CS1_EFUSE_LCPLL_KTDCf,         /* MACRO_CS1_EFUSE_LCPLL_KTDC */
H25_MACROAPI_CSR5_ALLf,                  /* MACROAPICSR5 */
    H25_MACRO_CSR5_SPARE31TO0f,              /* MACRO_CSR5_SPARE31TO0 */
H25_MACROAPI_CSR6_ALLf,                  /* MACROAPICSR6 */
    H25_MACRO_CSR6_SPARE31TO0f,              /* MACRO_CSR6_SPARE31TO0 */
H25_MACROAPI_CSR7_ALLf,                  /* MACROAPICSR7 */
    H25_MACRO_FW_HEART_CNT_APIf,             /* MACRO_FW_HEART_CNT_API */
H25_TOPFSMAPI_CSR0_ALLf,                        /* TOPFSM */
    H25_TOP_FSM_FUN_INPUT_PARA_32BIT0_APIf,  /* TOP_FSM_FUN_INPUT_PARA_32BIT0_API */
    H25_TOP_FSM_FUN_INPUT_PARA_16BIT0_APIf,  /* TOP_FSM_FUN_INPUT_PARA_16BIT0_API */
    H25_TOP_FSM_FUN_INPUT_PARA_16BIT1_APIf,  /* TOP_FSM_FUN_INPUT_PARA_16BIT1_API */
    H25_TOP_FSM_FUN_INPUT_PARA_8BIT0_APIf,   /* TOP_FSM_FUN_INPUT_PARA_8BIT0_API */
    H25_TOP_FSM_FUN_INPUT_PARA_8BIT1_APIf,   /* TOP_FSM_FUN_INPUT_PARA_8BIT1_API */
    H25_TOP_FSM_FUN_INPUT_PARA_8BIT2_APIf,   /* TOP_FSM_FUN_INPUT_PARA_8BIT2_API */
    H25_TOP_FSM_FUN_INPUT_PARA_8BIT3_APIf,   /* TOP_FSM_FUN_INPUT_PARA_8BIT3_API */
H25_TOPFSMAPI_CSR1_ALLf,                        /* TOPFSM */
    H25_TOP_FSM_FUN_INPUT_PARA_32BIT1_APIf,  /* TOP_FSM_FUN_INPUT_PARA_32BIT1_API */
    H25_TOP_FSM_FUN_INPUT_PARA_16BIT2_APIf,  /* TOP_FSM_FUN_INPUT_PARA_16BIT2_API */
    H25_TOP_FSM_FUN_INPUT_PARA_16BIT3_APIf,  /* TOP_FSM_FUN_INPUT_PARA_16BIT3_API */
    H25_TOP_FSM_FUN_INPUT_PARA_8BIT4_APIf,   /* TOP_FSM_FUN_INPUT_PARA_8BIT4_API */
    H25_TOP_FSM_FUN_INPUT_PARA_8BIT5_APIf,   /* TOP_FSM_FUN_INPUT_PARA_8BIT5_API */
    H25_TOP_FSM_FUN_INPUT_PARA_8BIT6_APIf,   /* TOP_FSM_FUN_INPUT_PARA_8BIT6_API */
    H25_TOP_FSM_FUN_INPUT_PARA_8BIT7_APIf,   /* TOP_FSM_FUN_INPUT_PARA_8BIT7_API */
H25_TOPFSMAPI_CSR2_ALLf,                        /* TOPFSM */
    H25_TOP_FSM_FUN_INPUT_PARA_32BIT2_APIf,  /* TOP_FSM_FUN_INPUT_PARA_32BIT2_API */
    H25_TOP_FSM_FUN_INPUT_PARA_16BIT4_APIf,  /* TOP_FSM_FUN_INPUT_PARA_16BIT4_API */
    H25_TOP_FSM_FUN_INPUT_PARA_16BIT5_APIf,  /* TOP_FSM_FUN_INPUT_PARA_16BIT5_API */
    H25_TOP_FSM_FUN_INPUT_PARA_8BIT8_APIf,   /* TOP_FSM_FUN_INPUT_PARA_8BIT8_API */
    H25_TOP_FSM_FUN_INPUT_PARA_8BIT9_APIf,   /* TOP_FSM_FUN_INPUT_PARA_8BIT9_API */
    H25_TOP_FSM_FUN_INPUT_PARA_8BIT10_APIf,  /* TOP_FSM_FUN_INPUT_PARA_8BIT10_API */
    H25_TOP_FSM_FUN_INPUT_PARA_8BIT11_APIf,  /* TOP_FSM_FUN_INPUT_PARA_8BIT11_API */
H25_TOPFSMAPI_CSR3_ALLf,                        /* TOPFSM */
    H25_TOP_FSM_FUN_INPUT_PARA_32BIT3_APIf,  /* TOP_FSM_FUN_INPUT_PARA_32BIT3_API */
    H25_TOP_FSM_FUN_INPUT_PARA_16BIT6_APIf,  /* TOP_FSM_FUN_INPUT_PARA_16BIT6_API */
    H25_TOP_FSM_FUN_INPUT_PARA_16BIT7_APIf,  /* TOP_FSM_FUN_INPUT_PARA_16BIT7_API */
    H25_TOP_FSM_FUN_INPUT_PARA_8BIT12_APIf,  /* TOP_FSM_FUN_INPUT_PARA_8BIT12_API */
    H25_TOP_FSM_FUN_INPUT_PARA_8BIT13_APIf,  /* TOP_FSM_FUN_INPUT_PARA_8BIT13_API */
    H25_TOP_FSM_FUN_INPUT_PARA_8BIT14_APIf,  /* TOP_FSM_FUN_INPUT_PARA_8BIT14_API */
    H25_TOP_FSM_FUN_INPUT_PARA_8BIT15_APIf,  /* TOP_FSM_FUN_INPUT_PARA_8BIT15_API */
H25_TOPFSMAPI_CSR4_ALLf,                        /* TOPFSM */
    H25_TOP_FSM_FUN_INPUT_PARA_32BIT4_APIf,  /* TOP_FSM_FUN_INPUT_PARA_32BIT4_API */
    H25_TOP_FSM_FUN_INPUT_PARA_16BIT8_APIf,  /* TOP_FSM_FUN_INPUT_PARA_16BIT8_API */
    H25_TOP_FSM_FUN_INPUT_PARA_16BIT9_APIf,  /* TOP_FSM_FUN_INPUT_PARA_16BIT9_API */
    H25_TOP_FSM_FUN_INPUT_PARA_8BIT16_APIf,  /* TOP_FSM_FUN_INPUT_PARA_8BIT16_API */
    H25_TOP_FSM_FUN_INPUT_PARA_8BIT17_APIf,  /* TOP_FSM_FUN_INPUT_PARA_8BIT17_API */
    H25_TOP_FSM_FUN_INPUT_PARA_8BIT18_APIf,  /* TOP_FSM_FUN_INPUT_PARA_8BIT18_API */
    H25_TOP_FSM_FUN_INPUT_PARA_8BIT19_APIf,  /* TOP_FSM_FUN_INPUT_PARA_8BIT19_API */
H25_TOPFSMAPI_CSR5_ALLf,                        /* TOPFSM */
    H25_TOP_FSM_FUN_OUTPUT_PARA_32BIT0_APIf, /* TOP_FSM_FUN_OUTPUT_PARA_32BIT0_API */
    H25_TOP_FSM_FUN_OUTPUT_PARA_16BIT0_APIf, /* TOP_FSM_FUN_OUTPUT_PARA_16BIT0_API */
    H25_TOP_FSM_FUN_OUTPUT_PARA_16BIT1_APIf, /* TOP_FSM_FUN_OUTPUT_PARA_16BIT1_API */
    H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT0_APIf,  /* TOP_FSM_FUN_OUTPUT_PARA_8BIT0_API */
    H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT1_APIf,  /* TOP_FSM_FUN_OUTPUT_PARA_8BIT1_API */
    H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT2_APIf,  /* TOP_FSM_FUN_OUTPUT_PARA_8BIT2_API */
    H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT3_APIf,  /* TOP_FSM_FUN_OUTPUT_PARA_8BIT3_API */
H25_TOPFSMAPI_CSR6_ALLf,                        /* TOPFSM */
    H25_TOP_FSM_FUN_OUTPUT_PARA_32BIT1_APIf, /* TOP_FSM_FUN_OUTPUT_PARA_32BIT1_API */
    H25_TOP_FSM_FUN_OUTPUT_PARA_16BIT2_APIf, /* TOP_FSM_FUN_OUTPUT_PARA_16BIT2_API */
    H25_TOP_FSM_FUN_OUTPUT_PARA_16BIT3_APIf, /* TOP_FSM_FUN_OUTPUT_PARA_16BIT3_API */
    H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT4_APIf,  /* TOP_FSM_FUN_OUTPUT_PARA_8BIT4_API */
    H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT5_APIf,  /* TOP_FSM_FUN_OUTPUT_PARA_8BIT5_API */
    H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT6_APIf,  /* TOP_FSM_FUN_OUTPUT_PARA_8BIT6_API */
    H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT7_APIf,  /* TOP_FSM_FUN_OUTPUT_PARA_8BIT7_API */
H25_TOPFSMAPI_CSR7_ALLf,                        /* TOPFSM */
    H25_TOP_FSM_FUN_OUTPUT_PARA_32BIT2_APIf, /* TOP_FSM_FUN_OUTPUT_PARA_32BIT2_API */
    H25_TOP_FSM_FUN_OUTPUT_PARA_16BIT4_APIf, /* TOP_FSM_FUN_OUTPUT_PARA_16BIT4_API */
    H25_TOP_FSM_FUN_OUTPUT_PARA_16BIT5_APIf, /* TOP_FSM_FUN_OUTPUT_PARA_16BIT5_API */
    H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT8_APIf,  /* TOP_FSM_FUN_OUTPUT_PARA_8BIT8_API */
    H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT9_APIf,  /* TOP_FSM_FUN_OUTPUT_PARA_8BIT9_API */
    H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT10_APIf, /* TOP_FSM_FUN_OUTPUT_PARA_8BIT10_API */
    H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT11_APIf, /* TOP_FSM_FUN_OUTPUT_PARA_8BIT11_API */
H25_TOPFSMAPI_CSR8_ALLf,                        /* TOPFSM */
    H25_TOP_FSM_FUN_OUTPUT_PARA_32BIT3_APIf, /* TOP_FSM_FUN_OUTPUT_PARA_32BIT3_API */
    H25_TOP_FSM_FUN_OUTPUT_PARA_16BIT6_APIf, /* TOP_FSM_FUN_OUTPUT_PARA_16BIT6_API */
    H25_TOP_FSM_FUN_OUTPUT_PARA_16BIT7_APIf, /* TOP_FSM_FUN_OUTPUT_PARA_16BIT7_API */
    H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT12_APIf, /* TOP_FSM_FUN_OUTPUT_PARA_8BIT12_API */
    H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT13_APIf, /* TOP_FSM_FUN_OUTPUT_PARA_8BIT13_API */
    H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT14_APIf, /* TOP_FSM_FUN_OUTPUT_PARA_8BIT14_API */
    H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT15_APIf, /* TOP_FSM_FUN_OUTPUT_PARA_8BIT15_API */
H25_TOPFSMAPI_CSR9_ALLf,                        /* TOPFSM */
    H25_TOP_FSM_FUN_OUTPUT_PARA_32BIT4_APIf, /* TOP_FSM_FUN_OUTPUT_PARA_32BIT4_API */
    H25_TOP_FSM_FUN_OUTPUT_PARA_16BIT8_APIf, /* TOP_FSM_FUN_OUTPUT_PARA_16BIT8_API */
    H25_TOP_FSM_FUN_OUTPUT_PARA_16BIT9_APIf, /* TOP_FSM_FUN_OUTPUT_PARA_16BIT9_API */
    H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT16_APIf, /* TOP_FSM_FUN_OUTPUT_PARA_8BIT16_API */
    H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT17_APIf, /* TOP_FSM_FUN_OUTPUT_PARA_8BIT17_API */
    H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT18_APIf, /* TOP_FSM_FUN_OUTPUT_PARA_8BIT18_API */
    H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT19_APIf, /* TOP_FSM_FUN_OUTPUT_PARA_8BIT19_API */
H25_TOPFSMAPI_CSR10_ALLf,                        /* TOPFSM */
    H25_TOP_FSM_FUN_LOCAL_PARA_32BIT0_APIf,  /* TOP_FSM_FUN_LOCAL_PARA_32BIT0_API */
    H25_TOP_FSM_FUN_LOCAL_PARA_16BIT0_APIf,  /* TOP_FSM_FUN_LOCAL_PARA_16BIT0_API */
    H25_TOP_FSM_FUN_LOCAL_PARA_16BIT1_APIf,  /* TOP_FSM_FUN_LOCAL_PARA_16BIT1_API */
    H25_TOP_FSM_FUN_LOCAL_PARA_8BIT0_APIf,   /* TOP_FSM_FUN_LOCAL_PARA_8BIT0_API */
    H25_TOP_FSM_FUN_LOCAL_PARA_8BIT1_APIf,   /* TOP_FSM_FUN_LOCAL_PARA_8BIT1_API */
    H25_TOP_FSM_FUN_LOCAL_PARA_8BIT2_APIf,   /* TOP_FSM_FUN_LOCAL_PARA_8BIT2_API */
    H25_TOP_FSM_FUN_LOCAL_PARA_8BIT3_APIf,   /* TOP_FSM_FUN_LOCAL_PARA_8BIT3_API */
H25_TOPFSMAPI_CSR11_ALLf,                        /* TOPFSM */
    H25_TOP_FSM_FUN_LOCAL_PARA_32BIT1_APIf,  /* TOP_FSM_FUN_LOCAL_PARA_32BIT1_API */
    H25_TOP_FSM_FUN_LOCAL_PARA_16BIT2_APIf,  /* TOP_FSM_FUN_LOCAL_PARA_16BIT2_API */
    H25_TOP_FSM_FUN_LOCAL_PARA_16BIT3_APIf,  /* TOP_FSM_FUN_LOCAL_PARA_16BIT3_API */
    H25_TOP_FSM_FUN_LOCAL_PARA_8BIT4_APIf,   /* TOP_FSM_FUN_LOCAL_PARA_8BIT4_API */
    H25_TOP_FSM_FUN_LOCAL_PARA_8BIT5_APIf,   /* TOP_FSM_FUN_LOCAL_PARA_8BIT5_API */
    H25_TOP_FSM_FUN_LOCAL_PARA_8BIT6_APIf,   /* TOP_FSM_FUN_LOCAL_PARA_8BIT6_API */
    H25_TOP_FSM_FUN_LOCAL_PARA_8BIT7_APIf,   /* TOP_FSM_FUN_LOCAL_PARA_8BIT7_API */
H25_TOPFSMAPI_CSR12_ALLf,                        /* TOPFSM */
    H25_TOP_FSM_FUN_LOCAL_PARA_32BIT2_APIf,  /* TOP_FSM_FUN_LOCAL_PARA_32BIT2_API */
    H25_TOP_FSM_FUN_LOCAL_PARA_16BIT4_APIf,  /* TOP_FSM_FUN_LOCAL_PARA_16BIT4_API */
    H25_TOP_FSM_FUN_LOCAL_PARA_16BIT5_APIf,  /* TOP_FSM_FUN_LOCAL_PARA_16BIT5_API */
    H25_TOP_FSM_FUN_LOCAL_PARA_8BIT8_APIf,   /* TOP_FSM_FUN_LOCAL_PARA_8BIT8_API */
    H25_TOP_FSM_FUN_LOCAL_PARA_8BIT9_APIf,   /* TOP_FSM_FUN_LOCAL_PARA_8BIT9_API */
    H25_TOP_FSM_FUN_LOCAL_PARA_8BIT10_APIf,  /* TOP_FSM_FUN_LOCAL_PARA_8BIT10_API */
    H25_TOP_FSM_FUN_LOCAL_PARA_8BIT11_APIf,  /* TOP_FSM_FUN_LOCAL_PARA_8BIT11_API */
H25_TOPFSMAPI_CSR13_ALLf,                        /* TOPFSM */
    H25_TOP_FSM_FUN_LOCAL_PARA_32BIT3_APIf,  /* TOP_FSM_FUN_LOCAL_PARA_32BIT3_API */
    H25_TOP_FSM_FUN_LOCAL_PARA_16BIT6_APIf,  /* TOP_FSM_FUN_LOCAL_PARA_16BIT6_API */
    H25_TOP_FSM_FUN_LOCAL_PARA_16BIT7_APIf,  /* TOP_FSM_FUN_LOCAL_PARA_16BIT7_API */
    H25_TOP_FSM_FUN_LOCAL_PARA_8BIT12_APIf,  /* TOP_FSM_FUN_LOCAL_PARA_8BIT12_API */
    H25_TOP_FSM_FUN_LOCAL_PARA_8BIT13_APIf,  /* TOP_FSM_FUN_LOCAL_PARA_8BIT13_API */
    H25_TOP_FSM_FUN_LOCAL_PARA_8BIT14_APIf,  /* TOP_FSM_FUN_LOCAL_PARA_8BIT14_API */
    H25_TOP_FSM_FUN_LOCAL_PARA_8BIT15_APIf,  /* TOP_FSM_FUN_LOCAL_PARA_8BIT15_API */
H25_DSFSMAPI_CSR0_ALLf,                         /* DSFSM */
    H25_DS_FSM_FUN_INPUT_PARA_32BIT0_APIf,   /* DS_FSM_FUN_INPUT_PARA_32BIT0_API */
    H25_DS_FSM_FUN_INPUT_PARA_16BIT0_APIf,   /* DS_FSM_FUN_INPUT_PARA_16BIT0_API */
    H25_DS_FSM_FUN_INPUT_PARA_16BIT1_APIf,   /* DS_FSM_FUN_INPUT_PARA_16BIT1_API */
    H25_DS_FSM_FUN_INPUT_PARA_8BIT0_APIf,    /* DS_FSM_FUN_INPUT_PARA_8BIT0_API */
    H25_DS_FSM_FUN_INPUT_PARA_8BIT1_APIf,    /* DS_FSM_FUN_INPUT_PARA_8BIT1_API */
    H25_DS_FSM_FUN_INPUT_PARA_8BIT2_APIf,    /* DS_FSM_FUN_INPUT_PARA_8BIT2_API */
    H25_DS_FSM_FUN_INPUT_PARA_8BIT3_APIf,    /* DS_FSM_FUN_INPUT_PARA_8BIT3_API */
H25_DSFSMAPI_CSR1_ALLf,                         /* DSFSM */
    H25_DS_FSM_FUN_INPUT_PARA_32BIT1_APIf,   /* DS_FSM_FUN_INPUT_PARA_32BIT1_API */
    H25_DS_FSM_FUN_INPUT_PARA_16BIT2_APIf,   /* DS_FSM_FUN_INPUT_PARA_16BIT2_API */
    H25_DS_FSM_FUN_INPUT_PARA_16BIT3_APIf,   /* DS_FSM_FUN_INPUT_PARA_16BIT3_API */
    H25_DS_FSM_FUN_INPUT_PARA_8BIT4_APIf,    /* DS_FSM_FUN_INPUT_PARA_8BIT4_API */
    H25_DS_FSM_FUN_INPUT_PARA_8BIT5_APIf,    /* DS_FSM_FUN_INPUT_PARA_8BIT5_API */
    H25_DS_FSM_FUN_INPUT_PARA_8BIT6_APIf,    /* DS_FSM_FUN_INPUT_PARA_8BIT6_API */
    H25_DS_FSM_FUN_INPUT_PARA_8BIT7_APIf,    /* DS_FSM_FUN_INPUT_PARA_8BIT7_API */
H25_DSFSMAPI_CSR2_ALLf,                         /* DSFSM */
    H25_DS_FSM_FUN_INPUT_PARA_32BIT2_APIf,   /* DS_FSM_FUN_INPUT_PARA_32BIT2_API */
    H25_DS_FSM_FUN_INPUT_PARA_16BIT4_APIf,   /* DS_FSM_FUN_INPUT_PARA_16BIT4_API */
    H25_DS_FSM_FUN_INPUT_PARA_16BIT5_APIf,   /* DS_FSM_FUN_INPUT_PARA_16BIT5_API */
    H25_DS_FSM_FUN_INPUT_PARA_8BIT8_APIf,    /* DS_FSM_FUN_INPUT_PARA_8BIT8_API */
    H25_DS_FSM_FUN_INPUT_PARA_8BIT9_APIf,    /* DS_FSM_FUN_INPUT_PARA_8BIT9_API */
    H25_DS_FSM_FUN_INPUT_PARA_8BIT10_APIf,   /* DS_FSM_FUN_INPUT_PARA_8BIT10_API */
    H25_DS_FSM_FUN_INPUT_PARA_8BIT11_APIf,   /* DS_FSM_FUN_INPUT_PARA_8BIT11_API */
H25_DSFSMAPI_CSR3_ALLf,                         /* DSFSM */
    H25_DS_FSM_FUN_INPUT_PARA_32BIT3_APIf,   /* DS_FSM_FUN_INPUT_PARA_32BIT3_API */
    H25_DS_FSM_FUN_INPUT_PARA_16BIT6_APIf,   /* DS_FSM_FUN_INPUT_PARA_16BIT6_API */
    H25_DS_FSM_FUN_INPUT_PARA_16BIT7_APIf,   /* DS_FSM_FUN_INPUT_PARA_16BIT7_API */
    H25_DS_FSM_FUN_INPUT_PARA_8BIT12_APIf,   /* DS_FSM_FUN_INPUT_PARA_8BIT12_API */
    H25_DS_FSM_FUN_INPUT_PARA_8BIT13_APIf,   /* DS_FSM_FUN_INPUT_PARA_8BIT13_API */
    H25_DS_FSM_FUN_INPUT_PARA_8BIT14_APIf,   /* DS_FSM_FUN_INPUT_PARA_8BIT14_API */
    H25_DS_FSM_FUN_INPUT_PARA_8BIT15_APIf,   /* DS_FSM_FUN_INPUT_PARA_8BIT15_API */
H25_DSFSMAPI_CSR4_ALLf,                         /* DSFSM */
    H25_DS_FSM_FUN_INPUT_PARA_32BIT4_APIf,   /* DS_FSM_FUN_INPUT_PARA_32BIT4_API */
    H25_DS_FSM_FUN_INPUT_PARA_16BIT8_APIf,   /* DS_FSM_FUN_INPUT_PARA_16BIT8_API */
    H25_DS_FSM_FUN_INPUT_PARA_16BIT9_APIf,   /* DS_FSM_FUN_INPUT_PARA_16BIT9_API */
    H25_DS_FSM_FUN_INPUT_PARA_8BIT16_APIf,   /* DS_FSM_FUN_INPUT_PARA_8BIT16_API */
    H25_DS_FSM_FUN_INPUT_PARA_8BIT17_APIf,   /* DS_FSM_FUN_INPUT_PARA_8BIT17_API */
    H25_DS_FSM_FUN_INPUT_PARA_8BIT18_APIf,   /* DS_FSM_FUN_INPUT_PARA_8BIT18_API */
    H25_DS_FSM_FUN_INPUT_PARA_8BIT19_APIf,   /* DS_FSM_FUN_INPUT_PARA_8BIT19_API */
H25_DSFSMAPI_CSR5_ALLf,                         /* DSFSM */
    H25_DS_FSM_FUN_OUTPUT_PARA_32BIT0_APIf,  /* DS_FSM_FUN_OUTPUT_PARA_32BIT0_API */
    H25_DS_FSM_FUN_OUTPUT_PARA_16BIT0_APIf,  /* DS_FSM_FUN_OUTPUT_PARA_16BIT0_API */
    H25_DS_FSM_FUN_OUTPUT_PARA_16BIT1_APIf,  /* DS_FSM_FUN_OUTPUT_PARA_16BIT1_API */
    H25_DS_FSM_FUN_OUTPUT_PARA_8BIT0_APIf,   /* DS_FSM_FUN_OUTPUT_PARA_8BIT0_API */
    H25_DS_FSM_FUN_OUTPUT_PARA_8BIT1_APIf,   /* DS_FSM_FUN_OUTPUT_PARA_8BIT1_API */
    H25_DS_FSM_FUN_OUTPUT_PARA_8BIT2_APIf,   /* DS_FSM_FUN_OUTPUT_PARA_8BIT2_API */
    H25_DS_FSM_FUN_OUTPUT_PARA_8BIT3_APIf,   /* DS_FSM_FUN_OUTPUT_PARA_8BIT3_API */
H25_DSFSMAPI_CSR6_ALLf,                         /* DSFSM */
    H25_DS_FSM_FUN_OUTPUT_PARA_32BIT1_APIf,  /* DS_FSM_FUN_OUTPUT_PARA_32BIT1_API */
    H25_DS_FSM_FUN_OUTPUT_PARA_16BIT2_APIf,  /* DS_FSM_FUN_OUTPUT_PARA_16BIT2_API */
    H25_DS_FSM_FUN_OUTPUT_PARA_16BIT3_APIf,  /* DS_FSM_FUN_OUTPUT_PARA_16BIT3_API */
    H25_DS_FSM_FUN_OUTPUT_PARA_8BIT4_APIf,   /* DS_FSM_FUN_OUTPUT_PARA_8BIT4_API */
    H25_DS_FSM_FUN_OUTPUT_PARA_8BIT5_APIf,   /* DS_FSM_FUN_OUTPUT_PARA_8BIT5_API */
    H25_DS_FSM_FUN_OUTPUT_PARA_8BIT6_APIf,   /* DS_FSM_FUN_OUTPUT_PARA_8BIT6_API */
    H25_DS_FSM_FUN_OUTPUT_PARA_8BIT7_APIf,   /* DS_FSM_FUN_OUTPUT_PARA_8BIT7_API */
H25_DSFSMAPI_CSR7_ALLf,                         /* DSFSM */
    H25_DS_FSM_FUN_OUTPUT_PARA_32BIT2_APIf,  /* DS_FSM_FUN_OUTPUT_PARA_32BIT2_API */
    H25_DS_FSM_FUN_OUTPUT_PARA_16BIT4_APIf,  /* DS_FSM_FUN_OUTPUT_PARA_16BIT4_API */
    H25_DS_FSM_FUN_OUTPUT_PARA_16BIT5_APIf,  /* DS_FSM_FUN_OUTPUT_PARA_16BIT5_API */
    H25_DS_FSM_FUN_OUTPUT_PARA_8BIT8_APIf,   /* DS_FSM_FUN_OUTPUT_PARA_8BIT8_API */
    H25_DS_FSM_FUN_OUTPUT_PARA_8BIT9_APIf,   /* DS_FSM_FUN_OUTPUT_PARA_8BIT9_API */
    H25_DS_FSM_FUN_OUTPUT_PARA_8BIT10_APIf,  /* DS_FSM_FUN_OUTPUT_PARA_8BIT10_API */
    H25_DS_FSM_FUN_OUTPUT_PARA_8BIT11_APIf,  /* DS_FSM_FUN_OUTPUT_PARA_8BIT11_API */
H25_DSFSMAPI_CSR8_ALLf,                         /* DSFSM */
    H25_DS_FSM_FUN_OUTPUT_PARA_32BIT3_APIf,  /* DS_FSM_FUN_OUTPUT_PARA_32BIT3_API */
    H25_DS_FSM_FUN_OUTPUT_PARA_16BIT6_APIf,  /* DS_FSM_FUN_OUTPUT_PARA_16BIT6_API */
    H25_DS_FSM_FUN_OUTPUT_PARA_16BIT7_APIf,  /* DS_FSM_FUN_OUTPUT_PARA_16BIT7_API */
    H25_DS_FSM_FUN_OUTPUT_PARA_8BIT12_APIf,  /* DS_FSM_FUN_OUTPUT_PARA_8BIT12_API */
    H25_DS_FSM_FUN_OUTPUT_PARA_8BIT13_APIf,  /* DS_FSM_FUN_OUTPUT_PARA_8BIT13_API */
    H25_DS_FSM_FUN_OUTPUT_PARA_8BIT14_APIf,  /* DS_FSM_FUN_OUTPUT_PARA_8BIT14_API */
    H25_DS_FSM_FUN_OUTPUT_PARA_8BIT15_APIf,  /* DS_FSM_FUN_OUTPUT_PARA_8BIT15_API */
H25_DSFSMAPI_CSR9_ALLf,                         /* DSFSM */
    H25_DS_FSM_FUN_OUTPUT_PARA_32BIT4_APIf,  /* DS_FSM_FUN_OUTPUT_PARA_32BIT4_API */
    H25_DS_FSM_FUN_OUTPUT_PARA_16BIT8_APIf,  /* DS_FSM_FUN_OUTPUT_PARA_16BIT8_API */
    H25_DS_FSM_FUN_OUTPUT_PARA_16BIT9_APIf,  /* DS_FSM_FUN_OUTPUT_PARA_16BIT9_API */
    H25_DS_FSM_FUN_OUTPUT_PARA_8BIT16_APIf,  /* DS_FSM_FUN_OUTPUT_PARA_8BIT16_API */
    H25_DS_FSM_FUN_OUTPUT_PARA_8BIT17_APIf,  /* DS_FSM_FUN_OUTPUT_PARA_8BIT17_API */
    H25_DS_FSM_FUN_OUTPUT_PARA_8BIT18_APIf,  /* DS_FSM_FUN_OUTPUT_PARA_8BIT18_API */
    H25_DS_FSM_FUN_OUTPUT_PARA_8BIT19_APIf,  /* DS_FSM_FUN_OUTPUT_PARA_8BIT19_API */
H25_DSFSMAPI_CSR10_ALLf,                         /* DSFSM */
    H25_DS_FSM_FUN_LOCAL_PARA_32BIT0_APIf,   /* DS_FSM_FUN_LOCAL_PARA_32BIT0_API */
    H25_DS_FSM_FUN_LOCAL_PARA_16BIT0_APIf,   /* DS_FSM_FUN_LOCAL_PARA_16BIT0_API */
    H25_DS_FSM_FUN_LOCAL_PARA_16BIT1_APIf,   /* DS_FSM_FUN_LOCAL_PARA_16BIT1_API */
    H25_DS_FSM_FUN_LOCAL_PARA_8BIT0_APIf,    /* DS_FSM_FUN_LOCAL_PARA_8BIT0_API */
    H25_DS_FSM_FUN_LOCAL_PARA_8BIT1_APIf,    /* DS_FSM_FUN_LOCAL_PARA_8BIT1_API */
    H25_DS_FSM_FUN_LOCAL_PARA_8BIT2_APIf,    /* DS_FSM_FUN_LOCAL_PARA_8BIT2_API */
    H25_DS_FSM_FUN_LOCAL_PARA_8BIT3_APIf,    /* DS_FSM_FUN_LOCAL_PARA_8BIT3_API */
H25_DSFSMAPI_CSR11_ALLf,                         /* DSFSM */
    H25_DS_FSM_FUN_LOCAL_PARA_32BIT1_APIf,   /* DS_FSM_FUN_LOCAL_PARA_32BIT1_API */
    H25_DS_FSM_FUN_LOCAL_PARA_16BIT2_APIf,   /* DS_FSM_FUN_LOCAL_PARA_16BIT2_API */
    H25_DS_FSM_FUN_LOCAL_PARA_16BIT3_APIf,   /* DS_FSM_FUN_LOCAL_PARA_16BIT3_API */
    H25_DS_FSM_FUN_LOCAL_PARA_8BIT4_APIf,    /* DS_FSM_FUN_LOCAL_PARA_8BIT4_API */
    H25_DS_FSM_FUN_LOCAL_PARA_8BIT5_APIf,    /* DS_FSM_FUN_LOCAL_PARA_8BIT5_API */
    H25_DS_FSM_FUN_LOCAL_PARA_8BIT6_APIf,    /* DS_FSM_FUN_LOCAL_PARA_8BIT6_API */
    H25_DS_FSM_FUN_LOCAL_PARA_8BIT7_APIf,    /* DS_FSM_FUN_LOCAL_PARA_8BIT7_API */
H25_DSFSMAPI_CSR12_ALLf,                         /* DSFSM */
    H25_DS_FSM_FUN_LOCAL_PARA_32BIT2_APIf,   /* DS_FSM_FUN_LOCAL_PARA_32BIT2_API */
    H25_DS_FSM_FUN_LOCAL_PARA_16BIT4_APIf,   /* DS_FSM_FUN_LOCAL_PARA_16BIT4_API */
    H25_DS_FSM_FUN_LOCAL_PARA_16BIT5_APIf,   /* DS_FSM_FUN_LOCAL_PARA_16BIT5_API */
    H25_DS_FSM_FUN_LOCAL_PARA_8BIT8_APIf,    /* DS_FSM_FUN_LOCAL_PARA_8BIT8_API */
    H25_DS_FSM_FUN_LOCAL_PARA_8BIT9_APIf,    /* DS_FSM_FUN_LOCAL_PARA_8BIT9_API */
    H25_DS_FSM_FUN_LOCAL_PARA_8BIT10_APIf,   /* DS_FSM_FUN_LOCAL_PARA_8BIT10_API */
    H25_DS_FSM_FUN_LOCAL_PARA_8BIT11_APIf,   /* DS_FSM_FUN_LOCAL_PARA_8BIT11_API */
H25_DSFSMAPI_CSR13_ALLf,                         /* DSFSM */
    H25_DS_FSM_FUN_LOCAL_PARA_32BIT3_APIf,   /* DS_FSM_FUN_LOCAL_PARA_32BIT3_API */
    H25_DS_FSM_FUN_LOCAL_PARA_16BIT6_APIf,   /* DS_FSM_FUN_LOCAL_PARA_16BIT6_API */
    H25_DS_FSM_FUN_LOCAL_PARA_16BIT7_APIf,   /* DS_FSM_FUN_LOCAL_PARA_16BIT7_API */
    H25_DS_FSM_FUN_LOCAL_PARA_8BIT12_APIf,   /* DS_FSM_FUN_LOCAL_PARA_8BIT12_API */
    H25_DS_FSM_FUN_LOCAL_PARA_8BIT13_APIf,   /* DS_FSM_FUN_LOCAL_PARA_8BIT13_API */
    H25_DS_FSM_FUN_LOCAL_PARA_8BIT14_APIf,   /* DS_FSM_FUN_LOCAL_PARA_8BIT14_API */
    H25_DS_FSM_FUN_LOCAL_PARA_8BIT15_APIf,   /* DS_FSM_FUN_LOCAL_PARA_8BIT15_API */
HILINK_H25_REG_FIELD_END
} HILINK_REG_FIELD_E;

#endif
