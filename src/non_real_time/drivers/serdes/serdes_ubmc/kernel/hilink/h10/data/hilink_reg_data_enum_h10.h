// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: This file contain all reg param.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#ifndef HILINK_REG_DATA_ENUM_H10_H
#define HILINK_REG_DATA_ENUM_H10_H

typedef enum {
    H10_CP_CSR0r = 0,
    H10_CP_CSR1r,
    H10_CP_CSR2r,
    H10_CP_CSR3r,
    H10_CP_CSR4r,
    H10_CP_CSR5r,
    H10_CP_CSR6r,
    H10_CP_CSR7r,
    H10_CP_CSR8r,
    H10_CP_CSR9r,
    H10_CP_CSR10r,
    H10_CP_CSR11r,
    H10_CP_CSR12r,
    H10_CP_CSR13r,
    H10_CP_CSR14r,
    H10_CP_CSR15r,
    H10_CP_CSR16r,
    H10_CP_CSR17r,
    H10_CP_CSR18r,
    H10_CP_CSR19r,
    H10_CP_CSR20r,
    H10_CP_CSR21r,
    H10_CP_CSR22r,
    H10_CP_CSR23r,
    H10_CP_CSR24r,
    H10_CP_CSR25r,
    H10_CP_CSR26r,
    H10_CP_CSR27r,
    H10_CP_CSR28r,
    H10_CP_CSR29r,
    H10_CP_CSR30r,
    H10_CP_CSR31r,
    H10_CP_CSR32r,
    H10_CP_CSR33r,
    H10_CP_CSR34r,
    H10_CP_CSR35r,
    H10_CP_CSR36r,
    H10_CP_CSR37r,
    H10_CP_CSR38r,
    H10_CP_CSR40r,

    H10_CS_CSR0r,
    H10_CS_CSR1r,
    H10_CS_CSR2r,
    H10_CS_CSR3r,
    H10_CS_CSR4r,
    H10_CS_CSR5r,
    H10_CS_CSR6r,
    H10_CS_CSR7r,
    H10_CS_CSR8r,
    H10_CS_CSR9r,
    H10_CS_CSR10r,
    H10_CS_CSR11r,
    H10_CS_CSR12r,
    H10_CS_CSR13r,
    H10_CS_CSR14r,
    H10_CS_CSR15r,
    H10_CS_CSR16r,
    H10_CS_CSR17r,
    H10_CS_CSR18r,
    H10_CS_CSR19r,
    H10_CS_CSR20r,
    H10_CS_CSR21r,
    H10_CS_CSR22r,
    H10_CS_CSR23r,
    H10_CS_CSR24r,
    H10_CS_CSR25r,
    H10_CS_CSR26r,
    H10_CS_CSR27r,
    H10_CS_CSR28r,
    H10_CS_CSR29r,
    H10_CS_CSR30r,
    H10_CS_CSR31r,
    H10_CS_CSR32r,
    H10_CS_CSR33r,
    H10_CS_CSR34r,
    H10_CS_CSR35r,
    H10_CS_CSR36r,
    H10_CS_CSR37r,
    H10_CS_CSR38r,
    H10_CS_CSR39r,
    H10_CS_CSR40r,
    H10_CS_CSR41r,
    H10_CS_CSR42r,
    H10_CS_CSR43r,
    H10_CS_CSR44r,
    H10_CS_CSR45r,
    H10_CS_CSR46r,
    H10_CS_CSR47r,
    H10_CS_CSR48r,
    H10_CS_CSR49r,
    H10_CS_CSR50r,
    H10_CS_CSR51r,
    H10_CS_CSR52r,
    H10_CS_CSR53r,
    H10_CS_CSR54r,
    H10_CS_CSR55r,
    H10_CS_CSR56r,
    H10_CS_CSR57r,
    H10_CS_CSR58r,
    H10_CS_CSR59r,
    H10_CS_CSR60r,
    H10_CS_CSR61r,
    H10_CS_CSR62r,
    H10_CS_CSR63r,
    H10_CS_CSR64r,
    H10_CS_CSR65r,
    H10_CS_CSR66r,
    H10_CS_CSR67r,
    H10_CS_CSR68r,
    H10_CS_CSR69r,
    H10_CS_CSR70r,
    H10_CS_CSR71r,
    H10_CS_CSR72r,
    H10_CS_CSR73r,
    H10_CS_CSR74r,
    H10_CS_CSR75r,
    H10_CS_CSR76r,
    H10_CS_CSR77r,
    H10_CS_CSR78r,
    H10_CS_CSR79r,
    H10_CS_CSR80r,
    H10_CS_CSR81r,
    H10_CS_CSR82r,
    H10_CS_CSR83r,
    H10_CS_CSR84r,
    H10_CS_CSR85r,
    H10_CS_CSR86r,
    H10_CS_CSR87r,
    H10_CS_CSR88r,
    H10_CS_CSR89r,
    H10_CS_CSR90r,
    H10_CS_CSR91r,
    H10_CS_CSR92r,
    H10_CS_CSR93r,
    H10_CS_CSR94r,
    H10_CS_CSR95r,
    H10_CS_CSR96r,
    H10_CS_CSR97r,
    H10_CS_CSR98r,
    H10_CS_CSR99r,
    H10_CS_CSR100r,
    H10_CS_CSR101r,
    H10_CS_CSR102r,
    H10_CS_CSR103r,
    H10_CS_CSR104r,
    H10_CS_CSR105r,
    H10_CS_CSR106r,
    H10_CS_CSR107r,
    H10_CS_CSR108r,
    H10_CS_CSR109r,
    H10_CS_CSR110r,
    H10_CS_CSR111r,
    H10_CS_CSR112r,
    H10_CS_CSR113r,
    H10_CS_CSR114r,
    H10_CS_CSR115r,
    H10_CS_CSR116r,
    H10_CS_CSR117r,
    H10_CS_CSR118r,
    H10_CS_CSR119r,
    H10_CS_CSR120r,
    H10_CS_CSR121r,
    H10_CS_CSR122r,
    H10_CS_CSR123r,
    H10_CS_CSR124r,
    H10_CS_CSR125r,
    H10_CS_CSR126r,
    H10_CS_CSR127r,

    H10_TX_CSR0r,
    H10_TX_CSR1r,
    H10_TX_CSR2r,
    H10_TX_CSR3r,
    H10_TX_CSR4r,
    H10_TX_CSR5r,
    H10_TX_CSR6r,
    H10_TX_CSR7r,
    H10_TX_CSR8r,
    H10_TX_CSR9r,
    H10_TX_CSR10r,
    H10_TX_CSR11r,
    H10_TX_CSR12r,
    H10_TX_CSR13r,
    H10_TX_CSR14r,
    H10_TX_CSR15r,
    H10_TX_CSR16r,
    H10_TX_CSR17r,
    H10_TX_CSR18r,
    H10_TX_CSR19r,
    H10_TX_CSR20r,
    H10_TX_CSR21r,
    H10_TX_CSR22r,
    H10_TX_CSR23r,
    H10_TX_CSR24r,
    H10_TX_CSR25r,
    H10_TX_CSR26r,
    H10_TX_CSR27r,
    H10_TX_CSR28r,
    H10_TX_CSR29r,
    H10_TX_CSR30r,
    H10_TX_CSR31r,
    H10_TX_CSR32r,
    H10_TX_CSR33r,
    H10_TX_CSR34r,
    H10_TX_CSR35r,
    H10_TX_CSR36r,
    H10_TX_CSR37r,
    H10_TX_CSR38r,
    H10_TX_CSR39r,
    H10_TX_CSR40r,
    H10_TX_CSR41r,
    H10_TX_CSR42r,
    H10_TX_CSR43r,
    H10_TX_CSR44r,

    H10_RX_CSR0r,
    H10_RX_CSR1r,
    H10_RX_CSR2r,
    H10_RX_CSR3r,
    H10_RX_CSR4r,
    H10_RX_CSR5r,
    H10_RX_CSR6r,
    H10_RX_CSR7r,
    H10_RX_CSR8r,
    H10_RX_CSR9r,
    H10_RX_CSR10r,
    H10_RX_CSR11r,
    H10_RX_CSR12r,
    H10_RX_CSR13r,
    H10_RX_CSR14r,
    H10_RX_CSR15r,
    H10_RX_CSR16r,
    H10_RX_CSR17r,
    H10_RX_CSR18r,
    H10_RX_CSR19r,
    H10_RX_CSR20r,
    H10_RX_CSR21r,
    H10_RX_CSR22r,
    H10_RX_CSR23r,
    H10_RX_CSR24r,
    H10_RX_CSR25r,
    H10_RX_CSR26r,
    H10_RX_CSR27r,
    H10_RX_CSR28r,
    H10_RX_CSR29r,
    H10_RX_CSR30r,
    H10_RX_CSR31r,
    H10_RX_CSR32r,
    H10_RX_CSR33r,
    H10_RX_CSR34r,
    H10_RX_CSR35r,
    H10_RX_CSR36r,
    H10_RX_CSR37r,
    H10_RX_CSR38r,
    H10_RX_CSR39r,
    H10_RX_CSR40r,
    H10_RX_CSR41r,
    H10_RX_CSR42r,
    H10_RX_CSR43r,
    H10_RX_CSR44r,
    H10_RX_CSR45r,
    H10_RX_CSR46r,
    H10_RX_CSR47r,
    H10_RX_CSR48r,
    H10_RX_CSR49r,
    H10_RX_CSR50r,
    H10_RX_CSR51r,
    H10_RX_CSR52r,
    H10_RX_CSR53r,
    H10_RX_CSR54r,
    H10_RX_CSR55r,
    H10_RX_CSR56r,
    H10_RX_CSR57r,
    H10_RX_CSR58r,
    H10_RX_CSR59r,
    H10_RX_CSR60r,
    H10_RX_CSR61r,
    H10_RX_CSR62r,
    H10_RX_CSR63r,
    H10_RX_CSR64r,
    H10_RX_CSR65r,
    H10_RX_CSR66r,
    H10_RX_CSR67r,
    H10_RX_CSR68r,
    H10_RX_CSR69r,
    H10_RX_CSR70r,

    /* API */
    H10_DSAPI_CSR0r,
    H10_DSAPI_CSR1r,
    H10_DSAPI_CSR2r,
    H10_DSAPI_CSR3r,
    H10_DSAPI_CSR4r,
    H10_DSAPI_CSR5r,
    H10_DSAPI_CSR6r,
    H10_DSAPI_CSR7r,

    H10_TOPAPI_CSR0r,
    H10_TOPAPI_CSR1r,

    H10_CSAPI_CSR0r,
    H10_CSAPI_CSR1r,
    H10_CSAPI_CSR2r,

    H10_ABISTAPI_CSR0r,
    H10_ABISTAPI_CSR1r,
    H10_ABISTAPI_CSR2r,
    H10_ABISTAPI_CSR3r,
    H10_ABISTAPI_CSR4r,
    H10_ABISTAPI_CSR5r,
    H10_ABISTAPI_CSR6r,

    H10_MACROAPI_CSR0r,
    H10_MACROAPI_CSR1r,
    H10_MACROAPI_CSR2r,
    H10_MACROAPI_CSR3r,
    H10_MACROAPI_CSR4r,
    H10_MACROAPI_CSR5r,
    H10_MACROAPI_CSR6r,
    H10_MACROAPI_CSR7r,
    H10_MACROAPI_CSR8r,
    H10_MACROAPI_CSR9r,
    H10_MACROAPI_CSR10r,
    H10_MACROAPI_CSR11r,
    H10_MACROAPI_CSR12r,
    H10_MACROAPI_CSR13r,
    H10_MACROAPI_CSR14r,
    H10_MACROAPI_CSR15r,
    H10_MACROAPI_CSR16r,
    H10_MACROAPI_CSR17r,
    H10_MACROAPI_CSR18r,
    H10_MACROAPI_CSR19r,
    H10_MACROAPI_CSR20r,
    H10_MACROAPI_CSR21r,
    H10_MACROAPI_CSR22r,
    H10_MACROAPI_CSR23r,
    H10_MACROAPI_CSR24r,
    H10_MACROAPI_CSR25r,
    H10_MACROAPI_CSR26r,
    H10_MACROAPI_CSR27r,
    H10_MACROAPI_CSR28r,
    H10_MACROAPI_CSR29r,
    H10_MACROAPI_CSR30r,
    H10_MACROAPI_CSR31r,

    HILINK_H10_REG_END
} HILINK_H10_REG_E;

typedef enum {
H10_CP_CSR0_ALLf,                        /* reg,default=0x00200060 */
    H10_PMA_TYPEf,                           /* field,bit[21:19],RO,default=0x4, */
    H10_MACRO_RATEf,                         /* field,bit[18:16],RO,default=0x0, */
    H10_MACRO_TYPEf,                         /* field,bit[15:10],RO,default=0x00, */
    H10_MACRO_FOUNDRYf,                      /* field,bit[9:8],RO,default=0x0, */
    H10_MACRO_TECHNODEf,                     /* field,bit[7:5],RO,default=0x3, */
    H10_MACRO_CPDIGREVf,                     /* field,bit[4:0],RO,default=0x00, */
H10_CP_CSR1_ALLf,                        /* reg,default=0x00000000 */
    H10_TOP_FSM_OPERAND_Lf,                  /* field,bit[31:16],RWW,default=0x0000, */
    H10_TOP_FSM_OPERAND_Rf,                  /* field,bit[15:0],RWW,default=0x0000, */
H10_CP_CSR2_ALLf,                        /* reg,default=0x00000000 */
    H10_TOP_FSM_SRAM_OFST_ADDRf,             /* field,bit[25:14],RW,default=0x000, */
    H10_TOP_FSM_CSR_OFST_ADDRf,              /* field,bit[13:0],RO,default=0x0000, */
H10_CP_CSR3_ALLf,                        /* reg,default=0x00000000 */
    H10_TOP_FSM_TIMER_EXPf,                  /* field,bit[30:27],RW,default=0x0, */
    H10_TOP_FSM_TIMER_BASEf,                 /* field,bit[26:13],RW,default=0x0000, */
    H10_TOP_FSM_STARTf,                      /* field,bit[12:12],RWW,default=0x0, */
    H10_TOP_FSM_START_ADDRf,                 /* field,bit[11:0],RW,default=0x000, */
H10_CP_CSR4_ALLf,                        /* reg,default=0x00000000 */
    H10_TOP_FSM_CALC_RESULTf,                /* field,bit[31:0],RO,default=0x00000000, */
H10_CP_CSR5_ALLf,                        /* reg,default=0x00000000 */
    H10_TOP_FSM_OPERATE_DATAf,               /* field,bit[31:0],RO,default=0x00000000, */
H10_CP_CSR6_ALLf,                        /* reg,default=0x00000000 */
    H10_TOP_FSM_OPERATE_ADDRf,               /* field,bit[31:18],RO,default=0x0000, */
    H10_TOP_FSM_CMD_POINTERf,                /* field,bit[11:0],RO,default=0x000, */
H10_CP_CSR7_ALLf,                        /* reg,default=0x00000000 */
    H10_TOP_FSM_OPERATE_MASKf,               /* field,bit[31:22],RO,default=0x000, */
    H10_TOP_FSM_OPERAND_SELf,                /* field,bit[21:21],RO,default=0x0, */
    H10_TOP_FSM_OPERATORf,                   /* field,bit[20:17],RO,default=0x0, */
    H10_TOP_FSM_DONEf,                       /* field,bit[16:16],RO,default=0x0, */
    H10_TOP_FSM_CMDf,                        /* field,bit[15:8],RO,default=0x00, */
    H10_TOP_FSM_STATUSf,                     /* field,bit[5:4],RO,default=0x0, */
    H10_TOP_FSM_POINTER_ERRORf,              /* field,bit[3:3],RC,default=0x0, */
    H10_TOP_FSM_CMD_ERRORf,                  /* field,bit[2:2],RC,default=0x0, */
    H10_TOP_FSM_APB_SLVERRf,                 /* field,bit[0:0],RC,default=0x0, */
H10_CP_CSR8_ALLf,                        /* reg,default=0x04000000 */
    H10_TOP_FSM_HOLD_ENf,                    /* field,bit[26:26],RWW,default=0x1, */
    H10_TOP_FSM_STEP_DEBUGf,                 /* field,bit[25:25],RW,default=0x0, */
    H10_TOP_FSM_CLRf,                        /* field,bit[24:24],RW,default=0x0, */
    H10_TOP_FSM_STACK_ADDR1f,                /* field,bit[23:12],RO,default=0x000, */
    H10_TOP_FSM_STACK_ADDR0f,                /* field,bit[11:0],RO ,default=0x000, */
H10_CP_CSR9_ALLf,                        /* reg,default=0x00000000 */
    H10_TOP_FSM_STACK_ADDR3f,                /* field,bit[23:12],RO,default=0x000, */
    H10_TOP_FSM_STACK_ADDR2f,                /* field,bit[11:0],RO ,default=0x000, */
H10_CP_CSR10_ALLf,                       /* reg,default=0x00000000 */
    H10_TOP_FSM_VARIABLE_Af,                 /* field,bit[31:0],RW,default=0x00000000, */
H10_CP_CSR11_ALLf,                       /* reg,default=0x00000000 */
    H10_TOP_FSM_VARIABLE_Bf,                 /* field,bit[31:0],RW,default=0x00000000, */
H10_CP_CSR12_ALLf,                       /* reg,default=0x00007FF9 */
    H10_SRAM_MAX_ADDRf,                      /* field,bit[14:3],RW,default=0xFFF, */
    H10_CORE_FREQf,                          /* field,bit[2:0],RW,default=0x1, */
H10_CP_CSR13_ALLf,                       /* reg,default=0x00000000 */
    H10_ITFMG_LANEX_RATE_FSM_REQ_ENf,        /* field,bit[31:24],RW,default=0x00, */
    H10_ITFMG_LANEX_POWERDOWN_FSM_REQ_ENf,   /* field,bit[23:16],RW,default=0x00, */
    H10_ITFMG_LANEX_RATE_PIN_ENf,            /* field,bit[15:8],RW,default=0x00, */
    H10_ITFMG_LANEX_POWERDOWN_PIN_ENf,       /* field,bit[7:0],RW,default=0x00, */
H10_CP_CSR14_ALLf,                       /* reg,default=0x0C000000 */
    H10_ALL_SLICE_PLLA_REQf,                 /* field,bit[27:27],RO,default=0x1, */
    H10_ALL_SLICE_PLLB_REQf,                 /* field,bit[26:26],RO,default=0x1, */
    H10_ITFMG_LANEX_LINK_MASKf,              /* field,bit[25:18],RW,default=0x00, */
    H10_ITFMG_LANEX_WIDTH_PIN_ENf,           /* field,bit[17:10],RW,default=0x00, */
    H10_ITFMG_LANEX_PHY_MODE_PIN_ENf,        /* field,bit[9:2],RW,default=0x00, */
    H10_ITFMG_TXRX_FSM_ACKf,                 /* field,bit[1:1],RO,default=0x0, */
    H10_ITFMG_TXRX_FSM_REQ_ENf,              /* field,bit[0:0],RW,default=0x0, */
H10_CP_CSR15_ALLf,                       /* reg,default=0x00000000 */
    H10_ITFMG_LANE0_POWERDOWNf,              /* field,bit[31:28],RW,default=0x0, */
    H10_ITFMG_LANE1_POWERDOWNf,              /* field,bit[27:24],RW,default=0x0, */
    H10_ITFMG_LANE2_POWERDOWNf,              /* field,bit[23:20],RW,default=0x0, */
    H10_ITFMG_LANE3_POWERDOWNf,              /* field,bit[19:16],RW,default=0x0, */
    H10_ITFMG_LANE4_POWERDOWNf,              /* field,bit[15:12],RW,default=0x0, */
    H10_ITFMG_LANE5_POWERDOWNf,              /* field,bit[11:8],RW,default=0x0, */
    H10_ITFMG_LANE6_POWERDOWNf,              /* field,bit[7:4],RW,default=0x0, */
    H10_ITFMG_LANE7_POWERDOWNf,              /* field,bit[3:0],RW,default=0x0, */
H10_CP_CSR16_ALLf,                       /* reg,default=0x00000000 */
    H10_ITFMG_LANE0_POWERDOWN_STATUSf,       /* field,bit[31:28],RO,default=0x0, */
    H10_ITFMG_LANE1_POWERDOWN_STATUSf,       /* field,bit[27:24],RO,default=0x0, */
    H10_ITFMG_LANE2_POWERDOWN_STATUSf,       /* field,bit[23:20],RO,default=0x0, */
    H10_ITFMG_LANE3_POWERDOWN_STATUSf,       /* field,bit[19:16],RO,default=0x0, */
    H10_ITFMG_LANE4_POWERDOWN_STATUSf,       /* field,bit[15:12],RO,default=0x0, */
    H10_ITFMG_LANE5_POWERDOWN_STATUSf,       /* field,bit[11:8],RO,default=0x0, */
    H10_ITFMG_LANE6_POWERDOWN_STATUSf,       /* field,bit[7:4],RO,default=0x0, */
    H10_ITFMG_LANE7_POWERDOWN_STATUSf,       /* field,bit[3:0],RO,default=0x0, */
H10_CP_CSR17_ALLf,                       /* reg,default=0x00000000 */
    H10_ITFMG_LANE0_POWERDOWN_PIN_STATUSf,   /* field,bit[31:28],RO,default=0x0, */
    H10_ITFMG_LANE1_POWERDOWN_PIN_STATUSf,   /* field,bit[27:24],RO,default=0x0, */
    H10_ITFMG_LANE2_POWERDOWN_PIN_STATUSf,   /* field,bit[23:20],RO,default=0x0, */
    H10_ITFMG_LANE3_POWERDOWN_PIN_STATUSf,   /* field,bit[19:16],RO,default=0x0, */
    H10_ITFMG_LANE4_POWERDOWN_PIN_STATUSf,   /* field,bit[15:12],RO,default=0x0, */
    H10_ITFMG_LANE5_POWERDOWN_PIN_STATUSf,   /* field,bit[11:8],RO,default=0x0, */
    H10_ITFMG_LANE6_POWERDOWN_PIN_STATUSf,   /* field,bit[7:4],RO,default=0x0, */
    H10_ITFMG_LANE7_POWERDOWN_PIN_STATUSf,   /* field,bit[3:0],RO,default=0x0, */
H10_CP_CSR18_ALLf,                       /* reg,default=0x00000000 */
    H10_ITFMG_LANE_RATE_ALLf,                /* field,bit[23:0],RW,default=0x0, */
    H10_ITFMG_LANE0_RATEf,                   /* field,bit[23:21],RW,default=0x0, */
    H10_ITFMG_LANE1_RATEf,                   /* field,bit[20:18],RW,default=0x0, */
    H10_ITFMG_LANE2_RATEf,                   /* field,bit[17:15],RW,default=0x0, */
    H10_ITFMG_LANE3_RATEf,                   /* field,bit[14:12],RW,default=0x0, */
    H10_ITFMG_LANE4_RATEf,                   /* field,bit[11:9],RW,default=0x0, */
    H10_ITFMG_LANE5_RATEf,                   /* field,bit[8:6],RW,default=0x0, */
    H10_ITFMG_LANE6_RATEf,                   /* field,bit[5:3],RW,default=0x0, */
    H10_ITFMG_LANE7_RATEf,                   /* field,bit[2:0],RW,default=0x0, */
H10_CP_CSR19_ALLf,                       /* reg,default=0x01000000 */
    H10_ITFMG_LANE0_RATE_STATUSf,            /* field,bit[23:21],RO,default=0x0, */
    H10_ITFMG_LANE1_RATE_STATUSf,            /* field,bit[20:18],RO,default=0x0, */
    H10_ITFMG_LANE2_RATE_STATUSf,            /* field,bit[17:15],RO,default=0x0, */
    H10_ITFMG_LANE3_RATE_STATUSf,            /* field,bit[14:12],RO,default=0x0, */
    H10_ITFMG_LANE4_RATE_STATUSf,            /* field,bit[11:9],RO,default=0x0, */
    H10_ITFMG_LANE5_RATE_STATUSf,            /* field,bit[8:6],RO,default=0x0, */
    H10_ITFMG_LANE6_RATE_STATUSf,            /* field,bit[5:3],RO,default=0x0, */
    H10_ITFMG_LANE7_RATE_STATUSf,            /* field,bit[2:0],RO,default=0x0, */
H10_CP_CSR20_ALLf,                       /* reg,default=0x01000000 */
    H10_ITFMG_LANE0_RATE_PIN_STATUSf,        /* field,bit[23:21],RO,default=0x0, */
    H10_ITFMG_LANE1_RATE_PIN_STATUSf,        /* field,bit[20:18],RO,default=0x0, */
    H10_ITFMG_LANE2_RATE_PIN_STATUSf,        /* field,bit[17:15],RO,default=0x0, */
    H10_ITFMG_LANE3_RATE_PIN_STATUSf,        /* field,bit[14:12],RO,default=0x0, */
    H10_ITFMG_LANE4_RATE_PIN_STATUSf,        /* field,bit[11:9],RO,default=0x0, */
    H10_ITFMG_LANE5_RATE_PIN_STATUSf,        /* field,bit[8:6],RO,default=0x0, */
    H10_ITFMG_LANE6_RATE_PIN_STATUSf,        /* field,bit[5:3],RO,default=0x0, */
    H10_ITFMG_LANE7_RATE_PIN_STATUSf,        /* field,bit[2:0],RO,default=0x0, */
H10_CP_CSR21_ALLf,                       /* reg,default=0x00000000 */
    H10_ITFMG_LANE_WIDTH_ALLf,               /* field,bit[15:0],RW,default=0x0, */
    H10_ITFMG_LANE0_WIDTHf,                  /* field,bit[15:14],RW,default=0x0, */
    H10_ITFMG_LANE1_WIDTHf,                  /* field,bit[13:12],RW,default=0x0, */
    H10_ITFMG_LANE2_WIDTHf,                  /* field,bit[11:10],RW,default=0x0, */
    H10_ITFMG_LANE3_WIDTHf,                  /* field,bit[9:8],RW,default=0x0, */
    H10_ITFMG_LANE4_WIDTHf,                  /* field,bit[7:6],RW,default=0x0, */
    H10_ITFMG_LANE5_WIDTHf,                  /* field,bit[5:4],RW,default=0x0, */
    H10_ITFMG_LANE6_WIDTHf,                  /* field,bit[3:2],RW,default=0x0, */
    H10_ITFMG_LANE7_WIDTHf,                  /* field,bit[1:0],RW,default=0x0, */
H10_CP_CSR22_ALLf,                       /* reg,default=0x00000000 */
    H10_ITFMG_LANE0_WIDTH_STATUSf,           /* field,bit[31:30],RO,default=0x0, */
    H10_ITFMG_LANE1_WIDTH_STATUSf,           /* field,bit[29:28],RO,default=0x0, */
    H10_ITFMG_LANE2_WIDTH_STATUSf,           /* field,bit[27:26],RO,default=0x0, */
    H10_ITFMG_LANE3_WIDTH_STATUSf,           /* field,bit[25:24],RO,default=0x0, */
    H10_ITFMG_LANE4_WIDTH_STATUSf,           /* field,bit[23:22],RO,default=0x0, */
    H10_ITFMG_LANE5_WIDTH_STATUSf,           /* field,bit[21:20],RO,default=0x0, */
    H10_ITFMG_LANE6_WIDTH_STATUSf,           /* field,bit[19:18],RO,default=0x0, */
    H10_ITFMG_LANE7_WIDTH_STATUSf,           /* field,bit[17:16],RO,default=0x0, */
    H10_ITFMG_LANE0_WIDTH_PIN_STATUSf,       /* field,bit[15:14],RO,default=0x0, */
    H10_ITFMG_LANE1_WIDTH_PIN_STATUSf,       /* field,bit[13:12],RO,default=0x0, */
    H10_ITFMG_LANE2_WIDTH_PIN_STATUSf,       /* field,bit[11:10],RO,default=0x0, */
    H10_ITFMG_LANE3_WIDTH_PIN_STATUSf,       /* field,bit[9:8],RO,default=0x0, */
    H10_ITFMG_LANE4_WIDTH_PIN_STATUSf,       /* field,bit[7:6],RO,default=0x0, */
    H10_ITFMG_LANE5_WIDTH_PIN_STATUSf,       /* field,bit[5:4],RO,default=0x0, */
    H10_ITFMG_LANE6_WIDTH_PIN_STATUSf,       /* field,bit[3:2],RO,default=0x0, */
    H10_ITFMG_LANE7_WIDTH_PIN_STATUSf,       /* field,bit[1:0],RO,default=0x0, */
H10_CP_CSR23_ALLf,                       /* reg,default=0x00000000 */
    H10_ITFMG_LANE0_PHY_MODEf,               /* field,bit[31:28],RW,default=0x0, */
    H10_ITFMG_LANE1_PHY_MODEf,               /* field,bit[27:24],RW,default=0x0, */
    H10_ITFMG_LANE2_PHY_MODEf,               /* field,bit[23:20],RW,default=0x0, */
    H10_ITFMG_LANE3_PHY_MODEf,               /* field,bit[19:16],RW,default=0x0, */
    H10_ITFMG_LANE4_PHY_MODEf,               /* field,bit[15:12],RW,default=0x0, */
    H10_ITFMG_LANE5_PHY_MODEf,               /* field,bit[11:8],RW,default=0x0, */
    H10_ITFMG_LANE6_PHY_MODEf,               /* field,bit[7:4],RW,default=0x0, */
    H10_ITFMG_LANE7_PHY_MODEf,               /* field,bit[3:0],RW,default=0x0, */
H10_CP_CSR24_ALLf,                       /* reg,default=0x00000000 */
    H10_ITFMG_LANE0_PHY_MODE_PIN_STATUSf,    /* field,bit[31:28],RO,default=0x0, */
    H10_ITFMG_LANE1_PHY_MODE_PIN_STATUSf,    /* field,bit[27:24],RO,default=0x0, */
    H10_ITFMG_LANE2_PHY_MODE_PIN_STATUSf,    /* field,bit[23:20],RO,default=0x0, */
    H10_ITFMG_LANE3_PHY_MODE_PIN_STATUSf,    /* field,bit[19:16],RO,default=0x0, */
    H10_ITFMG_LANE4_PHY_MODE_PIN_STATUSf,    /* field,bit[15:12],RO,default=0x0, */
    H10_ITFMG_LANE5_PHY_MODE_PIN_STATUSf,    /* field,bit[11:8],RO,default=0x0, */
    H10_ITFMG_LANE6_PHY_MODE_PIN_STATUSf,    /* field,bit[7:4],RO,default=0x0, */
    H10_ITFMG_LANE7_PHY_MODE_PIN_STATUSf,    /* field,bit[3:0],RO,default=0x0, */
H10_CP_CSR25_ALLf,                       /* reg,default=0x00000000 */
    H10_ITFMG_LANE0_PHY_MODE_STATUSf,        /* field,bit[31:28],RO,default=0x0, */
    H10_ITFMG_LANE1_PHY_MODE_STATUSf,        /* field,bit[27:24],RO,default=0x0, */
    H10_ITFMG_LANE2_PHY_MODE_STATUSf,        /* field,bit[23:20],RO,default=0x0, */
    H10_ITFMG_LANE3_PHY_MODE_STATUSf,        /* field,bit[19:16],RO,default=0x0, */
    H10_ITFMG_LANE4_PHY_MODE_STATUSf,        /* field,bit[15:12],RO,default=0x0, */
    H10_ITFMG_LANE5_PHY_MODE_STATUSf,        /* field,bit[11:8],RO,default=0x0, */
    H10_ITFMG_LANE6_PHY_MODE_STATUSf,        /* field,bit[7:4],RO,default=0x0, */
    H10_ITFMG_LANE7_PHY_MODE_STATUSf,        /* field,bit[3:0],RO,default=0x0, */
H10_CP_CSR26_ALLf,                       /* reg,default=0x00000000 */
    H10_ITFMG_PLL_FSM_REQ_ENf,               /* field,bit[24:24],RW,default=0x0, */
    H10_ITFMG_TOP_FSM_RATE_SW_ADDRf,         /* field,bit[23:12],RW,default=0x000, */
    H10_ITFMG_TOP_FSM_PWR_SW_ADDRf,          /* field,bit[11:0],RW,default=0x000, */
H10_CP_CSR27_ALLf,                       /* reg,default=0x00000005 */
    H10_PCS_WAIT_TIMER_THf,                  /* field,bit[2:0],RW,default=0x5, */
H10_CP_CSR28_ALLf,                       /* reg,default=0x00000005 */
    H10_MCU_CLK_ENf,                         /* field,bit[3:3],RW,default=0x0, */
    H10_TOP_FSM_CLK_ENf,                     /* field,bit[2:2],RW,default=0x1, */
    H10_MCU_SOFT_RSTNf,                      /* field,bit[1:1],RW,default=0x0, */
    H10_TOP_FSM_SOFT_RSTNf,                  /* field,bit[0:0],RW,default=0x1, */
H10_CP_CSR29_ALLf,                       /* reg,default=0x00000000 */
    H10_TX7_SOFT_INT_STATUSf,                /* field,bit[31],WC,default=0x0, */
    H10_TX7_FSM_INTf,                        /* field,bit[30],WC,default=0x0, */
    H10_TX7_FFE_INTf,                        /* field,bit[29],WC,default=0x0, */
    H10_TX6_SOFT_INT_STATUSf,                /* field,bit[28],WC,default=0x0, */
    H10_TX6_FSM_INTf,                        /* field,bit[27],WC,default=0x0, */
    H10_TX6_FFE_INTf,                        /* field,bit[26],WC,default=0x0, */
    H10_TX5_SOFT_INT_STATUSf,                /* field,bit[25],WC,default=0x0, */
    H10_TX5_FSM_INTf,                        /* field,bit[24],WC,default=0x0, */
    H10_TX5_FFE_INTf,                        /* field,bit[23],WC,default=0x0, */
    H10_TX4_SOFT_INT_STATUSf,                /* field,bit[22],WC,default=0x0, */
    H10_TX4_FSM_INTf,                        /* field,bit[21],WC,default=0x0, */
    H10_TX4_FFE_INTf,                        /* field,bit[20],WC,default=0x0, */
    H10_TX3_SOFT_INT_STATUSf,                /* field,bit[19],WC,default=0x0, */
    H10_TX3_FSM_INTf,                        /* field,bit[18],WC,default=0x0, */
    H10_TX3_FFE_INTf,                        /* field,bit[17],WC,default=0x0, */
    H10_TX2_SOFT_INT_STATUSf,                /* field,bit[16],WC,default=0x0, */
    H10_TX2_FSM_INTf,                        /* field,bit[15],WC,default=0x0, */
    H10_TX2_FFE_INTf,                        /* field,bit[14],WC,default=0x0, */
    H10_TX1_SOFT_INT_STATUSf,                /* field,bit[13],WC,default=0x0, */
    H10_TX1_FSM_INTf,                        /* field,bit[12],WC,default=0x0, */
    H10_TX1_FFE_INTf,                        /* field,bit[11],WC,default=0x0, */
    H10_TX0_SOFT_INT_STATUSf,                /* field,bit[10],WC,default=0x0, */
    H10_TX0_FSM_INTf,                        /* field,bit[9],WC,default=0x0, */
    H10_TX0_FFE_INTf,                        /* field,bit[8],WC,default=0x0, */
    H10_CP_SOFT_INT_STATUSf,                 /* field,bit[7],WC,default=0x0, */
    H10_CP_FSM_INTf,                         /* field,bit[6],WC,default=0x0, */
    H10_CS_SOFT_INT_STATUSf,                 /* field,bit[5],WC,default=0x0, */
    H10_CS_PLLB_AFC_FAIL_INTf,               /* field,bit[4],WC,default=0x0, */
    H10_CS_PLLA_AFC_FAIL_INTf,               /* field,bit[3],WC,default=0x0, */
    H10_CS_PLLB_LOCK2UNLOCK_INTf,            /* field,bit[2],WC,default=0x0, */
    H10_CS_PLLA_LOCK2UNLOCK_INTf,            /* field,bit[1],WC,default=0x0, */
    H10_CS_CALIB_GCAL_INTf,                  /* field,bit[0],WC,default=0x0, */
H10_CP_CSR30_ALLf,                       /* reg,default=0x00000000 */
    H10_RX7_SOFT_INT_STATUSf,                /* field,bit[31],WC,default=0x0, */
    H10_RX7_CALIB_INTf,                      /* field,bit[30],WC,default=0x0, */
    H10_RX7_EYE_INTf,                        /* field,bit[29],WC,default=0x0, */
    H10_RX7_FSM_INTf,                        /* field,bit[28],WC,default=0x0, */
    H10_RX6_SOFT_INT_STATUSf,                /* field,bit[27],WC,default=0x0, */
    H10_RX6_CALIB_INTf,                      /* field,bit[26],WC,default=0x0, */
    H10_RX6_EYE_INTf,                        /* field,bit[25],WC,default=0x0, */
    H10_RX6_FSM_INTf,                        /* field,bit[24],WC,default=0x0, */
    H10_RX5_SOFT_INT_STATUSf,                /* field,bit[23],WC,default=0x0, */
    H10_RX5_CALIB_INTf,                      /* field,bit[22],WC,default=0x0, */
    H10_RX5_EYE_INTf,                        /* field,bit[21],WC,default=0x0, */
    H10_RX5_FSM_INTf,                        /* field,bit[20],WC,default=0x0, */
    H10_RX4_SOFT_INT_STATUSf,                /* field,bit[19],WC,default=0x0, */
    H10_RX4_CALIB_INTf,                      /* field,bit[18],WC,default=0x0, */
    H10_RX4_EYE_INTf,                        /* field,bit[17],WC,default=0x0, */
    H10_RX4_FSM_INTf,                        /* field,bit[16],WC,default=0x0, */
    H10_RX3_SOFT_INT_STATUSf,                /* field,bit[15],WC,default=0x0, */
    H10_RX3_CALIB_INTf,                      /* field,bit[14],WC,default=0x0, */
    H10_RX3_EYE_INTf,                        /* field,bit[13],WC,default=0x0, */
    H10_RX3_FSM_INTf,                        /* field,bit[12],WC,default=0x0, */
    H10_RX2_SOFT_INT_STATUSf,                /* field,bit[11],WC,default=0x0, */
    H10_RX2_CALIB_INTf,                      /* field,bit[10],WC,default=0x0, */
    H10_RX2_EYE_INTf,                        /* field,bit[9],WC,default=0x0, */
    H10_RX2_FSM_INTf,                        /* field,bit[8],WC,default=0x0, */
    H10_RX1_SOFT_INT_STATUSf,                /* field,bit[7],WC,default=0x0, */
    H10_RX1_CALIB_INTf,                      /* field,bit[6],WC,default=0x0, */
    H10_RX1_EYE_INTf,                        /* field,bit[5],WC,default=0x0, */
    H10_RX1_FSM_INTf,                        /* field,bit[4],WC,default=0x0, */
    H10_RX0_SOFT_INT_STATUSf,                /* field,bit[3],WC,default=0x0, */
    H10_RX0_CALIB_INTf,                      /* field,bit[2],WC,default=0x0, */
    H10_RX0_EYE_INTf,                        /* field,bit[1],WC,default=0x0, */
    H10_RX0_FSM_INTf,                        /* field,bit[0],WC,default=0x0, */
H10_CP_CSR31_ALLf,                       /* reg,default=0x00000000 */
    H10_MCU_WDOG_INTf,                       /* field,bit[0],WC,default=0x0, */
H10_CP_CSR32_ALLf,                       /* reg,default=0x00000000 */
    H10_TX7_SOFT_INT_MASKf,                  /* field,bit[31],RW,default=0x0, */
    H10_TX7_FSM_INT_MASKf,                   /* field,bit[30],RW,default=0x0, */
    H10_TX7_FFE_INT_MASKf,                   /* field,bit[29],RW,default=0x0, */
    H10_TX6_SOFT_INT_MASKf,                  /* field,bit[28],RW,default=0x0, */
    H10_TX6_FSM_INT_MASKf,                   /* field,bit[27],RW,default=0x0, */
    H10_TX6_FFE_INT_MASKf,                   /* field,bit[26],RW,default=0x0, */
    H10_TX5_SOFT_INT_MASKf,                  /* field,bit[25],RW,default=0x0, */
    H10_TX5_FSM_INT_MASKf,                   /* field,bit[24],RW,default=0x0, */
    H10_TX5_FFE_INT_MASKf,                   /* field,bit[23],RW,default=0x0, */
    H10_TX4_SOFT_INT_MASKf,                  /* field,bit[22],RW,default=0x0, */
    H10_TX4_FSM_INT_MASKf,                   /* field,bit[21],RW,default=0x0, */
    H10_TX4_FFE_INT_MASKf,                   /* field,bit[20],RW,default=0x0, */
    H10_TX3_SOFT_INT_MASKf,                  /* field,bit[19],RW,default=0x0, */
    H10_TX3_FSM_INT_MASKf,                   /* field,bit[18],RW,default=0x0, */
    H10_TX3_FFE_INT_MASKf,                   /* field,bit[17],RW,default=0x0, */
    H10_TX2_SOFT_INT_MASKf,                  /* field,bit[16],RW,default=0x0, */
    H10_TX2_FSM_INT_MASKf,                   /* field,bit[15],RW,default=0x0, */
    H10_TX2_FFE_INT_MASKf,                   /* field,bit[14],RW,default=0x0, */
    H10_TX1_SOFT_INT_MASKf,                  /* field,bit[13],RW,default=0x0, */
    H10_TX1_FSM_INT_MASKf,                   /* field,bit[12],RW,default=0x0, */
    H10_TX1_FFE_INT_MASKf,                   /* field,bit[11],RW,default=0x0, */
    H10_TX0_SOFT_INT_MASKf,                  /* field,bit[10],RW,default=0x0, */
    H10_TX0_FSM_INT_MASKf,                   /* field,bit[9],RW,default=0x0, */
    H10_TX0_FFE_INT_MASKf,                   /* field,bit[8],RW,default=0x0, */
    H10_CP_SOFT_INT_MASKf,                   /* field,bit[7],RW,default=0x0, */
    H10_CP_FSM_INT_MASKf,                    /* field,bit[6],RW,default=0x0, */
    H10_CS_SOFT_INT_MASKf,                   /* field,bit[5],RW,default=0x0, */
    H10_CS_PLLB_AFC_FAIL_INT_MASKf,          /* field,bit[4],RW,default=0x0, */
    H10_CS_PLLA_AFC_FAIL_INT_MASKf,          /* field,bit[3],RW,default=0x0, */
    H10_CS_PLLB_LOCK2UNLOCK_INT_MASKf,       /* field,bit[2],RW,default=0x0, */
    H10_CS_PLLA_LOCK2UNLOCK_INT_MASKf,       /* field,bit[1],RW,default=0x0, */
    H10_CS_CALIB_GCAL_INT_MASKf,             /* field,bit[0],RW,default=0x0, */
H10_CP_CSR33_ALLf,                       /* reg,default=0x00000000 */
    H10_RX7_SOFT_INT_MASKf,                  /* field,bit[31],RW,default=0x0, */
    H10_RX7_CALIB_INT_MASKf,                 /* field,bit[30],RW,default=0x0, */
    H10_RX7_EYE_INT_MASKf,                   /* field,bit[29],RW,default=0x0, */
    H10_RX7_FSM_INT_MASKf,                   /* field,bit[28],RW,default=0x0, */
    H10_RX6_SOFT_INT_MASKf,                  /* field,bit[27],RW,default=0x0, */
    H10_RX6_CALIB_INT_MASKf,                 /* field,bit[26],RW,default=0x0, */
    H10_RX6_EYE_INT_MASKf,                   /* field,bit[25],RW,default=0x0, */
    H10_RX6_FSM_INT_MASKf,                   /* field,bit[24],RW,default=0x0, */
    H10_RX5_SOFT_INT_MASKf,                  /* field,bit[23],RW,default=0x0, */
    H10_RX5_CALIB_INT_MASKf,                 /* field,bit[22],RW,default=0x0, */
    H10_RX5_EYE_INT_MASKf,                   /* field,bit[21],RW,default=0x0, */
    H10_RX5_FSM_INT_MASKf,                   /* field,bit[20],RW,default=0x0, */
    H10_RX4_SOFT_INT_MASKf,                  /* field,bit[19],RW,default=0x0, */
    H10_RX4_CALIB_INT_MASKf,                 /* field,bit[18],RW,default=0x0, */
    H10_RX4_EYE_INT_MASKf,                   /* field,bit[17],RW,default=0x0, */
    H10_RX4_FSM_INT_MASKf,                   /* field,bit[16],RW,default=0x0, */
    H10_RX3_SOFT_INT_MASKf,                  /* field,bit[15],RW,default=0x0, */
    H10_RX3_CALIB_INT_MASKf,                 /* field,bit[14],RW,default=0x0, */
    H10_RX3_EYE_INT_MASKf,                   /* field,bit[13],RW,default=0x0, */
    H10_RX3_FSM_INT_MASKf,                   /* field,bit[12],RW,default=0x0, */
    H10_RX2_SOFT_INT_MASKf,                  /* field,bit[11],RW,default=0x0, */
    H10_RX2_CALIB_INT_MASKf,                 /* field,bit[10],RW,default=0x0, */
    H10_RX2_EYE_INT_MASKf,                   /* field,bit[9],RW,default=0x0, */
    H10_RX2_FSM_INT_MASKf,                   /* field,bit[8],RW,default=0x0, */
    H10_RX1_SOFT_INT_MASKf,                  /* field,bit[7],RW,default=0x0, */
    H10_RX1_CALIB_INT_MASKf,                 /* field,bit[6],RW,default=0x0, */
    H10_RX1_EYE_INT_MASKf,                   /* field,bit[5],RW,default=0x0, */
    H10_RX1_FSM_INT_MASKf,                   /* field,bit[4],RW,default=0x0, */
    H10_RX0_SOFT_INT_MASKf,                  /* field,bit[3],RW,default=0x0, */
    H10_RX0_CALIB_INT_MASKf,                 /* field,bit[2],RW,default=0x0, */
    H10_RX0_EYE_INT_MASKf,                   /* field,bit[1],RW,default=0x0, */
    H10_RX0_FSM_INT_MASKf,                   /* field,bit[0],RW,default=0x0, */
H10_CP_CSR34_ALLf,                       /* reg,default=0x00000000 */
    H10_MCU_WDOG_INT_MASKf,                  /* field,bit[0],RW,default=0x0, */
H10_CP_CSR35_ALLf,                       /* reg,default=0x00000000 */
    H10_CP_SOFT_INTf,                        /* field,bit[1:1],RW,default=0x0, */
    H10_PMA_INTf,                            /* field,bit[0:0],RO,default=0x0, */
H10_CP_CSR36_ALLf,                       /* reg,default=0x00000000 */
    H10_CP_DIG_SPARE0f,                      /* field,bit[31:0],RW,default=0x00000000, */
H10_CP_CSR37_ALLf,                       /* reg,default=0x00000000 */
    H10_CP_DIG_SPARE1f,                      /* field,bit[31:0],RW,default=0x00000000, */
H10_CP_CSR38_ALLf,                       /* reg,default=0x00000000 */
    H10_CP_DIG_SPARE2f,                      /* field,bit[31:0],RW,default=0x00000000, */
H10_CP_CSR40_ALLf,                       /* reg,default=0x00000000 */
    H10_TOP_ITFMG_CURR_MASTERf,              /* field,bit[20:0],RO,default=0x000000, */
H10_CS_CSR0_ALLf,                        /* reg,default=0x00000002 */
    H10_ATB_PIN_SELf,                        /* field,bit[27:25],RW,default=0x0, */
    H10_BGBUF_SRCFOLLOW_SELf,                /* field,bit[21:21],RW,default=0x0, */
    H10_CS_ANA_IDf,                          /* field,bit[14:9],RO,default=0x00, */
    H10_CS_SPARE1f,                          /* field,bit[8:1],RW,default=0x01, */
    H10_CS_TXDRV_SLICE_ENf,                  /* field,bit[0:0],RW,default=0x0, */
H10_CS_CSR1_ALLf,                        /* reg,default=0x00C8C000 */
    H10_CS_SPAREXf,                          /* field,bit[31:24],RW,default=0x00, */
    H10_CS_TXDRV_DN_CALf,                    /* field,bit[23:20],RW,default=0xC, */
    H10_CS_TXDRV_SLICE_OPENf,                /* field,bit[19:19],RW,default=0x1, */
    H10_CS_TXDRV_SLICE_SHORTf,               /* field,bit[18:18],RW,default=0x0, */
    H10_CS_TXDRV_UPB_CALf,                   /* field,bit[17:14],RW,default=0x3, */
    H10_CSBIASMST_ATB_SELf,                  /* field,bit[9:4],RW,default=0x00, */
    H10_CSBIASMST_ICC_IGENBPSf,              /* field,bit[3:2],RW,default=0x0, */
H10_CS_CSR2_ALLf,                        /* reg,default=0x040D6000 */
    H10_CSBIASMST_ICV_IGENBPSf,              /* field,bit[31:30],RW,default=0x0, */
    H10_CSBIASMST_SPAREf,                    /* field,bit[29:27],RW,default=0x0, */
    H10_CSBIASMST_VBG_BYPASSBf,              /* field,bit[26:26],RW,default=0x1, */
    H10_CSBIASMST_VBG_CHOPCLK_MODEf,         /* field,bit[25:25],RW,default=0x0, */
    H10_CSBIASMST_VBG_DEMCLK_MODEf,          /* field,bit[24:24],RW,default=0x0, */
    H10_CSBIASMST_VBG_ENB_CHOPf,             /* field,bit[23:23],RW,default=0x0, */
    H10_CSBIASMST_VBG_ENB_DEMf,              /* field,bit[22:22],RW,default=0x0, */
    H10_CSBIASMST_VBG_FORCE_STUPf,           /* field,bit[21:21],RW,default=0x0, */
    H10_CSBIASMST_VBG_LEVEL_DECf,            /* field,bit[20:18],RW,default=0x3, */
    H10_CSBIASMST_VBG_RSTBf,                 /* field,bit[16:16],RW,default=0x1, */
    H10_CSBIASMST_VBG_TCADJ_DECf,            /* field,bit[15:13],RW,default=0x3, */
H10_CS_CSR3_ALLf,                        /* reg,default=0x00000008 */
    H10_CSREG_PLLA_VREFGEN_CONTROLf,         /* field,bit[31:31],RW,default=0x0, */
    H10_CSREG_PLLB_VREFGEN_CONTROLf,         /* field,bit[21:21],RW,default=0x0, */
    H10_CTB_CTRLf,                           /* field,bit[20:16],RW,default=0x00, */
    H10_CTB_LOCAL_SELf,                      /* field,bit[15:15],RW,default=0x0, */
    H10_HVCC_HVCC12_ATB_CTRLf,               /* field,bit[5:4],RW,default=0x0, */
    H10_PLL_SELf,                            /* field,bit[3:2],RW,default=0x2, */
H10_CS_CSR4_ALLf,                        /* reg,default=0x00360408 */
    H10_PLLA_MDIV66_SELf,                    /* field,bit[29:28],RW,default=0x0, */
    H10_PLLA_KA_DIVf,                        /* field,bit[27:26],RW,default=0x0, */
    H10_PLLA_KB_DIVf,                        /* field,bit[24:21],RW,default=0x1, */
    H10_PLLA_KF_DIVf,                        /* field,bit[20:20],RW,default=0x1, */
    H10_PLLA_KSf,                            /* field,bit[19:18],RW,default=0x1, */
    H10_PLLA_KS66Bf,                         /* field,bit[17:16],RW,default=0x2, */
    H10_PLLA_MDIV_SELf,                      /* field,bit[13:12],RW,default=0x0, */
    H10_PLLA_REFDIV_SELf,                    /* field,bit[11:10],RW,default=0x1, */
    H10_PLLA_TDC_ALLHIf,                     /* field,bit[9:9],RW,default=0x0, */
    H10_PLLA_TDC_REF_DLY_SELf,               /* field,bit[4:3],RW,default=0x1, */
    H10_PLLA_TDC_TEST_MODEf,                 /* field,bit[2:2],RW,default=0x0, */
H10_CS_CSR5_ALLf,                        /* reg,default=0x0036040B */
    H10_PLLB_MDIV66_SELf,                    /* field,bit[29:28],RW,default=0x0, */
    H10_PLLB_KA_DIVf,                        /* field,bit[27:26],RW,default=0x0, */
    H10_PLLB_KB_DIVf,                        /* field,bit[24:21],RW,default=0x1, */
    H10_PLLB_KF_DIVf,                        /* field,bit[20:20],RW,default=0x1, */
    H10_PLLB_KSf,                            /* field,bit[19:18],RW,default=0x1, */
    H10_PLLB_KS66Bf,                         /* field,bit[17:16],RW,default=0x2, */
    H10_PLLB_MDIV_SELf,                      /* field,bit[13:12],RW,default=0x0, */
    H10_PLLB_REFDIV_SELf,                    /* field,bit[11:10],RW,default=0x1, */
    H10_PLLB_TDC_ALLHIf,                     /* field,bit[9:9],RW,default=0x0, */
    H10_PLLB_TDC_REF_DLY_SELf,               /* field,bit[4:3],RW,default=0x1, */
    H10_PLLB_TDC_TEST_MODEf,                 /* field,bit[2:2],RW,default=0x0, */
    H10_REFCLK2PLLA_SELf,                    /* field,bit[1:1],RW,default=0x1, */
    H10_REFCLK2PLLB_SELf,                    /* field,bit[0:0],RW,default=0x1, */
H10_CS_CSR6_ALLf,                        /* reg,default=0x81A80000 */
    H10_RXTERM_CAL_ENBf,                     /* field,bit[31:31],RW,default=0x1, */
    H10_SSADC_ABS_MEAS_ENBf,                 /* field,bit[30:30],RW,default=0x0, */
    H10_SSADC_OUT_GATINGf,                   /* field,bit[29:29],RW,default=0x0, */
    H10_SSADC_TSENSOR_PMOS_MIRROR_SELf,      /* field,bit[27:25],RW,default=0x0, */
    H10_SSADC_TSENSOR_TESTMODEBf,            /* field,bit[24:24],RW,default=0x1, */
    H10_SSADC_TSENSOR_TST_ENBf,              /* field,bit[23:23],RW,default=0x1, */
    H10_SSADC_TSENSOR_VBE_LOW_ENBf,          /* field,bit[22:22],RW,default=0x0, */
    H10_SSADC_TST_ENBf,                      /* field,bit[21:21],RW,default=0x1, */
    H10_SSADC_VCM_CTRLf,                     /* field,bit[20:19],RW,default=0x1, */
    H10_SSATB_TSENSOR_VBESELf,               /* field,bit[18:17],RW,default=0x0, */
    H10_TXTERM_CAL_ICCN_PWRDNBf,             /* field,bit[16:16],RW,default=0x0, */
    H10_TXTERM_CAL_ICCP_PWRDNBf,             /* field,bit[15:15],RW,default=0x0, */
H10_CS_CSR7_ALLf,                        /* reg,default=0x00000000 */
    H10_HSCLK0_2N_PWRDNBf,                   /* field,bit[28],RW,default=0x0, */
    H10_HSCLK1_2N_PWRDNBf,                   /* field,bit[27],RW,default=0x0, */
    H10_PLLB_MDIV66B_PWRDNBf,                /* field,bit[26],RW,default=0x0, */
    H10_PLLA_MDIV66B_PWRDNBf,                /* field,bit[25],RW,default=0x0, */
    H10_CSREG_HTOL_PWRDNBf,                  /* field,bit[24],RW,default=0x0, */
    H10_CTB_PWRDNBf,                         /* field,bit[23],RW,default=0x0, */
    H10_SSADC_PWRDNBf,                       /* field,bit[22],RW,default=0x0, */
    H10_VBG_BUFDRV_PWRDNBf,                  /* field,bit[21],RW,default=0x0, */
    H10_HSCLK0_PGATE2_PWRDNBf,               /* field,bit[20],RW,default=0x0, */
    H10_HSCLK0_PGATE1_PWRDNBf,               /* field,bit[19],RW,default=0x0, */
    H10_HSCLK0_2S_PWRDNBf,                   /* field,bit[18],RW,default=0x0, */
    H10_PLLA_HSCLK_PWRDNBf,                  /* field,bit[17],RW,default=0x0, */
    H10_HSCLK1_PGATE2_PWRDNBf,               /* field,bit[16],RW,default=0x0, */
    H10_HSCLK1_PGATE1_PWRDNBf,               /* field,bit[15],RW,default=0x0, */
    H10_HSCLK1_2S_PWRDNBf,                   /* field,bit[14],RW,default=0x0, */
    H10_PLLB_HSCLK_PWRDNBf,                  /* field,bit[13],RW,default=0x0, */
    H10_PLLB_MDIV_PWRDNBf,                   /* field,bit[12],RW,default=0x0, */
    H10_CSREG_PLLB_PFD_PWRDNBf,              /* field,bit[11],RW,default=0x0, */
    H10_PLLB_KA_PWRDNBf,                     /* field,bit[10],RW,default=0x0, */
    H10_CSREG_PLLB_DCO_PWRDNBf,              /* field,bit[9],RW,default=0x0, */
    H10_PLLA_MDIV_PWRDNBf,                   /* field,bit[8],RW,default=0x0, */
    H10_CSREG_PLLA_PFD_PWRDNBf,              /* field,bit[7],RW,default=0x0, */
    H10_PLLA_KA_PWRDNBf,                     /* field,bit[6],RW,default=0x0, */
    H10_CSREG_PLLA_DCO_PWRDNBf,              /* field,bit[5],RW,default=0x0, */
    H10_CSREG_PLLB_REF_PWRDNBf,              /* field,bit[4],RW,default=0x0, */
    H10_CSREG_PLLA_REF_PWRDNBf,              /* field,bit[3],RW,default=0x0, */
    H10_CSBIASMST_ICV_PWRDNBf,               /* field,bit[2],RW,default=0x0, */
    H10_CSBIASMST_ICC_PWRDNBf,               /* field,bit[1],RW,default=0x0, */
    H10_CSBIASMST_VBG_PWRDNBf,               /* field,bit[0],RW,default=0x0, */
H10_CS_CSR8_ALLf,                        /* reg,default=0x006B6000 */
    H10_REFCLK_OUT_SELf,                     /* field,bit[31:31],RW,default=0x0, */
    H10_PLLA_REFCLK_OUT_PWRDNBf,             /* field,bit[30:30],RW,default=0x0, */
    H10_PLLB_REFCLK_OUT_PWRDNBf,             /* field,bit[29:29],RW,default=0x0, */
    H10_BIASMST_BUFOFT_GRAYf,                /* field,bit[28:24],RW,default=0x00, */
    H10_CSREG_PLLB_VREF_SELf,                /* field,bit[23:19],RW,default=0x0D, */
    H10_CSREG_PLLA_VREF_SELf,                /* field,bit[18:14],RW,default=0x0D, */
    H10_BIASMST_BUFCAL_ENBf,                 /* field,bit[13],RW,default=0x1, */
    H10_ATB_ADC_SELf,                        /* field,bit[12:10],RW,default=0x0, */
    H10_ATB_TOP_SELf,                        /* field,bit[9:7],RW,default=0x0, */
    H10_CSREG_ATB_CTRLf,                     /* field,bit[6:4],RW,default=0x0, */
    H10_CSATB_SELf,                          /* field,bit[3:0],RW,default=0x0, */
H10_CS_CSR9_ALLf,                        /* reg,default=0x00000000 */
H10_CS_CSR10_ALLf,                       /* reg,default=0x00000000 */
H10_CS_CSR11_ALLf,                       /* reg,default=0x00000000 */
H10_CS_CSR12_ALLf,                       /* reg,default=0x00000001 */
    H10_CS_SOFT_INTf,                        /* field,bit[1],RW,default=0x0, */
    H10_AUX_CLK_ENf,                         /* field,bit[0],RW,default=0x1, */
H10_CS_CSR13_ALLf,                       /* reg,default=0x00000000 */
    H10_RX0_LOS_TRIGGERf,                    /* field,bit[8],RO,default=0x0, */
    H10_RX1_LOS_TRIGGERf,                    /* field,bit[7],RO,default=0x0, */
    H10_RX2_LOS_TRIGGERf,                    /* field,bit[6],RO,default=0x0, */
    H10_RX3_LOS_TRIGGERf,                    /* field,bit[5],RO,default=0x0, */
    H10_RX4_LOS_TRIGGERf,                    /* field,bit[4],RO,default=0x0, */
    H10_RX5_LOS_TRIGGERf,                    /* field,bit[3],RO,default=0x0, */
    H10_RX6_LOS_TRIGGERf,                    /* field,bit[2],RO,default=0x0, */
    H10_RX7_LOS_TRIGGERf,                    /* field,bit[1],RO,default=0x0, */
    H10_VBGBUF_OFST_TRIGGERf,                /* field,bit[0],RO,default=0x0, */
H10_CS_CSR14_ALLf,                       /* reg,default=0x000026B3 */
    H10_ADC_CLK_DIV_RATIOf,                  /* field,bit[16:10],RW,default=0x09, */
    H10_CORE_SRC_MCLK_DIVf,                  /* field,bit[9],RW,default=0x1, */
    H10_CALIB_CLK_ENf,                       /* field,bit[8],RW,default=0x0, */
    H10_CS_LCD_CLK_ENf,                      /* field,bit[7],RW,default=0x1, */
    H10_CORE_SRC_MCLK_SELf,                  /* field,bit[6],RW,default=0x0, */
    H10_PMA_MCLKB_SELf,                      /* field,bit[5],RW,default=0x1, */
    H10_PMA_MCLKA_SELf,                      /* field,bit[4],RW,default=0x1, */
    H10_CORECLK_SELf,                        /* field,bit[3:2],RW,default=0x0, */
    H10_CS_SOFT_RST_Nf,                      /* field,bit[1],RW,default=0x1, */
    H10_CALIB_SOFT_RST_Nf,                   /* field,bit[0],RW,default=0x1, */
H10_CS_CSR15_ALLf,                       /* reg,default=0x00618401 */
    H10_PLLA_CKD_HS_PRE_DIVf,                /* field,bit[22],RW,default=0x1, */
    H10_PLLA_REFCLK_DIV_RATIOf,              /* field,bit[21:19],RW,default=0x4, */
    H10_PLLA_MD_DIV_RATIOf,                  /* field,bit[18:15],RW,default=0x3, */
    H10_PLLA_MCLK_POSTDIVf,                  /* field,bit[14],RW,default=0x0, */
    H10_PLLA_CKD_HS_DIVf,                    /* field,bit[13],RW,default=0x0, */
    H10_PLLA_CKD_LS_ENf,                     /* field,bit[12],RW,default=0x0, */
    H10_PLLA_SSC_CLK_ENf,                    /* field,bit[11],RW,default=0x0, */
    H10_PLLA_AFC_CLK_ENf,                    /* field,bit[10],RW,default=0x1, */
    H10_PLLA_LLD_CLK_ENf,                    /* field,bit[9],RW,default=0x0, */
    H10_PLLA_CKV_ENf,                        /* field,bit[8],RW,default=0x0, */
    H10_PLLA_CKV_GATEf,                      /* field,bit[7],RW,default=0x0, */
    H10_PLLA_REFCLKD_ENf,                    /* field,bit[6],RW,default=0x0, */
    H10_PLLA_REFCLKD_GATEf,                  /* field,bit[5],RW,default=0x0, */
    H10_PLLA_MCLK66B_ENf,                    /* field,bit[4],RW,default=0x0, */
    H10_PLLA_MCLK66B_GATEf,                  /* field,bit[3],RW,default=0x0, */
    H10_PLLA_MCLK_ENf,                       /* field,bit[2],RW,default=0x0, */
    H10_PLLA_MCLK_GATEf,                     /* field,bit[1],RW,default=0x0, */
    H10_PLLA_ADPLL_SOFT_RST_Nf,              /* field,bit[0],RW,default=0x1, */
H10_CS_CSR16_ALLf,                       /* reg,default=0x00600401 */
    H10_PLLB_CKD_HS_PRE_DIVf,                /* field,bit[22],RW,default=0x1, */
    H10_PLLB_REFCLK_DIV_RATIOf,              /* field,bit[21:19],RW,default=0x4, */
    H10_PLLB_MD_DIV_RATIOf,                  /* field,bit[18:15],RW,default=0x0, */
    H10_PLLB_MCLK_POSTDIVf,                  /* field,bit[14],RW,default=0x0, */
    H10_PLLB_CKD_HS_DIVf,                    /* field,bit[13],RW,default=0x0, */
    H10_PLLB_CKD_LS_ENf,                     /* field,bit[12],RW,default=0x0, */
    H10_PLLB_SSC_CLK_ENf,                    /* field,bit[11],RW,default=0x0, */
    H10_PLLB_AFC_CLK_ENf,                    /* field,bit[10],RW,default=0x1, */
    H10_PLLB_LLD_CLK_ENf,                    /* field,bit[9],RW,default=0x0, */
    H10_PLLB_CKV_ENf,                        /* field,bit[8],RW,default=0x0, */
    H10_PLLB_CKV_GATEf,                      /* field,bit[7],RW,default=0x0, */
    H10_PLLB_REFCLKD_ENf,                    /* field,bit[6],RW,default=0x0, */
    H10_PLLB_REFCLKD_GATEf,                  /* field,bit[5],RW,default=0x0, */
    H10_PLLB_MCLK66B_ENf,                    /* field,bit[4],RW,default=0x0, */
    H10_PLLB_MCLK66B_GATEf,                  /* field,bit[3],RW,default=0x0, */
    H10_PLLB_MCLK_ENf,                       /* field,bit[2],RW,default=0x0, */
    H10_PLLB_MCLK_GATEf,                     /* field,bit[1],RW,default=0x0, */
    H10_PLLB_ADPLL_SOFT_RST_Nf,              /* field,bit[0],RW,default=0x1, */
H10_CS_CSR17_ALLf,                       /* reg,default=0x00000000 */
    H10_PLLB_ADPLL_LOCK_SELf,                /* field,bit[2],RW,default=0x0, */
    H10_PLLA_ADPLL_LOCK_SELf,                /* field,bit[1],RW,default=0x0, */
    H10_PMA_REFCLK_REQ_Nf,                   /* field,bit[0],RW,default=0x0, */
H10_CS_CSR18_ALLf,                       /* reg,default=0x00018B80 */
    H10_PLLA_TDC_CODE_MODEf,                 /* field,bit[16],RW,default=0x1, */
    H10_PLLA_TDC_COARSE_CALf,                /* field,bit[15:12],RW,default=0x8, */
    H10_PLLA_DTC_CALIB_MODEf,                /* field,bit[11],RW,default=0x1, */
    H10_PLLA_DTC_COARSE_CALf,                /* field,bit[10:7],RW,default=0x7, */
    H10_PLLA_DTCf,                           /* field,bit[6:0],RW,default=0x00, */
H10_CS_CSR19_ALLf,                       /* reg,default=0x00018B80 */
    H10_PLLB_TDC_CODE_MODEf,                 /* field,bit[16],RW,default=0x1, */
    H10_PLLB_TDC_COARSE_CALf,                /* field,bit[15:12],RW,default=0x8, */
    H10_PLLB_DTC_CALIB_MODEf,                /* field,bit[11],RW,default=0x1, */
    H10_PLLB_DTC_COARSE_CALf,                /* field,bit[10:7],RW,default=0x7, */
    H10_PLLB_DTCf,                           /* field,bit[6:0],RW,default=0x00, */
H10_CS_CSR20_ALLf,                       /* reg,default=0x00000000 */
H10_CS_CSR21_ALLf,                       /* reg,default=0x00000000 */
H10_CS_CSR22_ALLf,                       /* reg,default=0x00000000 */
H10_CS_CSR23_ALLf,                       /* reg,default=0x00000000 */
H10_CS_CSR24_ALLf,                       /* reg,default=0x00000000 */
H10_CS_CSR25_ALLf,                       /* reg,default=0x10820204 */
    H10_PLLA_ADPLL_FREQ_INDEXf,              /* field,bit[29],RW,default=0x0, */
    H10_CSREG_PLLA_FAST_STARTUPf,            /* field,bit[28],RW,default=0x1, */
    H10_PLLA_ADPLL_ENf,                      /* field,bit[27],RW,default=0x0, */
    H10_PLLA_KCAL_CNT_THf,                   /* field,bit[26:20],RW,default=0x08, */
    H10_PLLA_ACQ_LOCK_CNT_THf,               /* field,bit[19:14],RW,default=0x08, */
    H10_PLLA_DCAL_CNT_THf,                   /* field,bit[13:7],RW,default=0x04, */
    H10_PLLA_PACQ_CNT_THf,                   /* field,bit[6:0],RW,default=0x04, */
H10_CS_CSR26_ALLf,                       /* reg,default=0x005037FD */
    H10_PLLA_PPM_MODEf,                      /* field,bit[26:25],RW,default=0x0, */
    H10_PLLA_SSC_STARTf,                     /* field,bit[24],RW,default=0x0, */
    H10_PLLA_UNLOCK_FLAGf,                   /* field,bit[23],RO,default=0x0, */
    H10_PLLA_UNLOCK2INIT_FLAGf,              /* field,bit[22],RO,default=0x1, */
    H10_PLLA_START_LOCKf,                    /* field,bit[21],RO,default=0x0, */
    H10_PLLA_CURR_STATEf,                    /* field,bit[20:17],RO,default=0x8, */
    H10_PLLA_ACQ_LOCKf,                      /* field,bit[16],RO,default=0x0, */
    H10_PLLA_SSC_GENf,                       /* field,bit[15],RO,default=0x0, */
    H10_PLLA_FAST_LOCK_MODEf,                /* field,bit[14],RW,default=0x0, */
    H10_PLLA_DTC_BYPASSf,                    /* field,bit[13],RW,default=0x1, */
    H10_PLLA_PACQ_ENf,                       /* field,bit[12],RW,default=0x1, */
    H10_PLLA_DCAL_ENf,                       /* field,bit[11],RW,default=0x0, */
    H10_PLLA_PHS_ERR_FLAG_GEN_MODEf,         /* field,bit[10],RW,default=0x1, */
    H10_PLLA_LOCK_PHE_THf,                   /* field,bit[9:2],RW,default=0xFF, */
    H10_PLLA_SSC_ENf,                        /* field,bit[1],RW,default=0x0, */
    H10_PLLA_SSC4KCAL_ENf,                   /* field,bit[0],RW,default=0x1, */
H10_CS_CSR27_ALLf,                       /* reg,default=0x087FC031 */
    H10_PLLA_PHE_OFST_PCALf,                 /* field,bit[28:22],RW,default=0x21, */
    H10_PLLA_LARGE_TDEV_THf,                 /* field,bit[21:14],RW,default=0xFF, */
    H10_PLLA_PHE_OFSTf,                      /* field,bit[6:0],RW,default=0x31, */
H10_CS_CSR28_ALLf,                       /* reg,default=0x0014FA45 */
    H10_PLLA_FCW_DITHER_FDIV_DKCALf,         /* field,bit[23:21],RW,default=0x0, */
    H10_PLLA_FCW_DITHER_FDIV_FINEf,          /* field,bit[20:18],RW,default=0x5, */
    H10_PLLA_KTDCf,                          /* field,bit[17:7],RW,default=0x1F4, */
    H10_PLLA_FCW_DITHER_BYPASSf,             /* field,bit[6],RW,default=0x1, */
    H10_PLLA_FCW_DITHER_BIT_DKCALf,          /* field,bit[5:3],RW,default=0x0, */
    H10_PLLA_FCW_DITHER_BIT_FINEf,           /* field,bit[2:0],RW,default=0x5, */
H10_CS_CSR29_ALLf,                       /* reg,default=0x19000000 */
    H10_PLLA_FCW_CFG1f,                      /* field,bit[31:0],RW,default=0x19000000, */
H10_CS_CSR30_ALLf,                       /* reg,default=0x00000000 */
    H10_PLLA_KEEP_LOOP_INITf,                /* field,bit[27],RO,default=0x0, */
    H10_PLLA_LARGE_TDEVf,                    /* field,bit[26],RO,default=0x0, */
    H10_PLLA_LARGE_FERRf,                    /* field,bit[25],RO,default=0x0, */
    H10_PLLA_PFD_TDEV_OUT_DISABLEf,          /* field,bit[24],RO,default=0x0, */
    H10_PLLA_FCW_ACCUM_Ff,                   /* field,bit[23:14],RO,default=0x000, */
    H10_PLLA_REG_FDWf,                       /* field,bit[13:6],RO,default=0x00, */
    H10_PLLA_REG_PHEf,                       /* field,bit[5:0],RO,default=0x00, */
H10_CS_CSR31_ALLf,                       /* reg,default=0x00000000 */
    H10_PLLA_TDEV_If,                        /* field,bit[23:16],RO,default=0x00, */
    H10_PLLA_TDEV_Ff,                        /* field,bit[15:0],RO,default=0x0000, */
H10_CS_CSR32_ALLf,                       /* reg,default=0x01C00100 */
    H10_PLLA_KDTC_UPDATE_SRC_DCALf,          /* field,bit[24],RW,default=0x1, */
    H10_PLLA_KDTC_UPDATE_SRC_KCALf,          /* field,bit[23],RW,default=0x1, */
    H10_PLLA_KDTC_UPDATE_SRC_FINEf,          /* field,bit[22],RW,default=0x1, */
    H10_PLLA_KDTC_UPDATE_OFST_DCALf,         /* field,bit[21:20],RW,default=0x0, */
    H10_PLLA_KDTC_UPDATE_OFST_KCALf,         /* field,bit[19:18],RW,default=0x0, */
    H10_PLLA_KDTC_UPDATE_OFST_FINEf,         /* field,bit[17:16],RW,default=0x0, */
    H10_PLLA_KDTC_UPDATE_MU_DCALf,           /* field,bit[15:0],RW,default=0x0100, */
H10_CS_CSR33_ALLf,                       /* reg,default=0x08000100 */
    H10_PLLA_KDTC_UPDATE_MU_KCALf,           /* field,bit[31:16],RW,default=0x0800, */
    H10_PLLA_KDTC_UPDATE_MU_FINEf,           /* field,bit[15:0],RW,default=0x0100, */
H10_CS_CSR34_ALLf,                       /* reg,default=0x00640A00 */
    H10_PLLA_LARGE_FERR_THf,                 /* field,bit[31:21],RW,default=0x003, */
    H10_PLLA_KDTC_UPDATE_MODEf,              /* field,bit[20:19],RW,default=0x0, */
    H10_PLLA_TDEV_COMPENSATE_K_UPDATE_SRCf,  /* field,bit[18],RW,default=0x1, */
    H10_PLLA_TDEV_COMPENSATE_K_UPDATE_OFSTf, /* field,bit[17:16],RW,default=0x0, */
    H10_PLLA_TDEV_COMPENSATE_K_UPDATE_MUf,   /* field,bit[15:0],RW,default=0x0A00, */
H10_CS_CSR35_ALLf,                       /* reg,default=0x00000000 */
H10_CS_CSR36_ALLf,                       /* reg,default=0x00060060 */
    H10_PLLA_PHE_OVERBOUND_CNTf,             /* field,bit[26:22],RO,default=0x00, */
    H10_PLLA_PHE_OVERBOUND_THf,              /* field,bit[21:17],RW,default=0x03, */
    H10_PLLA_PHE_OVERBOUND_CNT_ENf,          /* field,bit[16],RW,default=0x0, */
    H10_PLLA_PHE_OVERBOUND_CNT_CLRf,         /* field,bit[15],RW,default=0x0, */
    H10_PLLA_PHE_UNDERBOUND_CNTf,            /* field,bit[14:10],RO,default=0x00, */
    H10_PLLA_PHE_UNDERBOUND_THf,             /* field,bit[9:5],RW,default=0x03, */
    H10_PLLA_PHE_UNDERBOUND_CNT_ENf,         /* field,bit[4],RW,default=0x0, */
    H10_PLLA_PHE_UNDERBOUND_CNT_CLRf,        /* field,bit[3],RW,default=0x0, */
    H10_PLLA_TDC_CAL_ENf,                    /* field,bit[2],RW,default=0x0, */
    H10_PLLA_DTC_CAL_ENf,                    /* field,bit[1],RW,default=0x0, */
    H10_PLLA_TDEV_COMPENSATE_ENf,            /* field,bit[0],RW,default=0x0, */
H10_CS_CSR37_ALLf,                       /* reg,default=0x00000000 */
    H10_PLLA_DCAL_CODE_UPDATE_ENf,           /* field,bit[28],RO,default=0x0, */
    H10_PLLA_DTC_K_UPDATE_ENf,               /* field,bit[27],RO,default=0x0, */
    H10_PLLA_DTC_DECODER_ENf,                /* field,bit[26],RO,default=0x0, */
    H10_PLLA_TDEV_COMPENSATE_K_UPDATE_ENf,   /* field,bit[25],RO,default=0x0, */
    H10_PLLA_KDTC_UPDATE_XVALf,              /* field,bit[24:13],RO,default=0x000, */
    H10_PLLA_KDTC_UPDATE_ERRf,               /* field,bit[12:0],RO,default=0x0000, */
H10_CS_CSR38_ALLf,                       /* reg,default=0x00000000 */
    H10_PLLA_DTC_K_2DECODERf,                /* field,bit[24:10],RO,default=0x0000, */
    H10_PLLA_TDEV_COMPENSATE_K_UPDATE_XVALf, /* field,bit[9:0],RO,default=0x000, */
H10_CS_CSR39_ALLf,                       /* reg,default=0x00000000 */
    H10_PLLA_TDEV_COMPENSATE_K_UPDATE_ERRf,  /* field,bit[29:12],RO,default=0x00000, */
    H10_PLLA_TDEV_COMPENSATE_Kf,             /* field,bit[11:0],RO,default=0x000, */
H10_CS_CSR40_ALLf,                       /* reg,default=0x00000000 */
    H10_PLLA_TDEV_COMPENSATEf,               /* field,bit[14:0],RO,default=0x0000, */
H10_CS_CSR41_ALLf,                       /* reg,default=0x00000000 */
    H10_PLLA_DTC_CAL_CODE_OUTPUTf,           /* field,bit[22:19],RO,default=0x0, */
    H10_PLLA_TDC_CAL_CODEf,                  /* field,bit[18:15],RO,default=0x0, */
    H10_PLLA_DTC_CODE_INTf,                  /* field,bit[14:8],RO,default=0x00, */
    H10_PLLA_DTC_CODE_Ff,                    /* field,bit[7:0],RO,default=0x00, */
H10_CS_CSR42_ALLf,                       /* reg,default=0x01854068 */
    H10_PLLA_KP_COARSEf,                     /* field,bit[27:20],RW,default=0x18, */
    H10_PLLA_KI_COARSEf,                     /* field,bit[19:16],RW,default=0x5, */
    H10_PLLA_KP_FINEf,                       /* field,bit[15:8],RW,default=0x40, */
    H10_PLLA_KI_FINEf,                       /* field,bit[7:4],RW,default=0x6, */
    H10_PLLA_MASH_DITHER_BYPASSf,            /* field,bit[3],RW,default=0x1, */
    H10_PLLA_TMODEf,                         /* field,bit[2:0],RW,default=0x0, */
H10_CS_CSR43_ALLf,                       /* reg,default=0x00000000 */
    H10_PLLA_TDEV_KPf,                       /* field,bit[24:0],RO,default=0x0000000, */
H10_CS_CSR44_ALLf,                       /* reg,default=0x00000000 */
    H10_PLLA_TDEV_KI_ACCUMf,                 /* field,bit[24:0],RO,default=0x0000000, */
H10_CS_CSR45_ALLf,                       /* reg,default=0x00000000 */
    H10_PLLA_LPF_CODEf,                      /* field,bit[26:9],RO,default=0x00000, */
    H10_PLLA_ABANK_CODEf,                    /* field,bit[8:0],RO,default=0x000, */
H10_CS_CSR46_ALLf,                       /* reg,default=0x003C0402 */
    H10_PLLA_TMODE_LPF_INT_CODE_0f,          /* field,bit[26:18],RW,default=0x00F, */
    H10_PLLA_TMODE_LPF_INT_CODE_1f,          /* field,bit[17:9],RW,default=0x002, */
    H10_PLLA_TMODE_LPF_FRAC_CODE_0f,         /* field,bit[8:0],RW,default=0x002, */
H10_CS_CSR47_ALLf,                       /* reg,default=0x003C0402 */
    H10_PLLA_TMODE_LPF_FRAC_CODE_1f,         /* field,bit[26:18],RW,default=0x00F, */
    H10_PLLA_TMODE_RC_CODE_0f,               /* field,bit[17:9],RW,default=0x002, */
    H10_PLLA_TMODE_RC_CODE_1f,               /* field,bit[8:0],RW,default=0x002, */
H10_CS_CSR48_ALLf,                       /* reg,default=0x00000529 */
    H10_PLLA_SSC_STEP_SIZE_CFG1f,            /* field,bit[23:0],RW,default=0x000529, */
H10_CS_CSR49_ALLf,                       /* reg,default=0x0C66028F */
    H10_PLLA_SSC_PERD_NCYCLE_CFG1f,          /* field,bit[27:16],RW,default=0xC66, */
    H10_PLLA_SSC_FCW_RECIPROCAL_CFG1f,       /* field,bit[9:0],RW,default=0x28F, */
H10_CS_CSR50_ALLf,                       /* reg,default=0x00000004 */
    H10_PLLA_SSC_MODEf,                      /* field,bit[3:2],RW,default=0x1, */
    H10_PLLA_SSC_DN_MODEf,                   /* field,bit[1:0],RW,default=0x0, */
H10_CS_CSR51_ALLf,                       /* reg,default=0x003FA010 */
    H10_PLLA_MAX_PBANK_CODEf,                /* field,bit[21:15],RW,default=0x7F, */
    H10_PLLA_AFC_DIFF_THf,                   /* field,bit[14:12],RW,default=0x2, */
    H10_PLLA_P_CNTf,                         /* field,bit[11:10],RW,default=0x0, */
    H10_PLLA_AFC_WAIT_TIMEf,                 /* field,bit[9:3],RW,default=0x02, */
    H10_PLLA_OBSV_PBANK_SELf,                /* field,bit[2:0],RW,default=0x0, */
H10_CS_CSR52_ALLf,                       /* reg,default=0x00000000 */
    H10_PLLA_OBSV_PBANKf,                    /* field,bit[22:16],RO,default=0x00, */
    H10_PLLA_OBSV_PBANK_TRANSITION_CNTf,     /* field,bit[15:12],RO,default=0x0, */
    H10_PLLA_OBSV_DIFF_ABS_FIRST_S1f,        /* field,bit[11:0],RO,default=0x000, */
H10_CS_CSR53_ALLf,                       /* reg,default=0x00000000 */
    H10_PLLA_AFC_DONEf,                      /* field,bit[13],RO,default=0x0, */
    H10_PLLA_AFC_FAILf,                      /* field,bit[12],RO,default=0x0, */
    H10_PLLA_OBSV_DIFF_ABS_FIRST_S2f,        /* field,bit[11:0],RO,default=0x000, */
H10_CS_CSR54_ALLf,                       /* reg,default=0x00004055 */
    H10_PLLA_TSEN_BYPASSf,                   /* field,bit[17],RW,default=0x0, */
    H10_PLLA_TSEN_PARA_Kf,                   /* field,bit[16:10],RW,default=0x10, */
    H10_PLLA_TSEN_PARA_Bf,                   /* field,bit[9:0],RW,default=0x055, */
H10_CS_CSR55_ALLf,                       /* reg,default=0x0004E890 */
    H10_PLLA_TSEN_PARA_OFFSETf,              /* field,bit[27:19],RW,default=0x000, */
    H10_PLLA_TSEN_TEMP_INf,                  /* field,bit[18:9],RW,default=0x274, */
    H10_PLLA_TCAL_ABANK_CODEf,               /* field,bit[8:0],RO,default=0x090, */
H10_CS_CSR56_ALLf,                       /* reg,default=0x0F010100 */
    H10_PLLA_PACQ2INIT_ENf,                  /* field,bit[27],RW,default=0x1, */
    H10_PLLA_ACQ2INIT_ENf,                   /* field,bit[26],RW,default=0x1, */
    H10_PLLA_UNLOCK2ACQ_ENf,                 /* field,bit[25],RW,default=0x1, */
    H10_PLLA_UNLOCK2INIT_ENf,                /* field,bit[24],RW,default=0x1, */
    H10_PLLA_LARGE_TDEV_GEN_MODEf,           /* field,bit[23],RW,default=0x0, */
    H10_PLLA_UNLOCK2INIT_CNT_THf,            /* field,bit[22:15],RW,default=0x02, */
    H10_PLLA_UNLOCK2INIT_CNTf,               /* field,bit[14:10],RO,default=0x00, */
    H10_PLLA_TDC_CAL_Kf,                     /* field,bit[9:6],RW,default=0x4, */
    H10_PLLA_TDC_CAL_BIASf,                  /* field,bit[5:1],RW,default=0x00, */
    H10_PLLA_ADPLL_RO_REFRESHf,              /* field,bit[0],RW,default=0x0, */
H10_CS_CSR57_ALLf,                       /* reg,default=0x00000000 */
    H10_PLLA_UNLOCK2INIT_FLAG_GEN_SRCf,      /* field,bit[31:31],RW,default=0x0, */
    H10_PLLA_UNLOCK2INIT_CNT_ENf,            /* field,bit[30],RW,default=0x0, */
    H10_PLLA_UNLOCK2INIT_CNT_CLRf,           /* field,bit[29],RW,default=0x0, */
    H10_PLLA_UNLOCK2ACQ_CNTf,                /* field,bit[28:24],RO,default=0x00, */
    H10_PLLA_UNLOCK2ACQ_CNT_ENf,             /* field,bit[23],RW,default=0x0, */
    H10_PLLA_UNLOCK2ACQ_CNT_CLRf,            /* field,bit[22],RW,default=0x0, */
    H10_PLLA_ACQ2INIT_CNTf,                  /* field,bit[21:17],RO,default=0x00, */
    H10_PLLA_ACQ2INIT_CNT_ENf,               /* field,bit[16],RW,default=0x0, */
    H10_PLLA_ACQ2INIT_CNT_CLRf,              /* field,bit[15],RW,default=0x0, */
    H10_PLLA_PACQ2INIT_CNTf,                 /* field,bit[14:10],RO,default=0x00, */
    H10_PLLA_PACQ2INIT_CNT_ENf,              /* field,bit[9],RW,default=0x0, */
    H10_PLLA_PACQ2INIT_CNT_CLRf,             /* field,bit[8],RW,default=0x0, */
    H10_PLLA_ADPLL_LOCKf,                    /* field,bit[7],RO,default=0x0, */
    H10_PLLA_LOCK2UNLOCK_CNTf,               /* field,bit[6:2],RO,default=0x00, */
    H10_PLLA_LOCK2UNLOCK_CNT_ENf,            /* field,bit[1],RW,default=0x0, */
    H10_PLLA_LOCK2UNLOCK_CNT_CLRf,           /* field,bit[0],RW,default=0x0, */
H10_CS_CSR58_ALLf,                       /* reg,default=0x00186186 */
    H10_PLLB_KP_FINE_SSCf,                   /* field,bit[23:16],RW,default=0x18, */
    H10_PLLB_KI_FINE_SSCf,                   /* field,bit[15:12],RW,default=0x6, */
    H10_PLLA_KP_FINE_SSCf,                   /* field,bit[11:4],RW,default=0x18, */
    H10_PLLA_KI_FINE_SSCf,                   /* field,bit[3:0],RW,default=0x6, */
H10_CS_CSR59_ALLf,                       /* reg,default=0x00000000 */
H10_CS_CSR60_ALLf,                       /* reg,default=0x10820204 */
    H10_PLLB_ADPLL_FREQ_INDEXf,              /* field,bit[29],RW,default=0x0, */
    H10_CSREG_PLLB_FAST_STARTUPf,            /* field,bit[28],RW,default=0x1, */
    H10_PLLB_ADPLL_ENf,                      /* field,bit[27],RW,default=0x0, */
    H10_PLLB_KCAL_CNT_THf,                   /* field,bit[26:20],RW,default=0x08, */
    H10_PLLB_ACQ_LOCK_CNT_THf,               /* field,bit[19:14],RW,default=0x08, */
    H10_PLLB_DCAL_CNT_THf,                   /* field,bit[13:7],RW,default=0x04, */
    H10_PLLB_PACQ_CNT_THf,                   /* field,bit[6:0],RW,default=0x04, */
H10_CS_CSR61_ALLf,                       /* reg,default=0x005037FD */
    H10_PLLB_PPM_MODEf,                      /* field,bit[26:25],RW,default=0x0, */
    H10_PLLB_SSC_STARTf,                     /* field,bit[24],RW,default=0x0, */
    H10_PLLB_UNLOCK_FLAGf,                   /* field,bit[23],RO,default=0x0, */
    H10_PLLB_UNLOCK2INIT_FLAGf,              /* field,bit[22],RO,default=0x1, */
    H10_PLLB_START_LOCKf,                    /* field,bit[21],RO,default=0x0, */
    H10_PLLB_CURR_STATEf,                    /* field,bit[20:17],RO,default=0x8, */
    H10_PLLB_ACQ_LOCKf,                      /* field,bit[16],RO,default=0x0, */
    H10_PLLB_SSC_GENf,                       /* field,bit[15],RO,default=0x0, */
    H10_PLLB_FAST_LOCK_MODEf,                /* field,bit[14],RW,default=0x0, */
    H10_PLLB_DTC_BYPASSf,                    /* field,bit[13],RW,default=0x1, */
    H10_PLLB_PACQ_ENf,                       /* field,bit[12],RW,default=0x1, */
    H10_PLLB_DCAL_ENf,                       /* field,bit[11],RW,default=0x0, */
    H10_PLLB_PHS_ERR_FLAG_GEN_MODEf,         /* field,bit[10],RW,default=0x1, */
    H10_PLLB_LOCK_PHE_THf,                   /* field,bit[9:2],RW,default=0xFF, */
    H10_PLLB_SSC_ENf,                        /* field,bit[1],RW,default=0x0, */
    H10_PLLB_SSC4KCAL_ENf,                   /* field,bit[0],RW,default=0x1, */
H10_CS_CSR62_ALLf,                       /* reg,default=0x087FC031 */
    H10_PLLB_PHE_OFST_PCALf,                 /* field,bit[28:22],RW,default=0x21, */
    H10_PLLB_LARGE_TDEV_THf,                 /* field,bit[21:14],RW,default=0xFF, */
    H10_PLLB_PHE_OFSTf,                      /* field,bit[6:0],RW,default=0x31, */
H10_CS_CSR63_ALLf,                       /* reg,default=0x00159045 */
    H10_PLLB_FCW_DITHER_FDIV_DKCALf,         /* field,bit[23:21],RW,default=0x0, */
    H10_PLLB_FCW_DITHER_FDIV_FINEf,          /* field,bit[20:18],RW,default=0x5, */
    H10_PLLB_KTDCf,                          /* field,bit[17:7],RW,default=0x320, */
    H10_PLLB_FCW_DITHER_BYPASSf,             /* field,bit[6],RW,default=0x1, */
    H10_PLLB_FCW_DITHER_BIT_DKCALf,          /* field,bit[5:3],RW,default=0x0, */
    H10_PLLB_FCW_DITHER_BIT_FINEf,           /* field,bit[2:0],RW,default=0x5, */
H10_CS_CSR64_ALLf,                       /* reg,default=0x14000000 */
    H10_PLLB_FCW_CFG1f,                      /* field,bit[31:0],RW,default=0x14000000, */
H10_CS_CSR65_ALLf,                       /* reg,default=0x00000000 */
    H10_PLLB_KEEP_LOOP_INITf,                /* field,bit[27],RO,default=0x0, */
    H10_PLLB_LARGE_TDEVf,                    /* field,bit[26],RO,default=0x0, */
    H10_PLLB_LARGE_FERRf,                    /* field,bit[25],RO,default=0x0, */
    H10_PLLB_PFD_TDEV_OUT_DISABLEf,          /* field,bit[24],RO,default=0x0, */
    H10_PLLB_FCW_ACCUM_Ff,                   /* field,bit[23:14],RO,default=0x000, */
    H10_PLLB_REG_FDWf,                       /* field,bit[13:6],RO,default=0x00, */
    H10_PLLB_REG_PHEf,                       /* field,bit[5:0],RO,default=0x00, */
H10_CS_CSR66_ALLf,                       /* reg,default=0x00000000 */
    H10_PLLB_TDEV_If,                        /* field,bit[23:16],RO,default=0x00, */
    H10_PLLB_TDEV_Ff,                        /* field,bit[15:0],RO,default=0x0000, */
H10_CS_CSR67_ALLf,                       /* reg,default=0x01C00100 */
    H10_PLLB_KDTC_UPDATE_SRC_DCALf,          /* field,bit[24],RW,default=0x1, */
    H10_PLLB_KDTC_UPDATE_SRC_KCALf,          /* field,bit[23],RW,default=0x1, */
    H10_PLLB_KDTC_UPDATE_SRC_FINEf,          /* field,bit[22],RW,default=0x1, */
    H10_PLLB_KDTC_UPDATE_OFST_DCALf,         /* field,bit[21:20],RW,default=0x0, */
    H10_PLLB_KDTC_UPDATE_OFST_KCALf,         /* field,bit[19:18],RW,default=0x0, */
    H10_PLLB_KDTC_UPDATE_OFST_FINEf,         /* field,bit[17:16],RW,default=0x0, */
    H10_PLLB_KDTC_UPDATE_MU_DCALf,           /* field,bit[15:0],RW,default=0x0100, */
H10_CS_CSR68_ALLf,                       /* reg,default=0x08000100 */
    H10_PLLB_KDTC_UPDATE_MU_KCALf,           /* field,bit[31:16],RW,default=0x0800, */
    H10_PLLB_KDTC_UPDATE_MU_FINEf,           /* field,bit[15:0],RW,default=0x0100, */
H10_CS_CSR69_ALLf,                       /* reg,default=0x00640A00 */
    H10_PLLB_LARGE_FERR_THf,                 /* field,bit[31:21],RW,default=0x003, */
    H10_PLLB_KDTC_UPDATE_MODEf,              /* field,bit[20:19],RW,default=0x0, */
    H10_PLLB_TDEV_COMPENSATE_K_UPDATE_SRCf,  /* field,bit[18],RW,default=0x1, */
    H10_PLLB_TDEV_COMPENSATE_K_UPDATE_OFSTf, /* field,bit[17:16],RW,default=0x0, */
    H10_PLLB_TDEV_COMPENSATE_K_UPDATE_MUf,   /* field,bit[15:0],RW,default=0x0A00, */
H10_CS_CSR70_ALLf,                       /* reg,default=0x00000000 */
H10_CS_CSR71_ALLf,                       /* reg,default=0x00060060 */
    H10_PLLB_PHE_OVERBOUND_CNTf,             /* field,bit[26:22],RO,default=0x00, */
    H10_PLLB_PHE_OVERBOUND_THf,              /* field,bit[21:17],RW,default=0x03, */
    H10_PLLB_PHE_OVERBOUND_CNT_ENf,          /* field,bit[16],RW,default=0x0, */
    H10_PLLB_PHE_OVERBOUND_CNT_CLRf,         /* field,bit[15],RW,default=0x0, */
    H10_PLLB_PHE_UNDERBOUND_CNTf,            /* field,bit[14:10],RO,default=0x00, */
    H10_PLLB_PHE_UNDERBOUND_THf,             /* field,bit[9:5],RW,default=0x03, */
    H10_PLLB_PHE_UNDERBOUND_CNT_ENf,         /* field,bit[4],RW,default=0x0, */
    H10_PLLB_PHE_UNDERBOUND_CNT_CLRf,        /* field,bit[3],RW,default=0x0, */
    H10_PLLB_TDC_CAL_ENf,                    /* field,bit[2],RW,default=0x0, */
    H10_PLLB_DTC_CAL_ENf,                    /* field,bit[1],RW,default=0x0, */
    H10_PLLB_TDEV_COMPENSATE_ENf,            /* field,bit[0],RW,default=0x0, */
H10_CS_CSR72_ALLf,                       /* reg,default=0x00000000 */
    H10_PLLB_DCAL_CODE_UPDATE_ENf,           /* field,bit[28],RO,default=0x0, */
    H10_PLLB_DTC_K_UPDATE_ENf,               /* field,bit[27],RO,default=0x0, */
    H10_PLLB_DTC_DECODER_ENf,                /* field,bit[26],RO,default=0x0, */
    H10_PLLB_TDEV_COMPENSATE_K_UPDATE_ENf,   /* field,bit[25],RO,default=0x0, */
    H10_PLLB_KDTC_UPDATE_XVALf,              /* field,bit[24:13],RO,default=0x000, */
    H10_PLLB_KDTC_UPDATE_ERRf,               /* field,bit[12:0],RO,default=0x0000, */
H10_CS_CSR73_ALLf,                       /* reg,default=0x00000000 */
    H10_PLLB_DTC_K_2DECODERf,                /* field,bit[24:10],RO,default=0x0000, */
    H10_PLLB_TDEV_COMPENSATE_K_UPDATE_XVALf, /* field,bit[9:0],RO,default=0x000, */
H10_CS_CSR74_ALLf,                       /* reg,default=0x00000000 */
    H10_PLLB_TDEV_COMPENSATE_K_UPDATE_ERRf,  /* field,bit[29:12],RO,default=0x00000, */
    H10_PLLB_TDEV_COMPENSATE_Kf,             /* field,bit[11:0],RO,default=0x000, */
H10_CS_CSR75_ALLf,                       /* reg,default=0x00000000 */
    H10_PLLB_TDEV_COMPENSATEf,               /* field,bit[14:0],RO,default=0x0000, */
H10_CS_CSR76_ALLf,                       /* reg,default=0x00000000 */
    H10_PLLB_DTC_CAL_CODE_OUTPUTf,           /* field,bit[22:19],RO,default=0x0, */
    H10_PLLB_TDC_CAL_CODEf,                  /* field,bit[18:15],RO,default=0x0, */
    H10_PLLB_DTC_CODE_INTf,                  /* field,bit[14:8],RO,default=0x00, */
    H10_PLLB_DTC_CODE_Ff,                    /* field,bit[7:0],RO,default=0x00, */
H10_CS_CSR77_ALLf,                       /* reg,default=0x01853068 */
    H10_PLLB_KP_COARSEf,                     /* field,bit[27:20],RW,default=0x18, */
    H10_PLLB_KI_COARSEf,                     /* field,bit[19:16],RW,default=0x5, */
    H10_PLLB_KP_FINEf,                       /* field,bit[15:8],RW,default=0x30, */
    H10_PLLB_KI_FINEf,                       /* field,bit[7:4],RW,default=0x6, */
    H10_PLLB_MASH_DITHER_BYPASSf,            /* field,bit[3],RW,default=0x1, */
    H10_PLLB_TMODEf,                         /* field,bit[2:0],RW,default=0x0, */
H10_CS_CSR78_ALLf,                       /* reg,default=0x00000000 */
    H10_PLLB_TDEV_KPf,                       /* field,bit[24:0],RO,default=0x0000000, */
H10_CS_CSR79_ALLf,                       /* reg,default=0x00000000 */
    H10_PLLB_TDEV_KI_ACCUMf,                 /* field,bit[24:0],RO,default=0x0000000, */
H10_CS_CSR80_ALLf,                       /* reg,default=0x00000000 */
    H10_PLLB_LPF_CODEf,                      /* field,bit[26:9],RO,default=0x00000, */
    H10_PLLB_ABANK_CODEf,                    /* field,bit[8:0],RO,default=0x000, */
H10_CS_CSR81_ALLf,                       /* reg,default=0x003C0402 */
    H10_PLLB_TMODE_LPF_INT_CODE_0f,          /* field,bit[26:18],RW,default=0x00F, */
    H10_PLLB_TMODE_LPF_INT_CODE_1f,          /* field,bit[17:9],RW,default=0x002, */
    H10_PLLB_TMODE_LPF_FRAC_CODE_0f,         /* field,bit[8:0],RW,default=0x002, */
H10_CS_CSR82_ALLf,                       /* reg,default=0x003C0402 */
    H10_PLLB_TMODE_LPF_FRAC_CODE_1f,         /* field,bit[26:18],RW,default=0x00F, */
    H10_PLLB_TMODE_RC_CODE_0f,               /* field,bit[17:9],RW,default=0x002, */
    H10_PLLB_TMODE_RC_CODE_1f,               /* field,bit[8:0],RW,default=0x002, */
H10_CS_CSR83_ALLf,                       /* reg,default=0x00000421 */
    H10_PLLB_SSC_STEP_SIZE_CFG1f,            /* field,bit[23:0],RW,default=0x000421, */
H10_CS_CSR84_ALLf,                       /* reg,default=0x0C66028F */
    H10_PLLB_SSC_PERD_NCYCLE_CFG1f,          /* field,bit[27:16],RW,default=0xC66, */
    H10_PLLB_SSC_FCW_RECIPROCAL_CFG1f,       /* field,bit[9:0],RW,default=0x28F, */
H10_CS_CSR85_ALLf,                       /* reg,default=0x00000004 */
    H10_PLLB_SSC_MODEf,                      /* field,bit[3:2],RW,default=0x1, */
    H10_PLLB_SSC_DN_MODEf,                   /* field,bit[1:0],RW,default=0x0, */
H10_CS_CSR86_ALLf,                       /* reg,default=0x003FA010 */
    H10_PLLB_MAX_PBANK_CODEf,                /* field,bit[21:15],RW,default=0x7F, */
    H10_PLLB_AFC_DIFF_THf,                   /* field,bit[14:12],RW,default=0x2, */
    H10_PLLB_P_CNTf,                         /* field,bit[11:10],RW,default=0x0, */
    H10_PLLB_AFC_WAIT_TIMEf,                 /* field,bit[9:3],RW,default=0x02, */
    H10_PLLB_OBSV_PBANK_SELf,                /* field,bit[2:0],RW,default=0x0, */
H10_CS_CSR87_ALLf,                       /* reg,default=0x00000000 */
    H10_PLLB_OBSV_PBANKf,                    /* field,bit[22:16],RO,default=0x00, */
    H10_PLLB_OBSV_PBANK_TRANSITION_CNTf,     /* field,bit[15:12],RO,default=0x0, */
    H10_PLLB_OBSV_DIFF_ABS_FIRST_S1f,        /* field,bit[11:0],RO,default=0x000, */
H10_CS_CSR88_ALLf,                       /* reg,default=0x00000000 */
    H10_PLLB_AFC_DONEf,                      /* field,bit[13],RO,default=0x0, */
    H10_PLLB_AFC_FAILf,                      /* field,bit[12],RO,default=0x0, */
    H10_PLLB_OBSV_DIFF_ABS_FIRST_S2f,        /* field,bit[11:0],RO,default=0x000, */
H10_CS_CSR89_ALLf,                       /* reg,default=0x00004055 */
    H10_PLLB_TSEN_BYPASSf,                   /* field,bit[17],RW,default=0x0, */
    H10_PLLB_TSEN_PARA_Kf,                   /* field,bit[16:10],RW,default=0x10, */
    H10_PLLB_TSEN_PARA_Bf,                   /* field,bit[9:0],RW,default=0x055, */
H10_CS_CSR90_ALLf,                       /* reg,default=0x0004E890 */
    H10_PLLB_TSEN_PARA_OFFSETf,              /* field,bit[27:19],RW,default=0x000, */
    H10_PLLB_TSEN_TEMP_INf,                  /* field,bit[18:9],RW,default=0x274, */
    H10_PLLB_TCAL_ABANK_CODEf,               /* field,bit[8:0],RO,default=0x090, */
H10_CS_CSR91_ALLf,                       /* reg,default=0x0F010100 */
    H10_PLLB_PACQ2INIT_ENf,                  /* field,bit[27],RW,default=0x1, */
    H10_PLLB_ACQ2INIT_ENf,                   /* field,bit[26],RW,default=0x1, */
    H10_PLLB_UNLOCK2ACQ_ENf,                 /* field,bit[25],RW,default=0x1, */
    H10_PLLB_UNLOCK2INIT_ENf,                /* field,bit[24],RW,default=0x1, */
    H10_PLLB_LARGE_TDEV_GEN_MODEf,           /* field,bit[23],RW,default=0x0, */
    H10_PLLB_UNLOCK2INIT_CNT_THf,            /* field,bit[22:15],RW,default=0x02, */
    H10_PLLB_UNLOCK2INIT_CNTf,               /* field,bit[14:10],RO,default=0x00, */
    H10_PLLB_TDC_CAL_Kf,                     /* field,bit[9:6],RW,default=0x4, */
    H10_PLLB_TDC_CAL_BIASf,                  /* field,bit[5:1],RW,default=0x00, */
    H10_PLLB_ADPLL_RO_REFRESHf,              /* field,bit[0],RW,default=0x0, */
H10_CS_CSR92_ALLf,                       /* reg,default=0x00000000 */
    H10_PLLB_UNLOCK2INIT_FLAG_GEN_SRCf,      /* field,bit[31:31],RW,default=0x0, */
    H10_PLLB_UNLOCK2INIT_CNT_ENf,            /* field,bit[30],RW,default=0x0, */
    H10_PLLB_UNLOCK2INIT_CNT_CLRf,           /* field,bit[29],RW,default=0x0, */
    H10_PLLB_UNLOCK2ACQ_CNTf,                /* field,bit[28:24],RO,default=0x00, */
    H10_PLLB_UNLOCK2ACQ_CNT_ENf,             /* field,bit[23],RW,default=0x0, */
    H10_PLLB_UNLOCK2ACQ_CNT_CLRf,            /* field,bit[22],RW,default=0x0, */
    H10_PLLB_ACQ2INIT_CNTf,                  /* field,bit[21:17],RO,default=0x00, */
    H10_PLLB_ACQ2INIT_CNT_ENf,               /* field,bit[16],RW,default=0x0, */
    H10_PLLB_ACQ2INIT_CNT_CLRf,              /* field,bit[15],RW,default=0x0, */
    H10_PLLB_PACQ2INIT_CNTf,                 /* field,bit[14:10],RO,default=0x00, */
    H10_PLLB_PACQ2INIT_CNT_ENf,              /* field,bit[9],RW,default=0x0, */
    H10_PLLB_PACQ2INIT_CNT_CLRf,             /* field,bit[8],RW,default=0x0, */
    H10_PLLB_ADPLL_LOCKf,                    /* field,bit[7],RO,default=0x0, */
    H10_PLLB_LOCK2UNLOCK_CNTf,               /* field,bit[6:2],RO,default=0x00, */
    H10_PLLB_LOCK2UNLOCK_CNT_ENf,            /* field,bit[1],RW,default=0x0, */
    H10_PLLB_LOCK2UNLOCK_CNT_CLRf,           /* field,bit[0],RW,default=0x0, */
H10_CS_CSR93_ALLf,                       /* reg,default=0x00000000 */
H10_CS_CSR94_ALLf,                       /* reg,default=0x00008090 */
    H10_PLLA_PBANK_CODE_CFG2f,               /* field,bit[15:9],RWW,default=0x40, */
    H10_PLLA_ABANK_CODE_CFG2f,               /* field,bit[8:0],RWW,default=0x090, */
H10_CS_CSR95_ALLf,                       /* reg,default=0x00008090 */
    H10_PLLA_PBANK_CODE_CFG1f,               /* field,bit[15:9],RWW,default=0x40, */
    H10_PLLA_ABANK_CODE_CFG1f,               /* field,bit[8:0],RWW,default=0x090, */
H10_CS_CSR96_ALLf,                       /* reg,default=0x05000000 */
    H10_PLLA_DTC_K_2DECODER_CFG1f,           /* field,bit[26:12],RWW,default=0x5000, */
    H10_PLLA_TDEV_COMPENSATE_K_CFG1f,        /* field,bit[11:0],RWW,default=0x000, */
H10_CS_CSR97_ALLf,                       /* reg,default=0x00007878 */
    H10_PLLA_DTC_CAL_CODE_OUTPUT_CFG2f,      /* field,bit[15:12],RWW,default=0x7, */
    H10_PLLA_TDC_CAL_CODE_CFG2f,             /* field,bit[11:8],RWW,default=0x8, */
    H10_PLLA_DTC_CAL_CODE_OUTPUT_CFG1f,      /* field,bit[7:4],RWW,default=0x7, */
    H10_PLLA_TDC_CAL_CODE_CFG1f,             /* field,bit[3:0],RWW,default=0x8, */
H10_CS_CSR98_ALLf,                       /* reg,default=0x05000000 */
    H10_PLLA_DTC_K_2DECODER_CFG2f,           /* field,bit[26:12],RWW,default=0x5000, */
    H10_PLLA_TDEV_COMPENSATE_K_CFG2f,        /* field,bit[11:0],RWW,default=0x000, */
H10_CS_CSR99_ALLf,                       /* reg,default=0x00008090 */
    H10_PLLB_PBANK_CODE_CFG2f,               /* field,bit[15:9],RWW,default=0x40, */
    H10_PLLB_ABANK_CODE_CFG2f,               /* field,bit[8:0],RWW,default=0x090, */
H10_CS_CSR100_ALLf,                      /* reg,default=0x00008090 */
    H10_PLLB_PBANK_CODE_CFG1f,               /* field,bit[15:9],RWW,default=0x40, */
    H10_PLLB_ABANK_CODE_CFG1f,               /* field,bit[8:0],RWW,default=0x090, */
H10_CS_CSR101_ALLf,                      /* reg,default=0x06400000 */
    H10_PLLB_DTC_K_2DECODER_CFG1f,           /* field,bit[26:12],RWW,default=0x6400, */
    H10_PLLB_TDEV_COMPENSATE_K_CFG1f,        /* field,bit[11:0],RWW,default=0x000, */
H10_CS_CSR102_ALLf,                      /* reg,default=0x00007878 */
    H10_PLLB_DTC_CAL_CODE_OUTPUT_CFG2f,      /* field,bit[15:12],RWW,default=0x7, */
    H10_PLLB_TDC_CAL_CODE_CFG2f,             /* field,bit[11:8],RWW,default=0x8, */
    H10_PLLB_DTC_CAL_CODE_OUTPUT_CFG1f,      /* field,bit[7:4],RWW,default=0x7, */
    H10_PLLB_TDC_CAL_CODE_CFG1f,             /* field,bit[3:0],RWW,default=0x8, */
H10_CS_CSR103_ALLf,                      /* reg,default=0x06400000 */
    H10_PLLB_DTC_K_2DECODER_CFG2f,           /* field,bit[26:12],RWW,default=0x6400, */
    H10_PLLB_TDEV_COMPENSATE_K_CFG2f,        /* field,bit[11:0],RWW,default=0x000, */
H10_CS_CSR104_ALLf,                      /* reg,default=0x00000000 */
H10_CS_CSR105_ALLf,                      /* reg,default=0x00883F80 */
    H10_GCALIB_CLRf,                         /* field,bit[29],RW,default=0x0, */
    H10_GCALIB_CODE_FORMATf,                 /* field,bit[28:27],RW,default=0x0, */
    H10_CALIB_STARTf,                        /* field,bit[26],RWW,default=0x0, */
    H10_GCALIB_DIRECTIONf,                   /* field,bit[25],RW,default=0x0, */
    H10_GCALIB_TRANS_MAXf,                   /* field,bit[24:21],RW,default=0x4, */
    H10_GCALIB_INIT_CTRL_CODEf,              /* field,bit[20:14],RWW,default=0x20, */
    H10_GCALIB_CTRL_CODE_MAXf,               /* field,bit[13:7],RW,default=0x7F, */
    H10_GCALIB_CTRL_CODE_MINf,               /* field,bit[6:0],RW,default=0x00, */
H10_CS_CSR106_ALLf,                      /* reg,default=0x00000100 */
    H10_CALIB_TRIGGER_SELf,                  /* field,bit[25:22],RW,default=0x0, */
    H10_GCALIB_DONEf,                        /* field,bit[21],RO,default=0x0, */
    H10_CTRL_CODE_GET_TYPEf,                 /* field,bit[20:18],RW,default=0x0, */
    H10_GCALIB_CODE_WARNINGf,                /* field,bit[17],RO,default=0x0, */
    H10_ADC_START_MEASUREMENTf,              /* field,bit[16],RWW,default=0x0, */
    H10_DECIMATION_FACTOR_SELf,              /* field,bit[15:14],RW,default=0x0, */
    H10_ADC_CONVERSION_MODEf,                /* field,bit[13],RW,default=0x0, */
    H10_ADC_FILTER_ORDERf,                   /* field,bit[12],RW,default=0x0, */
    H10_ADC_REFERENCE_VALUEf,                /* field,bit[11:0],RW,default=0x100, */
H10_CS_CSR107_ALLf,                      /* reg,default=0x00000000 */
    H10_ADC_DEADBAND_SELf,                   /* field,bit[27:26],RW,default=0x0, */
    H10_DECIMATION_READYf,                   /* field,bit[25],RO,default=0x0, */
    H10_DECIMATION_DATAf,                    /* field,bit[24:13],RO,default=0x000, */
    H10_ADC_COMPARE_STATUSf,                 /* field,bit[12],RO,default=0x0, */
    H10_ADC_COMPSTATUS_DEADBAND_Pf,          /* field,bit[11],RO,default=0x0, */
    H10_ADC_COMPSTATUS_DEADBAND_Mf,          /* field,bit[10],RO,default=0x0, */
H10_CS_CSR108_ALLf,                      /* reg,default=0x00190000 */
    H10_CS_TIMER_EXPf,                       /* field,bit[28],RW,default=0x0, */
    H10_CS_TIMER_BASEf,                      /* field,bit[27:14],RW,default=0x0064, */
    H10_CS_TIMER_STARTf,                     /* field,bit[1],RWW,default=0x0, */
    H10_CS_TIMER_CLRf,                       /* field,bit[0],RW,default=0x0, */
H10_CS_CSR109_ALLf,                      /* reg,default=0x00000500 */
    H10_CS_RD_REFRESHf,                      /* field,bit[19],RW,default=0x0, */
    H10_ADC_TIMER_CLRf,                      /* field,bit[18],RW,default=0x0, */
    H10_ADC_TIMER_BASEf,                     /* field,bit[17:4],RW,default=0x0050, */
    H10_ADC_TIMER_EXPf,                      /* field,bit[3],RW,default=0x0, */
H10_CS_CSR110_ALLf,                      /* reg,default=0x00000000 */
    H10_CS_SPARE_OUTf,                       /* field,bit[3:2],RW,default=0x0, */
    H10_CS_SPARE_INf,                        /* field,bit[1:0],RO,default=0x0, */
H10_CS_CSR111_ALLf,                      /* reg,default=0x00000000 */
H10_CS_CSR112_ALLf,                      /* reg,default=0x00000000 */
H10_CS_CSR113_ALLf,                      /* reg,default=0x00000421 */
    H10_PLLA_SSC_STEP_SIZE_CFG2f,            /* field,bit[23:0],RW,default=0x000421, */
H10_CS_CSR114_ALLf,                      /* reg,default=0x0C660333 */
    H10_PLLA_SSC_PERD_NCYCLE_CFG2f,          /* field,bit[27:16],RW,default=0xC66, */
    H10_PLLA_SSC_FCW_RECIPROCAL_CFG2f,       /* field,bit[9:0],RW,default=0x333, */
H10_CS_CSR115_ALLf,                      /* reg,default=0x00000421 */
    H10_PLLB_SSC_STEP_SIZE_CFG2f,            /* field,bit[23:0],RW,default=0x000421, */
H10_CS_CSR116_ALLf,                      /* reg,default=0x0C660333 */
    H10_PLLB_SSC_PERD_NCYCLE_CFG2f,          /* field,bit[27:16],RW,default=0xC66, */
    H10_PLLB_SSC_FCW_RECIPROCAL_CFG2f,       /* field,bit[9:0],RW,default=0x333, */
H10_CS_CSR117_ALLf,                      /* reg,default=0x14000000 */
    H10_PLLA_FCW_CFG2f,                      /* field,bit[31:0],RW,default=0x14000000, */
H10_CS_CSR118_ALLf,                      /* reg,default=0x14000000 */
    H10_PLLB_FCW_CFG2f,                      /* field,bit[31:0],RW,default=0x14000000, */
H10_CS_CSR119_ALLf,                      /* reg,default=0x04000602 */
    H10_LCD_HIS_STATUSf,                     /* field,bit[27],RO,default=0x0, */
    H10_LCD_WAIT_THRf,                       /* field,bit[26:24],RW,default=0x4, */
    H10_LCD_HIS_CLRf,                        /* field,bit[23],RW,default=0x0, */
    H10_LCD_ONESHOT_MODEf,                   /* field,bit[22],RW,default=0x0, */
    H10_LCD_STATUSf,                         /* field,bit[21],RO,default=0x0, */
    H10_LCD_DONEf,                           /* field,bit[20],RO,default=0x0, */
    H10_LCD_OVERRIDEf,                       /* field,bit[19],RW,default=0x0, */
    H10_LCD_STARTf,                          /* field,bit[18],RW,default=0x0, */
    H10_LCD_THf,                             /* field,bit[17:12],RW,default=0x00, */
    H10_LCD_FB_CNT_LVf,                      /* field,bit[11:9],RW,default=0x3, */
    H10_LCD_FB_DIV_RATIOf,                   /* field,bit[8:0],RW,default=0x002, */
H10_CS_CSR120_ALLf,                      /* reg,default=0x00008200 */
    H10_PLLA_LLD_LCK_THRESHOLDf,             /* field,bit[18:13],RW,default=0x04, */
    H10_PLLA_LLD_WAIT_THRESHOLDf,            /* field,bit[12:3],RW,default=0x040, */
    H10_PLLA_LLD_STARTf,                     /* field,bit[2:2],RW,default=0x0, */
    H10_PLLA_LLD_ONCEf,                      /* field,bit[1:1],RW,default=0x0, */
    H10_PLLA_LLD_CLRf,                       /* field,bit[0:0],RW,default=0x0, */
H10_CS_CSR121_ALLf,                      /* reg,default=0x138803E8 */
    H10_PLLA_LLD_FB_CNT_LVf,                 /* field,bit[31:16],RW,default=0x1388, */
    H10_PLLA_LLD_REF_CNT_LVf,                /* field,bit[15:0],RW,default=0x03E8, */
H10_CS_CSR122_ALLf,                      /* reg,default=0x00000002 */
    H10_PLLA_LLD_HISTORY_CLRf,               /* field,bit[22],RW,default=0x0, */
    H10_PLLA_LLD_HISTORY_STATUSf,            /* field,bit[21],RO,default=0x0, */
    H10_PLLA_LLD_FB_FREQf,                   /* field,bit[20:5],RO,default=0x0000, */
    H10_PLLA_LLD_FD_STATEf,                  /* field,bit[4:3],RO,default=0x0, */
    H10_PLLA_LLD_CMP_STATUSf,                /* field,bit[2:2],RO,default=0x0, */
    H10_PLLA_LLD_LCK_STATUSf,                /* field,bit[1:1],RO,default=0x1, */
    H10_PLLA_LLD_DONEf,                      /* field,bit[0:0],RO,default=0x0, */
H10_CS_CSR123_ALLf,                      /* reg,default=0x00000000 */
    H10_PLLA_LLD_REF_FREQf,                  /* field,bit[31:16],RO,default=0x0000, */
    H10_PLLA_LLD_DIFF_FREQf,                 /* field,bit[15:0],RO,default=0x0000, */
H10_CS_CSR124_ALLf,                      /* reg,default=0x00008200 */
    H10_PLLB_LLD_LCK_THRESHOLDf,             /* field,bit[18:13],RW,default=0x04, */
    H10_PLLB_LLD_WAIT_THRESHOLDf,            /* field,bit[12:3],RW,default=0x040, */
    H10_PLLB_LLD_STARTf,                     /* field,bit[2:2],RW,default=0x0, */
    H10_PLLB_LLD_ONCEf,                      /* field,bit[1:1],RW,default=0x0, */
    H10_PLLB_LLD_CLRf,                       /* field,bit[0:0],RW,default=0x0, */
H10_CS_CSR125_ALLf,                      /* reg,default=0x138803E8 */
    H10_PLLB_LLD_FB_CNT_LVf,                 /* field,bit[31:16],RW,default=0x1388, */
    H10_PLLB_LLD_REF_CNT_LVf,                /* field,bit[15:0],RW,default=0x03E8, */
H10_CS_CSR126_ALLf,                      /* reg,default=0x00000002 */
    H10_PLLB_LLD_HISTORY_CLRf,               /* field,bit[22],RW,default=0x0, */
    H10_PLLB_LLD_HISTORY_STATUSf,            /* field,bit[21],RO,default=0x0, */
    H10_PLLB_LLD_FB_FREQf,                   /* field,bit[20:5],RO,default=0x0000, */
    H10_PLLB_LLD_FD_STATEf,                  /* field,bit[4:3],RO,default=0x0, */
    H10_PLLB_LLD_CMP_STATUSf,                /* field,bit[2:2],RO,default=0x0, */
    H10_PLLB_LLD_LCK_STATUSf,                /* field,bit[1:1],RO,default=0x1, */
    H10_PLLB_LLD_DONEf,                      /* field,bit[0:0],RO,default=0x0, */
H10_CS_CSR127_ALLf,                      /* reg,default=0x00000000 */
    H10_PLLB_LLD_REF_FREQf,                  /* field,bit[31:16],RO,default=0x0000, */
    H10_PLLB_LLD_DIFF_FREQf,                 /* field,bit[15:0],RO,default=0x0000, */
H10_TX_CSR0_ALLf,                        /* reg,default=0x00000008 */
    H10_TX_SLICE_IDf,                        /* field,bit[8:6],RO,default=0x0, */
    H10_TXRX_ANA_IDf,                        /* field,bit[5:0],RO,default=0x08, */
H10_TX_CSR1_ALLf,                        /* reg,default=0x00000000 */
    H10_TX_FSM_OPERAND_Lf,                   /* field,bit[31:16],RWW,default=0x0000, */
    H10_TX_FSM_OPERAND_Rf,                   /* field,bit[15:0],RWW,default=0x0000, */
H10_TX_CSR2_ALLf,                        /* reg,default=0x00000000 */
    H10_TX_FSM_SRAM_OFST_ADDRf,              /* field,bit[25:14],RW,default=0x000, */
    H10_TX_FSM_CSR_OFST_ADDRf,               /* field,bit[13:0],RO,default=0x0000, */
H10_TX_CSR3_ALLf,                        /* reg,default=0x00000000 */
    H10_TX_FSM_TIMER_EXPf,                   /* field,bit[30:27],RW,default=0x0, */
    H10_TX_FSM_TIMER_BASEf,                  /* field,bit[26:13],RW,default=0x0000, */
    H10_TX_FSM_STARTf,                       /* field,bit[12:12],RWW,default=0x0, */
    H10_TX_FSM_START_ADDRf,                  /* field,bit[11:0],RW,default=0x000, */
H10_TX_CSR4_ALLf,                        /* reg,default=0x00000000 */
    H10_TX_FSM_CALC_RESULTf,                 /* field,bit[31:0],RO,default=0x00000000, */
H10_TX_CSR5_ALLf,                        /* reg,default=0x00000000 */
    H10_TX_FSM_OPERATE_DATAf,                /* field,bit[31:0],RO,default=0x00000000, */
H10_TX_CSR6_ALLf,                        /* reg,default=0x00000000 */
    H10_TX_FSM_OPERATE_ADDRf,                /* field,bit[31:18],RO,default=0x0000, */
    H10_TX_FSM_CMD_POINTERf,                 /* field,bit[11:0],RO,default=0x000, */
H10_TX_CSR7_ALLf,                        /* reg,default=0x00000000 */
    H10_TX_FSM_OPERATE_MASKf,                /* field,bit[31:22],RO,default=0x000, */
    H10_TX_FSM_OPERAND_SELf,                 /* field,bit[21:21],RO,default=0x0, */
    H10_TX_FSM_OPERATORf,                    /* field,bit[20:17],RO,default=0x0, */
    H10_TX_FSM_DONEf,                        /* field,bit[16:16],RO,default=0x0, */
    H10_TX_FSM_CMDf,                         /* field,bit[15:8],RO,default=0x00, */
    H10_TX_FSM_STATUSf,                      /* field,bit[5:4],RO,default=0x0, */
    H10_TX_FSM_POINTER_ERRORf,               /* field,bit[3:3],RC,default=0x0, */
    H10_TX_FSM_CMD_ERRORf,                   /* field,bit[2:2],RC,default=0x0, */
    H10_TX_FSM_APB_SLVERRf,                  /* field,bit[0:0],RC,default=0x0, */
H10_TX_CSR8_ALLf,                        /* reg,default=0x04000000 */
    H10_TX_FSM_HOLD_ENf,                     /* field,bit[26:26],RWW,default=0x1, */
    H10_TX_FSM_STEP_DEBUGf,                  /* field,bit[25:25],RW,default=0x0, */
    H10_TX_FSM_CLRf,                         /* field,bit[24:24],RW,default=0x0, */
    H10_TX_FSM_STACK_ADDR1f,                 /* field,bit[23:12],RO,default=0x000, */
    H10_TX_FSM_STACK_ADDR0f,                 /* field,bit[11:0],RO ,default=0x000, */
H10_TX_CSR9_ALLf,                        /* reg,default=0x00000000 */
    H10_TX_FSM_STACK_ADDR3f,                 /* field,bit[23:12],RO,default=0x000, */
    H10_TX_FSM_STACK_ADDR2f,                 /* field,bit[11:0],RO ,default=0x000, */
H10_TX_CSR10_ALLf,                       /* reg,default=0x00000000 */
    H10_TX_FSM_VARIABLE_Af,                  /* field,bit[31:0],RW,default=0x00000000, */
H10_TX_CSR11_ALLf,                       /* reg,default=0x00000000 */
    H10_TX_FSM_VARIABLE_Bf,                  /* field,bit[31:0],RW,default=0x00000000, */
H10_TX_CSR12_ALLf,                       /* reg,default=0x00000000 */
    H10_TX_FSM_TOP_FSM_REQf,                 /* field,bit[12:12],RW,default=0x0, */
    H10_TX_FSM_TOP_FSM_ADDRf,                /* field,bit[11:0],RW,default=0x000, */
H10_TX_CSR13_ALLf,                       /* reg,default=0x00000000 */
H10_TX_CSR14_ALLf,                       /* reg,default=0x00DA4D3C */
    H10_RXREG_CLK_VREF_SELf,                 /* field,bit[24:20],RW,default=0x0D, */
    H10_TXREG_DRV_CTRLf,                     /* field,bit[19:18],RW,default=0x2, */
    H10_TXREG_DRV_VREF_SELf,                 /* field,bit[17:13],RW,default=0x12, */
    H10_TXREG_CLK_VREF_SELf,                 /* field,bit[12:8],RW,default=0x0D, */
    H10_TXDRV_UPB_CALf,                      /* field,bit[7:4],RW,default=0x3, */
    H10_TXDRV_DN_CALf,                       /* field,bit[3:0],RW,default=0xC, */
H10_TX_CSR15_ALLf,                       /* reg,default=0x00000000 */
    H10_TXDRV_DETRX_PWRDNBf,                 /* field,bit[24:24],RWW,default=0x0, */
    H10_TXDP_LPBK_PATH_PWRDNBf,              /* field,bit[23:23],RW,default=0x0, */
    H10_TXDP_LPBK_LOCAL_PWRDNBf,             /* field,bit[22:22],RW,default=0x0, */
    H10_TXCP_CTB_LOCAL_PWRDNBf,              /* field,bit[21:21],RWW,default=0x0, */
    H10_TXCP_CTBCLKDIST_PWRDNBf,             /* field,bit[20:20],RW,default=0x0, */
    H10_TXCP_JITTERGEN_PWRDNBf,              /* field,bit[19:19],RW,default=0x0, */
    H10_TXREG_HTOL_PWRDNBf,                  /* field,bit[18:18],RW,default=0x0, */
    H10_TXDRV_VN_SLEW_PWRDNBf,               /* field,bit[17:17],RW,default=0x0, */
    H10_TXDRV_VP_SLEW_PWRDNBf,               /* field,bit[16:16],RW,default=0x0, */
    H10_TXDRV_POST_TAP_PWRDNBf,              /* field,bit[15:15],RWW,default=0x0, */
    H10_TXDRV_POST_EXTRA_TAP_PWRDNBf,        /* field,bit[14:14],RWW,default=0x0, */
    H10_TXDRV_PRE_TAP_PWRDNBf,               /* field,bit[13:13],RWW,default=0x0, */
    H10_TXDRV_PWRDNBf,                       /* field,bit[12:12],RW,default=0x0, */
    H10_TXCP_CLKTREE_PWRDNBf,                /* field,bit[11:11],RW,default=0x0, */
    H10_TXCP_DSCLK_PWRDNBf,                  /* field,bit[10:10],RW,default=0x0, */
    H10_TXCP_HSCLK1RCV_PWRDNBf,              /* field,bit[9:9],RW,default=0x0, */
    H10_TXCP_HSCLK0RCV_PWRDNBf,              /* field,bit[8:8],RW,default=0x0, */
    H10_TXREG_CLK_LOAD_PWRDNBf,              /* field,bit[7:7],RW,default=0x0, */
    H10_TXREG_DRV_LOAD_PWRDNBf,              /* field,bit[6:6],RW,default=0x0, */
    H10_TXREG_DRV_PWRDNBf,                   /* field,bit[5:5],RW,default=0x0, */
    H10_TXREG_CLK_PWRDNBf,                   /* field,bit[4:4],RW,default=0x0, */
    H10_TXREG_DRV_REF_PWRDNBf,               /* field,bit[3:3],RW,default=0x0, */
    H10_TXREG_CLK_REF_PWRDNBf,               /* field,bit[2:2],RW,default=0x0, */
    H10_RXREG_CLK_REF_PWRDNBf,               /* field,bit[1:1],RW,default=0x0, */
    H10_TXBIAS_PWRDNBf,                      /* field,bit[0:0],RW,default=0x0, */
H10_TX_CSR16_ALLf,                       /* reg,default=0x00000007 */
    H10_TXDRV_SLEW_ICCPf,                    /* field,bit[16:15],RW,default=0x0, */
    H10_TXDRV_SLEW_ICCNf,                    /* field,bit[14:13],RW,default=0x0, */
    H10_TXDRV_VN_SLEWf,                      /* field,bit[12:10],RW,default=0x0, */
    H10_TXDRV_VP_SLEWf,                      /* field,bit[9:7],RW,default=0x0, */
    H10_TXDRV_IDLE_CTRLf,                    /* field,bit[6:1],RW,default=0x03, */
    H10_TXDRV_SUPPLY_SELf,                   /* field,bit[0:0],RW,default=0x1, */
H10_TX_CSR17_ALLf,                       /* reg,default=0x00000018 */
    H10_TX_LANE_WIDTH_PINf,                  /* field,bit[8:7],RO,default=0x0, */
    H10_TX_LANE_WIDTHf,                      /* field,bit[6:4],RW,default=0x1, */
    H10_TXCP_DIV_SELf,                       /* field,bit[3:1],RW,default=0x4, */
    H10_TXCP_CLK_SELf,                       /* field,bit[0:0],RW,default=0x0, */
H10_TX_CSR18_ALLf,                       /* reg,default=0x00780000 */
    H10_TXCP_MODEf,                          /* field,bit[26:25],RWW,default=0x0, */
    H10_TXDRV_POST_SELf,                     /* field,bit[24:19],RWW,default=0x0F, */
    H10_TXDRV_PRE_SELf,                      /* field,bit[18:13],RWW,default=0x00, */
    H10_TXDP_LPBK_SELf,                      /* field,bit[12:12],RW,default=0x0, */
    H10_TXCP_WORDCLK_SELf,                   /* field,bit[11:11],RW,default=0x0, */
    H10_RXCP_CTB_LOCALSELf,                  /* field,bit[10:10],RW,default=0x0, */
    H10_TXCP_CTB_LOCALSELf,                  /* field,bit[9:9],RW,default=0x0, */
    H10_TXCP_CKTREE_AC_BYPASSf,              /* field,bit[8:8],RW,default=0x0, */
    H10_TXCP_RCV_AC_BYPASSf,                 /* field,bit[7:7],RW,default=0x0, */
    H10_TXDRV_HIZ_CTRLf,                     /* field,bit[6:6],RW,default=0x0, */
    H10_TXDRV_IDLE_LOWPOWER_SELf,            /* field,bit[5:5],RW,default=0x0, */
    H10_TXDRV_POST_TAP_POLARITY_SELf,        /* field,bit[4:4],RW,default=0x0, */
    H10_TXDRV_PRE_TAP_POLARITY_SELf,         /* field,bit[3:3],RW,default=0x0, */
    H10_TXDRV_CBOOSTf,                       /* field,bit[2:0],RW,default=0x0, */
H10_TX_CSR19_ALLf,                       /* reg,default=0x00000001 */
    H10_TXDRV_ENf,                           /* field,bit[31:8],RWW,default=0x000000, */
    H10_TXDRV_POST_EXTRA_SELf,               /* field,bit[7:2],RWW,default=0x00, */
    H10_TXDRV_DETRX_LEVELf,                  /* field,bit[1:0],RW,default=0x1, */
H10_TX_CSR20_ALLf,                       /* reg,default=0x7FFFFFB0 */
    H10_TXDRV_OCf,                           /* field,bit[30:7],RWW,default=0xFFFFFF, */
    H10_TXDRV_IDLE_DLYf,                     /* field,bit[6:4],RW,default=0x3, */
    H10_TXDRV_DETRX_MODEf,                   /* field,bit[3:1],RWW,default=0x0, */
    H10_TXDRV_DETRX_RESULT_SELf,             /* field,bit[0:0],RW,default=0x0, */
H10_TX_CSR21_ALLf,                       /* reg,default=0x00000035 */
    H10_TXDRV_SCf,                           /* field,bit[29:6],RWW,default=0x000000, */
    H10_TXREG_CLK_BLEEDBf,                   /* field,bit[5:5],RW,default=0x1, */
    H10_TXREG_CLK_CTRLf,                     /* field,bit[4:3],RW,default=0x2, */
    H10_TXREG_CLK_BIASf,                     /* field,bit[2:1],RW,default=0x2, */
    H10_TXREG_DRV_BLEEDBf,                   /* field,bit[0:0],RW,default=0x1, */
H10_TX_CSR22_ALLf,                       /* reg,default=0x00048000 */
    H10_TXREG_DRV_BIASf,                     /* field,bit[18:17],RW,default=0x2, */
    H10_TXREG_VREF_ICV_SELBf,                /* field,bit[16:16],RW,default=0x0, */
    H10_TXBIAS_TESTMODEBf,                   /* field,bit[15:15],RW,default=0x1, */
    H10_TXATB_REG_CLKf,                      /* field,bit[14:12],RW,default=0x0, */
    H10_TXATB_REG_DRVf,                      /* field,bit[11:9],RW,default=0x0, */
    H10_TXATB_DRVf,                          /* field,bit[8:6],RW,default=0x0, */
    H10_TXATB_TOPf,                          /* field,bit[5:3],RW,default=0x0, */
    H10_TXATB_BIASf,                         /* field,bit[2:0],RW,default=0x0, */
H10_TX_CSR23_ALLf,                       /* reg,default=0x00000000 */
    H10_TX_SPAREf,                           /* field,bit[15:8],RW,default=0x00, */
    H10_TXCS_SPAREf,                         /* field,bit[7:0],RW,default=0x00, */
H10_TX_CSR24_ALLf,                       /* reg,default=0x000008FF */
    H10_TX_LANE_STATUSf,                     /* field,bit[15:15],RW,default=0x0, */
    H10_TX_MCLK_ENf,                         /* field,bit[14:14],RW,default=0x0, */
    H10_TX_WCLK_GATEf,                       /* field,bit[13:13],RW,default=0x0, */
    H10_TX_WCLK_ENf,                         /* field,bit[12:12],RW,default=0x0, */
    H10_TX_FFE_CLK_ENf,                      /* field,bit[11:11],RW,default=0x1, */
    H10_TX_PRBS_CLK_ENf,                     /* field,bit[10:10],RW,default=0x0, */
    H10_TX_JTTR_CLK_ENf,                     /* field,bit[9:9],RW,default=0x0, */
    H10_TX_FSM_CLK_ENf,                      /* field,bit[8:8],RW,default=0x0, */
    H10_TX_PA_GRBX_SOFT_RSTNf,               /* field,bit[7:7],RW,default=0x1, */
    H10_TX_FFE_SOFT_RSTNf,                   /* field,bit[6:6],RW,default=0x1, */
    H10_TX_DTCT_SOFT_RSTNf,                  /* field,bit[5:5],RW,default=0x1, */
    H10_TX_BCN_LFPS_SOFT_RSTNf,              /* field,bit[4:4],RW,default=0x1, */
    H10_TX_PRBS_SOFT_RSTNf,                  /* field,bit[3:3],RW,default=0x1, */
    H10_TX_JTTR_SOFT_RSTNf,                  /* field,bit[2:2],RW,default=0x1, */
    H10_TX_FSM_SOFT_RSTNf,                   /* field,bit[1:1],RW,default=0x1, */
    H10_TX_SOFT_RSTNf,                       /* field,bit[0:0],RW,default=0x1, */
H10_TX_CSR25_ALLf,                       /* reg,default=0x000201E0 */
    H10_TXCP_CLKSLIP_SELf,                   /* field,bit[20],RW,default=0x0, */
    H10_TXCP_CLKSLIPf,                       /* field,bit[19],RW,default=0x0, */
    H10_TX_IDLE_NEGEDGE_DLYf,                /* field,bit[18:17],RW,default=0x1, */
    H10_TX_PA_SYNC_MODEf,                    /* field,bit[16:16],RW,default=0x0, */
    H10_TX_PA_SYNC_STARTf,                   /* field,bit[15:15],RWW,default=0x0, */
    H10_TX_PA_WAIT_TIMEf,                    /* field,bit[14:13],RW,default=0x0, */
    H10_TX_PA_CHECK_LENf,                    /* field,bit[12:11],RW,default=0x0, */
    H10_TX_PA_ADJ_TIMESf,                    /* field,bit[10:6],RW,default=0x07, */
    H10_TX_IDLE_POSEDGE_DLYf,                /* field,bit[5:4],RW,default=0x2, */
    H10_TX_POLARITY_ENf,                     /* field,bit[3:3],RW,default=0x0, */
    H10_TX_BIT_ORDER_ENf,                    /* field,bit[2:2],RW,default=0x0, */
    H10_TX_TX2RX_PARLPBK_ENf,                /* field,bit[1:1],RW,default=0x0, */
    H10_TX_RX2TX_PARLPBK_ENf,                /* field,bit[0:0],RW,default=0x0, */
H10_TX_CSR26_ALLf,                       /* reg,default=0x00000000 */
    H10_TX_PRBS_ENf,                         /* field,bit[12:12],RW,default=0x0, */
    H10_TX_PRBS_ERR_INJ_ENf,                 /* field,bit[11:11],RW,default=0x0, */
    H10_TX_PRBS_ERR_INJ_ONCEf,               /* field,bit[10:10],RW,default=0x0, */
    H10_TX_PRBS_ERR_INJ_POSITIONf,           /* field,bit[9:5],RW,default=0x00, */
    H10_TX_PRBS_PATT_SELf,                   /* field,bit[4:0],RW,default=0x00, */
H10_TX_CSR27_ALLf,                       /* reg,default=0x00000000 */
    H10_TX_PRBS_CUST_PATT_Lf,                /* field,bit[31:0],RW,default=0x00000000, */
H10_TX_CSR28_ALLf,                       /* reg,default=0x00000000 */
    H10_TX_PRBS_CUST_PATT_Mf,                /* field,bit[31:0],RW,default=0x00000000, */
H10_TX_CSR29_ALLf,                       /* reg,default=0x00000000 */
    H10_TX_PRBS_CUST_PATT_Hf,                /* field,bit[15:0],RW,default=0x0000, */
H10_TX_CSR30_ALLf,                       /* reg,default=0x00004000 */
    H10_TX_LFPS_CTRL_MODEf,                  /* field,bit[24],RW,default=0x0, */
    H10_TX_BCN_LFPS_LENf,                    /* field,bit[23:13],RW,default=0x002, */
    H10_TX_BCN_LFPS_DATAf,                   /* field,bit[12:12],RW,default=0x0, */
    H10_TX_BCN_LFPS_DATA_ENf,                /* field,bit[11:11],RW,default=0x0, */
    H10_TX_SHT_LENf,                         /* field,bit[10:0],RW,default=0x000, */
H10_TX_CSR31_ALLf,                       /* reg,default=0x000060C0 */
    H10_TX_LOCALFSf,                         /* field,bit[15:10],RW,default=0x18, */
    H10_TX_LOCALLFf,                         /* field,bit[9:4],RW,default=0x0C, */
    H10_TX_FFE_ERR0f,                        /* field,bit[2:2],RO,default=0x0, */
    H10_TX_FFE_ERR1f,                        /* field,bit[1:1],RO,default=0x0, */
    H10_TX_FFE_ERR2f,                        /* field,bit[0:0],RO,default=0x0, */
H10_TX_CSR32_ALLf,                       /* reg,default=0x03E80064 */
    H10_TX_DTCT_T1f,                         /* field,bit[28:16],RW,default=0x03E8, */
    H10_TX_DTCT_T2f,                         /* field,bit[10:0],RW,default=0x064, */
H10_TX_CSR33_ALLf,                       /* reg,default=0x03E803E8 */
    H10_TX_DETECTRX_READYf,                  /* field,bit[29:29],RO,default=0x0, */
    H10_TX_DETECTRX_RESULTf,                 /* field,bit[28:28],RO,default=0x0, */
    H10_TX_DTCT_T3f,                         /* field,bit[26:16],RW,default=0x3E8, */
    H10_TX_DTCT_T4f,                         /* field,bit[12:0],RW,default=0x03E8, */
H10_TX_CSR34_ALLf,                       /* reg,default=0x00000000 */
    H10_TX_SOFT_INTf,                        /* field,bit[14:14],RW,default=0x0, */
    H10_TX_JITTER_ENf,                       /* field,bit[13:13],RW,default=0x0, */
    H10_TX_JITTER_DELAYLINE_CTRLf,           /* field,bit[12:7],RW,default=0x00, */
    H10_TX_JITTER_AMP_SELf,                  /* field,bit[6:3],RW,default=0x0, */
    H10_TX_JITTER_FREQ_SELf,                 /* field,bit[2:0],RW,default=0x0, */
H10_TX_CSR35_ALLf,                       /* reg,default=0x00000000 */
    H10_ITFMG_TX_MARGIN_PIN_ENf,             /* field,bit[11:11],RW,default=0x0, */
    H10_ITFMG_TX_DEEMPH_PIN_ENf,             /* field,bit[10:10],RW,default=0x0, */
    H10_ITFMG_TX_DETECTRX_PIN_ENf,           /* field,bit[9:9],RW,default=0x0, */
    H10_ITFMG_TX_ELECIDLE_PIN_ENf,           /* field,bit[8:8],RW,default=0x0, */
    H10_ITFMG_TX_LFPS_EN_PIN_ENf,            /* field,bit[7:7],RW,default=0x0, */
    H10_ITFMG_TX_MARGIN_FSM_REQ_ENf,         /* field,bit[6:6],RW,default=0x0, */
    H10_ITFMG_TX_DEEMPH_FSM_REQ_ENf,         /* field,bit[5:5],RW,default=0x0, */
    H10_ITFMG_TX_DETECTRX_FSM_REQ_ENf,       /* field,bit[4:4],RW,default=0x0, */
    H10_ITFMG_TX_ELECIDLE_FSM_REQ_ENf,       /* field,bit[3:3],RW,default=0x0, */
    H10_ITFMG_TX_LFPS_EN_FSM_REQ_ENf,        /* field,bit[2:2],RW,default=0x0, */
    H10_ITFMG_TX_RATE_FSM_REQ_ENf,           /* field,bit[1:1],RW,default=0x0, */
    H10_ITFMG_TX_POWERDOWN_FSM_REQ_ENf,      /* field,bit[0:0],RW,default=0x0, */
H10_TX_CSR36_ALLf,                       /* reg,default=0x0F004500 */
    H10_TX_ALL_SLICE_PLLA_REQf,              /* field,bit[27:27],RO,default=0x1, */
    H10_TX_ALL_SLICE_PLLB_REQf,              /* field,bit[26:26],RO,default=0x1, */
    H10_TX_PLLB_REQf,                        /* field,bit[25:25],RW,default=0x1, */
    H10_TX_PLLA_REQf,                        /* field,bit[24:24],RW,default=0x1, */
    H10_ITFMG_TX_LFPS_ENf,                   /* field,bit[23:23],RW,default=0x0, */
    H10_ITFMG_TX_ELECIDLEf,                  /* field,bit[22:22],RW,default=0x0, */
    H10_ITFMG_TX_DETECTRXf,                  /* field,bit[21:21],RW,default=0x0, */
    H10_ITFMG_TX_MARGINf,                    /* field,bit[20:18],RW,default=0x0, */
    H10_ITFMG_TX_DEEMPHf,                    /* field,bit[17:0],RW,default=0x04500, */
H10_TX_CSR37_ALLf,                       /* reg,default=0x10004500 */
    H10_ITFMG_TX_POWERDOWN_STATUSf,          /* field,bit[30:27],RO,default=0x2, */
    H10_ITFMG_TX_RATE_STATUSf,               /* field,bit[26:24],RO,default=0x0, */
    H10_ITFMG_TX_LFPS_EN_STATUSf,            /* field,bit[23:23],RO,default=0x0, */
    H10_ITFMG_TX_ELECIDLE_STATUSf,           /* field,bit[22:22],RO,default=0x0, */
    H10_ITFMG_TX_DETECTRX_STATUSf,           /* field,bit[21:21],RO,default=0x0, */
    H10_ITFMG_TX_MARGIN_STATUSf,             /* field,bit[20:18],RO,default=0x0, */
    H10_ITFMG_TX_DEEMPH_STATUSf,             /* field,bit[17:0],RO,default=0x04500, */
H10_TX_CSR38_ALLf,                       /* reg,default=0x10404500 */
    H10_TX_LANE_POWERDOWN_PINf,              /* field,bit[30:27],RO,default=0x2, */
    H10_ITFMG_TX_RATE_TOP_STATUSf,           /* field,bit[26:24],RO,default=0x0, */
    H10_ITFMG_TX_LFPS_EN_PIN_STATUSf,        /* field,bit[23:23],RO,default=0x0, */
    H10_ITFMG_TX_ELECIDLE_PIN_STATUSf,       /* field,bit[22:22],RO,default=0x1, */
    H10_ITFMG_TX_DETECTRX_PIN_STATUSf,       /* field,bit[21:21],RO,default=0x0, */
    H10_ITFMG_TX_MARGIN_PIN_STATUSf,         /* field,bit[20:18],RO,default=0x0, */
    H10_ITFMG_TX_DEEMPH_PIN_STATUSf,         /* field,bit[17:0],RO,default=0x04500, */
H10_TX_CSR39_ALLf,                       /* reg,default=0x00000000 */
    H10_TX_ITFMG_CURR_MASTERf,               /* field,bit[23:16],RO,default=0x00, */
    H10_TX_LANE_PHY_MODE_PINf,               /* field,bit[15:12],RO,default=0x0, */
    H10_ITFMG_TX_FSM_PWR_SW_ADDRf,           /* field,bit[11:0],RW,default=0x000, */
H10_TX_CSR40_ALLf,                       /* reg,default=0x00000000 */
    H10_ITFMG_TX_FSM_RATE_SW_ADDRf,          /* field,bit[23:12],RW,default=0x000, */
    H10_ITFMG_TX_FSM_ITFMG_ADDRf,            /* field,bit[11:0],RW,default=0x000, */
H10_TX_CSR41_ALLf,                       /* reg,default=0x00000000 */
    H10_PMA_TX_SPARE_INf,                    /* field,bit[3:2],RO,default=0x0, */
    H10_PAM_TX_SPARE_OUTf,                   /* field,bit[1:0],RW,default=0x0, */
H10_TX_CSR42_ALLf,                       /* reg,default=0x00000000 */
    H10_TX_DIG_SPARE0f,                      /* field,bit[31:0],RW,default=0x00000000, */
H10_TX_CSR43_ALLf,                       /* reg,default=0x00000000 */
    H10_TX_DIG_SPARE1f,                      /* field,bit[31:0],RW,default=0x00000000, */
H10_TX_CSR44_ALLf,                       /* reg,default=0x00000030 */
    H10_TXTX_AUX_SPAREf,                     /* field,bit[12:10],RW,default=0x0, */
    H10_TXTX_AUX_RX_VCM_ENf,                 /* field,bit[9:9],RW,default=0x0, */
    H10_TXTX_AUX_POLARITY_CTRLf,             /* field,bit[8:8],RW,default=0x0, */
    H10_TXTX_AUX_RX_HYS_SELf,                /* field,bit[7:6],RW,default=0x0, */
    H10_TXTX_AUX_TX_AMP_CTRLf,               /* field,bit[5:5],RW,default=0x1, */
    H10_TXTX_AUX_TXDP_IN_PIN_ENf,            /* field,bit[4:4],RW,default=0x1, */
    H10_TXTX_AUX_TXDP_INf,                   /* field,bit[3:3],RW,default=0x0, */
    H10_TXTX_AUX_RX_ENf,                     /* field,bit[2:2],RW,default=0x0, */
    H10_TXTX_AUX_TX_ENf,                     /* field,bit[1:1],RW,default=0x0, */
    H10_TXTX_AUX_PWRDNBf,                    /* field,bit[0:0],RW,default=0x0, */
H10_RX_CSR0_ALLf,                        /* reg,default=0x00000000 */
    H10_RX_SLICE_IDf,                        /* field,bit[2:0],RO,default=0x0, */
H10_RX_CSR1_ALLf,                        /* reg,default=0x00000000 */
    H10_RX_FSM_OPERAND_Lf,                   /* field,bit[31:16],RWW,default=0x0000, */
    H10_RX_FSM_OPERAND_Rf,                   /* field,bit[15:0],RWW,default=0x0000, */
H10_RX_CSR2_ALLf,                        /* reg,default=0x00000000 */
    H10_RX_FSM_SRAM_OFST_ADDRf,              /* field,bit[25:14],RW,default=0x000, */
    H10_RX_FSM_CSR_OFST_ADDRf,               /* field,bit[13:0],RO,default=0x0000, */
H10_RX_CSR3_ALLf,                        /* reg,default=0x00000000 */
    H10_RX_FSM_TIMER_EXPf,                   /* field,bit[30:27],RW,default=0x0, */
    H10_RX_FSM_TIMER_BASEf,                  /* field,bit[26:13],RW,default=0x0000, */
    H10_RX_FSM_STARTf,                       /* field,bit[12:12],RWW,default=0x0, */
    H10_RX_FSM_START_ADDRf,                  /* field,bit[11:0],RW,default=0x000, */
H10_RX_CSR4_ALLf,                        /* reg,default=0x00000000 */
    H10_RX_FSM_CALC_RESULTf,                 /* field,bit[31:0],RO,default=0x00000000, */
H10_RX_CSR5_ALLf,                        /* reg,default=0x00000000 */
    H10_RX_FSM_OPERATE_DATAf,                /* field,bit[31:0],RO,default=0x00000000, */
H10_RX_CSR6_ALLf,                        /* reg,default=0x00000000 */
    H10_RX_FSM_OPERATE_ADDRf,                /* field,bit[31:18],RO,default=0x0000, */
    H10_RX_FSM_CMD_POINTERf,                 /* field,bit[11:0],RO,default=0x000, */
H10_RX_CSR7_ALLf,                        /* reg,default=0x00000000 */
    H10_RX_FSM_OPERATE_MASKf,                /* field,bit[31:22],RO,default=0x000, */
    H10_RX_FSM_OPERAND_SELf,                 /* field,bit[21:21],RO,default=0x0, */
    H10_RX_FSM_OPERATORf,                    /* field,bit[20:17],RO,default=0x0, */
    H10_RX_FSM_DONEf,                        /* field,bit[16:16],RO,default=0x0, */
    H10_RX_FSM_CMDf,                         /* field,bit[15:8],RO,default=0x00, */
    H10_RX_FSM_STATUSf,                      /* field,bit[5:4],RO,default=0x0, */
    H10_RX_FSM_POINTER_ERRORf,               /* field,bit[3:3],RC,default=0x0, */
    H10_RX_FSM_CMD_ERRORf,                   /* field,bit[2:2],RC,default=0x0, */
    H10_RX_FSM_APB_SLVERRf,                  /* field,bit[0:0],RC,default=0x0, */
H10_RX_CSR8_ALLf,                        /* reg,default=0x04000000 */
    H10_RX_FSM_HOLD_ENf,                     /* field,bit[26:26],RWW,default=0x1, */
    H10_RX_FSM_STEP_DEBUGf,                  /* field,bit[25:25],RW,default=0x0, */
    H10_RX_FSM_CLRf,                         /* field,bit[24:24],RW,default=0x0, */
    H10_RX_FSM_STACK_ADDR1f,                 /* field,bit[23:12],RO,default=0x000, */
    H10_RX_FSM_STACK_ADDR0f,                 /* field,bit[11:0],RO ,default=0x000, */
H10_RX_CSR9_ALLf,                        /* reg,default=0x00000000 */
    H10_RX_FSM_STACK_ADDR3f,                 /* field,bit[23:12],RO,default=0x000, */
    H10_RX_FSM_STACK_ADDR2f,                 /* field,bit[11:0],RO ,default=0x000, */
H10_RX_CSR10_ALLf,                       /* reg,default=0x00000000 */
    H10_RX_FSM_VARIABLE_Af,                  /* field,bit[31:0],RW,default=0x00000000, */
H10_RX_CSR11_ALLf,                       /* reg,default=0x00000000 */
    H10_RX_FSM_VARIABLE_Bf,                  /* field,bit[31:0],RW,default=0x00000000, */
H10_RX_CSR12_ALLf,                       /* reg,default=0x00000000 */
    H10_RX_FSM_TOP_FSM_REQf,                 /* field,bit[12:12],RW,default=0x0, */
    H10_RX_FSM_TOP_FSM_ADDRf,                /* field,bit[11:0],RW,default=0x000, */
H10_RX_CSR13_ALLf,                       /* reg,default=0x00000000 */
H10_RX_CSR14_ALLf,                       /* reg,default=0x00000000 */
    H10_RXPI_EDGE_CML2CMOS_PWRDNBf,          /* field,bit[17],RW,default=0x0, */
    H10_RXPI_EDGE_PICORE_PWRDNBf,            /* field,bit[16],RW,default=0x0, */
    H10_RXPI_EDGE_PREDRV_PWRDNBf,            /* field,bit[15],RW,default=0x0, */
    H10_RXPI_EDGE_PI_PWRDNBf,                /* field,bit[14],RW,default=0x0, */
    H10_RXCTLE_STG3_ODD_PWRDNBf,             /* field,bit[13],RW,default=0x0, */
    H10_RXCTLE_STG3_EVEN_PWRDNBf,            /* field,bit[12],RW,default=0x0, */
    H10_RXCTLE_STG2_PWRDNBf,                 /* field,bit[11],RW,default=0x0, */
    H10_RXCTLE_STG1_PWRDNBf,                 /* field,bit[10],RW,default=0x0, */
    H10_RXCTLE_STG3_BIAS_PWRDNBf,            /* field,bit[9],RW,default=0x0, */
    H10_RXCTLE_STG2_BIAS_PWRDNBf,            /* field,bit[8],RW,default=0x0, */
    H10_RXCTLE_STG1_BIAS_PWRDNBf,            /* field,bit[7],RW,default=0x0, */
    H10_RXCTLE_PWRDNBf,                      /* field,bit[6],RW,default=0x0, */
    H10_RXCTLE_VCMREF_PWRDNBf,               /* field,bit[5],RW,default=0x0, */
    H10_RXPI_QDIV_PWRDNBf,                   /* field,bit[4],RW,default=0x0, */
    H10_RXCP_DSCLK_PWRDNBf,                  /* field,bit[3],RW,default=0x0, */
    H10_RXCP_HSCLK1RCV_PWRDNBf,              /* field,bit[2],RW,default=0x0, */
    H10_RXCP_HSCLK0RCV_PWRDNBf,              /* field,bit[1],RW,default=0x0, */
    H10_RXREG_CLK_LOAD_PWRDNBf,              /* field,bit[0],RW,default=0x0, */
H10_RX_CSR15_ALLf,                       /* reg,default=0x00000000 */
    H10_RXCTLE_OFFSET_DAC_PWRDNBf,           /* field,bit[27],RW,default=0x0, */
    H10_RXCTLE_LPBK_PWRDNBf,                 /* field,bit[26],RW,default=0x0, */
    H10_RXDP_LPBK_PATH_PWRDNBf,              /* field,bit[25],RW,default=0x0, */
    H10_RXCP_WDIV66B_PWRDNBf,                /* field,bit[24],RW,default=0x0, */
    H10_RXLOSDET_PWRDNBf,                    /* field,bit[23],RW,default=0x0, */
    H10_RXLFPSDET_PWRDNBf,                   /* field,bit[22],RW,default=0x0, */
    H10_RXJTAG_PWRDNBf,                      /* field,bit[21],RW,default=0x0, */
    H10_RXDP_MON_SLICERIB_PWRDNBf,           /* field,bit[20],RW,default=0x0, */
    H10_RXDP_MON_SLICERI_PWRDNBf,            /* field,bit[19],RW,default=0x0, */
    H10_RXDP_MON_DEMUX_PWRDNBf,              /* field,bit[18],RW,default=0x0, */
    H10_RXPI_MON_CML2CMOS_PWRDNBf,           /* field,bit[17],RW,default=0x0, */
    H10_RXPI_MON_PICORE_PWRDNBf,             /* field,bit[16],RW,default=0x0, */
    H10_RXPI_MON_PREDRV_PWRDNBf,             /* field,bit[15],RW,default=0x0, */
    H10_RXPI_MON_PI_PWRDNBf,                 /* field,bit[14],RW,default=0x0, */
    H10_RXPI_QDIV_MON_PWRDNBf,               /* field,bit[13],RW,default=0x0, */
    H10_RXDP_EDGE_DEMUX_PWRDNBf,             /* field,bit[12],RW,default=0x0, */
    H10_RXDP_EDGE_SLICERIB_PWRDNBf,          /* field,bit[11],RW,default=0x0, */
    H10_RXDP_EDGE_SLICERI_PWRDNBf,           /* field,bit[10],RW,default=0x0, */
    H10_RXDP_CENTER_DEMUX_PWRDNBf,           /* field,bit[9],RW,default=0x0, */
    H10_RXDP_CENTER_SLICERIB_PWRDNBf,        /* field,bit[8],RW,default=0x0, */
    H10_RXDP_CENTER_SLICERI_PWRDNBf,         /* field,bit[7],RW,default=0x0, */
    H10_RXCP_WDIV_PWRDNBf,                   /* field,bit[6],RW,default=0x0, */
    H10_RXPI_CENTER_CML2CMOS_PWRDNBf,        /* field,bit[5],RW,default=0x0, */
    H10_RXPI_CENTER_PICORE_PWRDNBf,          /* field,bit[4],RW,default=0x0, */
    H10_RXPI_CENTER_PREDRV_PWRDNBf,          /* field,bit[3],RW,default=0x0, */
    H10_RXPI_CENTER_PI_PWRDNBf,              /* field,bit[2],RW,default=0x0, */
    H10_RXFE_VCMREF_PWRDNBf,                 /* field,bit[1],RW,default=0x0, */
    H10_RXREG_CLK_PWRDNBf,                   /* field,bit[0],RW,default=0x0, */
H10_RX_CSR16_ALLf,                       /* reg,default=0x003DF450 */
    H10_RXCP_CLK_SELf,                       /* field,bit[23:23],RW,default=0x0, */
    H10_RXPI_CML2CMOS_RES_CTRLf,             /* field,bit[22:21],RW,default=0x1, */
    H10_RXPI_CORE_INL_ADJUST_ENBf,           /* field,bit[20:16],RW,default=0x1D, */
    H10_RXPI_CORE_SR_CTRLf,                  /* field,bit[15:12],RW,default=0xF, */
    H10_RXPI_TAP_WEIGHT_CTRLf,               /* field,bit[11:10],RW,default=0x1, */
    H10_RXPI_PREDRV_CAP_SELf,                /* field,bit[9:8],RW,default=0x0, */
    H10_RXPI_PREDRVf,                        /* field,bit[7:3],RW,default=0x0A, */
    H10_RXCP_DIV_SELf,                       /* field,bit[2:0],RW,default=0x0, */
H10_RX_CSR17_ALLf,                       /* reg,default=0x00000000 */
    H10_RXCS_SPAREf,                         /* field,bit[14:11],RW,default=0x0, */
    H10_RX_SPAREf,                           /* field,bit[10:7],RW,default=0x0, */
    H10_RXCP_CTB_PI_CLK_PM_SELf,             /* field,bit[4:4],RW,default=0x0, */
    H10_RXCP_CTB_PI_CLK_SELf,                /* field,bit[3:2],RW,default=0x0, */
    H10_RXCP_CTBSRC_SELf,                    /* field,bit[1:0],RW,default=0x0, */
H10_RX_CSR18_ALLf,                       /* reg,default=0x081020E1 */
    H10_RXCTLE_OFFSET_DACMf,                 /* field,bit[27:21],RW,default=0x40, */
    H10_RXCTLE_OFFSET_DACPf,                 /* field,bit[20:14],RW,default=0x40, */
    H10_RXTERM_CALf,                         /* field,bit[13:10],RW,default=0x8, */
    H10_RXLOSDET_THRf,                       /* field,bit[9:5],RW,default=0x07, */
    H10_RXLOSDET_CALCODEf,                   /* field,bit[4:0],RW,default=0x01, */
H10_RX_CSR19_ALLf,                       /* reg,default=0x0C1000F3 */
    H10_RXCTLE_LATCH_OFFSETCAL_ENBf,         /* field,bit[27:27],RW,default=0x1, */
    H10_RXCTLE_LATCH_OFFSETMEAS_ENBf,        /* field,bit[26:26],RW,default=0x1, */
    H10_RXCTLE_BYPASSf,                      /* field,bit[25:25],RW,default=0x0, */
    H10_RXCTLE_AUX_GAIN_CTLRf,               /* field,bit[24:23],RW,default=0x0, */
    H10_RXCTLE_AUX_LOW_CURRENT_SELf,         /* field,bit[22:22],RW,default=0x0, */
    H10_RXCTLE_VCMREF_SELf,                  /* field,bit[21:20],RW,default=0x1, */
    H10_RXCTLE_GAIN_CTLRf,                   /* field,bit[19:16],RW,default=0x0, */
    H10_RXCTLE_BOOST_CTLCf,                  /* field,bit[15:12],RW,default=0x0, */
    H10_RXCTLE_BOOST_CTLRf,                  /* field,bit[11:8],RW,default=0x0, */
    H10_RXLOSDET_CONFIGf,                    /* field,bit[7:4],RW,default=0xF, */
    H10_RXLOSDET_HYSf,                       /* field,bit[3:2],RW,default=0x0, */
    H10_RXLOSDET_CALDAC_ENBf,                /* field,bit[1:1],RW,default=0x1, */
    H10_RXLOSDET_CAL_ENBf,                   /* field,bit[0:0],RW,default=0x1, */
H10_RX_CSR20_ALLf,                       /* reg,default=0x0002A096 */
    H10_RXCP_CTB_WORDCLK_66B_SELf,           /* field,bit[26:26],RW,default=0x0, */
    H10_RXDP_DFETAP1_FORCE_MODEf,            /* field,bit[25:25],RWW,default=0x0, */
    H10_RXDP_DFETAP1_D1_SELf,                /* field,bit[24:24],RWW,default=0x0, */
    H10_RXFE_HPF_MUTEf,                      /* field,bit[23:23],RW,default=0x0, */
    H10_RXFE_HPF_CTLCf,                      /* field,bit[22:21],RW,default=0x0, */
    H10_RXFE_HPF_CTLRf,                      /* field,bit[20:19],RW,default=0x0, */
    H10_RXFE_VCMREFM_SELf,                   /* field,bit[18:17],RW,default=0x1, */
    H10_RXFE_VCMREFP_SELf,                   /* field,bit[16:15],RW,default=0x1, */
    H10_RXLFPSDET_THRf,                      /* field,bit[13:12],RW,default=0x2, */
    H10_RXTERM_EXTENSIONf,                   /* field,bit[10:9],RW,default=0x0, */
    H10_RXPI_CML2CMOS_AC_BYPASSf,            /* field,bit[8:8],RW,default=0x0, */
    H10_RXPI_PREDRV_LOWPWR_ENBf,             /* field,bit[7:7],RW,default=0x1, */
    H10_RXCP_CLK_AC_BYPASSf,                 /* field,bit[6:6],RW,default=0x0, */
    H10_RXREG_CLK_BIASf,                     /* field,bit[4:3],RW,default=0x2, */
    H10_RXREG_CLK_BLEEDBf,                   /* field,bit[2:2],RW,default=0x1, */
    H10_RXREG_CLK_CTRLf,                     /* field,bit[1:0],RW,default=0x2, */
H10_RX_CSR21_ALLf,                       /* reg,default=0x00000000 */
    H10_RXATB_LOSDETf,                       /* field,bit[22:22],RW,default=0x0, */
    H10_RXATB_CTLE_DOUTf,                    /* field,bit[21:19],RW,default=0x0, */
    H10_RXATB_RXFEf,                         /* field,bit[18:16],RW,default=0x0, */
    H10_RXATB_EDGE_HVCC_INTf,                /* field,bit[15:13],RW,default=0x0, */
    H10_RXATB_CENTER_HVCC_INTf,              /* field,bit[12:10],RW,default=0x0, */
    H10_RXATB_TOP_HVCC_INTf,                 /* field,bit[9:6],RW,default=0x0, */
    H10_RXATB_REG_CLKf,                      /* field,bit[5:3],RW,default=0x0, */
    H10_RXATB_TOPf,                          /* field,bit[2:0],RW,default=0x0, */
H10_RX_CSR22_ALLf,                       /* reg,default=0x81020400 */
    H10_RXDP_CENTER_LATCHI_OFFSETM_D0f,      /* field,bit[31:25],RO,default=0x40, */
    H10_RXDP_CENTER_LATCHI_OFFSETM_D1f,      /* field,bit[24:18],RO,default=0x40, */
    H10_RXDP_CENTER_LATCHI_OFFSETP_D0f,      /* field,bit[17:11],RO,default=0x40, */
    H10_RXDP_CENTER_LATCHI_OFFSETP_D1f,      /* field,bit[10:4],RO,default=0x40, */
H10_RX_CSR23_ALLf,                       /* reg,default=0x81020400 */
    H10_RXDP_CENTER_LATCHIB_OFFSETM_D0f,     /* field,bit[31:25],RO,default=0x40, */
    H10_RXDP_CENTER_LATCHIB_OFFSETM_D1f,     /* field,bit[24:18],RO,default=0x40, */
    H10_RXDP_CENTER_LATCHIB_OFFSETP_D0f,     /* field,bit[17:11],RO,default=0x40, */
    H10_RXDP_CENTER_LATCHIB_OFFSETP_D1f,     /* field,bit[10:4],RO,default=0x40, */
H10_RX_CSR24_ALLf,                       /* reg,default=0x81020400 */
    H10_RXDP_EDGE_LATCHI_OFFSETMf,           /* field,bit[31:25],RO,default=0x40, */
    H10_RXDP_EDGE_LATCHI_OFFSETPf,           /* field,bit[24:18],RO,default=0x40, */
    H10_RXDP_EDGE_LATCHIB_OFFSETMf,          /* field,bit[17:11],RO,default=0x40, */
    H10_RXDP_EDGE_LATCHIB_OFFSETPf,          /* field,bit[10:4],RO,default=0x40, */
H10_RX_CSR25_ALLf,                       /* reg,default=0x81020408 */
    H10_RXDP_MON_LATCHI_OFFSETMf,            /* field,bit[31:25],RO,default=0x40, */
    H10_RXDP_MON_LATCHI_OFFSETPf,            /* field,bit[24:18],RO,default=0x40, */
    H10_RXDP_MON_LATCHIB_OFFSETMf,           /* field,bit[17:11],RO,default=0x40, */
    H10_RXDP_MON_LATCHIB_OFFSETPf,           /* field,bit[10:4],RO,default=0x40, */
    H10_RX_A2D_TIELOf,                       /* field,bit[3:3],RW,default=0x1, */
    H10_RXJTAG_OUT_Pf,                       /* field,bit[2:2],RO,default=0x0, */
    H10_RXJTAG_OUT_Mf,                       /* field,bit[1:1],RO,default=0x0, */
H10_RX_CSR26_ALLf,                       /* reg,default=0x00000052 */
    H10_RXJTAG_ACMODE_ENBf,                  /* field,bit[6:6],RW,default=0x1, */
    H10_RXJTAG_SELf,                         /* field,bit[5:5],RW,default=0x0, */
    H10_RXJTAG_THRf,                         /* field,bit[4:3],RW,default=0x2, */
    H10_RXJTAG_INITCLKf,                     /* field,bit[2:2],RW,default=0x0, */
    H10_RXJTAG_INITPf,                       /* field,bit[1:1],RW,default=0x1, */
    H10_RXJTAG_INITMf,                       /* field,bit[0:0],RW,default=0x0, */
H10_RX_CSR27_ALLf,                       /* reg,default=0x0000BD2C */
    H10_RX_LOS_EIOS_ENDf,                    /* field,bit[19:19],RW,default=0x0, */
    H10_RX_LFLOS_HISTORYf,                   /* field,bit[18:18],RO,default=0x0, */
    H10_RX_RX2TX_PARLPBK_ENf,                /* field,bit[17:17],RW,default=0x0, */
    H10_RX_TX2RX_PARLPBK_ENf,                /* field,bit[16:16],RW,default=0x0, */
    H10_RX_LOS_SOFT_RSTNf,                   /* field,bit[15:15],RW,default=0x1, */
    H10_RX_LOS_CLK_ENf,                      /* field,bit[14:14],RW,default=0x0, */
    H10_RX_EYEMON_SOFT_RSTNf,                /* field,bit[13:13],RW,default=0x1, */
    H10_RX_PRBS_SOFT_RSTNf,                  /* field,bit[12:12],RW,default=0x1, */
    H10_RX_CALIB_SOFT_RSTNf,                 /* field,bit[11:11],RW,default=0x1, */
    H10_RX_FSM_SOFT_RSTNf,                   /* field,bit[10:10],RW,default=0x1, */
    H10_RX_FSM_CLK_ENf,                      /* field,bit[9:9],RW,default=0x0, */
    H10_RX_CDR_CLK_ENf,                      /* field,bit[8:8],RW,default=0x1, */
    H10_RX_PRBS_CLK_ENf,                     /* field,bit[6:6],RW,default=0x0, */
    H10_RX_OCLK_ENf,                         /* field,bit[5:5],RW,default=0x1, */
    H10_RX_CALIB_CLK_ENf,                    /* field,bit[4:4],RW,default=0x0, */
    H10_RX_SOFT_RSTNf,                       /* field,bit[3:3],RW,default=0x1, */
    H10_RX_CDR_SOFT_RSTNf,                   /* field,bit[2:2],RW,default=0x1, */
    H10_RX_WCLK_GATEf,                       /* field,bit[1:1],RW,default=0x0, */
    H10_RX_WCLK_ENf,                         /* field,bit[0:0],RW,default=0x0, */
H10_RX_CSR28_ALLf,                       /* reg,default=0x20020200 */
    H10_RX_LANE_WIDTHf,                      /* field,bit[31:29],RW,default=0x1, */
    H10_RX_CDR_CEPHS_OFFSETf,                /* field,bit[28:23],RW,default=0x00, */
    H10_RX_DATA_RATE_MODEf,                  /* field,bit[22:22],RW,default=0x0, */
    H10_RX_CDR_FINTG_RESET_TIMERf,           /* field,bit[21:18],RW,default=0x0, */
    H10_RX_CDR_STUCK_PERIODICf,              /* field,bit[17:13],RW,default=0x10, */
    H10_RX_CDR_COARSE_TIMERf,                /* field,bit[12:1],RW ,default=0x100, */
    H10_RX_CDR_ENf,                          /* field,bit[0:0],RW,default=0x0, */
H10_RX_CSR29_ALLf,                       /* reg,default=0x04100C89 */
    H10_RX_CDR_STUCK_LOW_THf,                /* field,bit[29:24],RW,default=0x04, */
    H10_RX_CDR_STUCK_HIGH_THf,               /* field,bit[23:18],RW,default=0x04, */
    H10_RX_CDR_HIGH_FINTG_THf,               /* field,bit[11:6],RW,default=0x32, */
    H10_RX_CDR_LOW_FINTG_THf,                /* field,bit[5:0],RW,default=0x09, */
H10_RX_CSR30_ALLf,                       /* reg,default=0x00030000 */
    H10_RX_CDR_SSC_CANCEL_Kf,                /* field,bit[18:16],RW,default=0x3, */
    H10_RX_CDR_LOCK_DET_REF_TIMERf,          /* field,bit[15:0],RW,default=0x0000, */
H10_RX_CSR31_ALLf,                       /* reg,default=0x00000000 */
    H10_RX_CDR_LOCK_DET_LOW_THf,             /* field,bit[31:16],RW,default=0x0000, */
    H10_RX_CDR_LOCK_DET_HIGH_THf,            /* field,bit[15:0],RW,default=0x0000, */
H10_RX_CSR32_ALLf,                       /* reg,default=0x00000030 */
    H10_RX_CDRFREEZE_ENf,                    /* field,bit[30:30],RW,default=0x0, */
    H10_RX_BITSLIPf,                         /* field,bit[28:28],RW,default=0x0, */
    H10_RX_CONST_PPM_DATAf,                  /* field,bit[27:22],RW,default=0x00, */
    H10_RX_CDR_CONST_PPM_INJ_ENf,            /* field,bit[21:21],RW,default=0x0, */
    H10_RX_CDR_STUCK_ENf,                    /* field,bit[5:5],RW,default=0x1, */
    H10_RX_CDR_SSC_CANCEL_ENf,               /* field,bit[4:4],RW,default=0x1, */
    H10_RX_CDR_PPM_DET_ENf,                  /* field,bit[0:0],RW,default=0x0, */
H10_RX_CSR33_ALLf,                       /* reg,default=0x00009308 */
    H10_RX_CDR_EPHS_DELTA_DONEf,             /* field,bit[31:31],RO,default=0x0, */
    H10_RX_CDR_EPHS_DELTAf,                  /* field,bit[30:24],RW,default=0x00, */
    H10_RX_CDR_EPHS_DELTA_ACTIONf,           /* field,bit[23:23],RW,default=0x0, */
    H10_RX_CDR_KATTNf,                       /* field,bit[18:17],RW,default=0x0, */
    H10_RX_CDR_FREQ_GAIN_COARSEf,            /* field,bit[16:14],RW,default=0x2, */
    H10_RX_CDR_FREQ_GAIN_FINEf,              /* field,bit[13:11],RW,default=0x2, */
    H10_RX_CDR_PHS_GAIN_COARSEf,             /* field,bit[10:7],RW,default=0x6, */
    H10_RX_CDR_PHS_GAIN_FINEf,               /* field,bit[6:3],RW,default=0x1, */
    H10_RX_FINTG_RST_VALUE_COARSEf,          /* field,bit[2:0],RW,default=0x0, */
H10_RX_CSR34_ALLf,                       /* reg,default=0x00001000 */
    H10_RX_CDR_STUCK_MODEf,                  /* field,bit[12:12],RW,default=0x1, */
    H10_RX_CDR_MEPHS_OFFSETf,                /* field,bit[11:6],RW,default=0x00, */
H10_RX_CSR35_ALLf,                       /* reg,default=0x000000C0 */
    H10_RX_MEPHS_OFFSET_ADJUST_DONEf,        /* field,bit[7:7],RO,default=0x1, */
    H10_RX_CEPHS_OFFSET_ADJUST_DONEf,        /* field,bit[6:6],RO,default=0x1, */
    H10_RX_CDR_MON_PHASEf,                   /* field,bit[5:0],RO,default=0x00, */
H10_RX_CSR36_ALLf,                       /* reg,default=0x00000000 */
    H10_RX_CDR_FINTGf,                       /* field,bit[26:14],RO,default=0x0000, */
    H10_RX_CDR_CENTER_PHASEf,                /* field,bit[13:8],RO,default=0x00, */
    H10_RX_CDR_EDGE_PHASEf,                  /* field,bit[7:2],RO,default=0x00, */
    H10_RX_CDR_COARSE_LOCK_STf,              /* field,bit[1:1],RO,default=0x0, */
    H10_RX_CDR_RD_DATA_UPDATEf,              /* field,bit[0:0],RWW,default=0x0, */
H10_RX_CSR37_ALLf,                       /* reg,default=0x00000009 */
    H10_RX_OCLK_DIVf,                        /* field,bit[4:2],RO,default=0x2, */
    H10_RX2TX_CLK_DIVf,                      /* field,bit[1:0],RO,default=0x1, */
H10_RX_CSR38_ALLf,                       /* reg,default=0x00000000 */
    H10_RX_POLARITY_ENf,                     /* field,bit[2:2],RW,default=0x0, */
    H10_RX_BITORDER_ENf,                     /* field,bit[1:1],RW,default=0x0, */
H10_RX_CSR39_ALLf,                       /* reg,default=0x00000000 */
    H10_RX_PRBS_ENf,                         /* field,bit[6:6],RW,default=0x0, */
    H10_RX_PRBS_CHK_MODEf,                   /* field,bit[5:5],RW,default=0x0, */
    H10_RX_PRBS_PATT_SELf,                   /* field,bit[4:0],RW,default=0x00, */
H10_RX_CSR40_ALLf,                       /* reg,default=0x00000000 */
    H10_PRBS_ERROR_READ_CLEAR_PULSEf,        /* field,bit[16:16],RWW,default=0x0, */
    H10_PRBS_ERRCNT_EXPf,                    /* field,bit[15:12],RO,default=0x0, */
    H10_PRBS_ERRCNT_MTSf,                    /* field,bit[11:1],RO,default=0x000, */
    H10_PRBS_ERROR_STATUSf,                  /* field,bit[0:0],RO,default=0x0, */
H10_RX_CSR41_ALLf,                       /* reg,default=0x00000000 */
    H10_RX_CDR_HISTORIC_STUCKf,              /* field,bit[2:2],RC,default=0x0, */
    H10_RX_CDR_HISTORIC_UNLOCKf,             /* field,bit[1:1],RC,default=0x0, */
    H10_RX_CDR_LOCKf,                        /* field,bit[0:0],RO,default=0x0, */
H10_RX_CSR42_ALLf,                       /* reg,default=0x00000000 */
    H10_ITFMG_RX_TERMINATIONf,               /* field,bit[31:31],RW,default=0x0, */
    H10_ITFMG_RX_STANDBYf,                   /* field,bit[30:30],RW,default=0x0, */
    H10_ITFMG_RX_EQ_IN_PROGRASSf,            /* field,bit[29:29],RW,default=0x0, */
    H10_ITFMG_RX_EYEDIAG_STARTf,             /* field,bit[28:28],RW,default=0x0, */
    H10_ITFMG_RX_EQ_TRAININGf,               /* field,bit[27:27],RW,default=0x0, */
    H10_ITFMG_RX_PCS_RCV_EIOSf,              /* field,bit[26:26],RW,default=0x0, */
    H10_ITFMG_RX_TERMINATION_PIN_ENf,        /* field,bit[25:25],RW,default=0x0, */
    H10_ITFMG_RX_STANDBY_PIN_ENf,            /* field,bit[24:24],RW,default=0x0, */
    H10_ITFMG_RX_EQ_IN_PROGRASS_PIN_ENf,     /* field,bit[23:23],RW,default=0x0, */
    H10_ITFMG_RX_EYEDIAG_START_PIN_ENf,      /* field,bit[22:22],RW,default=0x0, */
    H10_ITFMG_RX_EQ_TRAINING_PIN_ENf,        /* field,bit[21:21],RW,default=0x0, */
    H10_ITFMG_RX_PCS_RCV_EIOS_PIN_ENf,       /* field,bit[20:20],RW,default=0x0, */
    H10_ITFMG_RX_RATE_FSM_REQ_ENf,           /* field,bit[19:19],RW,default=0x0, */
    H10_ITFMG_RX_POWERDOWN_FSM_REQ_ENf,      /* field,bit[18:18],RW,default=0x0, */
    H10_ITFMG_RX_TERMINATION_FSM_REQ_ENf,    /* field,bit[17:17],RW,default=0x0, */
    H10_ITFMG_RX_STANDBY_FSM_REQ_ENf,        /* field,bit[16:16],RW,default=0x0, */
    H10_ITFMG_RX_EQ_IN_PROGRASS_FSM_REQ_ENf, /* field,bit[15:15],RW,default=0x0, */
    H10_ITFMG_RX_EYEDIAG_START_FSM_REQ_ENf,  /* field,bit[14:14],RW,default=0x0, */
    H10_ITFMG_RX_EQ_TRAINING_FSM_REQ_ENf,    /* field,bit[13:13],RW,default=0x0, */
    H10_ITFMG_RX_PCS_RCV_EIOS_FSM_REQ_ENf,   /* field,bit[12:12],RW,default=0x0, */
    H10_ITFMG_RX_TERMINATION_STATUSf,        /* field,bit[11:11],RO,default=0x0, */
    H10_ITFMG_RX_TERMINATION_PIN_STATUSf,    /* field,bit[10:10],RO,default=0x0, */
    H10_ITFMG_RX_STANDBY_STATUSf,            /* field,bit[9:9],RO,default=0x0, */
    H10_ITFMG_RX_STANDBY_PIN_STATUSf,        /* field,bit[8:8],RO,default=0x0, */
    H10_ITFMG_RX_EQ_IN_PROGRASS_STATUSf,     /* field,bit[7:7],RO,default=0x0, */
    H10_ITFMG_RX_EQ_IN_PROGRASS_PIN_STATUSf, /* field,bit[6:6],RO,default=0x0, */
    H10_ITFMG_RX_EYEDIAG_START_STATUSf,      /* field,bit[5:5],RO,default=0x0, */
    H10_ITFMG_RX_EYEDIAG_START_PIN_STATUSf,  /* field,bit[4:4],RO,default=0x0, */
    H10_ITFMG_RX_EQ_TRAINING_STATUSf,        /* field,bit[3:3],RO,default=0x0, */
    H10_ITFMG_RX_EQ_TRAINING_PIN_STATUSf,    /* field,bit[2:2],RO,default=0x0, */
    H10_ITFMG_RX_PCS_RCV_EIOS_STATUSf,       /* field,bit[1:1],RO,default=0x0, */
    H10_ITFMG_RX_PCS_RCV_EIOS_PIN_STATUSf,   /* field,bit[0:0],RO,default=0x0, */
H10_RX_CSR43_ALLf,                       /* reg,default=0x00000000 */
    H10_ITFMG_RX_FSM_RATE_SW_ADDRf,          /* field,bit[25:14],RW,default=0x000, */
    H10_RX_PHY_MODE_STATUSf,                 /* field,bit[13:10],RO,default=0x0, */
    H10_RX_WIDTH_STATUSf,                    /* field,bit[8:7],RO,default=0x0, */
    H10_RX_RATE_STATUSf,                     /* field,bit[6:4],RO,default=0x0, */
    H10_RX_POWERDOWN_STATUSf,                /* field,bit[3:0],RO,default=0x0, */
H10_RX_CSR44_ALLf,                       /* reg,default=0x00000000 */
    H10_ITFMG_RX_FSM_PWR_SW_ADDRf,           /* field,bit[23:12],RW,default=0x000, */
    H10_ITFMG_RX_FSM_ITFMG_ADDRf,            /* field,bit[11:0],RW,default=0x000, */
H10_RX_CSR45_ALLf,                       /* reg,default=0x00000000 */
    H10_RX_SPARE_OUT_PINf,                   /* field,bit[3:2],RW,default=0x0, */
    H10_RX_SPARE_IN_PINf,                    /* field,bit[1:0],RO,default=0x0, */
H10_RX_CSR46_ALLf,                       /* reg,default=0x000000D8 */
    H10_RX_ITFMG_CURR_MASTERf,               /* field,bit[16:8],RO,default=0x000, */
    H10_RX_ALL_SLICE_PLLA_REQf,              /* field,bit[7:7],RO,default=0x1, */
    H10_RX_ALL_SLICE_PLLB_REQf,              /* field,bit[6:6],RO,default=0x1, */
    H10_RX_ADAPT_ENf,                        /* field,bit[5:5],RWW,default=0x0, */
    H10_RX_PLLB_REQf,                        /* field,bit[4:4],RW,default=0x1, */
    H10_RX_PLLA_REQf,                        /* field,bit[3:3],RW,default=0x1, */
    H10_RX_EYE_READYf,                       /* field,bit[2:2],RW,default=0x0, */
    H10_RX_LANE_STATUSf,                     /* field,bit[1:1],RW,default=0x0, */
    H10_RX_STANDBY_STATUSf,                  /* field,bit[0:0],RW,default=0x0, */
H10_RX_CSR47_ALLf,                       /* reg,default=0x00000000 */
H10_RX_CSR48_ALLf,                       /* reg,default=0x0300FF0F */
    H10_RX_EYE_STARTf,                       /* field,bit[27:27],RWW,default=0x0, */
    H10_RX_EYE_SCAN_MODEf,                   /* field,bit[26:25],RW,default=0x1, */
    H10_RX_EYE_SCAN_WIN_MODEf,               /* field,bit[24:24],RW,default=0x1, */
    H10_RX_EYE_SCAN_WINf,                    /* field,bit[23:8],RW,default=0x00FF, */
    H10_RX_FOM_POINT_ENf,                    /* field,bit[7:0],RW,default=0x0F, */
H10_RX_CSR49_ALLf,                       /* reg,default=0x00000032 */
    H10_RX_EYE_SCAN_BER_THRf,                /* field,bit[21:0],RW,default=0x000032, */
H10_RX_CSR50_ALLf,                       /* reg,default=0x00000000 */
    H10_RX_MON_PHASE_OFFSET_4f,              /* field,bit[29:24],RW,default=0x00, */
    H10_RX_MON_PHASE_OFFSET_3f,              /* field,bit[23:18],RW,default=0x00, */
    H10_RX_MON_PHASE_OFFSET_2f,              /* field,bit[17:12],RW,default=0x00, */
    H10_RX_MON_PHASE_OFFSET_1f,              /* field,bit[11:6],RW,default=0x00, */
    H10_RX_MON_PHASE_OFFSET_0f,              /* field,bit[5:0],RW,default=0x00, */
H10_RX_CSR51_ALLf,                       /* reg,default=0x00000000 */
    H10_RX_MON_PHASE_OFFSET_7f,              /* field,bit[17:12],RW,default=0x00, */
    H10_RX_MON_PHASE_OFFSET_6f,              /* field,bit[11:6],RW,default=0x00, */
    H10_RX_MON_PHASE_OFFSET_5f,              /* field,bit[5:0],RW,default=0x00, */
H10_RX_CSR52_ALLf,                       /* reg,default=0x00000000 */
    H10_RX_MON_VOLTAGE_OFFSET_3f,            /* field,bit[31:24],RW,default=0x00, */
    H10_RX_MON_VOLTAGE_OFFSET_2f,            /* field,bit[23:16],RW,default=0x00, */
    H10_RX_MON_VOLTAGE_OFFSET_1f,            /* field,bit[15:8],RW,default=0x00, */
    H10_RX_MON_VOLTAGE_OFFSET_0f,            /* field,bit[7:0],RW,default=0x00, */
H10_RX_CSR53_ALLf,                       /* reg,default=0x00000000 */
    H10_RX_MON_VOLTAGE_OFFSET_7f,            /* field,bit[31:24],RW,default=0x00, */
    H10_RX_MON_VOLTAGE_OFFSET_6f,            /* field,bit[23:16],RW,default=0x00, */
    H10_RX_MON_VOLTAGE_OFFSET_5f,            /* field,bit[15:8],RW,default=0x00, */
    H10_RX_MON_VOLTAGE_OFFSET_4f,            /* field,bit[7:0],RW,default=0x00, */
H10_RX_CSR54_ALLf,                       /* reg,default=0x00000000 */
    H10_RX_EYE_SCAN_PATTERN_7f,              /* field,bit[23:21],RW,default=0x0, */
    H10_RX_EYE_SCAN_PATTERN_6f,              /* field,bit[20:18],RW,default=0x0, */
    H10_RX_EYE_SCAN_PATTERN_5f,              /* field,bit[17:15],RW,default=0x0, */
    H10_RX_EYE_SCAN_PATTERN_4f,              /* field,bit[14:12],RW,default=0x0, */
    H10_RX_EYE_SCAN_PATTERN_3f,              /* field,bit[11:9],RW,default=0x0, */
    H10_RX_EYE_SCAN_PATTERN_2f,              /* field,bit[8:6],RW,default=0x0, */
    H10_RX_EYE_SCAN_PATTERN_1f,              /* field,bit[5:3],RW,default=0x0, */
    H10_RX_EYE_SCAN_PATTERN_0f,              /* field,bit[2:0],RW,default=0x0, */
H10_RX_CSR55_ALLf,                       /* reg,default=0x00000000 */
    H10_RX_EYE_SCAN_PATTERN_MASK_7f,         /* field,bit[23:21],RW,default=0x0, */
    H10_RX_EYE_SCAN_PATTERN_MASK_6f,         /* field,bit[20:18],RW,default=0x0, */
    H10_RX_EYE_SCAN_PATTERN_MASK_5f,         /* field,bit[17:15],RW,default=0x0, */
    H10_RX_EYE_SCAN_PATTERN_MASK_4f,         /* field,bit[14:12],RW,default=0x0, */
    H10_RX_EYE_SCAN_PATTERN_MASK_3f,         /* field,bit[11:9],RW,default=0x0, */
    H10_RX_EYE_SCAN_PATTERN_MASK_2f,         /* field,bit[8:6],RW,default=0x0, */
    H10_RX_EYE_SCAN_PATTERN_MASK_1f,         /* field,bit[5:3],RW,default=0x0, */
    H10_RX_EYE_SCAN_PATTERN_MASK_0f,         /* field,bit[2:0],RW,default=0x0, */
H10_RX_CSR56_ALLf,                       /* reg,default=0x00000000 */
    H10_RX_EYEMON_DONEf,                     /* field,bit[25:25],RO,default=0x0, */
    H10_RX_EYEMON_ERRORf,                    /* field,bit[24:24],RO,default=0x0, */
    H10_RX_EQ_FIG_MERITf,                    /* field,bit[23:16],RO,default=0x00, */
    H10_RX_EYE_TOPf,                         /* field,bit[15:8],RO,default=0x00, */
    H10_RX_EYE_DOWNf,                        /* field,bit[7:0],RO,default=0x00, */
H10_RX_CSR57_ALLf,                       /* reg,default=0x00000000 */
    H10_RX_EYESCAN_ERROR_RATEf,              /* field,bit[21:0],RO,default=0x000000, */
H10_RX_CSR58_ALLf,                       /* reg,default=0x00000000 */
H10_RX_CSR59_ALLf,                       /* reg,default=0x00000000 */
H10_RX_CSR60_ALLf,                       /* reg,default=0x00001200 */
    H10_RX_LOS_RCf,                          /* field,bit[12:12],RC,default=0x1, */
    H10_RX_LOSDET_SIGf,                      /* field,bit[11:11],RO,default=0x0, */
    H10_RX_LFPSDET_SIGf,                     /* field,bit[10:10],RO,default=0x0, */
    H10_RX_DIG_LOS_RESULTf,                  /* field,bit[9:9],RO,default=0x1, */
    H10_RX_LOS_MODEf,                        /* field,bit[8:7],RW,default=0x0, */
    H10_RX_LOS_THSDf,                        /* field,bit[6:4],RW,default=0x0, */
    H10_RX_LOS_WINDOWf,                      /* field,bit[3:1],RW,default=0x0, */
    H10_RX_LOS_ENf,                          /* field,bit[0:0],RW,default=0x0, */
H10_RX_CSR61_ALLf,                       /* reg,default=0x00000000 */
    H10_RX_CALIB_DETE_CDATAIB_BIT1_NUMf,     /* field,bit[31:16],RO,default=0x0000, */
    H10_RX_CALIB_DETE_CDATAI_BIT1_NUMf,      /* field,bit[15:0],RO,default=0x0000, */
H10_RX_CSR62_ALLf,                       /* reg,default=0x00000000 */
    H10_RX_CALIB_DETE_EMDATAI_BIT1_NUMf,     /* field,bit[31:16],RO,default=0x0000, */
    H10_RX_CALIB_DETE_EMDATAIB_BIT1_NUMf,    /* field,bit[15:0],RO,default=0x0000, */
H10_RX_CSR63_ALLf,                       /* reg,default=0x00000000 */
    H10_RX_CALIB_DONEf,                      /* field,bit[10:10],RO,default=0x0, */
    H10_RX_CALIB_WARNINGf,                   /* field,bit[9:9],RO,default=0x0, */
    H10_RX_CALIB_STATUSf,                    /* field,bit[8:6],RO,default=0x0, */
    H10_RX_CALIB_DIRECTIONf,                 /* field,bit[5:5],RW,default=0x0, */
    H10_RX_CALIB_STARTf,                     /* field,bit[4:4],RW,default=0x0, */
    H10_RX_CALIB_DETE_STARTf,                /* field,bit[3:3],RWW,default=0x0, */
    H10_RX_CALIB_WINDOWf,                    /* field,bit[2:1],RW,default=0x0, */
H10_RX_CSR64_ALLf,                       /* reg,default=0x03E800FE */
    H10_RX_CALIB_TIMERf,                     /* field,bit[29:16],RW,default=0x03E8, */
    H10_RX_CALIB_CODE_MINf,                  /* field,bit[15:8],RW,default=0x00, */
    H10_RX_CALIB_CODE_MAXf,                  /* field,bit[7:0],RW,default=0xFE, */
H10_RX_CSR65_ALLf,                       /* reg,default=0x7F7F7F7F */
    H10_RX_EDG_LATCHIBf,                     /* field,bit[31:24],RWW,default=0x7F, */
    H10_RX_EDG_LATCHIf,                      /* field,bit[23:16],RWW,default=0x7F, */
    H10_RX_CEN_LATCHIB_D0f,                  /* field,bit[15:8],RWW,default=0x7F, */
    H10_RX_CEN_LATCHI_D0f,                   /* field,bit[7:0],RWW,default=0x7F, */
H10_RX_CSR66_ALLf,                       /* reg,default=0x7F7F7F7F */
    H10_RX_MON_LATCHIBf,                     /* field,bit[31:24],RWW,default=0x7F, */
    H10_RX_MON_LATCHIf,                      /* field,bit[23:16],RWW,default=0x7F, */
    H10_RX_CEN_LATCHIB_D1f,                  /* field,bit[15:8],RWW,default=0x7F, */
    H10_RX_CEN_LATCHI_D1f,                   /* field,bit[7:0],RWW,default=0x7F, */
H10_RX_CSR67_ALLf,                       /* reg,default=0x00000000 */
    H10_RX_SOFT_INTf,                        /* field,bit[0:0],RW,default=0x0, */
H10_RX_CSR68_ALLf,                       /* reg,default=0x00000000 */
    H10_RX_LATCH_COMON_MODE_OFFSETf,         /* field,bit[22:16],RW,default=0x00, */
    H10_RX_DFE_TAP1_D1f,                     /* field,bit[15:8],RW,default=0x00, */
    H10_RX_DFE_TAP1_D0f,                     /* field,bit[7:0],RW,default=0x00, */
H10_RX_CSR69_ALLf,                       /* reg,default=0x00000000 */
    H10_RX_DIG_SPARE0f,                      /* field,bit[31:0],RW,default=0x00000000, */
H10_RX_CSR70_ALLf,                       /* reg,default=0x00000000 */
    H10_RX_DIG_SPARE1f,                      /* field,bit[31:0],RW,default=0x00000000, */

/* API */
H10_DSAPI_CSR0_ALLf,                     /* DSAPICSR0 */
    H10_DS_CSR0_SPARE31TO27_APIf,            /* DS_CSR0_SPARE31TO27_API */
    H10_DS_INIT_ADAPT_EN_APIf,               /* DS_INIT_ADAPT_EN_API */
    H10_DS_CONT_ADAPT_EN_APIf,               /* DS_CONT_ADAPT_EN_API */
    H10_DS_ADAPT_LFLOS_PROT_EN_APIf,         /* DS_ADAPT_LFLOS_PROT_EN_API */
    H10_DS_CSR0_SPARE23TO0_APIf,             /* DS_CSR0_SPARE23TO0_API */
H10_DSAPI_CSR1_ALLf,                     /* DSAPICSR1 */
    H10_DS_ADAPT_CTLE_SAVE_10G_APIf,         /* DS_ADAPT_CTLE_SAVE_10G_API */
    H10_DS_ADAPT_CTLE_SAVE_5G_APIf,          /* DS_ADAPT_CTLE_SAVE_5G_API */
    H10_DS_ADAPT_CTLE_SAVE_8G_APIf,          /* DS_ADAPT_CTLE_SAVE_8G_API */
    H10_DS_CSR1_SPARE31TO13_APIf,            /* DS_CSR1_SPARE31TO13_API */
    H10_DS_ADAPT_CM_SKEW_APIf,               /* DS_ADAPT_CM_SKEW_API */
    H10_DS_ADAPT_CEPHS_ADJ_NUM_APIf,         /* DS_ADAPT_CEPHS_ADJ_NUM_API */
H10_DSAPI_CSR2_ALLf,                     /* DSAPICSR2 */
    H10_DS_CTLE_INDEX_MAX_APIf,              /* DS_CTLE_INDEX_MAX_API */
    H10_DS_CTLE_INDEX_MIN_APIf,              /* DS_CTLE_INDEX_MIN_API */
    H10_DS_RX_DFE_TAP1_D0_SAVE_10G_APIf,     /* DS_RX_DFE_TAP1_D0_SAVE_10G_API */
    H10_DS_RX_DFE_TAP1_D0_SAVE_5G_APIf,      /* DS_RX_DFE_TAP1_D0_SAVE_5G_API */
    H10_DS_RX_DFE_TAP1_D0_SAVE_8G_APIf,      /* DS_RX_DFE_TAP1_D0_SAVE_8G_API */
H10_DSAPI_CSR3_ALLf,                     /* DSAPICSR3 */
    H10_DS_CSR3_SPARE31TO18f,                /* DS_CSR3_SPARE31TO18 */
    H10_DS_INIT_CTLEVCM_BYPASS_APIf,         /* DS_INIT_CTLEVCM_BYPASS_API */
    H10_DS_INIT_SQUELCH_BYPASS_APIf,         /* DS_INIT_SQUELCH_BYPASS_API */
    H10_DS_CSR3_SPARE15TO2f,                 /* DS_CSR3_SPARE15TO2 */
    H10_DS_INIT_CENTERING_FINETUNE_BYPASS_APIf, /* DS_INIT_CENTERING_FINETUNE_BYPASS_API */
    H10_DS_CSR3_SPARE0TO0f,                  /* DS_CSR3_SPARE0TO0 */
H10_DSAPI_CSR4_ALLf,                     /* DSAPICSR4 */
    H10_DS_TOP_FSM_APIf,                     /* DS_TOP_FSM_API */
    H10_DS_SUB0_FSM_APIf,                    /* DS_SUB0_FSM_API */
    H10_DS_SUB1_FSM_APIf,                    /* DS_SUB1_FSM_API */
    H10_DS_SUB2_FSM_APIf,                    /* DS_SUB2_FSM_API */
    H10_DS_SUB3_FSM_APIf,                    /* DS_SUB3_FSM_API */
    H10_DS_CSR4_SPARE7TO0f,                  /* DS_CSR4_SPARE7TO0 */
H10_DSAPI_CSR5_ALLf,                     /* DSAPICSR5 */
    H10_DS_DONE_STATUS_APIf,                 /* DS_DONE_STATUS_API */
    H10_DS_CSR11_SPARE30TO30f,               /* DS_CSR11_SPARE30TO30 */
    H10_DS_INIT_ADAPT_SUCCESS_STATUS_APIf,   /* DS_INIT_ADAPT_SUCCESS_STATUS_API */
    H10_DS_CSR11_SPARE28TO26f,               /* DS_CSR11_SPARE28TO26 */
    H10_DS_LOS_DET_STATUS_APIf,              /* DS_LOS_DET_STATUS_API */
    H10_DS_LFLOS_STATUS_APIf,                /* DS_LFLOS_STATUS_API */
    H10_DS_CSR5_SPARE23TO18f,                /* DS_CSR5_SPARE23TO18 */
    H10_DS_CEPHS_OFFSET_10G_SAVE_APIf,       /* DS_CEPHS_OFFSET_10G_SAVE_API */
    H10_DS_CEPHS_OFFSET_5G_SAVE_APIf,        /* DS_CEPHS_OFFSET_5G_SAVE_API */
    H10_DS_CEPHS_OFFSET_8G_SAVE_APIf,        /* DS_CEPHS_OFFSET_8G_SAVE_API */
H10_DSAPI_CSR6_ALLf,                     /* DSAPICSR6 */
    H10_DS_ERR_MSG_APIf,                     /* DS_ERR_MSG_API */
    H10_DS_WARNING_MSG_APIf,                 /* DS_WARNING_MSG_API */
    H10_DS_WARNING_MSG_TOP_FSM_APIf,         /* DS_WARNING_MSG_TOP_FSM_API */
    H10_DS_CSR6_SPARE10TO0f,                 /* DS_CSR6_SPARE10TO0 */
H10_DSAPI_CSR7_ALLf,                     /* DSAPICSR7 */
    H10_DS_CSR7_SPARE31TO0f,                 /* DS_CSR7_SPARE31TO0 */
    H10_DS_RX_DFE_TAP1_D1_SAVE_10G_APIf,     /* DS_RX_DFE_TAP1_D1_SAVE_10G_API */
    H10_DS_RX_DFE_TAP1_D1_SAVE_5G_APIf,      /* DS_RX_DFE_TAP1_D1_SAVE_5G_API */
    H10_DS_RX_DFE_TAP1_D1_SAVE_8G_APIf,      /* DS_RX_DFE_TAP1_D1_SAVE_8G_API */
H10_TOPAPI_CSR0_ALLf,                /* TOPAPICSR0(TOP */
    H10_TOP_HALTSINGLESTEP_APIf,             /* TOP_HALTSINGLESTEP_API */
    H10_TOP_HALTSTATECHANGE_APIf,            /* TOP_HALTSTATECHANGE_API */
    H10_TOP_HALTIMMEDIATELY_APIf,            /* TOP_HALTIMMEDIATELY_API */
    H10_TOP_HALT_ID_APIf,                    /* TOP_HALT_ID_API */
    H10_TOP_CSR1_SPARE20TO1f,                /* TOP_CSR1_SPARE20TO1 */
    H10_CODE_CRC_EN_APIf,                    /* CODE_CRC_EN_API */
H10_TOPAPI_CSR1_ALLf,                    /* TOPAPICSR1 */
    H10_TOP_CSR0_SPARE31TO14f,               /* TOP_CSR0_SPARE31TO14 */
    H10_TOP_ERR_MSG_APIf,                    /* TOP_ERR_MSG_API */
    H10_TOP_WARNING_MSG_APIf,                /* TOP_WARNING_MSG_API */
    H10_CODE_CRC_STATUS_APIf,                /* CODE_CRC_STATUS_API */
    H10_TOP_FSM_DONE_APIf,                   /* TOP_FSM_DONE_API */
    H10_DS_SLICE_COUNT_APIf,                 /* DS_SLICE_COUNT_API */
H10_CSAPI_CSR0_ALLf,                     /* CSAPICSR0 */
    H10_DS_CSR0_SPARE31TO0f,                 /* DS_CSR0_SPARE31TO0 */
H10_CSAPI_CSR1_ALLf,                     /* CSAPICSR1 */
    H10_CS_CSR1_SPARE31TO0f,                 /* CS_CSR1_SPARE31TO0 */
H10_CSAPI_CSR2_ALLf,                     /* CSAPICSR2 */
    H10_CS_CSR6_SPARE31TO24f,                /* CS_CSR6_SPARE31TO24 */
    H10_CS_WARNING_MSG_APIf,                 /* CS_WARNING_MSG_API */
    H10_CS_ERR_MSG_APIf,                     /* CS_ERR_MSG_API */
    H10_CS_DEAD_LOOP_COUNTER_APIf,           /* CS_DEAD_LOOP_COUNTER_API */
H10_ABISTAPI_CSR0_ALLf,                  /* ABISTAPICSR0 */
    H10_EN_TESTITEM_ABIST_APIf,              /* EN_TESTITEM_ABIST_API */
    H10_ABIST_MAX_DATARATE_APIf,             /* ABIST_MAX_DATARATE_API */
    H10_ABIST_DATARATE_BYPASS_APIf,          /* ABIST_DATARATE_BYPASS_API */
H10_ABISTAPI_CSR1_ALLf,                  /* ABISTAPICSR1 */
    H10_IS_TESTCHIP_ABIST_APIf,              /* IS_TESTCHIP_ABIST_API */
    H10_ABIST_LPBK_MODE_APIf,                /* ABIST_LPBK_MODE_API */
    H10_ABIST_TEST_MODE_APIf,                /* ABIST_TEST_MODE_API */
    H10_ABIST_HVCC_MODE_APIf,                /* ABIST_HVCC_MODE_API */
    H10_DSTX_BYPASS_ABIST_APIf,              /* DSTX_BYPASS_ABIST_API */
    H10_DSRX_BYPASS_ABIST_APIf,              /* DSRX_BYPASS_ABIST_API */
H10_ABISTAPI_CSR2_ALLf,                  /* ABISTAPICSR2 */
    H10_ABIST_CSR2_SPARE31TO24f,             /* ABIST_CSR2_SPARE31TO24 */
    H10_ABIST_CS_TEST_RESULT_APIf,           /* ABIST_CS_TEST_RESULT_API */
    H10_ABIST_RESULT_LEN_APIf,               /* ABIST_RESULT_LEN_API */
H10_ABISTAPI_CSR3_ALLf,                  /* ABISTAPICSR3 */
    H10_SS_IS_EXIST_ABIST_APIf,              /* SS_IS_EXIST_ABIST_API */
    H10_ABIST_SUM_TEST_RESULT_APIf,          /* ABIST_SUM_TEST_RESULT_API */
    H10_ABIST_CSR3_SPARE28TO24f,             /* ABIST_CSR3_SPARE28TO24 */
    H10_ABIST_DS_TEST_RESULT_APIf,           /* ABIST_DS_TEST_RESULT_API */
    H10_ABIST_HVCC_VOLT_STAT_APIf,           /* ABIST_HVCC_VOLT_STAT_API */
H10_ABISTAPI_CSR4_ALLf,                  /* ABISTAPICSR4 */
    H10_ABIST_DS_LANE_MAP_APIf,              /* ABIST_DS_LANE_MAP_API */
H10_ABISTAPI_CSR5_ALLf,                  /* ABISTAPICSR5 */
    H10_ABIST_CSR5_SPARE31TO0f,              /* ABIST_CSR5_SPARE31TO0 */
    H10_ABIST_CMSKEW_APIf,                   /* ABIST_CMSKEW_API */
    H10_ABIST_HTOL_DONE_STATUS_APIf,         /* ABIST_HTOL_DONE_STATUS_API */
    H10_ABIST_HTOL_TEST_INDEX_APIf,          /* ABIST_HTOL_TEST_INDEX_API */
    H10_ABIST_HTOL_STATUS_APIf,              /* ABIST_HTOL_STATUS_API */
H10_ABISTAPI_CSR6_ALLf,                  /* ABISTAPICSR6 */
    H10_ABIST_CSR6_SPARE31TO0f,              /* ABIST_CSR6_SPARE31TO0 */
H10_MACROAPI_CSR0_ALLf,                  /* MACROAPICSR0 */
    H10_API_SUPPLY_MODEf,                    /* API_SUPPLY_MODE */
    H10_SPARE30TO27f,                        /* SPARE30TO27 */
    H10_API_ABISTf,                          /* API_ABIST */
    H10_API_CAL_PLLA_CFG2_BYPASSf,           /* API_CAL_PLLA_CFG2_BYPASS */
    H10_API_CAL_PLLA_CFG1_BYPASSf,           /* API_CAL_PLLA_CFG1_BYPASS */
    H10_API_CAL_LOSDET_VTH_MODEf,            /* API_CAL_LOSDET_VTH_MODE */
    H10_API_CAL_PLLB_DTC_MODEf,              /* API_CAL_PLLB_DTC_MODE */
    H10_API_CAL_PLLA_DTC_MODEf,              /* API_CAL_PLLA_DTC_MODE */
    H10_API_CAL_PLLB_LDO_MODEf,              /* API_CAL_PLLB_LDO_MODE */
    H10_API_CAL_PLLA_LDO_MODEf,              /* API_CAL_PLLA_LDO_MODE */
    H10_API_CAL_RX_CML_OFFSET_BYPASSf,       /* API_CAL_RX_CML_OFFSET_BYPASS */
    H10_API_CAL_PLLB_DTC_BYPASSf,            /* API_CAL_PLLB_DTC_BYPASS */
    H10_API_CAL_PLLA_DTC_BYPASSf,            /* API_CAL_PLLA_DTC_BYPASS */
    H10_API_CAL_LOSDET_OFFSET_BYPASSf,       /* API_CAL_LOSDET_OFFSET_BYPASS */
    H10_API_CAL_LOSDET_VTH_BYPASSf,          /* API_CAL_LOSDET_VTH_BYPASS */
    H10_API_CAL_LATCH_OFFSET_BYPASSf,        /* API_CAL_LATCH_OFFSET_BYPASS */
    H10_API_CAL_TXTERM_BYPASSf,              /* API_CAL_TXTERM_BYPASS */
    H10_API_CAL_TXCLK_LDO_BYPASSf,           /* API_CAL_TXCLK_LDO_BYPASS */
    H10_API_CAL_TXDRV_LDO_BYPASSf,           /* API_CAL_TXDRV_LDO_BYPASS */
    H10_API_CAL_PLLB_CFG1_BYPASSf,           /* API_CAL_PLLB_CFG1_BYPASS */
    H10_API_CAL_RXCLK_LDO_BYPASSf,           /* API_CAL_RXCLK_LDO_BYPASS */
    H10_API_CAL_PLLB_CFG2_BYPASSf,           /* API_CAL_PLLB_CFG2_BYPASS */
    H10_API_CAL_TSENSOR_BYPASSf,             /* API_CAL_TSENSOR_BYPASS */
    H10_API_CAL_PLLB_LDO_BYPASSf,            /* API_CAL_PLLB_LDO_BYPASS */
    H10_API_CAL_PLLA_LDO_BYPASSf,            /* API_CAL_PLLA_LDO_BYPASS */
    H10_API_CAL_RXTERM_BYPASSf,              /* API_CAL_RXTERM_BYPASS */
    H10_API_CAL_BANDGAP_BUFFER_BYPASSf,      /* API_CAL_BANDGAP_BUFFER_BYPASS */
H10_MACROAPI_CSR1_ALLf,                      /* MACROAPI */
    H10_SPARE31TO27f,                        /* SPARE31TO27 */
    H10_API_DS_NUMf,                         /* API_DS_NUM */
    H10_API_LINK_MODEf,                      /* API_LINK_MODE */
    H10_API_XGE_LANE0_WIDTHQf,               /* API_XGE_LANE0_WIDTHQ */
    H10_API_REFCLK_FREQf,                    /* API_REFCLK_FREQ */
    H10_API_PA_MODEf,                        /* API_PA_MODE */
    H10_API_LANE_NUMf,                       /* API_LANE_NUM */
    H10_API_CAL_SLICE_BYPASSf,               /* API_CAL_SLICE_BYPASS */
    H10_API_PLLB_SSC_ENf,                    /* API_PLLB_SSC_EN */
    H10_API_PLLA_SSC_ENf,                    /* API_PLLA_SSC_EN */
    H10_API_PIN_EN_BYPASSf,                  /* API_PIN_EN_BYPASS */
H10_MACROAPI_CSR2_ALLf,                      /* MACROAPI */
    H10_SPARE31TO4f,                         /* SPARE31TO4 */
    H10_API_INI_STf,                         /* API_INI_ST */
H10_MACROAPI_CSR3_ALLf,                      /* MACROAPI */
    H10_CSR3_SPARE31TO2f,                    /* SPARE31TO2 */
    H10_API_PLLA_STf,                        /* API_PLLA_ST */
H10_MACROAPI_CSR4_ALLf,                      /* MACROAPI */
    H10_CSR4_SPARE31TO2f,                    /* SPARE31TO2 */
    H10_API_PLLB_STf,                        /* API_PLLB_ST */
H10_MACROAPI_CSR5_ALLf,                      /* MACROAPI */
    H10_CSR5_SPARE31TO1f,                    /* SPARE31TO1 */
    H10_API_TXRX_STf,                        /* API_TXRX_ST */
H10_MACROAPI_CSR6_ALLf,                      /* MACROAPI */
    H10_SPARE31TO5f,                         /* SPARE31TO5 */
    H10_API_CAL_STf,                         /* API_CAL_ST */
H10_MACROAPI_CSR7_ALLf,                      /* MACROAPI */
    H10_API_SPARE0_IB_D1f,                   /* API_SPARE0_IB_D1 */
    H10_API_SPARE0_I_D1f,                    /* API_SPARE0_I_D1 */
    H10_API_SPARE0_IB_D0f,                   /* API_SPARE0_IB_D0 */
    H10_API_SPARE0_I_D0f,                    /* API_SPARE0_I_D0 */
H10_MACROAPI_CSR8_ALLf,                      /* MACROAPI */
    H10_CSR8_SPARE31TO1f,                    /* SPARE31TO1 */
    H10_API_SPARE1f,                         /* API_SPARE1 */
H10_MACROAPI_CSR9_ALLf,                      /* MACROAPI */
    H10_SPARE31TO7f,                         /* SPARE31TO7 */
    H10_API_HTOLf,                           /* API_HTOL */
    H10_SPARE5TO0f,                          /* SPARE5TO0 */
H10_MACROAPI_CSR10_ALLf,                      /* MACROAPI */
    H10_API_ETH_TX_CFGf,                     /* API_ETH_TX_CFG */
H10_MACROAPI_CSR11_ALLf,                      /* MACROAPI */
    H10_API_ETH_RX_CFG1f,                    /* API_ETH_RX_CFG1 */
H10_MACROAPI_CSR12_ALLf,                      /* MACROAPI */
    H10_API_ETH_RX_CFG2f,                    /* API_ETH_RX_CFG2 */
H10_MACROAPI_CSR13_ALLf,                      /* MACROAPI */
    H10_API_ETH_RX_CFG3f,                    /* API_ETH_RX_CFG3 */
H10_MACROAPI_CSR14_ALLf,                      /* MACROAPI */
    H10_API_ETH_PLL_CFG1f,                   /* API_ETH_PLL_CFG1 */
H10_MACROAPI_CSR15_ALLf,                      /* MACROAPI */
    H10_API_ETH_PLL_CFG2f,                   /* API_ETH_PLL_CFG2 */
H10_MACROAPI_CSR16_ALLf,                      /* MACROAPI */
    H10_API_ETH_PLL_CFG3f,                   /* API_ETH_PLL_CFG3 */
H10_MACROAPI_CSR17_ALLf,                      /* MACROAPI */
    H10_API_ETH_PLL_CFG4f,                   /* API_ETH_PLL_CFG4 */
H10_MACROAPI_CSR18_ALLf,                      /* MACROAPI */
    H10_API_ETH_PLL_CFG5f,                   /* API_ETH_PLL_CFG5 */
H10_MACROAPI_CSR19_ALLf,                      /* MACROAPI */
    H10_API_ETH_PLL_CFG6f,                   /* API_ETH_PLL_CFG6 */
H10_MACROAPI_CSR20_ALLf,                      /* MACROAPI */
    H10_API_PLL_RATE1_PLL_CFG1f,             /* API_PLL_RATE1_PLL_CFG1 */
H10_MACROAPI_CSR21_ALLf,                      /* MACROAPI */
    H10_API_PLL_RATE1_PLL_CFG2f,             /* API_PLL_RATE1_PLL_CFG2 */
H10_MACROAPI_CSR22_ALLf,                      /* MACROAPI */
    H10_API_PLL_RATE1_PLL_CFG3f,             /* API_PLL_RATE1_PLL_CFG3 */
H10_MACROAPI_CSR23_ALLf,                      /* MACROAPI */
    H10_API_PLL_RATE1_PLL_CFG4f,             /* API_PLL_RATE1_PLL_CFG4 */
H10_MACROAPI_CSR24_ALLf,                      /* MACROAPI */
    H10_API_PLL_RATE1_PLL_CFG5f,             /* API_PLL_RATE1_PLL_CFG5 */
H10_MACROAPI_CSR25_ALLf,                      /* MACROAPI */
    H10_API_PLL_RATE1_PLL_CFG6f,             /* API_PLL_RATE1_PLL_CFG6 */
H10_MACROAPI_CSR26_ALLf,                      /* MACROAPI */
    H10_API_PLL_RATE2_PLL_CFG1f,             /* API_PLL_RATE2_PLL_CFG1 */
H10_MACROAPI_CSR27_ALLf,                      /* MACROAPI */
    H10_API_PLL_RATE2_PLL_CFG2f,             /* API_PLL_RATE2_PLL_CFG2 */
H10_MACROAPI_CSR28_ALLf,                      /* MACROAPI */
    H10_API_PLL_RATE2_PLL_CFG3f,             /* API_PLL_RATE2_PLL_CFG3 */
H10_MACROAPI_CSR29_ALLf,                      /* MACROAPI */
    H10_API_PLL_RATE2_PLL_CFG4f,             /* API_PLL_RATE2_PLL_CFG4 */
H10_MACROAPI_CSR30_ALLf,                      /* MACROAPI */
    H10_API_PLL_RATE2_PLL_CFG5f,             /* API_PLL_RATE2_PLL_CFG5 */
H10_MACROAPI_CSR31_ALLf,                      /* MACROAPI */
    H10_API_PLL_RATE2_PLL_CFG6f,             /* API_PLL_RATE2_PLL_CFG6 */
HILINK_H10_REG_FIELD_END
} HILINK_H10_REG_FIELD_E;

#endif
