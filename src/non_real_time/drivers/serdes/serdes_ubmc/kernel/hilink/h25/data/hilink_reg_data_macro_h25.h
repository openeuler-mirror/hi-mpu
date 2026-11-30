// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file contain all reg param
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#ifndef HILINK_REG_DATA_MACRO_H25_H
#define HILINK_REG_DATA_MACRO_H25_H

#include "hilink_reg_data_comm_h25.h"

#define CP_REG_OFFSET             0
#define CS_REG_OFFSET             0x400U
#define DS_REG_OFFSET             0x800U
#define ADAP_REG_OFFSET           0x400U
#define CSAPI_REG_OFFSET          0
#define DSAPI_REG_OFFSET          0x838U

/* reg addr */
#define    CP_CSR0r     ((CP_REG_OFFSET << 20) + CP_BASE + 0x0000) /* reg  default(0x00210101) */
#define    CP_CSR1r     ((CP_REG_OFFSET << 20) + CP_BASE + 0x0004) /* reg  default(0x00000000) */
#define    CP_CSR2r     ((CP_REG_OFFSET << 20) + CP_BASE + 0x0008) /* reg  default(0x40000000) */
#define    CP_CSR3r     ((CP_REG_OFFSET << 20) + CP_BASE + 0x000C) /* reg  default(0x00000000) */
#define    CP_CSR4r     ((CP_REG_OFFSET << 20) + CP_BASE + 0x0010) /* reg  default(0x00000000) */
#define    CP_CSR5r     ((CP_REG_OFFSET << 20) + CP_BASE + 0x0014) /* reg  default(0x00000000) */
#define    CP_CSR6r     ((CP_REG_OFFSET << 20) + CP_BASE + 0x0018) /* reg  default(0x00000000) */
#define    CP_CSR7r     ((CP_REG_OFFSET << 20) + CP_BASE + 0x001C) /* reg  default(0x00010000) */
#define    CP_CSR8r     ((CP_REG_OFFSET << 20) + CP_BASE + 0x0020) /* reg  default(0x00000000) */
#define    CP_CSR9r     ((CP_REG_OFFSET << 20) + CP_BASE + 0x0024) /* reg  default(0x00000000) */
#define    CP_CSR10r    ((CP_REG_OFFSET << 20) + CP_BASE + 0x0028) /* reg  default(0x00000000) */
#define    CP_CSR11r    ((CP_REG_OFFSET << 20) + CP_BASE + 0x002C) /* reg  default(0x00000000) */
#define    CP_CSR12r    ((CP_REG_OFFSET << 20) + CP_BASE + 0x0030) /* reg  default(0x00100000) */
#define    CP_CSR13r    ((CP_REG_OFFSET << 20) + CP_BASE + 0x0034) /* reg  default(0x0003FFF0) */
#define    CP_CSR14r    ((CP_REG_OFFSET << 20) + CP_BASE + 0x0038) /* reg  default(0x00000016) */
#define    CP_CSR15r    ((CP_REG_OFFSET << 20) + CP_BASE + 0x003C) /* reg  default(0x00000000) */
#define    CP_CSR16r    ((CP_REG_OFFSET << 20) + CP_BASE + 0x0040) /* reg  default(0x00108B80) */
#define    CP_CSR17r    ((CP_REG_OFFSET << 20) + CP_BASE + 0x0044) /* reg  default(0x00000098) */
#define    CP_CSR18r    ((CP_REG_OFFSET << 20) + CP_BASE + 0x0048) /* reg  default(0x00000000) */
#define    CP_CSR19r    ((CP_REG_OFFSET << 20) + CP_BASE + 0x004C) /* reg  default(0x00000000) */
#define    CP_CSR20r    ((CP_REG_OFFSET << 20) + CP_BASE + 0x0050) /* reg  default(0x00000000) */
#define    CP_CSR21r    ((CP_REG_OFFSET << 20) + CP_BASE + 0x0054) /* reg  default(0x0EF00008) */
#define    CP_CSR22r    ((CP_REG_OFFSET << 20) + CP_BASE + 0x0058) /* reg  default(0x00000000) */
#define    CP_CSR23r    ((CP_REG_OFFSET << 20) + CP_BASE + 0x005C) /* reg  default(0x0000001F) */
#define    CP_CSR24r    ((CP_REG_OFFSET << 20) + CP_BASE + 0x0060) /* reg  default(0x00000020) */
#define    CP_CSR25r    ((CP_REG_OFFSET << 20) + CP_BASE + 0x0064) /* reg  default(0x0000003F) */
#define    CP_CSR26r    ((CP_REG_OFFSET << 20) + CP_BASE + 0x0068) /* reg  default(0x00010000) */
#define    CP_CSR27r    ((CP_REG_OFFSET << 20) + CP_BASE + 0x006C) /* reg  default(0x00013FFF) */
#define    CP_CSR28r    ((CP_REG_OFFSET << 20) + CP_BASE + 0x0070) /* reg  default(0x00000000) */
#define    CP_CSR29r    ((CP_REG_OFFSET << 20) + CP_BASE + 0x0074) /* reg  default(0xFFFFFFFF) */
#define    CP_CSR30r    ((CP_REG_OFFSET << 20) + CP_BASE + 0x0078) /* reg  default(0x00000000) */
#define    CP_CSR31r    ((CP_REG_OFFSET << 20) + CP_BASE + 0x007C) /* reg  default(0x00000000) */
#define    CP_CSR32r    ((CP_REG_OFFSET << 20) + CP_BASE + 0x0080) /* reg  default(0x00000000) */
#define    CP_CSR33r    ((CP_REG_OFFSET << 20) + CP_BASE + 0x0084) /* reg  default(0x407FFFFF) */
#define    CP_CSR34r    ((CP_REG_OFFSET << 20) + CP_BASE + 0x0088) /* reg  default(0x00002008) */
#define    CP_CSR35r    ((CP_REG_OFFSET << 20) + CP_BASE + 0x008C) /* reg  default(0x00000000) */
#define    CP_CSR36r    ((CP_REG_OFFSET << 20) + CP_BASE + 0x0090) /* reg  default(0x00000000) */
#define    CP_CSR37r    ((CP_REG_OFFSET << 20) + CP_BASE + 0x0094) /* reg  default(0x00000000) */
#define    CP_CSR38r    ((CP_REG_OFFSET << 20) + CP_BASE + 0x0098) /* reg  default(0x00000000) */
#define    CP_CSR39r    ((CP_REG_OFFSET << 20) + CP_BASE + 0x009C) /* reg  default(0x00001FFF) */
#define    CP_CSR40r    ((CP_REG_OFFSET << 20) + CP_BASE + 0x00A0) /* reg  default(0x00000000) */
#define    CS_CSR0r     ((CS_REG_OFFSET << 20) + CS_BASE + 0x0000) /* reg  default(0x00000000) */
#define    CS_CSR1r     ((CS_REG_OFFSET << 20) + CS_BASE + 0x0004) /* reg  default(0x0000001F) */
#define    CS_CSR2r     ((CS_REG_OFFSET << 20) + CS_BASE + 0x0008) /* reg  default(0x0001069E) */
#define    CS_CSR3r     ((CS_REG_OFFSET << 20) + CS_BASE + 0x000C) /* reg  default(0x0002C000) */
#define    CS_CSR4r     ((CS_REG_OFFSET << 20) + CS_BASE + 0x0010) /* reg  default(0x0FF10204) */
#define    CS_CSR5r     ((CS_REG_OFFSET << 20) + CS_BASE + 0x0014) /* reg  default(0x00000000) */
#define    CS_CSR6r     ((CS_REG_OFFSET << 20) + CS_BASE + 0x0018) /* reg  default(0x0003FA80) */
#define    CS_CSR7r     ((CS_REG_OFFSET << 20) + CS_BASE + 0x001C) /* reg  default(0x01C00410) */
#define    CS_CSR8r     ((CS_REG_OFFSET << 20) + CS_BASE + 0x0020) /* reg  default(0x00C00410) */
#define    CS_CSR9r     ((CS_REG_OFFSET << 20) + CS_BASE + 0x0024) /* reg  default(0x00000000) */
#define    CS_CSR10r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0028) /* reg  default(0x00000000) */
#define    CS_CSR11r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x002C) /* reg  default(0x00000000) */
#define    CS_CSR12r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0030) /* reg  default(0x00000000) */
#define    CS_CSR13r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0034) /* reg  default(0x001F43E8) */
#define    CS_CSR14r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0038) /* reg  default(0x0FF0F081) */
#define    CS_CSR15r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x003C) /* reg  default(0x00000000) */
#define    CS_CSR16r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0040) /* reg  default(0x31000000) */
#define    CS_CSR17r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0044) /* reg  default(0x000C186A) */
#define    CS_CSR18r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0048) /* reg  default(0x000004B2) */
#define    CS_CSR19r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x004C) /* reg  default(0x00000000) */
#define    CS_CSR20r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0050) /* reg  default(0x003C0402) */
#define    CS_CSR21r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0054) /* reg  default(0x00081E02) */
#define    CS_CSR22r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0058) /* reg  default(0x00004034) */
#define    CS_CSR23r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x005C) /* reg  default(0x0000AA74) */
#define    CS_CSR24r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0060) /* reg  default(0x00140BF8) */
#define    CS_CSR25r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0064) /* reg  default(0x00000000) */
#define    CS_CSR26r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0068) /* reg  default(0x84800000) */
#define    CS_CSR27r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x006C) /* reg  default(0x00000000) */
#define    CS_CSR28r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0070) /* reg  default(0x00000000) */
#define    CS_CSR29r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0074) /* reg  default(0x00000000) */
#define    CS_CSR30r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0078) /* reg  default(0x00008040) */
#define    CS_CSR31r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x007C) /* reg  default(0x0177012C) */
#define    CS_CSR32r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0080) /* reg  default(0x00008200) */
#define    CS_CSR33r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0084) /* reg  default(0x03E81388) */
#define    CS_CSR34r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0088) /* reg  default(0x00200002) */
#define    CS_CSR35r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x008C) /* reg  default(0x00000000) */
#define    CS_CSR36r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0090) /* reg  default(0x00000000) */
#define    CS_CSR37r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0094) /* reg  default(0x0F000000) */
#define    CS_CSR38r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0098) /* reg  default(0x000A04F8) */
#define    CS_CSR39r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x009C) /* reg  default(0x00400000) */
#define    CS_CSR40r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x00A0) /* reg  default(0x04207F00) */
#define    CS_CSR41r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x00A4) /* reg  default(0x00000000) */
#define    CS_CSR42r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x00A8) /* reg  default(0x00000200) */
#define    CS_CSR43r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x00AC) /* reg  default(0x00640000) */
#define    CS_CSR44r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x00B0) /* reg  default(0x00000050) */
#define    CS_CSR45r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x00B4) /* reg  default(0x00000000) */
#define    CS_CSR46r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x00B8) /* reg  default(0x00000000) */
#define    CS_CSR47r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x00BC) /* reg  default(0x00000000) */
#define    CS_CSR48r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x00C0) /* reg  default(0x00000000) */
#define    CS_CSR49r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x00C4) /* reg  default(0x0000001F) */
#define    CS_CSR50r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x00C8) /* reg  default(0x00000000) */
#define    CS_CSR51r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x00CC) /* reg  default(0x00000000) */
#define    CS_CSR52r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x00D0) /* reg  default(0x00000000) */
#define    CS_CSR53r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x00D4) /* reg  default(0x00000000) */
#define    CS_CSR54r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x00D8) /* reg  default(0x00001000) */
#define    CS_CSR55r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x00DC) /* reg  default(0x0A800002) */
#define    CS_CSR56r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x00E0) /* reg  default(0x00000000) */
#define    CS_CSR57r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x00E4) /* reg  default(0x06306000) */
#define    CS_CSR58r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x00E8) /* reg  default(0x0020300F) */
#define    CS_CSR59r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x00EC) /* reg  default(0x0058C640) */
#define    CS_CSR60r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x00F0) /* reg  default(0x00000040) */
#define    CS_CSR61r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x00F4) /* reg  default(0x0000C000) */
#define    CS_CSR62r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x00F8) /* reg  default(0x00002A00) */
#define    CS_CSR63r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x00FC) /* reg  default(0x001F0000) */
#define    CS_CSR64r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0100) /* reg  default(0x00F00008) */
#define    CS_CSR65r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0104) /* reg  default(0x00000000) */
#define    CS_CSR66r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0108) /* reg  default(0x00000000) */
#define    TX_CSR0r     ((DS_REG_OFFSET << 20) + TX_BASE + 0x0000) /* reg  default(0x00000008) */
#define    TX_CSR1r     ((DS_REG_OFFSET << 20) + TX_BASE + 0x0004) /* reg  default(0x00000000) */
#define    TX_CSR2r     ((DS_REG_OFFSET << 20) + TX_BASE + 0x0008) /* reg  default(0x40000000) */
#define    TX_CSR3r     ((DS_REG_OFFSET << 20) + TX_BASE + 0x000C) /* reg  default(0x00000000) */
#define    TX_CSR4r     ((DS_REG_OFFSET << 20) + TX_BASE + 0x0010) /* reg  default(0x00000000) */
#define    TX_CSR5r     ((DS_REG_OFFSET << 20) + TX_BASE + 0x0014) /* reg  default(0x00000000) */
#define    TX_CSR6r     ((DS_REG_OFFSET << 20) + TX_BASE + 0x0018) /* reg  default(0x00000000) */
#define    TX_CSR7r     ((DS_REG_OFFSET << 20) + TX_BASE + 0x001C) /* reg  default(0x00010000) */
#define    TX_CSR8r     ((DS_REG_OFFSET << 20) + TX_BASE + 0x0020) /* reg  default(0x00000000) */
#define    TX_CSR9r     ((DS_REG_OFFSET << 20) + TX_BASE + 0x0024) /* reg  default(0x00000000) */
#define    TX_CSR10r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x0028) /* reg  default(0x00000000) */
#define    TX_CSR11r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x002C) /* reg  default(0x00000000) */
#define    TX_CSR12r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x0030) /* reg  default(0x00100000) */
#define    TX_CSR13r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x0034) /* reg  default(0x00000000) */
#define    TX_CSR14r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x0038) /* reg  default(0x00000000) */
#define    TX_CSR15r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x003C) /* reg  default(0x00000000) */
#define    TX_CSR16r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x0040) /* reg  default(0x00000000) */
#define    TX_CSR17r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x0044) /* reg  default(0x00000000) */
#define    TX_CSR18r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x0048) /* reg  default(0x00000000) */
#define    TX_CSR19r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x004C) /* reg  default(0x00000000) */
#define    TX_CSR20r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x0050) /* reg  default(0x09000000) */
#define    TX_CSR21r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x0054) /* reg  default(0x00000000) */
#define    TX_CSR22r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x0058) /* reg  default(0x0000007F) */
#define    TX_CSR23r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x005C) /* reg  default(0x00004F9E) */
#define    TX_CSR24r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x0060) /* reg  default(0x00000019) */
#define    TX_CSR25r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x0064) /* reg  default(0x1C000000) */
#define    TX_CSR26r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x0068) /* reg  default(0x007D03E8) */
#define    TX_CSR27r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x006C) /* reg  default(0x00258FA0) */
#define    TX_CSR28r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x0070) /* reg  default(0x00E00040) */
#define    TX_CSR29r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x0074) /* reg  default(0x00000000) */
#define    TX_CSR30r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x0078) /* reg  default(0x0FFFFFFF) */
#define    TX_CSR31r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x007C) /* reg  default(0x00000820) */
#define    TX_CSR32r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x0080) /* reg  default(0x00000000) */
#define    TX_CSR33r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x0084) /* reg  default(0x00000000) */
#define    TX_CSR34r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x0088) /* reg  default(0x00000000) */
#define    TX_CSR35r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x008C) /* reg  default(0x00000000) */
#define    TX_CSR36r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x0090) /* reg  default(0x00000000) */
#define    TX_CSR37r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x0094) /* reg  default(0x04207F00) */
#define    TX_CSR38r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x0098) /* reg  default(0x00000000) */
#define    TX_CSR39r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x009C) /* reg  default(0x00000200) */
#define    TX_CSR40r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x00A0) /* reg  default(0x00640000) */
#define    TX_CSR41r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x00A4) /* reg  default(0x00200050) */
#define    TX_CSR42r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x00A8) /* reg  default(0x00000000) */
#define    TX_CSR43r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x00AC) /* reg  default(0x00000000) */
#define    TX_CSR44r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x00B0) /* reg  default(0x00000000) */
#define    TX_CSR45r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x00B4) /* reg  default(0x000007FF) */
#define    TX_CSR46r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x00B8) /* reg  default(0x00000000) */
#define    TX_CSR47r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x00BC) /* reg  default(0x00000000) */
#define    TX_CSR48r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x00C0) /* reg  default(0x00000000) */
#define    TX_CSR49r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x00C4) /* reg  default(0x00000000) */
#define    TX_CSR50r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x00C8) /* reg  default(0x00000000) */
#define    TX_CSR51r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x00CC) /* reg  default(0x00000000) */
#define    TX_CSR52r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x00D0) /* reg  default(0x22000000) */
#define    TX_CSR53r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x00D4) /* reg  default(0x00000000) */
#define    TX_CSR54r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x00D8) /* reg  default(0x00801740) */
#define    TX_CSR55r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x00DC) /* reg  default(0x0FFFFFFF) */
#define    TX_CSR56r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x00E0) /* reg  default(0x00000000) */
#define    TX_CSR57r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x00E4) /* reg  default(0x3E500088) */
#define    TX_CSR58r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x00E8) /* reg  default(0x00000000) */
#define    TX_CSR59r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x00EC) /* reg  default(0x00000000) */
#define    TX_CSR60r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x00F0) /* reg  default(0x00004400) */
#define    TX_CSR61r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x00F4) /* reg  default(0x00063230) */
#define    TX_CSR62r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x00F8) /* reg  default(0x00012A00) */
#define    TX_CSR63r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x00FC) /* reg  default(0x00000000) */
#define    RX_CSR0r     ((DS_REG_OFFSET << 20) + RX_BASE + 0x0000) /* reg  default(0x00000000) */
#define    RX_CSR1r     ((DS_REG_OFFSET << 20) + RX_BASE + 0x0004) /* reg  default(0x00000000) */
#define    RX_CSR2r     ((DS_REG_OFFSET << 20) + RX_BASE + 0x0008) /* reg  default(0x40000000) */
#define    RX_CSR3r     ((DS_REG_OFFSET << 20) + RX_BASE + 0x000C) /* reg  default(0x00000000) */
#define    RX_CSR4r     ((DS_REG_OFFSET << 20) + RX_BASE + 0x0010) /* reg  default(0x00000000) */
#define    RX_CSR5r     ((DS_REG_OFFSET << 20) + RX_BASE + 0x0014) /* reg  default(0x00000000) */
#define    RX_CSR6r     ((DS_REG_OFFSET << 20) + RX_BASE + 0x0018) /* reg  default(0x00000000) */
#define    RX_CSR7r     ((DS_REG_OFFSET << 20) + RX_BASE + 0x001C) /* reg  default(0x00010000) */
#define    RX_CSR8r     ((DS_REG_OFFSET << 20) + RX_BASE + 0x0020) /* reg  default(0x00000000) */
#define    RX_CSR9r     ((DS_REG_OFFSET << 20) + RX_BASE + 0x0024) /* reg  default(0x00000000) */
#define    RX_CSR10r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0028) /* reg  default(0x00000000) */
#define    RX_CSR11r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x002C) /* reg  default(0x00000000) */
#define    RX_CSR12r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0030) /* reg  default(0x00100000) */
#define    RX_CSR13r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0034) /* reg  default(0x00000000) */
#define    RX_CSR14r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0038) /* reg  default(0x0000000A) */
#define    RX_CSR15r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x003C) /* reg  default(0x00000000) */
#define    RX_CSR16r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0040) /* reg  default(0x00000000) */
#define    RX_CSR17r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0044) /* reg  default(0x00000000) */
#define    RX_CSR18r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0048) /* reg  default(0x12000000) */
#define    RX_CSR19r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x004C) /* reg  default(0x00000000) */
#define    RX_CSR20r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0050) /* reg  default(0x00000000) */
#define    RX_CSR21r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0054) /* reg  default(0x00003800) */
#define    RX_CSR22r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0058) /* reg  default(0x000000FF) */
#define    RX_CSR23r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x005C) /* reg  default(0x00000000) */
#define    RX_CSR24r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0060) /* reg  default(0x01818000) */
#define    RX_CSR25r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0064) /* reg  default(0x08002606) */
#define    RX_CSR26r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0068) /* reg  default(0x00000000) */
#define    RX_CSR27r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x006C) /* reg  default(0x00000011) */
#define    RX_CSR28r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0070) /* reg  default(0x00000000) */
#define    RX_CSR29r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0074) /* reg  default(0x00000000) */
#define    RX_CSR30r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0078) /* reg  default(0x00007E08) */
#define    RX_CSR31r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x007C) /* reg  default(0x0000000C) */
#define    RX_CSR32r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0080) /* reg  default(0x040401CE) */
#define    RX_CSR33r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0084) /* reg  default(0x00000000) */
#define    RX_CSR34r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0088) /* reg  default(0x00000000) */
#define    RX_CSR35r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x008C) /* reg  default(0x00000000) */
#define    RX_CSR36r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0090) /* reg  default(0x00000000) */
#define    RX_CSR37r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0094) /* reg  default(0x00000000) */
#define    RX_CSR38r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0098) /* reg  default(0x00000000) */
#define    RX_CSR39r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x009C) /* reg  default(0x00000012) */
#define    RX_CSR40r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x00A0) /* reg  default(0x00000000) */
#define    RX_CSR41r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x00A4) /* reg  default(0x00000000) */
#define    RX_CSR42r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x00A8) /* reg  default(0x00000000) */
#define    RX_CSR43r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x00AC) /* reg  default(0x00000000) */
#define    RX_CSR44r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x00B0) /* reg  default(0x000000A8) */
#define    RX_CSR45r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x00B4) /* reg  default(0x00000000) */
#define    RX_CSR46r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x00B8) /* reg  default(0x05400000) */
#define    RX_CSR47r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x00BC) /* reg  default(0x00000000) */
#define    RX_CSR48r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x00C0) /* reg  default(0x80000000) */
#define    RX_CSR49r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x00C4) /* reg  default(0x00000000) */
#define    RX_CSR50r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x00C8) /* reg  default(0x00000000) */
#define    RX_CSR51r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x00CC) /* reg  default(0x00000000) */
#define    RX_CSR52r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x00D0) /* reg  default(0x00000000) */
#define    RX_CSR53r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x00D4) /* reg  default(0x00000000) */
#define    RX_CSR54r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x00D8) /* reg  default(0x00000000) */
#define    RX_CSR55r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x00DC) /* reg  default(0x00000000) */
#define    RX_CSR56r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x00E0) /* reg  default(0x00000000) */
#define    RX_CSR57r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x00E4) /* reg  default(0x00000000) */
#define    RX_CSR58r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x00E8) /* reg  default(0x00000000) */
#define    RX_CSR59r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x00EC) /* reg  default(0x0007F000) */
#define    RX_CSR60r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x00F0) /* reg  default(0x0000000A) */
#define    RX_CSR61r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x00F4) /* reg  default(0x00000000) */
#define    RX_CSR62r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x00F8) /* reg  default(0x00000000) */
#define    RX_CSR63r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0FC) /* reg  default(0x00000000) */
#define    RX_CSR64r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0100) /* reg  default(0x00000000) */
#define    RX_CSR65r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0104) /* reg  default(0x0000152A) */
#define    RX_CSR66r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0108) /* reg  default(0x054A952A) */
#define    RX_CSR67r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x010C) /* reg  default(0x054A952A) */
#define    RX_CSR68r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0110) /* reg  default(0x054A952A) */
#define    RX_CSR69r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0114) /* reg  default(0x00005555) */
#define    RX_CSR70r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0118) /* reg  default(0x55555555) */
#define    RX_CSR71r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x011C) /* reg  default(0x00000000) */
#define    RX_CSR72r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0120) /* reg  default(0x00000000) */
#define    RX_CSR73r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0124) /* reg  default(0x000003FF) */
#define    RX_CSR74r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0128) /* reg  default(0x00000000) */
#define    RX_CSR75r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x012C) /* reg  default(0x00000000) */
#define    RX_CSR76r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0130) /* reg  default(0x00000000) */
#define    RX_CSR77r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0134) /* reg  default(0x00000000) */
#define    RX_CSR78r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0138) /* reg  default(0x00000000) */
#define    RX_CSR79r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x013C) /* reg  default(0x00000000) */
#define    RX_CSR80r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0140) /* reg  default(0x00000000) */
#define    RX_CSR81r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0144) /* reg  default(0x0000A800) */
#define    RX_CSR82r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0148) /* reg  default(0x00000000) */
#define    RX_CSR83r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x014C) /* reg  default(0x00000000) */
#define    RX_CSR84r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0150) /* reg  default(0x00000000) */
#define    RX_CSR85r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0154) /* reg  default(0x00000000) */
#define    RX_CSR86r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0158) /* reg  default(0x001BA38F) */
#define    RX_CSR87r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x015C) /* reg  default(0x02C00000) */
#define    RX_CSR88r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0160) /* reg  default(0x00000000) */
#define    RX_CSR89r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0164) /* reg  default(0x04027702) */
#define    RX_CSR90r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0168) /* reg  default(0x0F5100CC) */
#define    RX_CSR91r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x016C) /* reg  default(0x1620199D) */
#define    RX_CSR92r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0170) /* reg  default(0x0192BE80) */
#define    RX_CSR93r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0174) /* reg  default(0x152A152A) */
#define    RX_CSR94r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0178) /* reg  default(0x152A152A) */
#define    RX_CSR95r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x017C) /* reg  default(0x152A152A) */
#define    RX_CSR96r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0180) /* reg  default(0x152A152A) */
#define    RX_CSR97r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0184) /* reg  default(0x152A152A) */
#define    RX_CSR98r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0188) /* reg  default(0x152A152A) */
#define    RX_CSR99r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x018C) /* reg  default(0x152A152A) */
#define    RX_CSR100r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x0190) /* reg  default(0x55555555) */
#define    RX_CSR101r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x0194) /* reg  default(0x55555555) */
#define    RX_CSR102r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x0198) /* reg  default(0x00C00000) */
#define    RX_CSR103r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x019C) /* reg  default(0x00000000) */
#define    RX_CSR104r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x01A0) /* reg  default(0x0008E3C0) */
#define    RX_CSR105r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x01A4) /* reg  default(0x00000010) */
#define    RX_CSR106r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x01A8) /* reg  default(0x00022180) */
#define    RX_CSR107r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x01AC) /* reg  default(0x00011000) */

/* API */
#define TOPAPI_CSR0r        ((CSAPI_REG_OFFSET << 20) + TOPAPI_BASE + 0x0)
#define TOPAPI_CSR1r        ((CSAPI_REG_OFFSET << 20) + TOPAPI_BASE + 0x4)
#define CSAPI_CSR0r         ((CSAPI_REG_OFFSET << 20) + CSAPI_BASE + 0x0)
#define CSAPI_CSR1r         ((CSAPI_REG_OFFSET << 20) + CSAPI_BASE + 0x4)
#define CSAPI_CSR2r         ((CSAPI_REG_OFFSET << 20) + CSAPI_BASE + 0x8)
#define CSAPI_CSR3r         ((CSAPI_REG_OFFSET << 20) + CSAPI_BASE + 0xc)
#define CSAPI_CSR4r         ((CSAPI_REG_OFFSET << 20) + CSAPI_BASE + 0x10)
#define CSAPI_CSR5r         ((CSAPI_REG_OFFSET << 20) + CSAPI_BASE + 0x14)
#define CSAPI_CSR6r         ((CSAPI_REG_OFFSET << 20) + CSAPI_BASE + 0x18)
#define DSAPI_CSR0r         ((DSAPI_REG_OFFSET << 20) + DSAPI_BASE + 0x0)
#define DSAPI_CSR1r         ((DSAPI_REG_OFFSET << 20) + DSAPI_BASE + 0x4)
#define DSAPI_CSR2r         ((DSAPI_REG_OFFSET << 20) + DSAPI_BASE + 0x8)
#define DSAPI_CSR3r         ((DSAPI_REG_OFFSET << 20) + DSAPI_BASE + 0xc)
#define DSAPI_CSR4r         ((DSAPI_REG_OFFSET << 20) + DSAPI_BASE + 0x10)
#define DSAPI_CSR5r         ((DSAPI_REG_OFFSET << 20) + DSAPI_BASE + 0x14)
#define DSAPI_CSR6r         ((DSAPI_REG_OFFSET << 20) + DSAPI_BASE + 0x18)
#define DSAPI_CSR7r         ((DSAPI_REG_OFFSET << 20) + DSAPI_BASE + 0x1c)
#define DSAPI_CSR8r         ((DSAPI_REG_OFFSET << 20) + DSAPI_BASE + 0x20)
#define DSAPI_CSR9r         ((DSAPI_REG_OFFSET << 20) + DSAPI_BASE + 0x24)
#define DSAPI_CSR10r        ((DSAPI_REG_OFFSET << 20) + DSAPI_BASE + 0x28)
#define DSAPI_CSR11r        ((DSAPI_REG_OFFSET << 20) + DSAPI_BASE + 0x2c)
#define DSAPI_CSR12r        ((DSAPI_REG_OFFSET << 20) + DSAPI_BASE + 0x30)
#define DSAPI_CSR13r        ((DSAPI_REG_OFFSET << 20) + DSAPI_BASE + 0x34)
#define ABISTAPI_CSR0r      ((CSAPI_REG_OFFSET << 20) + ABISTAPI_BASE + 0x0)
#define ABISTAPI_CSR1r      ((CSAPI_REG_OFFSET << 20) + ABISTAPI_BASE + 0x4)
#define ABISTAPI_CSR2r      ((CSAPI_REG_OFFSET << 20) + ABISTAPI_BASE + 0x8)
#define ABISTAPI_CSR3r      ((CSAPI_REG_OFFSET << 20) + ABISTAPI_BASE + 0xc)
#define ABISTAPI_CSR4r      ((CSAPI_REG_OFFSET << 20) + ABISTAPI_BASE + 0x10)
#define ABISTAPI_CSR5r      ((CSAPI_REG_OFFSET << 20) + ABISTAPI_BASE + 0x14)
#define ABISTAPI_CSR6r      ((CSAPI_REG_OFFSET << 20) + ABISTAPI_BASE + 0x18)
#define ROMAPI_CSR0r        ((CSAPI_REG_OFFSET << 20) + ROMAPI_BASE + 0x0)
#define ROMAPI_CSR1r        ((CSAPI_REG_OFFSET << 20) + ROMAPI_BASE + 0x4)
#define ROMAPI_CSR2r        ((CSAPI_REG_OFFSET << 20) + ROMAPI_BASE + 0x8)
#define ROMAPI_CSR3r        ((CSAPI_REG_OFFSET << 20) + ROMAPI_BASE + 0xc)
#define ROMAPI_CSR4r        ((CSAPI_REG_OFFSET << 20) + ROMAPI_BASE + 0x10)
#define ROMAPI_CSR5r        ((CSAPI_REG_OFFSET << 20) + ROMAPI_BASE + 0x14)
#define ROMAPI_CSR6r        ((CSAPI_REG_OFFSET << 20) + ROMAPI_BASE + 0x18)
#define ROMAPI_CSR7r        ((CSAPI_REG_OFFSET << 20) + ROMAPI_BASE + 0x1c)
#define MACROAPI_CSR0r      ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x0)
#define MACROAPI_CSR1r      ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x4)
#define MACROAPI_CSR2r      ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x8)
#define MACROAPI_CSR3r      ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0xc)
#define MACROAPI_CSR4r      ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x10)
#define MACROAPI_CSR5r      ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x14)
#define MACROAPI_CSR6r      ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x18)
#define MACROAPI_CSR7r      ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x1c)
#define TOPFSMAPI_CSR0r     ((CSAPI_REG_OFFSET << 20) + TOPFSMAPI_BASE + 0x0)
#define TOPFSMAPI_CSR1r     ((CSAPI_REG_OFFSET << 20) + TOPFSMAPI_BASE + 0x4)
#define TOPFSMAPI_CSR2r     ((CSAPI_REG_OFFSET << 20) + TOPFSMAPI_BASE + 0x8)
#define TOPFSMAPI_CSR3r     ((CSAPI_REG_OFFSET << 20) + TOPFSMAPI_BASE + 0xc)
#define TOPFSMAPI_CSR4r     ((CSAPI_REG_OFFSET << 20) + TOPFSMAPI_BASE + 0x10)
#define TOPFSMAPI_CSR5r     ((CSAPI_REG_OFFSET << 20) + TOPFSMAPI_BASE + 0x14)
#define TOPFSMAPI_CSR6r     ((CSAPI_REG_OFFSET << 20) + TOPFSMAPI_BASE + 0x18)
#define TOPFSMAPI_CSR7r     ((CSAPI_REG_OFFSET << 20) + TOPFSMAPI_BASE + 0x1c)
#define TOPFSMAPI_CSR8r     ((CSAPI_REG_OFFSET << 20) + TOPFSMAPI_BASE + 0x20)
#define TOPFSMAPI_CSR9r     ((CSAPI_REG_OFFSET << 20) + TOPFSMAPI_BASE + 0x24)
#define TOPFSMAPI_CSR10r    ((CSAPI_REG_OFFSET << 20) + TOPFSMAPI_BASE + 0x28)
#define TOPFSMAPI_CSR11r    ((CSAPI_REG_OFFSET << 20) + TOPFSMAPI_BASE + 0x2c)
#define TOPFSMAPI_CSR12r    ((CSAPI_REG_OFFSET << 20) + TOPFSMAPI_BASE + 0x30)
#define TOPFSMAPI_CSR13r    ((CSAPI_REG_OFFSET << 20) + TOPFSMAPI_BASE + 0x34)
#define DSFSMAPI_CSR0r      ((DSAPI_REG_OFFSET << 20) + DSFSMAPI_BASE + 0x0)
#define DSFSMAPI_CSR1r      ((DSAPI_REG_OFFSET << 20) + DSFSMAPI_BASE + 0x4)
#define DSFSMAPI_CSR2r      ((DSAPI_REG_OFFSET << 20) + DSFSMAPI_BASE + 0x8)
#define DSFSMAPI_CSR3r      ((DSAPI_REG_OFFSET << 20) + DSFSMAPI_BASE + 0xc)
#define DSFSMAPI_CSR4r      ((DSAPI_REG_OFFSET << 20) + DSFSMAPI_BASE + 0x10)
#define DSFSMAPI_CSR5r      ((DSAPI_REG_OFFSET << 20) + DSFSMAPI_BASE + 0x14)
#define DSFSMAPI_CSR6r      ((DSAPI_REG_OFFSET << 20) + DSFSMAPI_BASE + 0x18)
#define DSFSMAPI_CSR7r      ((DSAPI_REG_OFFSET << 20) + DSFSMAPI_BASE + 0x1c)
#define DSFSMAPI_CSR8r      ((DSAPI_REG_OFFSET << 20) + DSFSMAPI_BASE + 0x20)
#define DSFSMAPI_CSR9r      ((DSAPI_REG_OFFSET << 20) + DSFSMAPI_BASE + 0x24)
#define DSFSMAPI_CSR10r     ((DSAPI_REG_OFFSET << 20) + DSFSMAPI_BASE + 0x28)
#define DSFSMAPI_CSR11r     ((DSAPI_REG_OFFSET << 20) + DSFSMAPI_BASE + 0x2c)
#define DSFSMAPI_CSR12r     ((DSAPI_REG_OFFSET << 20) + DSFSMAPI_BASE + 0x30)
#define DSFSMAPI_CSR13r     ((DSAPI_REG_OFFSET << 20) + DSFSMAPI_BASE + 0x34)

#define ADAP_CSR0r          ((ADAP_REG_OFFSET << 20) + ADAP_BASE + 0x0000) /* reg  default(0x00000408) */
#define ADAP_CSR1r          ((ADAP_REG_OFFSET << 20) + ADAP_BASE + 0x0004) /* reg  default(0x00000000) */
#define ADAP_CSR2r          ((ADAP_REG_OFFSET << 20) + ADAP_BASE + 0x0008) /* reg  default(0x00000000) */
#define ADAP_CSR3r          ((ADAP_REG_OFFSET << 20) + ADAP_BASE + 0x000C) /* reg  default(0x00000000) */
#define ADAP_CSR4r          ((ADAP_REG_OFFSET << 20) + ADAP_BASE + 0x0010) /* reg  default(0x00000000) */
#define ADAP_CSR5r          ((ADAP_REG_OFFSET << 20) + ADAP_BASE + 0x0014) /* reg  default(0x00000000) */
#define ADAP_CSR6r          ((ADAP_REG_OFFSET << 20) + ADAP_BASE + 0x0018) /* reg  default(0x00000000) */
#define ADAP_CSR7r          ((ADAP_REG_OFFSET << 20) + ADAP_BASE + 0x001C) /* reg  default(0x00000000) */
#define ADAP_CSR8r          ((ADAP_REG_OFFSET << 20) + ADAP_BASE + 0x0020) /* reg  default(0x00000000) */
#define ADAP_CSR9r          ((ADAP_REG_OFFSET << 20) + ADAP_BASE + 0x0024) /* reg  default(0x00000000) */
#define ADAP_CSR10r         ((ADAP_REG_OFFSET << 20) + ADAP_BASE + 0x0028) /* reg  default(0x00000000) */
#define ADAP_CSR11r         ((ADAP_REG_OFFSET << 20) + ADAP_BASE + 0x002C) /* reg  default(0x00000000) */
#define ADAP_CSR12r         ((ADAP_REG_OFFSET << 20) + ADAP_BASE + 0x0030) /* reg  default(0x00707540) */
#define ADAP_CSR13r         ((ADAP_REG_OFFSET << 20) + ADAP_BASE + 0x0034) /* reg  default(0x003055C0) */
#define ADAP_CSR14r         ((ADAP_REG_OFFSET << 20) + ADAP_BASE + 0x0038) /* reg  default(0x00000700) */
#define ADAP_CSR15r         ((ADAP_REG_OFFSET << 20) + ADAP_BASE + 0x003C) /* reg  default(0x00000000) */

#define H25_CP_CSR0_ALLf                        0xffffffff /* reg,default=0x00210101 */
#define H25_CS_NUMf                             0x06000000 /* field,bit[26:25],RO,default=0x0 */
#define H25_DDS_NUMf                            0x01c00000 /* field,bit[24:22],RO,default=0x0 */
#define H25_SERDES_TYPEf                        0x00380000 /* field,bit[21:19],RO,default=0x4 */
#define H25_MACRO_RATEf                         0x00070000 /* field,bit[18:16],RO,default=0x1 */
#define H25_MACRO_TYPEf                         0x0000fc00 /* field,bit[15:10],RO,default=0x00 */
#define H25_MACRO_FOUNDRYf                      0x00000300 /* field,bit[9:8],RO,default=0x1 */
#define H25_MACRO_TECHNODEf                     0x000000e0 /* field,bit[7:5],RO,default=0x0 */
#define H25_MACRO_CPDIGREVf                     0x0000001f /* field,bit[4:0],RO,default=0x01 */
#define H25_CP_CSR1_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H25_TOP_FSM_OPERAND_Lf                  0xffff0000 /* field,bit[31:16],RWW,default=0x0000 */
#define H25_TOP_FSM_OPERAND_Rf                  0x0000ffff /* field,bit[15:0],RWW,default=0x0000 */
#define H25_CP_CSR2_ALLf                        0xffffffff /* reg,default=0x40000000 */
#define H25_TOP_FSM_PAGE_SELf                   0x70000000 /* field,bit[30:28],RO,default=0x4 */
#define H25_TOP_FSM_SRAM_OFST_ADDRf             0x0fffc000 /* field,bit[27:14],RW,default=0x0000 */
#define H25_TOP_FSM_CSR_OFST_ADDRf              0x00003fff /* field,bit[13:0],RO,default=0x0000 */
#define H25_CP_CSR3_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H25_TOP_FSM_STARTf                      0x00004000 /* field,bit[14:14],RWW,default=0x0 */
#define H25_TOP_FSM_START_ADDRf                 0x00003fff /* field,bit[13:0],RW,default=0x0000 */
#define H25_CP_CSR4_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H25_TOP_FSM_CALC_RESULTf                0xffffffff /* field,bit[31:0],RO,default=0x00000000 */
#define H25_CP_CSR5_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H25_TOP_FSM_OPERATE_DATAf               0xffffffff /* field,bit[31:0],RO,default=0x00000000 */
#define H25_CP_CSR6_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H25_TOP_FSM_OPERATE_ADDRf               0xffff8000 /* field,bit[31:15],RO,default=0x00000 */
#define H25_TOP_FSM_CMD_POINTERf                0x00003fff /* field,bit[13:0],RO,default=0x0000 */
#define H25_CP_CSR7_ALLf                        0xffffffff /* reg,default=0x00010000 */
#define H25_TOP_FSM_OPERATE_MASKf               0xffc00000 /* field,bit[31:22],RO,default=0x000 */
#define H25_TOP_FSM_OPERATORf                   0x001e0000 /* field,bit[20:17],RO,default=0x0 */
#define H25_TOP_FSM_DONEf                       0x00010000 /* field,bit[16:16],RO,default=0x1 */
#define H25_TOP_FSM_CMDf                        0x0000ff00 /* field,bit[15:8],RO,default=0x00 */
#define H25_TOP_FSM_STATUSf                     0x00000003 /* field,bit[1:0],RO,default=0x0 */
#define H25_CP_CSR8_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H25_TOP_FSM_STACK_ADDR1f                0x0fffc000 /* field,bit[27:14],RO,default=0x0000 */
#define H25_TOP_FSM_STACK_ADDR0f                0x00003fff /* field,bit[13:0],RO ,default=0x0000 */
#define H25_CP_CSR9_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H25_TOP_FSM_STACK_ADDR3f                0x0fffc000 /* field,bit[27:14],RO,default=0x0000 */
#define H25_TOP_FSM_STACK_ADDR2f                0x00003fff /* field,bit[13:0],RO ,default=0x0000 */
#define H25_CP_CSR10_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_TOP_FSM_VARIABLE_Af                 0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H25_CP_CSR11_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_TOP_FSM_VARIABLE_Bf                 0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H25_CP_CSR12_ALLf                       0xffffffff /* reg,default=0x00100000 */
#define H25_TOP_FSM_HOLD_ENf                    0x00100000 /* field,bit[20:20],RWW,default=0x1 */
#define H25_TOP_FSM_STEP_DEBUGf                 0x00080000 /* field,bit[19:19],RW,default=0x0 */
#define H25_TOP_FSM_CLRf                        0x00040000 /* field,bit[18:18],RW,default=0x0 */
#define H25_TOP_FSM_TIMER_EXPf                  0x0003c000 /* field,bit[17:14],RW,default=0x0 */
#define H25_TOP_FSM_TIMER_BASEf                 0x00003fff /* field,bit[13:0],RW,default=0x0000 */
#define H25_CP_CSR13_ALLf                       0xffffffff /* reg,default=0x0003FFF0 */
#define H25_SRAM_MAX_ADDRf                      0x0003fff0 /* field,bit[17:4],RW,default=0x3FFF */
#define H25_CORE_FREQf                          0x0000000f /* field,bit[3:0],RW,default=0x0 */
#define H25_CP_CSR14_ALLf                       0xffffffff /* reg,default=0x00000016 */
#define H25_TOP_FSM_CLR_ENf                     0x00800000 /* field,bit[23],RWW,default=0x0 */
#define H25_TOP_FSM_WAIT_FLAG_CTRLf             0x00700000 /* field,bit[22:20],RW,default=0x0 */
#define H25_INIT_REQ_ENf                        0x000c0000 /* field,bit[19:18],RW,default=0x0 */
#define H25_PLL1_REQ_ENf                        0x00030000 /* field,bit[17:16],RW,default=0x0 */
#define H25_PLL0_REQ_ENf                        0x0000c000 /* field,bit[15:14],RW,default=0x0 */
#define H25_TOP_FSM_REQ_START_ADDRf             0x00003fff /* field,bit[13:0],RW,default=0x0016 */
#define H25_CP_CSR15_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RV_INIT_REQ_INTf                    0x00080000 /* field,bit[19],RWW,default=0x0 */
#define H25_RV_PLL1_REQ_INTf                    0x00040000 /* field,bit[18],RWW,default=0x0 */
#define H25_RV_PLL0_REQ_INTf                    0x00020000 /* field,bit[17],RWW,default=0x0 */
#define H25_ALL_SLICE_INIT_REQf                 0x00010000 /* field,bit[16:16],RO,default=0x0 */
#define H25_ALL_SLICE_PLL1_REQf                 0x00008000 /* field,bit[15:15],RO,default=0x0 */
#define H25_ALL_SLICE_PLL0_REQf                 0x00004000 /* field,bit[14:14],RO,default=0x0 */
#define H25_TOP_CURR_RXX_FSM_INT1f              0x00003c00 /* field,bit[13:10],RO,default=0x0 */
#define H25_TOP_CURR_TXX_FSM_INT0f              0x000003c0 /* field,bit[9:6],RO,default=0x0 */
#define H25_TOP_FSM_CURR_FWf                    0x0000003f /* field,bit[5:0],RO,default=0x00 */
#define H25_CP_CSR16_ALLf                       0xffffffff /* reg,default=0x00108B80 */
#define H25_CP_DTB_SELf                         0x03c00000 /* field,bit[25:22],RW,default=0x0 */
#define H25_CP_CS_CALIB_SELf                    0x00200000 /* field,bit[21],RW,default=0x0 */
#define H25_CPDFX_CLK_SOFT_RSTNf                0x00100000 /* field,bit[20],RW,default=0x1 */
#define H25_CPDFX_CLK_ENf                       0x00080000 /* field,bit[19],RW,default=0x0 */
#define H25_CPDFX_LFDATA_TEST_ENf               0x00040000 /* field,bit[18],RW,default=0x0 */
#define H25_CPDFX_HIGH_LENGTHf                  0x0003c000 /* field,bit[17:14],RW,default=0x2 */
#define H25_CPDFX_LOW_LENGTHf                   0x00003c00 /* field,bit[13:10],RW,default=0x2 */
#define H25_PCS_WAIT_TIME_THf                   0x00000380 /* field,bit[9:7],RW,default=0x7 */
#define H25_WSRAM_BYTE_MASK_ENABLEf             0x00000040 /* field,bit[6],RW,default=0x0 */
#define H25_CP_SRAM1_RETURN_CNTf                0x00000038 /* field,bit[5:3],RW,default=0x0 */
#define H25_CP_SRAM0_RETURN_CNTf                0x00000007 /* field,bit[2:0],RW,default=0x0 */
#define H25_CP_CSR17_ALLf                       0xffffffff /* reg,default=0x00000098 */
#define H25_RV_CP_FSM_INTf                      0x00001e00 /* field,bit[12:9],RW,default=0x0 */
#define H25_RV_TIMER_INT_REQf                   0x00000100 /* field,bit[8:8],RWW,default=0x0 */
#define H25_RV_TIMER_INT_REQ_MASKf              0x00000080 /* field,bit[7:7],RW,default=0x1 */
#define H25_RV_WDOG_RST_BYPASSf                 0x00000010 /* field,bit[4:4],RW,default=0x1 */
#define H25_RV_INT_MODEf                        0x00000008 /* field,bit[3:3],RW,default=0x1 */
#define H25_CP_CSR18_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_CP_SPARE0f                          0x00000001 /* field,bit[0:0],RW,default=0x00000000 */
#define H25_CP_CSR19_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_CP_SPARE1f                          0xf0000000 /* field,bit[31:28],RW,default=0x00000000 */
#define H25_CP_CSR20_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_CP_SPARE2f                          0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H25_CP_CSR21_ALLf                       0xffffffff /* reg,default=0x0EF00008 */
#define H25_RV_CLK_ENf                          0x80000000 /* field,bit[31],RW,default=0x0 */
#define H25_RV_TIMER_CLK_ENf                    0x40000000 /* field,bit[30],RW,default=0x0 */
#define H25_RV_WDOG_CLK_ENf                     0x20000000 /* field,bit[29],RW,default=0x0 */
#define H25_RV_CLK_SOFT_RSTNf                   0x10000000 /* field,bit[28],RW,default=0x0 */
#define H25_RV_TIMER_CLK_SOFT_RSTNf             0x08000000 /* field,bit[27],RW,default=0x1 */
#define H25_RV_WDOG_CLK_SOFT_RSTNf              0x04000000 /* field,bit[26],RW,default=0x1 */
#define H25_TOP_FSM_SOFT_RSTNf                  0x02000000 /* field,bit[25],RW,default=0x1 */
#define H25_TOP_FSM_CLK_ENf                     0x01000000 /* field,bit[24],RW,default=0x0 */
#define H25_PHY_MCLK_ENf                        0x00c00000 /* field,bit[23:22],RW,default=0x3 */
#define H25_PHY_SYS_CLK_ENf                     0x00300000 /* field,bit[21:20],RW,default=0x3 */
#define H25_CORE_CLK_DIVf                       0x00080000 /* field,bit[19:19],RW,default=0x0 */
#define H25_PHY_MCLK_DIVf                       0x00078000 /* field,bit[18:15],RW,default=0x0 */
#define H25_RV_TIMER_CLK_DIVf                   0x000003c0 /* field,bit[9:6],RW,default=0x0 */
#define H25_MCLK_CLK_SELf                       0x00000030 /* field,bit[5:4],RW,default=0x0 */
#define H25_MCLK_SOURCE_SELf                    0x0000000c /* field,bit[3:2],RW,default=0x2 */
#define H25_CORE_CLK_SELf                       0x00000003 /* field,bit[1:0],RW,default=0x0 */
#define H25_CP_CSR22_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_ITCM_RGN_START_ADDRf                0x000fffff /* field,bit[19:0],RW,default=0x00000 */
#define H25_CP_CSR23_ALLf                       0xffffffff /* reg,default=0x0000001F */
#define H25_ITCM_RGN_END_ADDRf                  0x000fffff /* field,bit[19:0],RW,default=0x0001F */
#define H25_CP_CSR24_ALLf                       0xffffffff /* reg,default=0x00000020 */
#define H25_DTCM_RGN_START_ADDRf                0x000fffff /* field,bit[19:0],RW,default=0x00020 */
#define H25_CP_CSR25_ALLf                       0xffffffff /* reg,default=0x0000003F */
#define H25_DTCM_RGN_END_ADDRf                  0x000fffff /* field,bit[19:0],RW,default=0x0003F */
#define H25_CP_CSR26_ALLf                       0xffffffff /* reg,default=0x00010000 */
#define H25_AHB_RGN_START_ADDRf                 0x000fffff /* field,bit[19:0],RW,default=0x10000 */
#define H25_CP_CSR27_ALLf                       0xffffffff /* reg,default=0x00013FFF */
#define H25_AHB_RGN_END_ADDRf                   0x000fffff /* field,bit[19:0],RW,default=0x13FFF */
#define H25_CP_CSR28_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_POR_RST_PCf                         0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H25_CP_CSR29_ALLf                       0xffffffff /* reg,default=0xFFFFFFFF */
#define H25_TIMER_THRf                          0xffffffff /* field,bit[31:0],RW,default=0xFFFFFFFF */
#define H25_CP_CSR30_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_TIMER_CNTf                          0xffffffff /* field,bit[31:0],RO,default=0x00000000 */
#define H25_CP_CSR31_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_CORE_IRF_STACK_POINTERf             0xffffffff /* field,bit[31:0],RO,default=0x00000000 */
#define H25_CP_CSR32_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_CORE_PCf                            0xffffffff /* field,bit[31:0],RO,default=0x00000000 */
#define H25_CP_CSR33_ALLf                       0xffffffff /* reg,default=0x407FFFFF */
#define H25_CORE_WAITf                          0x40000000 /* field,bit[30:30],RW,default=0x1 */
#define H25_TIMER_STARTf                        0x20000000 /* field,bit[29:29],RW,default=0x0 */
#define H25_TIMER_STOPf                         0x10000000 /* field,bit[28:28],RW,default=0x0 */
#define H25_WDOG_ENAf                           0x08000000 /* field,bit[27:27],RW,default=0x0 */
#define H25_WDOG_LOADf                          0x04000000 /* field,bit[26:26],RW,default=0x0 */
#define H25_CORE_SLEEP_MODEf                    0x02000000 /* field,bit[25:25],RO,default=0x0 */
#define H25_CORE_DEBUG_MODEf                    0x01000000 /* field,bit[24:24],RO,default=0x0 */
#define H25_CODE_HARD_FAULT_MODEf               0x00800000 /* field,bit[23:23],RO,default=0x0 */
#define H25_WDOG_LOAD_DATAf                     0x007fffff /* field,bit[22:0],RW,default=0x7FFFFF */
#define H25_CP_CSR34_ALLf                       0xffffffff /* reg,default=0x00002008 */
#define H25_HVCC_VOLTAGE_SEL_FROMCPf            0x00100000 /* field,bit[20],RW,default=0x0 */
#define H25_CS1_RCD_CLK_SOURCE_SEL_FROMCPf      0x00080000 /* field,bit[19],RW,default=0x0 */
#define H25_CS1_RCVLDO_VREF_SOURCE_SEL_FROMCPf  0x00040000 /* field,bit[18],RW,default=0x0 */
#define H25_CS1_RCD_X2N_FROMCPf                 0x00030000 /* field,bit[17:16],RW,default=0x0 */
#define H25_CS1_RCD_X2S_FROMCPf                 0x0000c000 /* field,bit[15:14],RW,default=0x0 */
#define H25_CS1_REFCLK_PWRDNB_FROMCPf           0x00002000 /* field,bit[13],RW,default=0x1 */
#define H25_CS1_REFCLK_SEL_FROMCPf              0x00001c00 /* field,bit[12:10],RW,default=0x0 */
#define H25_CS0_RCD_CLK_SOURCE_SEL_FROMCPf      0x00000200 /* field,bit[9],RW,default=0x0 */
#define H25_CS0_RCVLDO_VREF_SOURCE_SEL_FROMCPf  0x00000100 /* field,bit[8],RW,default=0x0 */
#define H25_CS0_RCD_X2N_FROMCPf                 0x000000c0 /* field,bit[7:6],RW,default=0x0 */
#define H25_CS0_RCD_X2S_FROMCPf                 0x00000030 /* field,bit[5:4],RW,default=0x0 */
#define H25_CS0_REFCLK_PWRDNB_FROMCPf           0x00000008 /* field,bit[3],RW,default=0x1 */
#define H25_CS0_REFCLK_SEL_FROMCPf              0x00000007 /* field,bit[2:0],RW,default=0x0 */
#define H25_CP_CSR35_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX5_SPARE_IN_FROMCPf                0xc0000000 /* field,bit[31:30],RW,default=0x0 */
#define H25_RX4_SPARE_IN_FROMCPf                0x30000000 /* field,bit[29:28],RW,default=0x0 */
#define H25_RX3_SPARE_IN_FROMCPf                0x0c000000 /* field,bit[27:26],RW,default=0x0 */
#define H25_RX2_SPARE_IN_FROMCPf                0x03000000 /* field,bit[25:24],RW,default=0x0 */
#define H25_RX1_SPARE_IN_FROMCPf                0x00c00000 /* field,bit[23:22],RW,default=0x0 */
#define H25_RX0_SPARE_IN_FROMCPf                0x00300000 /* field,bit[21:20],RW,default=0x0 */
#define H25_TX7_SPARE_IN_FROMCPf                0x000c0000 /* field,bit[19:18],RW,default=0x0 */
#define H25_TX6_SPARE_IN_FROMCPf                0x00030000 /* field,bit[17:16],RW,default=0x0 */
#define H25_TX5_SPARE_IN_FROMCPf                0x0000c000 /* field,bit[15:14],RW,default=0x0 */
#define H25_TX4_SPARE_IN_FROMCPf                0x00003000 /* field,bit[13:12],RW,default=0x0 */
#define H25_TX3_SPARE_IN_FROMCPf                0x00000c00 /* field,bit[11:10],RW,default=0x0 */
#define H25_TX2_SPARE_IN_FROMCPf                0x00000300 /* field,bit[9:8],RW,default=0x0 */
#define H25_TX1_SPARE_IN_FROMCPf                0x000000c0 /* field,bit[7:6],RW,default=0x0 */
#define H25_TX0_SPARE_IN_FROMCPf                0x00000030 /* field,bit[5:4],RW,default=0x0 */
#define H25_CS1_SPARE_IN_FROMCPf                0x0000000c /* field,bit[3:2],RW,default=0x0 */
#define H25_CS0_SPARE_IN_FROMCPf                0x00000003 /* field,bit[1:0],RW,default=0x0 */
#define H25_CP_CSR36_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX3_SPARE_OUT_FROMCPf               0xc0000000 /* field,bit[31:30],RO,default=0x0 */
#define H25_RX2_SPARE_OUT_FROMCPf               0x30000000 /* field,bit[29:28],RO,default=0x0 */
#define H25_RX1_SPARE_OUT_FROMCPf               0x0c000000 /* field,bit[27:26],RO,default=0x0 */
#define H25_RX0_SPARE_OUT_FROMCPf               0x03000000 /* field,bit[25:24],RO,default=0x0 */
#define H25_TX7_SPARE_OUT_FROMCPf               0x00c00000 /* field,bit[23:22],RO,default=0x0 */
#define H25_TX6_SPARE_OUT_FROMCPf               0x00300000 /* field,bit[21:20],RO,default=0x0 */
#define H25_TX5_SPARE_OUT_FROMCPf               0x000c0000 /* field,bit[19:18],RO,default=0x0 */
#define H25_TX4_SPARE_OUT_FROMCPf               0x00030000 /* field,bit[17:16],RO,default=0x0 */
#define H25_TX3_SPARE_OUT_FROMCPf               0x0000c000 /* field,bit[15:14],RO,default=0x0 */
#define H25_TX2_SPARE_OUT_FROMCPf               0x00003000 /* field,bit[13:12],RO,default=0x0 */
#define H25_TX1_SPARE_OUT_FROMCPf               0x00000c00 /* field,bit[11:10],RO,default=0x0 */
#define H25_TX0_SPARE_OUT_FROMCPf               0x00000300 /* field,bit[9:8],RO,default=0x0 */
#define H25_CS1_SPARE_OUT_FROMCPf               0x000000c0 /* field,bit[7:6],RO,default=0x0 */
#define H25_CS0_SPARE_OUT_FROMCPf               0x00000030 /* field,bit[5:4],RO,default=0x0 */
#define H25_RX7_SPARE_IN_FROMCPf                0x0000000c /* field,bit[3:2],RW,default=0x0 */
#define H25_RX6_SPARE_IN_FROMCPf                0x00000003 /* field,bit[1:0],RW,default=0x0 */
#define H25_CP_CSR37_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX7_SPARE_OUT_FROMCPf               0x000000c0 /* field,bit[7:6],RO,default=0x0 */
#define H25_RX6_SPARE_OUT_FROMCPf               0x00000030 /* field,bit[5:4],RO,default=0x0 */
#define H25_RX5_SPARE_OUT_FROMCPf               0x0000000c /* field,bit[3:2],RO,default=0x0 */
#define H25_RX4_SPARE_OUT_FROMCPf               0x00000003 /* field,bit[1:0],RO,default=0x0 */
#define H25_CP_CSR38_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_CP_CS_INT_SOURCEf                   0x00001800 /* field,bit[12:11],RO,default=0x0 */
#define H25_CP_DDS_INT_SOURCEf                  0x00000780 /* field,bit[10:7],RO,default=0x0 */
#define H25_CP_SOFT_INT_SOURCEf                 0x00000040 /* field,bit[6],RW,default=0x0 */
#define H25_TOP_FSM_POINTER_ERROR_INT_SOURCEf   0x00000020 /* field,bit[5],RWW,default=0x0 */
#define H25_TOP_FSM_CMD_ERROR_INT_SOURCEf       0x00000010 /* field,bit[4],RWW,default=0x0 */
#define H25_TOP_FSM_WAIT_OUT_FLAG_INT_SOURCEf   0x00000008 /* field,bit[3],RWW,default=0x0 */
#define H25_TOP_FSM_APB_SLVERR_INT_SOURCEf      0x00000004 /* field,bit[2],RWW,default=0x0 */
#define H25_RV_APB_SLVERR_INT_SOURCEf           0x00000002 /* field,bit[1],RWW,default=0x0 */
#define H25_RV_WDOG_INT_SOURCEf                 0x00000001 /* field,bit[0],RWW,default=0x0 */
#define H25_CP_CSR39_ALLf                       0xffffffff /* reg,default=0x00001FFF */
#define H25_CP_CS_INT_MASKf                     0x00001800 /* field,bit[12:11],RW,default=0x3 */
#define H25_CP_DDS_INT_MASKf                    0x00000780 /* field,bit[10:7],RW,default=0xF */
#define H25_CP_SOFT_INT_MASKf                   0x00000040 /* field,bit[6],RW,default=0x1 */
#define H25_TOP_FSM_POINTER_ERROR_INT_MASKf     0x00000020 /* field,bit[5],RW,default=0x1 */
#define H25_TOP_FSM_CMD_ERROR_INT_MASKf         0x00000010 /* field,bit[4],RW,default=0x1 */
#define H25_TOP_FSM_WAIT_OUT_FLAG_INT_MASKf     0x00000008 /* field,bit[3],RW,default=0x1 */
#define H25_TOP_FSM_APB_SLVERR_INT_MASKf        0x00000004 /* field,bit[2],RW,default=0x1 */
#define H25_RV_APB_SLVERR_INT_MASKf             0x00000002 /* field,bit[1],RW,default=0x1 */
#define H25_RV_WDOG_INT_MASKf                   0x00000001 /* field,bit[0],RW,default=0x1 */
#define H25_CP_CSR40_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_SDS_INTf                            0x00002000 /* field,bit[13],RO,default=0x0 */
#define H25_CP_CS_INTf                          0x00001800 /* field,bit[12:11],RO,default=0x0 */
#define H25_CP_DDS_INTf                         0x00000780 /* field,bit[10:7],RO,default=0x0 */
#define H25_CP_SOFT_INTf                        0x00000040 /* field,bit[6],RO,default=0x0 */
#define H25_TOP_FSM_POINTER_ERROR_INTf          0x00000020 /* field,bit[5],RO,default=0x0 */
#define H25_TOP_FSM_CMD_ERROR_INTf              0x00000010 /* field,bit[4],RO,default=0x0 */
#define H25_TOP_FSM_WAIT_OUT_FLAG_INTf          0x00000008 /* field,bit[3],RO,default=0x0 */
#define H25_TOP_FSM_APB_SLVERR_INTf             0x00000004 /* field,bit[2],RO,default=0x0 */
#define H25_RV_APB_SLVERR_INTf                  0x00000002 /* field,bit[1],RO,default=0x0 */
#define H25_RV_WDOG_INTf                        0x00000001 /* field,bit[0],RO,default=0x0 */
#define H25_CS_CSR0_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H25_CS_ANA_IDf                          0x0000003f /* field,bit[5:0],RO,default=0x00 */
#define H25_CS_CSR1_ALLf                        0xffffffff /* reg,default=0x0000001F */
#define H25_CS_RWREG_CLK_ONLINE_ENf             0x00100000 /* field,bit[20:20],RWW,default=0x0 */
#define H25_LCPLL_REFCLK_REQ_Nf                 0x00080000 /* field,bit[19:19],RW,default=0x0 */
#define H25_LCPLL_REFCLKD_ENf                   0x00040000 /* field,bit[18:18],RW,default=0x0 */
#define H25_LCPLL_REFCLKD_GATEf                 0x00020000 /* field,bit[17:17],RW,default=0x0 */
#define H25_LCPLL_MCLK_ENf                      0x00010000 /* field,bit[16:16],RW,default=0x0 */
#define H25_LCPLL_MCLK_GATEf                    0x00008000 /* field,bit[15:15],RW,default=0x0 */
#define H25_LCPLL_LIFECLK_ENf                   0x00004000 /* field,bit[14:14],RW,default=0x0 */
#define H25_LCPLL_LIFECLK_GATEf                 0x00002000 /* field,bit[13:13],RW,default=0x0 */
#define H25_LCPLL_SSC_CLK_ENf                   0x00001000 /* field,bit[12:12],RW,default=0x0 */
#define H25_LCPLL_OLT_CLK_ENf                   0x00000800 /* field,bit[11:11],RW,default=0x0 */
#define H25_LCPLL_AFC_CLK_ENf                   0x00000400 /* field,bit[10:10],RW,default=0x0 */
#define H25_LCPLL_CKV_ENf                       0x00000200 /* field,bit[9:9],RW,default=0x0 */
#define H25_LCPLL_CKV_GATEf                     0x00000100 /* field,bit[8:8],RW,default=0x0 */
#define H25_LCPLL_KCKD_HS_PRE_DIVf              0x00000080 /* field,bit[7:7],RW,default=0x0 */
#define H25_LCPLL_KCKD_HS_DIVf                  0x00000040 /* field,bit[6:6],RW,default=0x0 */
#define H25_LCPLL_KREF_DIVf                     0x00000030 /* field,bit[5:4],RW,default=0x1 */
#define H25_LCPLL_SOFT_RSTNf                    0x00000008 /* field,bit[3:3],RW,default=0x1 */
#define H25_CS_SOFT_RSTNf                       0x00000004 /* field,bit[2:2],RW,default=0x1 */
#define H25_CS_LLD_SOFT_RSTNf                   0x00000002 /* field,bit[1:1],RW,default=0x1 */
#define H25_CS_CALIB_SOFT_RSTNf                 0x00000001 /* field,bit[0:0],RW,default=0x1 */
#define H25_CS_CSR2_ALLf                        0xffffffff /* reg,default=0x0001069E */
#define H25_CS_ADC_CLK_ENf                      0x00010000 /* field,bit[16:16],RW,default=0x1 */
#define H25_CS_LLD_CLK_SELf                     0x00008000 /* field,bit[15:15],RW,default=0x0 */
#define H25_CS_LLD_CLK_ENf                      0x00004000 /* field,bit[14:14],RW,default=0x0 */
#define H25_CS_BOOSTOSC_DIVOUT_CLK_ENf          0x00002000 /* field,bit[13:13],RW,default=0x0 */
#define H25_CS_BOOSTOSC_DIVOUT_CLK_GATEf        0x00001000 /* field,bit[12:12],RW,default=0x0 */
#define H25_CS_BOOSTOSC_CAL_AFC_SELf            0x00000800 /* field,bit[11:11],RW,default=0x0 */
#define H25_CS_BOOSTOSC_CAL_AFC_DIVf            0x00000600 /* field,bit[10:9],RW,default=0x3 */
#define H25_CS_LIFE_CLK_DIVf                    0x00000100 /* field,bit[8:8],RW,default=0x0 */
#define H25_CS_ADC_CLK_DIV_RATIOf               0x000000fe /* field,bit[7:1],RW,default=0x4F */
#define H25_CS_CALIB_CLK_ENf                    0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H25_CS_CSR3_ALLf                        0xffffffff /* reg,default=0x0002C000 */
#define H25_LCPLL_ADPLL_LOCK_FLAGf              0x00100000 /* field,bit[20:20],RO,default=0x0 */
#define H25_LCPLL_ADPLL_ENf                     0x00080000 /* field,bit[19:19],RW,default=0x0 */
#define H25_LCPLL_FAST_LOCK_MODEf               0x00040000 /* field,bit[18:18],RW,default=0x0 */
#define H25_LCPLL_PHS_ERR_FLAG_GEN_MODEf        0x00020000 /* field,bit[17:17],RW,default=0x1 */
#define H25_LCPLL_UNLOCK2INIT_FLAG_GEN_SRCf     0x00010000 /* field,bit[16:16],RW,default=0x0 */
#define H25_LCPLL_PACQ_ENf                      0x00008000 /* field,bit[15:15],RW,default=0x1 */
#define H25_LCPLL_SSC4KCAL_ENf                  0x00004000 /* field,bit[14:14],RW,default=0x1 */
#define H25_LCPLL_ACQ2INIT_ENf                  0x00002000 /* field,bit[13:13],RW,default=0x0 */
#define H25_LCPLL_UNLOCK2ACQ_ENf                0x00001000 /* field,bit[12:12],RW,default=0x0 */
#define H25_LCPLL_UNLOCK2INIT_ENf               0x00000800 /* field,bit[11:11],RW,default=0x0 */
#define H25_LCPLL_LOCK2UNLOCK_CNT_ENf           0x00000400 /* field,bit[10:10],RW,default=0x0 */
#define H25_LCPLL_UNLOCK2INIT_CNT_ENf           0x00000200 /* field,bit[9:9],RW,default=0x0 */
#define H25_LCPLL_UNLOCK2ACQ_CNT_ENf            0x00000100 /* field,bit[8:8],RW,default=0x0 */
#define H25_LCPLL_ACQ2INIT_CNT_ENf              0x00000080 /* field,bit[7:7],RW,default=0x0 */
#define H25_LCPLL_LOCK2UNLOCK_CNT_CLRf          0x00000040 /* field,bit[6:6],RW,default=0x0 */
#define H25_LCPLL_UNLOCK2INIT_CNT_CLRf          0x00000020 /* field,bit[5:5],RW,default=0x0 */
#define H25_LCPLL_UNLOCK2ACQ_CNT_CLRf           0x00000010 /* field,bit[4:4],RW,default=0x0 */
#define H25_LCPLL_ACQ2INIT_CNT_CLRf             0x00000008 /* field,bit[3:3],RW,default=0x0 */
#define H25_LCPLL_ADPLL_LOCK_SOURCE_SELf        0x00000004 /* field,bit[2:2],RW,default=0x0 */
#define H25_LCPLL_ADPLL_RO_REFRESHf             0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H25_CS_CSR4_ALLf                        0xffffffff /* reg,default=0x0FF10204 */
#define H25_LCPLL_LOCK_PHE_THf                  0x0ff00000 /* field,bit[27:20],RW,default=0xFF */
#define H25_LCPLL_PACQ_CNT_THf                  0x000fe000 /* field,bit[19:13],RW,default=0x08 */
#define H25_LCPLL_KCAL_CNT_THf                  0x00001fc0 /* field,bit[12:6],RW,default=0x08 */
#define H25_LCPLL_ACQ_LOCK_CNT_THf              0x0000003f /* field,bit[5:0],RW,default=0x04 */
#define H25_CS_CSR5_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H25_LCPLL_LOCK2UNLOCK_CNTf              0xf8000000 /* field,bit[31:27],RO,default=0x00 */
#define H25_LCPLL_UNLOCK2INIT_CNTf              0x07c00000 /* field,bit[26:22],RO,default=0x00 */
#define H25_LCPLL_UNLOCK2ACQ_CNTf               0x003e0000 /* field,bit[21:17],RO,default=0x00 */
#define H25_LCPLL_ACQ2INIT_CNTf                 0x0001f000 /* field,bit[16:12],RO,default=0x00 */
#define H25_LCPLL_CURR_STATEf                   0x00000f00 /* field,bit[11:8],RO,default=0x0 */
#define H25_LCPLL_UNLOCK_FLAGf                  0x00000080 /* field,bit[7:7],RO,default=0x0 */
#define H25_LCPLL_UNLOCK2INIT_FLAGf             0x00000040 /* field,bit[6:6],RO,default=0x0 */
#define H25_LCPLL_START_LOCKf                   0x00000020 /* field,bit[5:5],RO,default=0x0 */
#define H25_LCPLL_ACQ_LOCKf                     0x00000010 /* field,bit[4:4],RO,default=0x0 */
#define H25_LCPLL_SSC_GEN_STATEf                0x00000008 /* field,bit[3:3],RO,default=0x0 */
#define H25_LCPLL_AFC_FAILf                     0x00000004 /* field,bit[2:2],RO,default=0x0 */
#define H25_LCPLL_AFC_DONEf                     0x00000002 /* field,bit[1:1],RO,default=0x0 */
#define H25_LCPLL_ADPLL_FSM_LOCK_FLAGf          0x00000001 /* field,bit[0:0],RO,default=0x0 */
#define H25_CS_CSR6_ALLf                        0xffffffff /* reg,default=0x0003FA80 */
#define H25_LCPLL_DTC_TEST_MODEf                0x04000000 /* field,bit[26:26],RW,default=0x0 */
#define H25_LCPLL_DTC_TEST_CODEf                0x03fc0000 /* field,bit[25:18],RW,default=0x00 */
#define H25_LCPLL_KDTC_UPDATE_SRC_FINEf         0x00020000 /* field,bit[17:17],RW,default=0x1 */
#define H25_LCPLL_KDTC_UPDATE_SRC_KCALf         0x00010000 /* field,bit[16:16],RW,default=0x1 */
#define H25_LCPLL_KDTC_UPDATE_MU_KCALf          0x0000ff00 /* field,bit[15:8],RW,default=0xFA */
#define H25_LCPLL_KDTC_UPDATE_MU_FINEf          0x000000ff /* field,bit[7:0],RW,default=0x80 */
#define H25_CS_CSR7_ALLf                        0xffffffff /* reg,default=0x01C00410 */
#define H25_LCPLL_TDEV_COMPENSATE_ENf           0x01000000 /* field,bit[24:24],RW,default=0x1 */
#define H25_LCPLL_TDEV_COMPENSATE_K_UPDATE_SRCf 0x00800000 /* field,bit[23:23],RW,default=0x1 */
#define H25_LCPLL_TDEV_COMPENSATE_K_UPDATE_MU_COARSEf0x007f8000 /* field,bit[22:15],RW,default=0x80 */
#define H25_LCPLL_TDEV_COMPENSATE_K_UPDATE_MU_FINEf0x00007f80 /* field,bit[14:7],RW,default=0x08 */
#define H25_LCPLL_TDEV_COMPENSATE_K_UPDATE_COARSE_CNT_THf0x0000007f /* field,bit[6:0],RW,default=0x10 */
#define H25_CS_CSR8_ALLf                        0xffffffff /* reg,default=0x00C00410 */
#define H25_LCPLL_VCOK_LMS_ENf                  0x00800000 /* field,bit[23:23],RW,default=0x1 */
#define H25_LCPLL_VCO_K_UPDATE_MU_COARSEf       0x007f8000 /* field,bit[22:15],RW,default=0x80 */
#define H25_LCPLL_VCO_K_UPDATE_MU_FINEf         0x00007f80 /* field,bit[14:7],RW,default=0x08 */
#define H25_LCPLL_VCO_K_UPDATE_COARSE_CNT_THf   0x0000007f /* field,bit[6:0],RW,default=0x10 */
#define H25_CS_CSR9_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H25_LCPLL_DTC_K_UPDATE_ENf              0x00080000 /* field,bit[19:19],RO,default=0x0 */
#define H25_LCPLL_DTC_DECODER_ENf               0x00040000 /* field,bit[18:18],RO,default=0x0 */
#define H25_LCPLL_TDEV_COMPENSATE_K_UPDATE_ENf  0x00020000 /* field,bit[17:17],RO,default=0x0 */
#define H25_LCPLL_VCO_K_UPDATE_ENf              0x00010000 /* field,bit[16:16],RO,default=0x0 */
#define H25_LCPLL_TDEV_COMPENSATEf              0x00007fff /* field,bit[14:0],RO,default=0x0000 */
#define H25_CS_CSR10_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_LCPLL_TDEV_COMPENSATE_K_2PFDf       0x0fff0000 /* field,bit[27:16],RO,default=0x000 */
#define H25_LCPLL_DTC_K_2DECODERf               0x0000ffff /* field,bit[15:0],RO,default=0x0000 */
#define H25_CS_CSR11_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_LCPLL_DTC_CODE_INTf                 0x0003fc00 /* field,bit[17:10],RO,default=0x00 */
#define H25_LCPLL_DTC_CODE_Ff                   0x000003ff /* field,bit[9:0],RO,default=0x000 */
#define H25_CS_CSR12_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_LCPLL_TDC_Kf                        0x03fffc00 /* field,bit[25:10],RO,default=0x0000 */
#define H25_LCPLL_VCO_Kf                        0x000003ff /* field,bit[9:0],RO,default=0x000 */
#define H25_CS_CSR13_ALLf                       0xffffffff /* reg,default=0x001F43E8 */
#define H25_LCPLL_KTDCf                         0x003ff800 /* field,bit[21:11],RW,default=0x3E8 */
#define H25_LCPLL_KTDC_SSCf                     0x000007ff /* field,bit[10:0],RW,default=0x3E8 */
#define H25_CS_CSR14_ALLf                       0xffffffff /* reg,default=0x0FF0F081 */
#define H25_LCPLL_LARGE_TDEV_THf                0x0ff00000 /* field,bit[27:20],RW,default=0xFF */
#define H25_LCPLL_LARGE_FERR_THf                0x000fc000 /* field,bit[19:14],RW,default=0x03 */
#define H25_LCPLL_PHE_OVERBOUND_CNT_ENf         0x00002000 /* field,bit[13:13],RW,default=0x1 */
#define H25_LCPLL_PHE_UNDERBOUND_CNT_ENf        0x00001000 /* field,bit[12:12],RW,default=0x1 */
#define H25_LCPLL_PHE_OVERBOUND_CNT_CLRf        0x00000800 /* field,bit[11:11],RW,default=0x0 */
#define H25_LCPLL_PHE_UNDERBOUND_CNT_CLRf       0x00000400 /* field,bit[10:10],RW,default=0x0 */
#define H25_LCPLL_PHE_OVERBOUND_THf             0x000003e0 /* field,bit[9:5],RW,default=0x04 */
#define H25_LCPLL_PHE_UNDERBOUND_THf            0x0000001f /* field,bit[4:0],RW,default=0x01 */
#define H25_CS_CSR15_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_LCPLL_KEEP_LOOP_INITf               0x20000000 /* field,bit[29:29],RO,default=0x0 */
#define H25_LCPLL_PHE_OVERBOUNDf                0x10000000 /* field,bit[28:28],RO,default=0x0 */
#define H25_LCPLL_PHE_UNDERBOUNDf               0x08000000 /* field,bit[27:27],RO,default=0x0 */
#define H25_LCPLL_LARGE_TDEVf                   0x04000000 /* field,bit[26:26],RO,default=0x0 */
#define H25_LCPLL_LARGE_FERRf                   0x02000000 /* field,bit[25:25],RO,default=0x0 */
#define H25_LCPLL_PFD_TDEV_OUT_DISABLEf         0x01000000 /* field,bit[24:24],RO,default=0x0 */
#define H25_LCPLL_TDEV_If                       0x00ff0000 /* field,bit[23:16],RO,default=0x00 */
#define H25_LCPLL_TDEV_Ff                       0x0000ffff /* field,bit[15:0],RO,default=0x0000 */
#define H25_CS_CSR16_ALLf                       0xffffffff /* reg,default=0x31000000 */
#define H25_LCPLL_PHE_OFSTf                     0x7f000000 /* field,bit[30:24],RW,default=0x31 */
#define H25_LCPLL_REG_FDWf                      0x00ff0000 /* field,bit[23:16],RO,default=0x00 */
#define H25_LCPLL_REG_PHEf                      0x0000fc00 /* field,bit[15:10],RO,default=0x00 */
#define H25_LCPLL_PHE_OVERBOUND_CNTf            0x000003e0 /* field,bit[9:5],RO,default=0x00 */
#define H25_LCPLL_PHE_UNDERBOUND_CNTf           0x0000001f /* field,bit[4:0],RO,default=0x00 */
#define H25_CS_CSR17_ALLf                       0xffffffff /* reg,default=0x000C186A */
#define H25_LCPLL_MASH_DITHER_BYPASSf           0x20000000 /* field,bit[29:29],RW,default=0x0 */
#define H25_LCPLL_TMODEf                        0x1c000000 /* field,bit[28:26],RW,default=0x0 */
#define H25_LCPLL_ABANK_STEP_SIZEf              0x03000000 /* field,bit[25:24],RW,default=0x0 */
#define H25_LCPLL_KP_FINEf                      0x00ff0000 /* field,bit[23:16],RW,default=0x0C */
#define H25_LCPLL_KP_FINE_SSCf                  0x0000ff00 /* field,bit[15:8],RW,default=0x18 */
#define H25_LCPLL_KI_FINE_SSCf                  0x000000f0 /* field,bit[7:4],RW,default=0x6 */
#define H25_LCPLL_KI_FINEf                      0x0000000f /* field,bit[3:0],RW,default=0xA */
#define H25_CS_CSR18_ALLf                       0xffffffff /* reg,default=0x000004B2 */
#define H25_LCPLL_KP_COARSEf                    0x00000ff0 /* field,bit[11:4],RW,default=0x4B */
#define H25_LCPLL_KI_COARSEf                    0x0000000f /* field,bit[3:0],RW,default=0x2 */
#define H25_CS_CSR19_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_LCPLL_PBANK_CODEf                   0x01fc0000 /* field,bit[24:18],RO,default=0x00 */
#define H25_LCPLL_ABANK_CODEf                   0x0003fe00 /* field,bit[17:9],RO,default=0x000 */
#define H25_LCPLL_TCAL_ABANK_CODEf              0x000001ff /* field,bit[8:0],RO,default=0x000 */
#define H25_CS_CSR20_ALLf                       0xffffffff /* reg,default=0x003C0402 */
#define H25_LCPLL_TMODE_LPF_INT_CODE_0f         0x07fc0000 /* field,bit[26:18],RW,default=0x00F */
#define H25_LCPLL_TMODE_LPF_FRAC_CODE_0f        0x0003fe00 /* field,bit[17:9],RW,default=0x002 */
#define H25_LCPLL_TMODE_RC_CODE_0f              0x000001ff /* field,bit[8:0],RW,default=0x002 */
#define H25_CS_CSR21_ALLf                       0xffffffff /* reg,default=0x00081E02 */
#define H25_LCPLL_TMODE_LPF_INT_CODE_1f         0x07fc0000 /* field,bit[26:18],RW,default=0x002 */
#define H25_LCPLL_TMODE_LPF_FRAC_CODE_1f        0x0003fe00 /* field,bit[17:9],RW,default=0x00F */
#define H25_LCPLL_TMODE_RC_CODE_1f              0x000001ff /* field,bit[8:0],RW,default=0x002 */
#define H25_CS_CSR22_ALLf                       0xffffffff /* reg,default=0x00004034 */
#define H25_LCPLL_TSEN_BYPASSf                  0x00020000 /* field,bit[17:17],RW,default=0x0 */
#define H25_LCPLL_TSEN_PARA_Kf                  0x0001fc00 /* field,bit[16:10],RW,default=0x10 */
#define H25_LCPLL_TSEN_PARA_Bf                  0x000003ff /* field,bit[9:0],RW,default=0x034 */
#define H25_CS_CSR23_ALLf                       0xffffffff /* reg,default=0x0000AA74 */
#define H25_LCPLL_TSEN_PARA_OFFSETf             0x0007fc00 /* field,bit[18:10],RW,default=0x02A */
#define H25_LCPLL_TSEN_TEMP_INf                 0x000003ff /* field,bit[9:0],RW,default=0x274 */
#define H25_CS_CSR24_ALLf                       0xffffffff /* reg,default=0x00140BF8 */
#define H25_LCPLL_AFC_CNT_MODEf                 0x00300000 /* field,bit[21:20],RW,default=0x1 */
#define H25_LCPLL_AFC_DIFF_THf                  0x000e0000 /* field,bit[19:17],RW,default=0x2 */
#define H25_LCPLL_AFC_WAIT_TIMEf                0x0001fc00 /* field,bit[16:10],RW,default=0x02 */
#define H25_LCPLL_MAX_PBANK_CODEf               0x000003f8 /* field,bit[9:3],RW,default=0x7F */
#define H25_LCPLL_OBSV_PBANK_SELf               0x00000007 /* field,bit[2:0],RW,default=0x0 */
#define H25_CS_CSR25_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_LCPLL_OBSV_PBANKf                   0x0007f000 /* field,bit[18:12],RO,default=0x00 */
#define H25_LCPLL_OBSV_PBANK_TRANSITION_CNTf    0x00000f00 /* field,bit[11:8],RO,default=0x0 */
#define H25_LCPLL_OBSV_DIFF_ABS_FIRST_S1f       0x000000f0 /* field,bit[7:4],RO,default=0x0 */
#define H25_LCPLL_OBSV_DIFF_ABS_FIRST_S2f       0x0000000f /* field,bit[3:0],RO,default=0x0 */
#define H25_CS_CSR26_ALLf                       0xffffffff /* reg,default=0x84800000 */
#define H25_LCPLL_DTC_BYPASSf                   0x80000000 /* field,bit[31:31],RW,default=0x1 */
#define H25_LCPLL_SSC_ENf                       0x40000000 /* field,bit[30:30],RW,default=0x0 */
#define H25_LCPLL_SSC_STARTf                    0x20000000 /* field,bit[29:29],RW,default=0x0 */
#define H25_LCPLL_SSC_START_SOURCE_SELf         0x10000000 /* field,bit[28:28],RW,default=0x0 */
#define H25_LCPLL_SSC_MODEf                     0x0c000000 /* field,bit[27:26],RW,default=0x1 */
#define H25_LCPLL_SSC_DYNAMIC_SHUTOFF_MODEf     0x03000000 /* field,bit[25:24],RW,default=0x0 */
#define H25_LCPLL_SSC_PPM_OFST_GEN_STEPSIZE_CFGf0x00c00000 /* field,bit[23:22],RW,default=0x2 */
#define H25_LCPLL_SSC_PPM_OFST_CFGf             0x003ff000 /* field,bit[21:12],RW,default=0x000 */
#define H25_LCPLL_SSC_QRT_PERD_NCYCLE_CFGf      0x00000fff /* field,bit[11:0],RW,default=0x000 */
#define H25_CS_CSR27_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_LCPLL_SSC_EN_PIN_STf                0x01000000 /* field,bit[24:24],RO,default=0x0 */
#define H25_LCPLL_SSC_STEP_SIZE_CFGf            0x00ffffff /* field,bit[23:0],RW,default=0x000000 */
#define H25_CS_CSR28_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_LCPLL_FCW_CFGf                      0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H25_CS_CSR29_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_LCPLL_FCW_RECIPROCAL_CFGf           0x01fff800 /* field,bit[24:11],RW,default=0x0000 */
#define H25_LCPLL_KA_SELf                       0x00000180 /* field,bit[8:7],RW,default=0x0 */
#define H25_LCPLL_KA_DIV1P5_DCD_THMf            0x00000007 /* field,bit[2:0],RW,default=0x0 */
#define H25_CS_CSR30_ALLf                       0xffffffff /* reg,default=0x00008040 */
#define H25_LCPLL_ABANK_CODE_CFGf               0x0000ff80 /* field,bit[15:7],RWW,default=0x100 */
#define H25_LCPLL_PBANK_CODE_CFGf               0x0000007f /* field,bit[6:0],RWW,default=0x40 */
#define H25_CS_CSR31_ALLf                       0xffffffff /* reg,default=0x0177012C */
#define H25_LCPLL_DTC_K2DECODER_CFGf            0x0ffff000 /* field,bit[27:12],RWW,default=0x1770 */
#define H25_LCPLL_TDEV_COMPENSATE_K_CFGf        0x00000fff /* field,bit[11:0],RWW,default=0x12C */
#define H25_CS_CSR32_ALLf                       0xffffffff /* reg,default=0x00008200 */
#define H25_CS_LLD_LCK_THRESHOLDf               0x0007e000 /* field,bit[18:13],RW,default=0x04 */
#define H25_CS_LLD_WAIT_THRESHOLDf              0x00001ff8 /* field,bit[12:3],RW,default=0x040 */
#define H25_CS_LLD_STARTf                       0x00000004 /* field,bit[2:2],RW,default=0x0 */
#define H25_CS_LLD_ONCEf                        0x00000002 /* field,bit[1:1],RW,default=0x0 */
#define H25_CS_LLD_CLRf                         0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H25_CS_CSR33_ALLf                       0xffffffff /* reg,default=0x03E81388 */
#define H25_CS_LLD_REF_CNT_LVf                  0xffff0000 /* field,bit[31:16],RW,default=0x03E8 */
#define H25_CS_LLD_FB_CNT_LVf                   0x0000ffff /* field,bit[15:0],RW,default=0x1388 */
#define H25_CS_CSR34_ALLf                       0xffffffff /* reg,default=0x00200002 */
#define H25_CS_LLD_HISTORY_CLRf                 0x00400000 /* field,bit[22:22],RW,default=0x0 */
#define H25_CS_LLD_HISTORY_STATUSf              0x00200000 /* field,bit[21:21],RO,default=0x1 */
#define H25_CS_LLD_FB_FREQf                     0x001fffe0 /* field,bit[20:5],RO,default=0x0000 */
#define H25_CS_LLD_FD_STATEf                    0x00000018 /* field,bit[4:3],RO,default=0x0 */
#define H25_CS_LLD_CMP_STATUSf                  0x00000004 /* field,bit[2:2],RO,default=0x0 */
#define H25_CS_LLD_LCK_STATUSf                  0x00000002 /* field,bit[1:1],RO,default=0x1 */
#define H25_CS_LLD_DONEf                        0x00000001 /* field,bit[0:0],RO,default=0x0 */
#define H25_CS_CSR35_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_CS_LLD_DIFF_FREQf                   0xffff0000 /* field,bit[31:16],RO,default=0x0000 */
#define H25_CS_LLD_REF_FREQf                    0x0000ffff /* field,bit[15:0],RO,default=0x0000 */
#define H25_CS_CSR36_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_CS_CSR37_ALLf                       0xffffffff /* reg,default=0x0F000000 */
#define H25_CS_BOOSTOSC_FCWf                    0xffffffff /* field,bit[31:0],RW,default=0x0F000000 */
#define H25_CS_CSR38_ALLf                       0xffffffff /* reg,default=0x000A04F8 */
#define H25_CS_BOOSTOSC_AFC_WORK_ENf            0x00200000 /* field,bit[21:21],RW,default=0x0 */
#define H25_CS_BOOSTOSC_AFC_CNT_MODEf           0x00180000 /* field,bit[20:19],RW,default=0x1 */
#define H25_CS_BOOSTOSC_AFC_DIFF_THf            0x00070000 /* field,bit[18:16],RW,default=0x2 */
#define H25_CS_BOOSTOSC_AFC_WAIT_TIMEf          0x0000fe00 /* field,bit[15:9],RW,default=0x02 */
#define H25_CS_BOOSTOSC_MAX_IDAC_CALf           0x000001f8 /* field,bit[8:3],RW,default=0x1F */
#define H25_CS_BOOSTOSC_OBSV_IDAC_CAL_SELf      0x00000007 /* field,bit[2:0],RW,default=0x0 */
#define H25_CS_CSR39_ALLf                       0xffffffff /* reg,default=0x00400000 */
#define H25_CS_BOOSTOSC_IDAC_CAL_SELf           0x02000000 /* field,bit[25:25],RW,default=0x0 */
#define H25_CS_BOOSTOSC_INIT_IDAC_CALf          0x01f80000 /* field,bit[24:19],RW,default=0x08 */
#define H25_CS_BOOSTOSC_AFC_DONEf               0x00040000 /* field,bit[18:18],RO,default=0x0 */
#define H25_CS_BOOSTOSC_OBSV_IDAC_CALf          0x0003f000 /* field,bit[17:12],RO,default=0x00 */
#define H25_CS_BOOSTOSC_OBSV_IDAC_CAL_TRANSITION_CNTf0x00000f00 /* field,bit[11:8],RO,default=0x0 */
#define H25_CS_BOOSTOSC_OBSV_DIFF_ABS_FIRST_S1f 0x000000f0 /* field,bit[7:4],RO,default=0x0 */
#define H25_CS_BOOSTOSC_OBSV_DIFF_ABS_FIRST_S2f 0x0000000f /* field,bit[3:0],RO,default=0x0 */
#define H25_CS_CSR40_ALLf                       0xffffffff /* reg,default=0x04207F00 */
#define H25_CS_CALIB_TRIGGER_SELf               0xc0000000 /* field,bit[31:30],RW,default=0x0 */
#define H25_CS_GCALIB_CODE_FORMATf              0x20000000 /* field,bit[29:29],RW,default=0x0 */
#define H25_CS_GCALIB_DIRECTIONf                0x10000000 /* field,bit[28:28],RW,default=0x0 */
#define H25_CS_GCALIB_TRANS_MAXf                0x0f000000 /* field,bit[27:24],RW,default=0x4 */
#define H25_CS_GCALIB_INIT_CTRL_CODEf           0x00ff0000 /* field,bit[23:16],RWW,default=0x20 */
#define H25_CS_GCALIB_CTRL_CODE_MAXf            0x0000ff00 /* field,bit[15:8],RW,default=0x7F */
#define H25_CS_GCALIB_CTRL_CODE_MINf            0x000000ff /* field,bit[7:0],RW,default=0x00 */
#define H25_CS_CSR41_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_CS_GCALIB_CLRf                      0x00800000 /* field,bit[23:23],RW,default=0x0 */
#define H25_CS_GCALIB_TRANS_CNTf                0x00780000 /* field,bit[22:19],RO,default=0x0 */
#define H25_CS_GCALIB_DONEf                     0x00040000 /* field,bit[18:18],RO,default=0x0 */
#define H25_CS_CALIB_STARTf                     0x00020000 /* field,bit[17:17],RWW,default=0x0 */
#define H25_CS_CTRL_CODE_GET_TYPEf              0x0000e000 /* field,bit[15:13],RW,default=0x0 */
#define H25_CS_DECIMATION_READYf                0x00001000 /* field,bit[12:12],RO,default=0x0 */
#define H25_CS_DECIMATION_DATAf                 0x00000fff /* field,bit[11:0],RO,default=0x000 */
#define H25_CS_CSR42_ALLf                       0xffffffff /* reg,default=0x00000200 */
#define H25_CS_ADC_COMPARE_STATUSf              0x00200000 /* field,bit[21:21],RO,default=0x0 */
#define H25_CS_ADC_COMPSTATUS_DEADBAND_Pf       0x00100000 /* field,bit[20:20],RO,default=0x0 */
#define H25_CS_ADC_COMPSTATUS_DEADBAND_Mf       0x00080000 /* field,bit[19:19],RO,default=0x0 */
#define H25_CS_ADC_CONVERSION_MODEf             0x00040000 /* field,bit[18:18],RW,default=0x0 */
#define H25_CS_ADC_DEADBAND_SELf                0x00030000 /* field,bit[17:16],RW,default=0x0 */
#define H25_CS_ADC_FILTER_ORDERf                0x00008000 /* field,bit[15:15],RW,default=0x0 */
#define H25_CS_DECIMATION_FACTOR_SELf           0x00006000 /* field,bit[14:13],RW,default=0x0 */
#define H25_CS_ADC_REFERENCE_VALUEf             0x00001ffe /* field,bit[12:1],RW,default=0x100 */
#define H25_CS_ADC_START_MEASUREMENTf           0x00000001 /* field,bit[0:0],RWW,default=0x0 */
#define H25_CS_CSR43_ALLf                       0xffffffff /* reg,default=0x00640000 */
#define H25_CS_TIMER_EXPf                       0x40000000 /* field,bit[30:30],RW,default=0x0 */
#define H25_CS_TIMER_BASEf                      0x3fff0000 /* field,bit[29:16],RW,default=0x0064 */
#define H25_CS_TIMER_STARTf                     0x00000002 /* field,bit[1:1],RWW,default=0x0 */
#define H25_CS_TIMER_CLRf                       0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H25_CS_CSR44_ALLf                       0xffffffff /* reg,default=0x00000050 */
#define H25_CS_COMPARE_OUTf                     0x00020000 /* field,bit[17:17],RO,default=0x0 */
#define H25_CS_RD_REFRESHf                      0x00010000 /* field,bit[16:16],RW,default=0x0 */
#define H25_CS_ADC_TIMER_CLRf                   0x00008000 /* field,bit[15:15],RW,default=0x0 */
#define H25_CS_ADC_TIMER_EXPf                   0x00004000 /* field,bit[14:14],RW,default=0x0 */
#define H25_CS_ADC_TIMER_BASEf                  0x00003fff /* field,bit[13:0],RW,default=0x0050 */
#define H25_CS_CSR45_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_CS_CSR46_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_CS_CSR47_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_LCPLL_LOCK2UNLOCK_INTf              0x00000010 /* field,bit[4:4],RO,default=0x0 */
#define H25_LCPLL_AFC_FAIL_INTf                 0x00000008 /* field,bit[3:3],RO,default=0x0 */
#define H25_CS_CALIB_GCAL_INTf                  0x00000004 /* field,bit[2:2],RO,default=0x0 */
#define H25_CS_BOOSTOSC_AFC_FAIL_INTf           0x00000002 /* field,bit[1:1],RO,default=0x0 */
#define H25_CS_SOFT_INTf                        0x00000001 /* field,bit[0:0],RO,default=0x0 */
#define H25_CS_CSR48_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_LCPLL_LOCK2UNLOCK_INT_SOURCEf       0x00000010 /* field,bit[4:4],RWW,default=0x0 */
#define H25_LCPLL_AFC_FAIL_INT_SOURCEf          0x00000008 /* field,bit[3:3],RWW,default=0x0 */
#define H25_CS_CALIB_GCAL_INT_SOURCEf           0x00000004 /* field,bit[2:2],RWW,default=0x0 */
#define H25_CS_BOOSTOSC_AFC_FAIL_INT_SOURCEf    0x00000002 /* field,bit[1:1],RWW,default=0x0 */
#define H25_CS_SOFT_INT_SOURCEf                 0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H25_CS_CSR49_ALLf                       0xffffffff /* reg,default=0x0000001F */
#define H25_CS_DTB_OUT_SELf                     0x000001e0 /* field,bit[8:5],RW,default=0x0 */
#define H25_LCPLL_LOCK2UNLOCK_INT_MASKf         0x00000010 /* field,bit[4:4],RW,default=0x1 */
#define H25_LCPLL_AFC_FAIL_INT_MASKf            0x00000008 /* field,bit[3:3],RW,default=0x1 */
#define H25_CS_CALIB_GCAL_INT_MASKf             0x00000004 /* field,bit[2:2],RW,default=0x1 */
#define H25_CS_BOOSTOSC_AFC_FAIL_INT_MASKf      0x00000002 /* field,bit[1:1],RW,default=0x1 */
#define H25_CS_SOFT_INT_MASKf                   0x00000001 /* field,bit[0:0],RW,default=0x1 */
#define H25_CS_CSR50_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_CS_SPARE_OUTf                       0x0000000c /* field,bit[3:2],RW,default=0x0 */
#define H25_CS_SPARE_INf                        0x00000003 /* field,bit[1:0],RO,default=0x0 */
#define H25_CS_CSR51_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_CS_DIG_SPARE0f                      0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H25_CS_CSR52_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_CS_DIG_SPARE1f                      0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H25_CS_CSR53_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_CS_CSR54_ALLf                       0xffffffff /* reg,default=0x00001000 */
#define H25_CS_VBG_PWRDNBf                      0x00800000 /* field,bit[23:23],RW,default=0x0 */
#define H25_CS_BIASMST_TEST_ENf                 0x00400000 /* field,bit[22:22],RW,default=0x0 */
#define H25_CS_RCVLDO_BLEED_ENf                 0x00200000 /* field,bit[21:21],RW,default=0x0 */
#define H25_CS_BIASMST_ICC_PWRDNBf              0x00100000 /* field,bit[20:20],RW,default=0x0 */
#define H25_CS_BIASMST_ICV_PWRDNBf              0x00080000 /* field,bit[19:19],RW,default=0x0 */
#define H25_CS_BOOSTOSC_CAL_ENf                 0x00040000 /* field,bit[18:18],RW,default=0x0 */
#define H25_CS_BOOSTOSC_PWRDNBf                 0x00020000 /* field,bit[17:17],RW,default=0x0 */
#define H25_CS_BOOSTOSC_RPLL_PWRDNBf            0x00010000 /* field,bit[16:16],RW,default=0x0 */
#define H25_CS_BOOSTOSC_LCPLL_PWRDNBf           0x00008000 /* field,bit[15:15],RW,default=0x0 */
#define H25_CS_BOOSTOSC_CLKNORTH_PWRDNBf        0x00004000 /* field,bit[14:14],RW,default=0x0 */
#define H25_CS_BOOSTOSC_CLKSOUTH_PWRDNBf        0x00002000 /* field,bit[13:13],RW,default=0x0 */
#define H25_CS_HSCLK_SUPPLY_SELf                0x00001000 /* field,bit[12:12],RW,default=0x1 */
#define H25_CS_HSCLK_NORTH_PWRDNBf              0x00000800 /* field,bit[11:11],RW,default=0x0 */
#define H25_CS_HSCLK_SOUTH_PWRDNBf              0x00000400 /* field,bit[10:10],RW,default=0x0 */
#define H25_CS_HSCLKLDO_PGATE_PWRDNBf           0x00000200 /* field,bit[9:9],RW,default=0x0 */
#define H25_CS_HSCLK_STG1_PWRDNBf               0x00000100 /* field,bit[8:8],RW,default=0x0 */
#define H25_CS_HSCLK_STG2_PWRDNBf               0x00000080 /* field,bit[7:7],RW,default=0x0 */
#define H25_CS_HSCLK_STG3_PWRDNBf               0x00000040 /* field,bit[6:6],RW,default=0x0 */
#define H25_CS_SPINECLK_HSCLK_SOUTH_DRVSELf     0x00000038 /* field,bit[5:3],RW,default=0x0 */
#define H25_CS_SPINECLK_HSCLK_NORTH_DRVSELf     0x00000007 /* field,bit[2:0],RW,default=0x0 */
#define H25_CS_CSR55_ALLf                       0xffffffff /* reg,default=0x0A800002 */
#define H25_LCPLL_KM_SELf                       0x1e000000 /* field,bit[28:25],RW,default=0x5 */
#define H25_LCPLL_KS_SELf                       0x01800000 /* field,bit[24:23],RW,default=0x1 */
#define H25_LCPLL_LDOBST_BLEED_ENf              0x00400000 /* field,bit[22:22],RW,default=0x0 */
#define H25_LCPLL_LDOBST_PREOPAMP_PWRDNBf       0x00200000 /* field,bit[21:21],RW,default=0x0 */
#define H25_LCPLL_CPUMP_PWRDNBf                 0x00100000 /* field,bit[20:20],RW,default=0x0 */
#define H25_LCPLL_DCOLDO_VREF_PWRDNBf           0x00040000 /* field,bit[18:18],RW,default=0x0 */
#define H25_LCPLL_DTCLDO_VREF_PWRDNBf           0x00020000 /* field,bit[17:17],RW,default=0x0 */
#define H25_LCPLL_PFDLDO_VREF_PWRDNBf           0x00010000 /* field,bit[16:16],RW,default=0x0 */
#define H25_CS_HSCLKLDO_VREF_PWRDNBf            0x00008000 /* field,bit[15:15],RW,default=0x0 */
#define H25_LCPLL_DTCLDO_BLEED_ENf              0x00004000 /* field,bit[14:14],RW,default=0x0 */
#define H25_LCPLL_PFDLDO_BLEED_ENf              0x00002000 /* field,bit[13:13],RW,default=0x0 */
#define H25_LCPLL_DCOLDO_BLEED_ENf              0x00001000 /* field,bit[12:12],RW,default=0x0 */
#define H25_CS_HSCLKLDO_BLEED_ENf               0x00000800 /* field,bit[11:11],RW,default=0x0 */
#define H25_LCPLL_DCOLDO_PGATE_PWRDNBf          0x00000400 /* field,bit[10:10],RW,default=0x0 */
#define H25_LCPLL_DTCLDO_PGATE_PWRDNBf          0x00000200 /* field,bit[9:9],RW,default=0x0 */
#define H25_LCPLL_PFDLDO_PGATE_PWRDNBf          0x00000100 /* field,bit[8:8],RW,default=0x0 */
#define H25_LCPLL_DCOLDO_PWRDNBf                0x00000080 /* field,bit[7:7],RW,default=0x0 */
#define H25_LCPLL_DTCLDO_PWRDNBf                0x00000040 /* field,bit[6:6],RW,default=0x0 */
#define H25_LCPLL_PFDLDO_PWRDNBf                0x00000020 /* field,bit[5:5],RW,default=0x0 */
#define H25_CS_HSCLKLDO_PWRDNBf                 0x00000010 /* field,bit[4:4],RW,default=0x0 */
#define H25_LCPLL_KA_PWRDNBf                    0x00000008 /* field,bit[3:3],RW,default=0x0 */
#define H25_LCPLL_KF_SELf                       0x00000006 /* field,bit[2:1],RW,default=0x1 */
#define H25_LCPLL_KM_PWRDNBf                    0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H25_CS_CSR56_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_CS_CSR57_ALLf                       0xffffffff /* reg,default=0x06306000 */
#define H25_CS_VBG_STARTUP_BYPASSf              0x10000000 /* field,bit[28:28],RW,default=0x0 */
#define H25_CS_VBG_FORCE_STARTUPf               0x08000000 /* field,bit[27:27],RW,default=0x0 */
#define H25_CS_VBG_CHOP_ENf                     0x04000000 /* field,bit[26:26],RW,default=0x1 */
#define H25_CS_VBG_DEM_ENf                      0x02000000 /* field,bit[25:25],RW,default=0x1 */
#define H25_CS_VBG_RSTf                         0x01000000 /* field,bit[24:24],RW,default=0x0 */
#define H25_CS_VBG_BYPASSf                      0x00800000 /* field,bit[23:23],RW,default=0x0 */
#define H25_CS_VBG_LEVEL_SELf                   0x00700000 /* field,bit[22:20],RW,default=0x3 */
#define H25_CS_VBG_CLKFREQ_SELf                 0x000c0000 /* field,bit[19:18],RW,default=0x0 */
#define H25_CS_VBG_DEMCLK_SELf                  0x00020000 /* field,bit[17:17],RW,default=0x0 */
#define H25_CS_VBG_CHOPCLK_SELf                 0x00010000 /* field,bit[16:16],RW,default=0x0 */
#define H25_CS_VBG_TEMPCOEFf                    0x0000e000 /* field,bit[15:13],RW,default=0x3 */
#define H25_CS_BIASMST_VREF_BYPSELf             0x00001800 /* field,bit[12:11],RW,default=0x0 */
#define H25_CS_BIASMST_BG_SPAREf                0x00000380 /* field,bit[9:7],RW,default=0x0 */
#define H25_CS_BIASMST_BGBUF_OFST_GRAYf         0x0000007c /* field,bit[6:2],RW,default=0x00 */
#define H25_CS_BIASMST_BGBUF_PWRDNBf            0x00000002 /* field,bit[1:1],RW,default=0x0 */
#define H25_CS_BIASMST_BGBUF_CAL_ENf            0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H25_CS_CSR58_ALLf                       0xffffffff /* reg,default=0x0020300F */
#define H25_CS_BIASMST_ICC_STARTUP_BYPASSf      0x04000000 /* field,bit[26:26],RW,default=0x0 */
#define H25_CS_BIASMST_ICV_STARTUP_BYPASSf      0x02000000 /* field,bit[25:25],RW,default=0x0 */
#define H25_CS_BIASMST_ICC_FORCE_STARTUPf       0x01000000 /* field,bit[24:24],RW,default=0x0 */
#define H25_CS_BIASMST_ICV_FORCE_STARTUPf       0x00800000 /* field,bit[23:23],RW,default=0x0 */
#define H25_CS_VBGBUF_CALIB_OUTf                0x00400000 /* field,bit[22:22],RO,default=0x0 */
#define H25_CS_LVRf                             0x00200000 /* field,bit[21:21],RO,default=0x1 */
#define H25_CS_RCVLDO_HTOL_ENf                  0x00020000 /* field,bit[17:17],RW,default=0x0 */
#define H25_CS_RCVLDO_PGATE_PWRDNBf             0x00010000 /* field,bit[16:16],RW,default=0x0 */
#define H25_CS_RCVLDO_FAST_STUPf                0x00008000 /* field,bit[15:15],RW,default=0x0 */
#define H25_CS_RCVLDO_VREF_SELf                 0x00007c00 /* field,bit[14:10],RW,default=0x0C */
#define H25_CS_REFCLK2LCPLL_SELf                0x00000380 /* field,bit[9:7],RW,default=0x0 */
#define H25_CS_REFCLK2RPLL_SELf                 0x00000070 /* field,bit[6:4],RW,default=0x0 */
#define H25_CS_CRYSTAL_DRV_THMf                 0x0000000f /* field,bit[3:0],RW,default=0xF */
#define H25_CS_CSR59_ALLf                       0xffffffff /* reg,default=0x0058C640 */
#define H25_LCPLL_LDO_HTOL_ENf                  0x02000000 /* field,bit[25:25],RW,default=0x0 */
#define H25_LCPLL_DCO_LDOVREF_SOURCE_SELf       0x01000000 /* field,bit[24:24],RW,default=0x0 */
#define H25_LCPLL_DCOLDO_FAST_STUPf             0x00800000 /* field,bit[23:23],RW,default=0x0 */
#define H25_LCPLL_LDOBST_CLKDIV2_SELf           0x00400000 /* field,bit[22:22],RW,default=0x1 */
#define H25_LCPLL_DCOLDO_VREF_SELf              0x003e0000 /* field,bit[21:17],RW,default=0x0C */
#define H25_LCPLL_PFDLDO_VREF_SELf              0x0001f000 /* field,bit[16:12],RW,default=0x0C */
#define H25_LCPLL_DTCLDO_VREF_SELf              0x00000f80 /* field,bit[11:7],RW,default=0x0C */
#define H25_LCPLL_LDOBST_VREF_SELf              0x0000007c /* field,bit[6:2],RW,default=0x10 */
#define H25_LCPLL_LDOBST_BYPASSf                0x00000002 /* field,bit[1:1],RW,default=0x0 */
#define H25_LCPLL_PFDLDO_FAST_STUPf             0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H25_CS_CSR60_ALLf                       0xffffffff /* reg,default=0x00000040 */
#define H25_LCPLL_K160_PWRDNBf                  0x00010000 /* field,bit[16:16],RW,default=0x0 */
#define H25_LCPLL_K160_SELf                     0x0000c000 /* field,bit[15:14],RW,default=0x0 */
#define H25_LCPLL_SPAREf                        0x00003f00 /* field,bit[13:8],RW,default=0x00 */
#define H25_LCPLL_TDC_DELAY_SELf                0x000000c0 /* field,bit[7:6],RW,default=0x1 */
#define H25_LCPLL_TDC_TEST_ENf                  0x00000020 /* field,bit[5:5],RW,default=0x0 */
#define H25_LCPLL_TDC_TEST_ALLHIf               0x00000010 /* field,bit[4:4],RW,default=0x0 */
#define H25_LCPLL_CTB_ENf                       0x00000008 /* field,bit[3:3],RW,default=0x0 */
#define H25_LCPLL_DCO_LDOVREF_HVCC_SELf         0x00000007 /* field,bit[2:0],RW,default=0x0 */
#define H25_CS_CSR61_ALLf                       0xffffffff /* reg,default=0x0000C000 */
#define H25_CS_HSCLKLDO_HTOL_ENf                0x00040000 /* field,bit[18:18],RW,default=0x0 */
#define H25_CS_HSCLKLDO_FAST_STUPf              0x00020000 /* field,bit[17:17],RW,default=0x0 */
#define H25_CS_HSCLKLDO_VREF_SELf               0x0001f000 /* field,bit[16:12],RW,default=0x0C */
#define H25_CS_REPEATER_N2S_DRVSELf             0x00000e00 /* field,bit[11:9],RW,default=0x0 */
#define H25_CS_REPEATER_S2N_DRVSELf             0x000001c0 /* field,bit[8:6],RW,default=0x0 */
#define H25_CS_REPEATER_N2S_TERMf               0x00000038 /* field,bit[5:3],RW,default=0x0 */
#define H25_CS_REPEATER_S2N_TERMf               0x00000007 /* field,bit[2:0],RW,default=0x0 */
#define H25_CS_CSR62_ALLf                       0xffffffff /* reg,default=0x00002A00 */
#define H25_CS_ADC_PWRDNBf                      0x00008000 /* field,bit[15:15],RW,default=0x0 */
#define H25_CS_TSENSOR_ENf                      0x00004000 /* field,bit[14:14],RW,default=0x0 */
#define H25_CS_ADC_VREF_SELf                    0x00002000 /* field,bit[13:13],RW,default=0x1 */
#define H25_CS_ADC_RSTf                         0x00000800 /* field,bit[11:11],RO,default=0x1 */
#define H25_CS_ADC_TEST_ENf                     0x00000400 /* field,bit[10:10],RW,default=0x0 */
#define H25_CS_ADC_VCM_SELf                     0x00000300 /* field,bit[9:8],RW,default=0x2 */
#define H25_CS_ADC_BITSTREAMOUTf                0x00000080 /* field,bit[7:7],RO,default=0x0 */
#define H25_CS_TXTERM_CAL_ICCN_PWRDNBf          0x00000002 /* field,bit[1:1],RW,default=0x0 */
#define H25_CS_TXTERM_CAL_ICCP_PWRDNBf          0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H25_CS_CSR63_ALLf                       0xffffffff /* reg,default=0x001F0000 */
#define H25_CS_RXTERM_CAL_ENf                   0x40000000 /* field,bit[30:30],RW,default=0x0 */
#define H25_CS_TXDRV_UP_OCBf                    0x20000000 /* field,bit[29:29],RW,default=0x0 */
#define H25_CS_TXDRV_UP_SCf                     0x10000000 /* field,bit[28:28],RW,default=0x0 */
#define H25_CS_TXDRV_DN_OCf                     0x08000000 /* field,bit[27:27],RW,default=0x0 */
#define H25_CS_TXDRV_DN_SCBf                    0x04000000 /* field,bit[26:26],RW,default=0x0 */
#define H25_CS_TXDRV_DN_CALf                    0x03e00000 /* field,bit[25:21],RW,default=0x00 */
#define H25_CS_TXDRV_UPB_CALf                   0x001f0000 /* field,bit[20:16],RW,default=0x1F */
#define H25_CS_REFCLK_COM_SPAREf                0x0000ff00 /* field,bit[15:8],RW,default=0x00 */
#define H25_CS_SS_SPAREf                        0x000000ff /* field,bit[7:0],RW,default=0x00 */
#define H25_CS_CSR64_ALLf                       0xffffffff /* reg,default=0x00F00008 */
#define H25_CS_RCD2RCV_PWRDNBf                  0x08000000 /* field,bit[27:27],RO,default=0x0 */
#define H25_CS_RCD_X_BUF_PWRDNBf                0x04000000 /* field,bit[26:26],RO,default=0x0 */
#define H25_CS_RCD_NORTH_BUF_PWRDNBf            0x02000000 /* field,bit[25:25],RO,default=0x0 */
#define H25_CS_RCD_SOUTH_BUF_PWRDNBf            0x01000000 /* field,bit[24:24],RO,default=0x0 */
#define H25_CS_RCD_NORTH_BIAS_SELf              0x00c00000 /* field,bit[23:22],RW,default=0x3 */
#define H25_CS_RCD_SOUTH_BIAS_SELf              0x00300000 /* field,bit[21:20],RW,default=0x3 */
#define H25_CS_SEL_N2Xf                         0x00080000 /* field,bit[19:19],RO,default=0x0 */
#define H25_CS_SEL_S2Xf                         0x00040000 /* field,bit[18:18],RO,default=0x0 */
#define H25_CS_SEL_X2Nf                         0x00020000 /* field,bit[17:17],RO,default=0x0 */
#define H25_CS_SEL_X2Sf                         0x00010000 /* field,bit[16:16],RO,default=0x0 */
#define H25_CS_BOOSTOSC_DIV2SELf                0x00000080 /* field,bit[7:7],RW,default=0x0 */
#define H25_CS_BOOSTOSC_IDAC_CALf               0x0000003f /* field,bit[5:0],RW,default=0x08 */
#define H25_CS_CSR65_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_CS_BANDGAP_ATB_SELf                 0xe0000000 /* field,bit[31:29],RW,default=0x0 */
#define H25_CS_TSENSOR_ATB_SELf                 0x18000000 /* field,bit[28:27],RW,default=0x0 */
#define H25_CS_SUPPLYHALF_ATB_SELf              0x06000000 /* field,bit[26:25],RW,default=0x0 */
#define H25_CS_BIASMST_ATB_SELf                 0x01c00000 /* field,bit[24:22],RW,default=0x0 */
#define H25_CS_REFCLK_COM_ATB_SELf              0x00300000 /* field,bit[21:20],RW,default=0x0 */
#define H25_CS_RCVLDO_ATB_SELf                  0x000e0000 /* field,bit[19:17],RW,default=0x0 */
#define H25_LCPLL_LDOBST_ATB_SELf               0x0001c000 /* field,bit[16:14],RW,default=0x0 */
#define H25_LCPLL_LDO_ATB_SELf                  0x00003800 /* field,bit[13:11],RW,default=0x0 */
#define H25_CS_BOOSTOSC_ATB_SELf                0x00000600 /* field,bit[10:9],RW,default=0x0 */
#define H25_CS_SPINECLK_ATB_SELf                0x000001c0 /* field,bit[8:6],RW,default=0x0 */
#define H25_CS_ATB_SELf                         0x00000038 /* field,bit[5:3],RW,default=0x0 */
#define H25_CS_ADC_ATB_SELf                     0x00000007 /* field,bit[2:0],RW,default=0x0 */
#define H25_CS_CSR66_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_CS_PIN_ATB_SELf                     0x00700000 /* field,bit[22:20],RW,default=0x0 */
#define H25_CS_BIASMST_VGS_SENSOR_ATB_SELf      0x000f0000 /* field,bit[19:16],RW,default=0x0 */
#define H25_CS_CTB_ENf                          0x00000080 /* field,bit[7:7],RW,default=0x0 */
#define H25_CS_CTB_LOCALSELf                    0x00000040 /* field,bit[6:6],RW,default=0x0 */
#define H25_CS_CTB_SELf                         0x0000003c /* field,bit[5:2],RW,default=0x0 */
#define H25_CS_DFX_ENf                          0x00000002 /* field,bit[1:1],RW,default=0x0 */
#define H25_CS_DFX_OUTf                         0x00000001 /* field,bit[0:0],RO,default=0x0 */
#define H25_TX_CSR0_ALLf                        0xffffffff /* reg,default=0x00000008 */
#define H25_TX_DIG_IDf                          0x00000040 /* field,bit[6:6],RO,default=0x0 */
#define H25_DDS_ANA_IDf                         0x0000003f /* field,bit[5:0],RO,default=0x08 */
#define H25_TX_CSR1_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H25_TX_FSM_OPERAND_Lf                   0xffff0000 /* field,bit[31:16],RWW,default=0x0000 */
#define H25_TX_FSM_OPERAND_Rf                   0x0000ffff /* field,bit[15:0],RWW,default=0x0000 */
#define H25_TX_CSR2_ALLf                        0xffffffff /* reg,default=0x40000000 */
#define H25_TX_FSM_PAGE_SELf                    0x70000000 /* field,bit[30:28],RO,default=0x4 */
#define H25_TX_FSM_SRAM_OFST_ADDRf              0x0fffc000 /* field,bit[27:14],RW,default=0x0000 */
#define H25_TX_FSM_OFST_ADDRf                   0x00003fff /* field,bit[13:0],RO,default=0x0000 */
#define H25_TX_CSR3_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H25_TX_FSM_STARTf                       0x00004000 /* field,bit[14:14],RWW,default=0x0 */
#define H25_TX_FSM_START_ADDRf                  0x00003fff /* field,bit[13:0],RW,default=0x0000 */
#define H25_TX_CSR4_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H25_TX_FSM_CALC_RESULTf                 0xffffffff /* field,bit[31:0],RO,default=0x00000000 */
#define H25_TX_CSR5_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H25_TX_FSM_OPERATE_DATAf                0xffffffff /* field,bit[31:0],RO,default=0x00000000 */
#define H25_TX_CSR6_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H25_TX_FSM_OPERATE_ADDRf                0xffff8000 /* field,bit[31:15],RO,default=0x00000 */
#define H25_TX_FSM_CMD_POINTERf                 0x00003fff /* field,bit[13:0],RO,default=0x0000 */
#define H25_TX_CSR7_ALLf                        0xffffffff /* reg,default=0x00010000 */
#define H25_TX_FSM_OPERATE_MASKf                0xffc00000 /* field,bit[31:22],RO,default=0x000 */
#define H25_TX_FSM_OPERATORf                    0x001e0000 /* field,bit[20:17],RO,default=0x0 */
#define H25_TX_FSM_DONEf                        0x00010000 /* field,bit[16:16],RO,default=0x1 */
#define H25_TX_FSM_CMDf                         0x0000ff00 /* field,bit[15:8],RO,default=0x00 */
#define H25_TX_FSM_STATUSf                      0x00000003 /* field,bit[1:0],RO,default=0x0 */
#define H25_TX_CSR8_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H25_TX_FSM_STACK_ADDR1f                 0x0fffc000 /* field,bit[27:14],RO,default=0x0000 */
#define H25_TX_FSM_STACK_ADDR0f                 0x00003fff /* field,bit[13:0],RO ,default=0x0000 */
#define H25_TX_CSR9_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H25_TX_FSM_STACK_ADDR3f                 0x0fffc000 /* field,bit[27:14],RO,default=0x0000 */
#define H25_TX_FSM_STACK_ADDR2f                 0x00003fff /* field,bit[13:0],RO ,default=0x0000 */
#define H25_TX_CSR10_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_TX_FSM_VARIABLE_Af                  0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H25_TX_CSR11_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_TX_FSM_VARIABLE_Bf                  0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H25_TX_CSR12_ALLf                       0xffffffff /* reg,default=0x00100000 */
#define H25_TX_FSM_HOLD_ENf                     0x00100000 /* field,bit[20:20],RWW,default=0x1 */
#define H25_TX_FSM_STEP_DEBUGf                  0x00080000 /* field,bit[19:19],RW,default=0x0 */
#define H25_TX_FSM_CLRf                         0x00040000 /* field,bit[18:18],RW,default=0x0 */
#define H25_TX_FSM_TIMER_EXPf                   0x0003c000 /* field,bit[17:14],RW,default=0x0 */
#define H25_TX_FSM_TIMER_BASEf                  0x00003fff /* field,bit[13:0],RW,default=0x0000 */
#define H25_TX_CSR13_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_TX_INIT_STATUSf                     0x00100000 /* field,bit[20:20],RW,default=0x0 */
#define H25_TX_PLL1_STATUSf                     0x00080000 /* field,bit[19:19],RW,default=0x0 */
#define H25_TX_PLL0_STATUSf                     0x00040000 /* field,bit[18:18],RW,default=0x0 */
#define H25_TX_ALL_SLICE_INIT_REQf              0x00020000 /* field,bit[17:17],RO,default=0x0 */
#define H25_TX_ALL_SLICE_PLL1_REQf              0x00010000 /* field,bit[16:16],RO,default=0x0 */
#define H25_TX_ALL_SLICE_PLL0_REQf              0x00008000 /* field,bit[15:15],RO,default=0x0 */
#define H25_TX_INIT_REQf                        0x00004000 /* field,bit[14:14],RW,default=0x0 */
#define H25_TX_PLL1_REQf                        0x00002000 /* field,bit[13:13],RW,default=0x0 */
#define H25_TX_PLL0_REQf                        0x00001000 /* field,bit[12:12],RW,default=0x0 */
#define H25_TX_FSM_INT2f                        0x00000f00 /* field,bit[11:8],RWW,default=0x0 */
#define H25_TX_FSM_INT1f                        0x000000f0 /* field,bit[7:4],RWW,default=0x0 */
#define H25_TX_FSM_INT0f                        0x0000000f /* field,bit[3:0],RWW,default=0x0 */
#define H25_TX_CSR14_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_TX_CSR15_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_TX_FSM_WAIT_FLAG_CTRLf              0x60000000 /* field,bit[30:29],RW,default=0x0 */
#define H25_TX_FSM_CLR_ENf                      0x10000000 /* field,bit[28],RWW,default=0x0 */
#define H25_TX_FSM_TRX_INT_ADDRf                0x0fffc000 /* field,bit[27:14],RW,default=0x0000 */
#define H25_TX_FSM_SDPI_START_ADDRf             0x00003fff /* field,bit[13:0],RW,default=0x0000 */
#define H25_TX_CSR16_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_TX_FSM_CURR_FWf                     0x00fc0000 /* field,bit[23:18],RO,default=0x00 */
#define H25_TX_SDPI_EVENT_ACKf                  0x00020000 /* field,bit[17:17],RW,default=0x0 */
#define H25_TX_SDPI_READYf                      0x00010000 /* field,bit[16:16],RW,default=0x0 */
#define H25_TX_SDPI_EVENT_STATUSf               0x0000ffff /* field,bit[15:0],RW,default=0x0000 */
#define H25_TX_CSR17_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_TX_SDPI_EVENT_CMD_PINf              0xffffffff /* field,bit[31:0],RO,default=0x00000000 */
#define H25_TX_CSR18_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_TX_CSR19_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_TX_SDPI_EVENT_CMDf                  0xffffffff /* field,bit[31:0],RWW,default=0x00000000 */
#define H25_TX_CSR20_ALLf                       0xffffffff /* reg,default=0x09000000 */
#define H25_TX_SDPI_PHY_MODE_PIN_ENf            0x20000000 /* field,bit[29:29],RW,default=0x0 */
#define H25_TX_SDPI_RESET_PIN_ENf               0x10000000 /* field,bit[28:28],RW,default=0x0 */
#define H25_TX_SDPI_EVENT_PIN_ENf               0x08000000 /* field,bit[27:27],RW,default=0x1 */
#define H25_TX_SDPI_RESET_FSM_ENf               0x04000000 /* field,bit[26:26],RW,default=0x0 */
#define H25_TX_SDPI_EVENT_FSM_ENf               0x03fc0000 /* field,bit[25:18],RW,default=0x40 */
#define H25_TX_SDPI_MODEf                       0x0003c000 /* field,bit[17:14],RW,default=0x0 */
#define H25_TX_SDPI_RESETf                      0x00002000 /* field,bit[13:13],RW,default=0x0 */
#define H25_TX_SDPI_EVENT_REQf                  0x00001000 /* field,bit[12:12],RWW,default=0x0 */
#define H25_TX_SDPI_MODE_STATUSf                0x00000f00 /* field,bit[11:8],RO,default=0x0 */
#define H25_TX_SDPI_RESET_STATUSf               0x00000080 /* field,bit[7:7],RO,default=0x0 */
#define H25_TX_SDPI_EVENT_ENABLE_STATUSf        0x00000040 /* field,bit[6:6],RO,default=0x0 */
#define H25_TX_SDPI_MODE_PINf                   0x0000003c /* field,bit[5:2],RO,default=0x0 */
#define H25_TX_SDPI_RESET_PINf                  0x00000002 /* field,bit[1:1],RO,default=0x0 */
#define H25_TX_SDPI_EVENT_ENABLE_PINf           0x00000001 /* field,bit[0:0],RO,default=0x0 */
#define H25_TX_CSR21_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_TX_CURR_RATE_STATUSf                0x003f0000 /* field,bit[21:16],RW,default=0x00 */
#define H25_TX_CURR_POWER_STATUSf               0x0000f000 /* field,bit[15:12],RW,default=0x0 */
#define H25_TX_LOCAL_LFf                        0x00000fc0 /* field,bit[11:6],RW,default=0x00 */
#define H25_TX_LOCAL_FSf                        0x0000003f /* field,bit[5:0],RW,default=0x00 */
#define H25_TX_CSR22_ALLf                       0xffffffff /* reg,default=0x0000007F */
#define H25_TX_RWREG_CLK_ONLINE_ENf             0x00010000 /* field,bit[16],RWW,default=0x0 */
#define H25_TX_WCLK_ENf                         0x00008000 /* field,bit[15:15],RW,default=0x0 */
#define H25_TX_WCLK_GATEf                       0x00004000 /* field,bit[14:14],RW,default=0x0 */
#define H25_TX_PRBS_CLK_ENf                     0x00002000 /* field,bit[13:13],RW,default=0x0 */
#define H25_TX_PA_CLK_ENf                       0x00001000 /* field,bit[12:12],RW,default=0x0 */
#define H25_TX_DETECTRX_CLK_ENf                 0x00000800 /* field,bit[11:11],RW,default=0x0 */
#define H25_TX_FFE_MAPPING_DGf                  0x00000400 /* field,bit[10:10],RO,default=0x0 */
#define H25_TX_FFE_MAPPING_CLK_ENf              0x00000200 /* field,bit[9:9],RW,default=0x0 */
#define H25_TX_FSM_CLK_ENf                      0x00000100 /* field,bit[8:8],RW,default=0x0 */
#define H25_TX_TXO_CLK_ENf                      0x00000080 /* field,bit[7:7],RW,default=0x0 */
#define H25_TX_CALIB_SOFT_RSTNf                 0x00000040 /* field,bit[6:6],RW,default=0x1 */
#define H25_TX_PRBS_SOFT_RSTNf                  0x00000020 /* field,bit[5:5],RW,default=0x1 */
#define H25_TX_SOFT_RSTNf                       0x00000010 /* field,bit[4:4],RW,default=0x1 */
#define H25_TX_PA_GRBX_SOFT_RSTNf               0x00000008 /* field,bit[3:3],RW,default=0x1 */
#define H25_TX_FFE_SOFT_RSTNf                   0x00000004 /* field,bit[2:2],RW,default=0x1 */
#define H25_TX_FSM_SOFT_RSTNf                   0x00000002 /* field,bit[1:1],RW,default=0x1 */
#define H25_TX_DETECTRX_SOFT_RSTNf              0x00000001 /* field,bit[0:0],RW,default=0x1 */
#define H25_TX_CSR23_ALLf                       0xffffffff /* reg,default=0x00004F9E */
#define H25_TX_ADC_CLK_DIV_RATIOf               0x00007f00 /* field,bit[14:8],RW,default=0x4F */
#define H25_TX_COMP_CLK_DIV_RATIOf              0x000000fe /* field,bit[7:1],RW,default=0x4F */
#define H25_TX_CALIB_CLK_ENf                    0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H25_TX_CSR24_ALLf                       0xffffffff /* reg,default=0x00000019 */
#define H25_TX_IDLE_EN_POSEDGE_DLYf             0x00000038 /* field,bit[5:3],RW,default=0x3 */
#define H25_TX_IDLE_EN_NEGEDGE_DLYf             0x00000007 /* field,bit[2:0],RW,default=0x1 */
#define H25_TX_CSR25_ALLf                       0xffffffff /* reg,default=0x1C000000 */
#define H25_TX_LFDATA_ENABLE_PIN_ENf            0x20000000 /* field,bit[29:29],RW,default=0x0 */
#define H25_TX_CTB_DRV_PWRDNB_CTRL_MODEf        0x10000000 /* field,bit[28:28],RW,default=0x1 */
#define H25_TXCP_SOURCE_SEL_CTRL_MODEf          0x08000000 /* field,bit[27:27],RW,default=0x1 */
#define H25_TX_LFDATA_PIN_ENf                   0x04000000 /* field,bit[26:26],RW,default=0x1 */
#define H25_TX_ELECIDLE_PIN_ENf                 0x02000000 /* field,bit[25:25],RW,default=0x0 */
#define H25_TX_LFDATA_ENABLEf                   0x01000000 /* field,bit[24:24],RW,default=0x0 */
#define H25_TX_ELECIDLEf                        0x00010000 /* field,bit[16],RW,default=0x0 */
#define H25_TX_CTB_DRV_PWRDNBf                  0x00008000 /* field,bit[15:15],RW,default=0x0 */
#define H25_TXCP_SOURCE_SELf                    0x00006000 /* field,bit[14:13],RW,default=0x0 */
#define H25_TX_LFDATA_ENABLE_PIN_STf            0x00001000 /* field,bit[12:12],RO,default=0x0 */
#define H25_TX_ELECIDLE_PIN_STf                 0x00000ff0 /* field,bit[11:4],RO,default=0x00 */
#define H25_TX_CTB_DRV_PWRDNB_CURR_STf          0x00000008 /* field,bit[3:3],RO,default=0x0 */
#define H25_TXCP_SOURCE_SEL_CURR_STf            0x00000006 /* field,bit[2:1],RO,default=0x0 */
#define H25_TX_TXDRV_IDLE_EN_CURR_STf           0x00000001 /* field,bit[0:0],RO,default=0x0 */
#define H25_TX_CSR26_ALLf                       0xffffffff /* reg,default=0x007D03E8 */
#define H25_TX_DETECTRX_ENABLEf                 0x04000000 /* field,bit[26:26],RWW,default=0x0 */
#define H25_TX_DETECTRX_WAIT1_TIMEf             0x03ffe000 /* field,bit[25:13],RW,default=0x03E8 */
#define H25_TX_DETECTRX_WAIT2_TIMEf             0x00001fff /* field,bit[12:0],RW,default=0x03E8 */
#define H25_TX_CSR27_ALLf                       0xffffffff /* reg,default=0x00258FA0 */
#define H25_TX_DETECTRX_CHARGE_TIMEf            0x00ffe000 /* field,bit[23:13],RW,default=0x12C */
#define H25_TX_DETECTRX_DISCHARGE_TIMEf         0x00001ffc /* field,bit[12:2],RW,default=0x3E8 */
#define H25_TX_DETECTRX_READYf                  0x00000002 /* field,bit[1:1],RWW,default=0x0 */
#define H25_TX_DETECTRX_RESULT_Nf               0x00000001 /* field,bit[0:0],RWW,default=0x0 */
#define H25_TX_CSR28_ALLf                       0xffffffff /* reg,default=0x00E00040 */
#define H25_TX_DEEMPHf                          0x7fffe000 /* field,bit[30:13],RWW,default=0x00700 */
#define H25_TX_MARGINf                          0x00001e00 /* field,bit[12:9],RWW,default=0x0 */
#define H25_TX_TERMINATION_CTRLf                0x00000100 /* field,bit[8:8],RWW,default=0x0 */
#define H25_TX_FFE_MODEf                        0x00000040 /* field,bit[6],RW,default=0x1 */
#define H25_TX_FFE_ENABLE_NEG_DLYf              0x00000030 /* field,bit[5:4],RW,default=0x0 */
#define H25_TX_FFE_ENABLEf                      0x00000008 /* field,bit[3:3],RW,default=0x0 */
#define H25_TX_FFE_ENABLE_PIN_ENf               0x00000004 /* field,bit[2:2],RW,default=0x0 */
#define H25_TX_FFE_ENABLE_PIN_STf               0x00000002 /* field,bit[1:1],RO,default=0x0 */
#define H25_TX_FFE_ENABLE_CURR_STf              0x00000001 /* field,bit[0:0],RO,default=0x0 */
#define H25_TX_CSR29_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_TXDRV_PRE1TAP_PWRDNB_CURR_STf       0x00200000 /* field,bit[21],RO,default=0x0 */
#define H25_TXDRV_POST1TAP_PWRDNB_CURR_STf      0x00100000 /* field,bit[20],RO,default=0x0 */
#define H25_TXDRV_POST1XTAP_PWRDNB_CURR_STf     0x00080000 /* field,bit[19],RO,default=0x0 */
#define H25_TXDRV_PRE1_SEL_CURR_STf             0x0007f000 /* field,bit[18:12],RO,default=0x00 */
#define H25_TXDRV_POST1_SEL_CURR_STf            0x00000fc0 /* field,bit[11:6],RO,default=0x00 */
#define H25_TXDRV_POST1X_SEL_CURR_STf           0x0000003f /* field,bit[5:0],RO,default=0x00 */
#define H25_TX_CSR30_ALLf                       0xffffffff /* reg,default=0x0FFFFFFF */
#define H25_TXDRV_DN_SCB_CURR_STf               0x0fffffff /* field,bit[27:0],RO,default=0xFFFFFFF */
#define H25_TX_CSR31_ALLf                       0xffffffff /* reg,default=0x00000820 */
#define H25_TX_DATA_VALID_PIN_ENf               0x00100000 /* field,bit[20:20],RW,default=0x0 */
#define H25_TX_POLARITY_ENf                     0x00080000 /* field,bit[19:19],RW,default=0x0 */
#define H25_TX_TX2RX_PARLPBK_ENf                0x00040000 /* field,bit[18:18],RW,default=0x0 */
#define H25_TX_RX2TX_PARLPBK_ENf                0x00020000 /* field,bit[17:17],RW,default=0x0 */
#define H25_TXCP_CLKSLIP_SELf                   0x00008000 /* field,bit[15:15],RW,default=0x0 */
#define H25_TX_PA_TEST_ENf                      0x00002000 /* field,bit[13:13],RW,default=0x0 */
#define H25_TX_PA_LOCK_SUCCESSf                 0x00001000 /* field,bit[12:12],RO,default=0x0 */
#define H25_TX_PA_COMPARE_COUNT_THf             0x00000f00 /* field,bit[11:8],RW,default=0x8 */
#define H25_TX_PA_STARTf                        0x00000080 /* field,bit[7:7],RWW,default=0x0 */
#define H25_TX_PA_WAIT_TIMEf                    0x00000060 /* field,bit[6:5],RW,default=0x1 */
#define H25_TX_PA_ADJ_TIMESf                    0x0000001f /* field,bit[4:0],RW,default=0x00 */
#define H25_TX_CSR32_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_TX_PRBS_WIDTH_SELf                  0x000c0000 /* field,bit[19:18],RW,default=0x0 */
#define H25_TX_PRBS_ENf                         0x00020000 /* field,bit[17:17],RW,default=0x0 */
#define H25_TX_PRBS_PATT_SELf                   0x0001f000 /* field,bit[16:12],RW,default=0x00 */
#define H25_TX_PRBS_ERR_INJ_ENf                 0x00000800 /* field,bit[11:11],RW,default=0x0 */
#define H25_TX_PRBS_ERR_INJ_ONCEf               0x00000400 /* field,bit[10:10],RW,default=0x0 */
#define H25_TX_PRBS_ERR_INJ_POSITIONf           0x000003f0 /* field,bit[9:4],RW,default=0x00 */
#define H25_TX_PRBS_ERR_INJ_INTVLf              0x0000000f /* field,bit[3:0],RW,default=0x0 */
#define H25_TX_CSR33_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_TX_PRBS_CUST_PATT_0f                0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H25_TX_CSR34_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_TX_PRBS_CUST_PATT_1f                0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H25_TX_CSR35_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_TX_PRBS_CUST_PATT_2f                0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H25_TX_CSR36_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_TX_PRBS_CUST_PATT_3f                0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H25_TX_CSR37_ALLf                       0xffffffff /* reg,default=0x04207F00 */
#define H25_DDS_CALIB_TRIGGER_SELf              0xc0000000 /* field,bit[31:30],RW,default=0x0 */
#define H25_DDS_GCALIB_CODE_FORMATf             0x20000000 /* field,bit[29:29],RW,default=0x0 */
#define H25_DDS_GCALIB_DIRECTIONf               0x10000000 /* field,bit[28:28],RW,default=0x0 */
#define H25_DDS_GCALIB_TRANS_MAXf               0x0f000000 /* field,bit[27:24],RW,default=0x4 */
#define H25_DDS_GCALIB_INIT_CTRL_CODEf          0x00ff0000 /* field,bit[23:16],RWW,default=0x20 */
#define H25_DDS_GCALIB_CTRL_CODE_MAXf           0x0000ff00 /* field,bit[15:8],RW,default=0x7F */
#define H25_DDS_GCALIB_CTRL_CODE_MINf           0x000000ff /* field,bit[7:0],RW,default=0x00 */
#define H25_TX_CSR38_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_DDS_GCALIB_CLRf                     0x00800000 /* field,bit[23:23],RW,default=0x0 */
#define H25_DDS_GCALIB_TRANS_CNTf               0x00780000 /* field,bit[22:19],RO,default=0x0 */
#define H25_DDS_GCALIB_DONEf                    0x00040000 /* field,bit[18:18],RO,default=0x0 */
#define H25_DDS_CALIB_STARTf                    0x00020000 /* field,bit[17:17],RWW,default=0x0 */
#define H25_DDS_CTRL_CODE_GET_TYPEf             0x0000e000 /* field,bit[15:13],RW,default=0x0 */
#define H25_DDS_DECIMATION_READYf               0x00001000 /* field,bit[12:12],RO,default=0x0 */
#define H25_DDS_DECIMATION_DATAf                0x00000fff /* field,bit[11:0],RO,default=0x000 */
#define H25_TX_CSR39_ALLf                       0xffffffff /* reg,default=0x00000200 */
#define H25_DDS_ADC_COMPARE_STATUSf             0x00200000 /* field,bit[21:21],RO,default=0x0 */
#define H25_DDS_ADC_COMPSTATUS_DEADBAND_Pf      0x00100000 /* field,bit[20:20],RO,default=0x0 */
#define H25_DDS_ADC_COMPSTATUS_DEADBAND_Mf      0x00080000 /* field,bit[19:19],RO,default=0x0 */
#define H25_DDS_ADC_CONVERSION_MODEf            0x00040000 /* field,bit[18:18],RW,default=0x0 */
#define H25_DDS_ADC_DEADBAND_SELf               0x00030000 /* field,bit[17:16],RW,default=0x0 */
#define H25_DDS_ADC_FILTER_ORDERf               0x00008000 /* field,bit[15:15],RW,default=0x0 */
#define H25_DDS_DECIMATION_FACTOR_SELf          0x00006000 /* field,bit[14:13],RW,default=0x0 */
#define H25_DDS_ADC_REFERENCE_VALUEf            0x00001ffe /* field,bit[12:1],RW,default=0x100 */
#define H25_DDS_ADC_START_MEASUREMENTf          0x00000001 /* field,bit[0:0],RWW,default=0x0 */
#define H25_TX_CSR40_ALLf                       0xffffffff /* reg,default=0x00640000 */
#define H25_DDS_TIMER_EXPf                      0x40000000 /* field,bit[30:30],RW,default=0x0 */
#define H25_DDS_TIMER_BASEf                     0x3fff0000 /* field,bit[29:16],RW,default=0x0064 */
#define H25_DDS_TIMER_STARTf                    0x00000002 /* field,bit[1:1],RWW,default=0x0 */
#define H25_DDS_TIMER_CLRf                      0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H25_TX_CSR41_ALLf                       0xffffffff /* reg,default=0x00200050 */
#define H25_DDS_RXSUMMER_OFST_CALIBf            0x00800000 /* field,bit[23:23],RW,default=0x0 */
#define H25_DDS_RX_CALIB_PWM_HSDECT_WINDOWf     0x00600000 /* field,bit[22:21],RW,default=0x1 */
#define H25_DDS_RX_CALIB_PWM_HSDECT_SELf        0x00100000 /* field,bit[20:20],RW,default=0x0 */
#define H25_DDS_RX1_CALIB_PWM_HSDECT_DETE_STARTf0x00080000 /* field,bit[19:19],RWW,default=0x0 */
#define H25_DDS_RX0_CALIB_PWM_HSDECT_DETE_STARTf0x00040000 /* field,bit[18:18],RWW,default=0x0 */
#define H25_DDS_COMPARE_OUTf                    0x00020000 /* field,bit[17:17],RO,default=0x0 */
#define H25_DDS_RD_REFRESHf                     0x00010000 /* field,bit[16:16],RW,default=0x0 */
#define H25_DDS_ADC_TIMER_CLRf                  0x00008000 /* field,bit[15:15],RW,default=0x0 */
#define H25_DDS_ADC_TIMER_EXPf                  0x00004000 /* field,bit[14:14],RW,default=0x0 */
#define H25_DDS_ADC_TIMER_BASEf                 0x00003fff /* field,bit[13:0],RW,default=0x0050 */
#define H25_TX_CSR42_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_TXDRV_DN_OC_CURR_STf                0x0fffffff /* field,bit[27:0],RO,default=0x0000000 */
#define H25_TX_CSR43_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_TX_MARGIN_ERR_INTf                  0x00000400 /* field,bit[10:10],RO,default=0x0 */
#define H25_TX_FFE_C_MIN1_ERR_INTf              0x00000200 /* field,bit[9:9],RO,default=0x0 */
#define H25_TX_FFE_C_PLUS1_ERR_INTf             0x00000100 /* field,bit[8:8],RO,default=0x0 */
#define H25_TX_FFE_C_0_ERR_INTf                 0x00000080 /* field,bit[7:7],RO,default=0x0 */
#define H25_TX_FSM_POINT_ERROR_INTf             0x00000040 /* field,bit[6:6],RO,default=0x0 */
#define H25_TX_FSM_CMD_ERROR_INTf               0x00000020 /* field,bit[5:5],RO,default=0x0 */
#define H25_TX_FSM_APB_SLVERR_INTf              0x00000010 /* field,bit[4:4],RO,default=0x0 */
#define H25_TX_FSM_WAIT_OUT_FLAG_INTf           0x00000008 /* field,bit[3:3],RO,default=0x0 */
#define H25_TX_SDPI_ERROR_INTf                  0x00000004 /* field,bit[2:2],RO,default=0x0 */
#define H25_DDS_CALIB_GCAL_INTf                 0x00000002 /* field,bit[1:1],RO,default=0x0 */
#define H25_TX_SOFT_INTf                        0x00000001 /* field,bit[0:0],RO,default=0x0 */
#define H25_TX_CSR44_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_TX_MARGIN_ERR_INT_SOURCEf           0x00000400 /* field,bit[10:10],RWW,default=0x0 */
#define H25_TX_FFE_C_MIN1_ERR_INT_SOURCEf       0x00000200 /* field,bit[9:9],RWW,default=0x0 */
#define H25_TX_FFE_C_PLUS1_ERR_INT_SOURCEf      0x00000100 /* field,bit[8:8],RWW,default=0x0 */
#define H25_TX_FFE_C_0_ERR_INT_SOURCEf          0x00000080 /* field,bit[7:7],RWW,default=0x0 */
#define H25_TX_FSM_POINT_ERROR_INT_SOURCEf      0x00000040 /* field,bit[6:6],RWW,default=0x0 */
#define H25_TX_FSM_CMD_ERROR_INT_SOURCEf        0x00000020 /* field,bit[5:5],RWW,default=0x0 */
#define H25_TX_FSM_APB_SLVERR_INT_SOURCEf       0x00000010 /* field,bit[4:4],RWW,default=0x0 */
#define H25_TX_FSM_WAIT_OUT_FLAG_INT_SOURCEf    0x00000008 /* field,bit[3:3],RWW,default=0x0 */
#define H25_TX_SDPI_ERROR_INT_SOURCEf           0x00000004 /* field,bit[2:2],RWW,default=0x0 */
#define H25_DDS_CALIB_GCAL_INT_SOURCEf          0x00000002 /* field,bit[1:1],RWW,default=0x0 */
#define H25_TX_SOFT_INT_SOURCEf                 0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H25_TX_CSR45_ALLf                       0xffffffff /* reg,default=0x000007FF */
#define H25_DDS_DTB_OUT_SELf                    0x00038000 /* field,bit[17:15],RW,default=0x0 */
#define H25_TX_DTB_OUT_SELf                     0x00007800 /* field,bit[14:11],RW,default=0x0 */
#define H25_TX_MARGIN_ERR_INT_MASKf             0x00000400 /* field,bit[10:10],RW,default=0x1 */
#define H25_TX_FFE_C_MIN1_ERR_INT_MASKf         0x00000200 /* field,bit[9:9],RW,default=0x1 */
#define H25_TX_FFE_C_PLUS1_ERR_INT_MASKf        0x00000100 /* field,bit[8:8],RW,default=0x1 */
#define H25_TX_FFE_C_0_ERR_INT_MASKf            0x00000080 /* field,bit[7:7],RW,default=0x1 */
#define H25_TX_FSM_POINT_ERROR_INT_MASKf        0x00000040 /* field,bit[6:6],RW,default=0x1 */
#define H25_TX_FSM_CMD_ERROR_INT_MASKf          0x00000020 /* field,bit[5:5],RW,default=0x1 */
#define H25_TX_FSM_APB_SLVERR_INT_MASKf         0x00000010 /* field,bit[4:4],RW,default=0x1 */
#define H25_TX_FSM_WAIT_OUT_FLAG_INT_MASKf      0x00000008 /* field,bit[3:3],RW,default=0x1 */
#define H25_TX_SDPI_ERROR_INT_MASKf             0x00000004 /* field,bit[2:2],RW,default=0x1 */
#define H25_DDS_CALIB_GCAL_INT_MASKf            0x00000002 /* field,bit[1:1],RW,default=0x1 */
#define H25_TX_SOFT_INT_MASKf                   0x00000001 /* field,bit[0:0],RW,default=0x1 */
#define H25_TX_CSR46_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_TX_BSEf                             0x00001000 /* field,bit[12:12],RW,default=0x0 */
#define H25_TX_SPARE_OUTf                       0x00000c00 /* field,bit[11:10],RW,default=0x0 */
#define H25_TX_SPARE_INf                        0x00000300 /* field,bit[9:8],RO,default=0x0 */
#define H25_TX_SPAREf                           0x000000ff /* field,bit[7:0],RW,default=0x00 */
#define H25_TX_CSR47_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_TX_DIG_SPARE0f                      0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H25_TX_CSR48_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_TX_DIG_SPARE1f                      0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H25_TX_CSR49_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_TX_CSR50_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_DDS_BIASRCV_ICC_TESTMODEf           0x10000000 /* field,bit[28],RW,default=0x0 */
#define H25_DDS_BIASRCV_ICV_TESTMODEf           0x08000000 /* field,bit[27],RW,default=0x0 */
#define H25_TXDRV_MAINTAP_PWRDNBf               0x07800000 /* field,bit[26:23],RW,default=0x0 */
#define H25_TXDP_P2S_PWRDNBf                    0x00400000 /* field,bit[22],RW,default=0x0 */
#define H25_TXCP_CKTREE_PWRDNBf                 0x00200000 /* field,bit[21],RW,default=0x0 */
#define H25_TXCP_QDIV_PWRDNBf                   0x00100000 /* field,bit[20],RW,default=0x0 */
#define H25_TXCP_PDIV_HALF_PWRDNBf              0x00080000 /* field,bit[19],RW,default=0x0 */
#define H25_TXCP_PDIV_PWRDNBf                   0x00040000 /* field,bit[18],RW,default=0x0 */
#define H25_TXDRVLDO_PWRDNBf                    0x00020000 /* field,bit[17],RW,default=0x0 */
#define H25_TXDRVLDO_PGATE_PWRDNBf              0x00010000 /* field,bit[16],RW,default=0x0 */
#define H25_TXDRVLDO_BLEED_ENf                  0x00008000 /* field,bit[15],RW,default=0x0 */
#define H25_TXDRV_LVCCPGATE_PWRDNBf             0x00004000 /* field,bit[14],RW,default=0x0 */
#define H25_TXCP_LVCCPGATE_PWRDNBf              0x00002000 /* field,bit[13],RW,default=0x0 */
#define H25_DSCP_HSCLK1RCV_1STAGE_PWRDNBf       0x00001000 /* field,bit[12],RW,default=0x0 */
#define H25_DSCP_HSCLK1RCV_2NDSTAGE_PWRDNBf     0x00000800 /* field,bit[11],RW,default=0x0 */
#define H25_DSCP_HSCLK0RCV_1STAGE_PWRDNBf       0x00000400 /* field,bit[10],RW,default=0x0 */
#define H25_DSCP_HSCLK0RCV_2NDSTAGE_PWRDNBf     0x00000200 /* field,bit[9],RW,default=0x0 */
#define H25_TXCLKLDO_PWRDNBf                    0x00000100 /* field,bit[8],RW,default=0x0 */
#define H25_TXCLKLDO_PGATE_PWRDNBf              0x00000080 /* field,bit[7],RW,default=0x0 */
#define H25_TXCLKLDO_BLEED_ENf                  0x00000040 /* field,bit[6],RW,default=0x0 */
#define H25_DDS_CPUMP_PWRDNBf                   0x00000020 /* field,bit[5],RW,default=0x0 */
#define H25_DDS_LDOBST_PREOPAMP_PWRDNBf         0x00000010 /* field,bit[4],RW,default=0x0 */
#define H25_DDS_LDOBST_BLEED_ENf                0x00000008 /* field,bit[3],RW,default=0x0 */
#define H25_DS_LDO_VREF_PWRDNBf                 0x00000004 /* field,bit[2],RW,default=0x0 */
#define H25_DDS_BIASRCV_ICV_PWRDNBf             0x00000002 /* field,bit[1],RW,default=0x0 */
#define H25_DDS_BIASRCV_ICC_PWRDNBf             0x00000001 /* field,bit[0],RW,default=0x0 */
#define H25_TX_CSR51_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_TXCP_DCD_ADJ_CODEf                  0x003e0000 /* field,bit[21:17],RW,default=0x00 */
#define H25_TXCP_CKTREE_AC_BYPASSf              0x00001000 /* field,bit[12:12],RW,default=0x0 */
#define H25_TXCP_SUPPLY_SELf                    0x00000800 /* field,bit[11:11],RW,default=0x0 */
#define H25_TX_WIDTHf                           0x00000700 /* field,bit[10:8],RW,default=0x0 */
#define H25_TXDP_WDIV_SELf                      0x000000c0 /* field,bit[7:6],RW,default=0x0 */
#define H25_TXCP_PREDIV_SELf                    0x00000038 /* field,bit[5:3],RW,default=0x0 */
#define H25_DSCP_RCV_HSCLK0_AC_BYPASSf          0x00000004 /* field,bit[2:2],RW,default=0x0 */
#define H25_DSCP_RCV_HSCLK1_AC_BYPASSf          0x00000002 /* field,bit[1:1],RW,default=0x0 */
#define H25_DSCP_SPINECLK_SELf                  0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H25_TX_CSR52_ALLf                       0xffffffff /* reg,default=0x22000000 */
#define H25_TX_SPINECLK_TERM_HSf                0x78000000 /* field,bit[30:27],RW,default=0x4 */
#define H25_TX_SPINECLK_TERM_LSf                0x07800000 /* field,bit[26:23],RW,default=0x4 */
#define H25_TXDRV_SUPPLY_SELf                   0x00600000 /* field,bit[22:21],RW,default=0x0 */
#define H25_TXDRV_IBST_ENf                      0x00020000 /* field,bit[17:17],RW,default=0x0 */
#define H25_TXDRV_IBST_ICCN_SELf                0x00018000 /* field,bit[16:15],RW,default=0x0 */
#define H25_TXDRV_IBST_ICCP_SELf                0x00006000 /* field,bit[14:13],RW,default=0x0 */
#define H25_TXDRV_IBST_NEXTf                    0x00001800 /* field,bit[12:11],RW,default=0x0 */
#define H25_TXDRV_IBST_PEXTf                    0x00000600 /* field,bit[10:9],RW,default=0x0 */
#define H25_TXCP_CLKSLIP_1UI_ENf                0x00000020 /* field,bit[5:5],RW,default=0x0 */
#define H25_TXCP_CLKSLIP_2UI_ENf                0x00000010 /* field,bit[4:4],RW,default=0x0 */
#define H25_TXCP_WCLK_SLIP_TRIGGERf             0x00000008 /* field,bit[3:3],RW,default=0x0 */
#define H25_TXCP_WCLK_TIMINGWINDOW_SELf         0x00000004 /* field,bit[2:2],RW,default=0x0 */
#define H25_TXDRVLDO_PGATE_BULK_SELf            0x00000002 /* field,bit[1:1],RW,default=0x0 */
#define H25_TXCLKLDO_PGATE_BULK_SELf            0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H25_TX_CSR53_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_TX_CSR54_ALLf                       0xffffffff /* reg,default=0x00801740 */
#define H25_TXCP_DCD_ADJ_SIGNf                  0x00800000 /* field,bit[23:23],RO,default=0x1 */
#define H25_TXCP_DCD_ADJ_ENf                    0x00780000 /* field,bit[22:19],RO,default=0x0 */
#define H25_DS_CTBSPINE_PWRDNBf                 0x00040000 /* field,bit[18:18],RW,default=0x0 */
#define H25_DS_CTB_SOURCE_SELf                  0x00020000 /* field,bit[17:17],RW,default=0x0 */
#define H25_DS_CTB_TXRX_SELf                    0x00010000 /* field,bit[16:16],RW,default=0x0 */
#define H25_TXCP_CTB_AC_BYPASSf                 0x00008000 /* field,bit[15:15],RW,default=0x0 */
#define H25_TXDRV_UPB_CALf                      0x00001f00 /* field,bit[12:8],RW,default=0x17 */
#define H25_TXDRV_DN_CALf                       0x000000f8 /* field,bit[7:3],RW,default=0x08 */
#define H25_TX_PWM_ENf                          0x00000004 /* field,bit[2:2],RW,default=0x0 */
#define H25_TX_DIFFN_DRV_PULL_ENf               0x00000002 /* field,bit[1:1],RW,default=0x0 */
#define H25_TX_DIFFN_2TO1_PULL_ENf              0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H25_TX_CSR55_ALLf                       0xffffffff /* reg,default=0x0FFFFFFF */
#define H25_TXDRV_DN_SCBf                       0x0fffffff /* field,bit[27:0],RWW,default=0xFFFFFFF */
#define H25_TX_CSR56_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_TXDRV_PRE1TAP_PWRDNBf               0x10000000 /* field,bit[28],RWW,default=0x0 */
#define H25_TXDRV_POST1TAP_PWRDNBf              0x08000000 /* field,bit[27],RWW,default=0x0 */
#define H25_TXDRV_POST1XTAP_PWRDNBf             0x04000000 /* field,bit[26],RWW,default=0x0 */
#define H25_TXDRV_POST2TAP_PWRDNBf              0x02000000 /* field,bit[25],RW,default=0x0 */
#define H25_TXDRV_PRE1_SELf                     0x01fc0000 /* field,bit[24:18],RWW,default=0x00 */
#define H25_TXDRV_POST1_SELf                    0x0003f000 /* field,bit[17:12],RWW,default=0x00 */
#define H25_TXDRV_POST1X_SELf                   0x00000fc0 /* field,bit[11:6],RWW,default=0x00 */
#define H25_TXDRV_POST2_SELf                    0x0000003f /* field,bit[5:0],RW,default=0x00 */
#define H25_TX_CSR57_ALLf                       0xffffffff /* reg,default=0x3E500088 */
#define H25_TXDRV_AMP_CTRLf                     0x3e000000 /* field,bit[29:25],RWW,default=0x1F */
#define H25_TXDRV_DETRX_VREFf                   0x01c00000 /* field,bit[24:22],RW,default=0x1 */
#define H25_TXDRV_DETRX_PWRDNBf                 0x00200000 /* field,bit[21:21],RWW,default=0x0 */
#define H25_TXDRV_DETRX_DETTYPE_SELf            0x00100000 /* field,bit[20:20],RW,default=0x1 */
#define H25_TXDRV_DETRX_CTRLf                   0x000e0000 /* field,bit[19:17],RWW,default=0x0 */
#define H25_TXDRV_DETRX_OUTf                    0x00010000 /* field,bit[16:16],RO,default=0x0 */
#define H25_TXDRV_IDLE_ENf                      0x00000800 /* field,bit[11:11],RO,default=0x0 */
#define H25_TXDRV_IDLE_UP_SELf                  0x00000780 /* field,bit[10:7],RW,default=0x1 */
#define H25_TXDRV_IDLE_DN_SELf                  0x00000078 /* field,bit[6:3],RW,default=0x1 */
#define H25_TXDRV_IDLE_DLYf                     0x00000007 /* field,bit[2:0],RW,default=0x0 */
#define H25_TX_CSR58_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_TXDP_LPBK_PATH_PWRDNBf              0x00008000 /* field,bit[15:15],RW,default=0x0 */
#define H25_TX2RX_LPBK_LOCAL_PWRDNBf            0x00004000 /* field,bit[14:14],RW,default=0x0 */
#define H25_TXDP_LPBK_SELf                      0x00002000 /* field,bit[13:13],RW,default=0x0 */
#define H25_TXDRV_ATB_SELf                      0x00000700 /* field,bit[10:8],RW,default=0x0 */
#define H25_TXTOP_ATB_SELf                      0x000000c0 /* field,bit[7:6],RW,default=0x0 */
#define H25_TXDRVLDO_ATB_SELf                   0x00000038 /* field,bit[5:3],RW,default=0x0 */
#define H25_TXCLKLDO_ATB_SELf                   0x00000007 /* field,bit[2:0],RW,default=0x0 */
#define H25_TX_CSR59_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_TXDRV_DN_OCf                        0x0fffffff /* field,bit[27:0],RWW,default=0x0000000 */
#define H25_TX_CSR60_ALLf                       0xffffffff /* reg,default=0x00004400 */
#define H25_LVCCLDO_TX_VREF_SELf                0x0000f000 /* field,bit[15:12],RW,default=0x4 */
#define H25_LVCCLDO_RX_VREF_SELf                0x00000f00 /* field,bit[11:8],RW,default=0x4 */
#define H25_LVCCLDO_TX_BLEED_ENf                0x00000080 /* field,bit[7:7],RW,default=0x0 */
#define H25_LVCCLDO_RX_BLEED_ENf                0x00000040 /* field,bit[6:6],RW,default=0x0 */
#define H25_LVCCLDO_TX_ATB_SELf                 0x00000038 /* field,bit[5:3],RW,default=0x0 */
#define H25_LVCCLDO_RX_ATB_SELf                 0x00000007 /* field,bit[2:0],RW,default=0x0 */
#define H25_TX_CSR61_ALLf                       0xffffffff /* reg,default=0x00063230 */
#define H25_DS_TX_DRVLDO_VREF_SELf              0x000f8000 /* field,bit[19:15],RW,default=0x0C */
#define H25_DS_TX_CLKLDO_VREF_SELf              0x00007c00 /* field,bit[14:10],RW,default=0x0C */
#define H25_DS_RX_CLKLDO_VREF_SELf              0x000003e0 /* field,bit[9:5],RW,default=0x11 */
#define H25_DS_LDOBST_VREF_SELf                 0x0000001f /* field,bit[4:0],RW,default=0x10 */
#define H25_TX_CSR62_ALLf                       0xffffffff /* reg,default=0x00012A00 */
#define H25_DDS_LDOBST_BYPASSf                  0x00020000 /* field,bit[17:17],RW,default=0x0 */
#define H25_DDS_CPUMP_CLKDIV2_SELf              0x00010000 /* field,bit[16:16],RW,default=0x1 */
#define H25_DDS_LDO_HTOL_ENf                    0x00008000 /* field,bit[15:15],RW,default=0x0 */
#define H25_DDS_ADC_PWRDNBf                     0x00004000 /* field,bit[14:14],RW,default=0x0 */
#define H25_DDS_ADC_RSTf                        0x00002000 /* field,bit[13:13],RO,default=0x1 */
#define H25_DDS_ADC_VREF_SELf                   0x00000800 /* field,bit[11:11],RW,default=0x1 */
#define H25_DDS_ADC_TEST_ENf                    0x00000400 /* field,bit[10:10],RW,default=0x0 */
#define H25_DDS_ADC_VCM_SELf                    0x00000300 /* field,bit[9:8],RW,default=0x2 */
#define H25_DDS_ADC_BITSTREAMOUTf               0x00000080 /* field,bit[7:7],RO,default=0x0 */
#define H25_DDS_COMP_PWRDNBf                    0x00000040 /* field,bit[6:6],RW,default=0x0 */
#define H25_DDS_COMP_MODE_SELf                  0x00000020 /* field,bit[5:5],RW,default=0x0 */
#define H25_DDS_COMP_OTB_SELf                   0x0000000e /* field,bit[3:1],RW,default=0x0 */
#define H25_DDS_COMP_OUTf                       0x00000001 /* field,bit[0:0],RO,default=0x0 */
#define H25_TX_CSR63_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_DDS_BIASRCV_ICC_ATB_SELf            0x000e0000 /* field,bit[19:17],RW,default=0x0 */
#define H25_DDS_BIASRCV_ICV_ATB_SELf            0x0001c000 /* field,bit[16:14],RW,default=0x0 */
#define H25_DDS_LDOBST_ATB_SELf                 0x00003800 /* field,bit[13:11],RW,default=0x0 */
#define H25_DDS_SUPPLYHALF_ATB_SELf             0x00000600 /* field,bit[10:9],RW,default=0x0 */
#define H25_DDS_COMP_ATB_SELf                   0x000001c0 /* field,bit[8:6],RW,default=0x0 */
#define H25_DDS_ATB_SELf                        0x00000038 /* field,bit[5:3],RW,default=0x0 */
#define H25_DDS_ADC_ATB_SELf                    0x00000007 /* field,bit[2:0],RW,default=0x0 */
#define H25_RX_CSR0_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H25_RX_DIG_SLICE_IDf                    0x00000038 /* field,bit[5:3],RO,default=0x0 */
#define H25_RX_ANA_SLICE_IDf                    0x00000007 /* field,bit[2:0],RO,default=0x0 */
#define H25_RX_CSR1_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H25_RX_FSM_OPERAND_Lf                   0xffff0000 /* field,bit[31:16],RWW,default=0x0000 */
#define H25_RX_FSM_OPERAND_Rf                   0x0000ffff /* field,bit[15:0],RWW,default=0x0000 */
#define H25_RX_CSR2_ALLf                        0xffffffff /* reg,default=0x40000000 */
#define H25_RX_FSM_PAGE_SELf                    0x70000000 /* field,bit[30:28],RO,default=0x4 */
#define H25_RX_FSM_SRAM_OFST_ADDRf              0x0fffc000 /* field,bit[27:14],RW,default=0x0000 */
#define H25_RX_FSM_CSR_OFST_ADDRf               0x00003fff /* field,bit[13:0],RO,default=0x0000 */
#define H25_RX_CSR3_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H25_RX_FSM_STARTf                       0x00004000 /* field,bit[14:14],RWW,default=0x0 */
#define H25_RX_FSM_START_ADDRf                  0x00003fff /* field,bit[13:0],RW,default=0x0000 */
#define H25_RX_CSR4_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H25_RX_FSM_CALC_RESULTf                 0xffffffff /* field,bit[31:0],RO,default=0x00000000 */
#define H25_RX_CSR5_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H25_RX_FSM_OPERATE_DATAf                0xffffffff /* field,bit[31:0],RO,default=0x00000000 */
#define H25_RX_CSR6_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H25_RX_FSM_OPERATE_ADDRf                0xffff8000 /* field,bit[31:15],RO,default=0x00000 */
#define H25_RX_FSM_CMD_POINTERf                 0x00003fff /* field,bit[13:0],RO,default=0x0000 */
#define H25_RX_CSR7_ALLf                        0xffffffff /* reg,default=0x00010000 */
#define H25_RX_FSM_OPERATE_MASKf                0xffc00000 /* field,bit[31:22],RO,default=0x000 */
#define H25_RX_FSM_OPERATORf                    0x001e0000 /* field,bit[20:17],RO,default=0x0 */
#define H25_RX_FSM_DONEf                        0x00010000 /* field,bit[16:16],RO,default=0x1 */
#define H25_RX_FSM_CMDf                         0x0000ff00 /* field,bit[15:8],RO,default=0x00 */
#define H25_RX_FSM_STATUSf                      0x00000003 /* field,bit[1:0],RO,default=0x0 */
#define H25_RX_CSR8_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H25_RX_FSM_STACK_ADDR1f                 0x0fffc000 /* field,bit[27:14],RO,default=0x0000 */
#define H25_RX_FSM_STACK_ADDR0f                 0x00003fff /* field,bit[13:0],RO ,default=0x0000 */
#define H25_RX_CSR9_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H25_RX_FSM_STACK_ADDR3f                 0x0fffc000 /* field,bit[27:14],RO,default=0x0000 */
#define H25_RX_FSM_STACK_ADDR2f                 0x00003fff /* field,bit[13:0],RO ,default=0x0000 */
#define H25_RX_CSR10_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_FSM_VARIABLE_Af                  0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H25_RX_CSR11_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_FSM_VARIABLE_Bf                  0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H25_RX_CSR12_ALLf                       0xffffffff /* reg,default=0x00100000 */
#define H25_RX_FSM_HOLD_ENf                     0x00100000 /* field,bit[20:20],RWW,default=0x1 */
#define H25_RX_FSM_STEP_DEBUGf                  0x00080000 /* field,bit[19:19],RW,default=0x0 */
#define H25_RX_FSM_CLRf                         0x00040000 /* field,bit[18:18],RW,default=0x0 */
#define H25_RX_FSM_TIMER_EXPf                   0x0003c000 /* field,bit[17:14],RW,default=0x0 */
#define H25_RX_FSM_TIMER_BASEf                  0x00003fff /* field,bit[13:0],RW,default=0x0000 */
#define H25_RX_CSR13_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_INIT_STATUSf                     0x01000000 /* field,bit[24],RW,default=0x0 */
#define H25_RX_PLL1_STATUSf                     0x00800000 /* field,bit[23],RW,default=0x0 */
#define H25_RX_PLL0_STATUSf                     0x00400000 /* field,bit[22],RW,default=0x0 */
#define H25_RX_ALL_SLICE_INIT_REQf              0x00200000 /* field,bit[21],RO,default=0x0 */
#define H25_RX_ALL_SLICE_PLL1_REQf              0x00100000 /* field,bit[20],RO,default=0x0 */
#define H25_RX_ALL_SLICE_PLL0_REQf              0x00080000 /* field,bit[19],RO,default=0x0 */
#define H25_RX_INIT_REQf                        0x00040000 /* field,bit[18],RW,default=0x0 */
#define H25_RX_PLL1_REQf                        0x00020000 /* field,bit[17],RW,default=0x0 */
#define H25_RX_PLL0_REQf                        0x00010000 /* field,bit[16],RW,default=0x0 */
#define H25_RX_FSM_INT3f                        0x0000f000 /* field,bit[15:12],RWW,default=0x0 */
#define H25_RX_FSM_INT2f                        0x00000f00 /* field,bit[11:8],RWW,default=0x0 */
#define H25_RX_FSM_INT1f                        0x000000f0 /* field,bit[7:4],RWW,default=0x0 */
#define H25_RX_FSM_INT0f                        0x0000000f /* field,bit[3:0],RWW,default=0x0 */
#define H25_RX_CSR14_ALLf                       0xffffffff /* reg,default=0x0000000A */
#define H25_RX_FSM_WAIT_FLAG_CTRLf              0x00070000 /* field,bit[18:16],RW,default=0x0 */
#define H25_RX_MARGIN_CNT_READYf                0x00008000 /* field,bit[15],RWW,default=0x0 */
#define H25_RX_FSM_CLR_ENf                      0x00004000 /* field,bit[14:14],RWW,default=0x0 */
#define H25_RX_FSM_SDPI_START_ADDRf             0x00003fff /* field,bit[13:0],RW,default=0x000A */
#define H25_RX_CSR15_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_FSM_CURR_FWf                     0x70000000 /* field,bit[30:28],RO,default=0x0 */
#define H25_RX_CURR_RATE_STATUSf                0x0fc00000 /* field,bit[27:22],RW,default=0x00 */
#define H25_RX_CURR_POWER_STATUSf               0x003c0000 /* field,bit[21:18],RW,default=0x0 */
#define H25_RX_SDPI_READYf                      0x00020000 /* field,bit[17],RW,default=0x0 */
#define H25_RX_SDPI_EVENT_STATUS_Nf             0x0001fffe /* field,bit[16:1],RW,default=0x0000 */
#define H25_RX_SDPI_EVENT_ACKf                  0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H25_RX_CSR16_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_SDPI_EVENT_CMD_PINf              0xffffffff /* field,bit[31:0],RO,default=0x00000000 */
#define H25_RX_CSR17_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_SDPI_EVENT_CMDf                  0xffffffff /* field,bit[31:0],RWW,default=0x00000000 */
#define H25_RX_CSR18_ALLf                       0xffffffff /* reg,default=0x12000000 */
#define H25_RX_SDPI_PHY_MODE_PIN_ENf            0x40000000 /* field,bit[30],RW,default=0x0 */
#define H25_RX_SDPI_RESET_PIN_ENf               0x20000000 /* field,bit[29],RW,default=0x0 */
#define H25_RX_SDPI_EVENT_PIN_ENf               0x10000000 /* field,bit[28],RW,default=0x1 */
#define H25_RX_SDPI_RESET_FSM_ENf               0x08000000 /* field,bit[27],RW,default=0x0 */
#define H25_RX_SDPI_EVENT_FSM_ENf               0x07fc0000 /* field,bit[26:18],RW,default=0x080 */
#define H25_RX_SDPI_MODEf                       0x0003c000 /* field,bit[17:14],RW,default=0x0 */
#define H25_RX_SDPI_RESETf                      0x00002000 /* field,bit[13:13],RW,default=0x0 */
#define H25_RX_SDPI_EVENT_REQf                  0x00001000 /* field,bit[12:12],RWW,default=0x0 */
#define H25_RX_SDPI_MODE_STATUSf                0x00000f00 /* field,bit[11:8],RO,default=0x0 */
#define H25_RX_SDPI_RESET_STATUSf               0x00000080 /* field,bit[7:7],RO,default=0x0 */
#define H25_RX_SDPI_EVENT_ENABLE_STATUSf        0x00000040 /* field,bit[6:6],RO,default=0x0 */
#define H25_RX_SDPI_MODE_PINf                   0x0000003c /* field,bit[5:2],RO,default=0x0 */
#define H25_RX_SDPI_RESET_PINf                  0x00000002 /* field,bit[1:1],RO,default=0x0 */
#define H25_RX_SDPI_EVENT_ENABLE_PINf           0x00000001 /* field,bit[0:0],RO,default=0x0 */
#define H25_RX_CSR19_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_SPARE_INf                        0x0000000c /* field,bit[3:2],RO,default=0x0 */
#define H25_RX_SPARE_OUTf                       0x00000003 /* field,bit[1:0],RW,default=0x0 */
#define H25_RX_CSR20_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_CSR21_ALLf                       0xffffffff /* reg,default=0x00003800 */
#define H25_RX_RWREG_CLK_ONLINE_ENf             0x00040000 /* field,bit[18],RWW,default=0x0 */
#define H25_RX_SPINECLK_SELf                    0x00020000 /* field,bit[17],RO,default=0x0 */
#define H25_RX_CM_COARSE_ALIGN_CLK_ENf          0x00010000 /* field,bit[16],RW,default=0x0 */
#define H25_RX_RX2TX_PARLPBK_CLK_ENf            0x00008000 /* field,bit[15],RW,default=0x0 */
#define H25_RX_PRBS_CLK_ENf                     0x00004000 /* field,bit[14],RW,default=0x0 */
#define H25_RX_ICLK_ENf                         0x00002000 /* field,bit[13],RW,default=0x1 */
#define H25_RX_DCLK_ENf                         0x00001000 /* field,bit[12],RW,default=0x1 */
#define H25_RX_REFCLK_ENf                       0x00000800 /* field,bit[11],RW,default=0x1 */
#define H25_RX_LFSIGDET_CLK_ENf                 0x00000400 /* field,bit[10],RW,default=0x0 */
#define H25_RX_DLOS_CLK_ENf                     0x00000200 /* field,bit[9],RW,default=0x0 */
#define H25_RX_EYEMONITOR_CLK_ENf               0x00000100 /* field,bit[8],RW,default=0x0 */
#define H25_RX_LATCH_START_ENf                  0x00000080 /* field,bit[7],RW,default=0x0 */
#define H25_RX_OCLK_ENf                         0x00000040 /* field,bit[6],RW,default=0x0 */
#define H25_RX_PCLK_GATEf                       0x00000020 /* field,bit[5],RW,default=0x0 */
#define H25_RX_PCLK_ENf                         0x00000010 /* field,bit[4],RW,default=0x0 */
#define H25_RX_HFSIGDET_CLK_ENf                 0x00000008 /* field,bit[3],RW,default=0x0 */
#define H25_RX_HFSIGDET_CLK_GATEf               0x00000004 /* field,bit[2],RW,default=0x0 */
#define H25_RX_WCLK_ENf                         0x00000002 /* field,bit[1],RW,default=0x0 */
#define H25_RX_WCLK_GATEf                       0x00000001 /* field,bit[0],RW,default=0x0 */
#define H25_RX_CSR22_ALLf                       0xffffffff /* reg,default=0x000000FF */
#define H25_RX_EYEMONITOR_SOFT_RSTNf            0x00000080 /* field,bit[7:7],RW,default=0x1 */
#define H25_RX_CALIB_SOFT_RSTNf                 0x00000040 /* field,bit[6:6],RW,default=0x1 */
#define H25_RX_FSM_SOFT_RSTNf                   0x00000020 /* field,bit[5:5],RW,default=0x1 */
#define H25_RX_PRBS_SOFT_RSTNf                  0x00000010 /* field,bit[4:4],RW,default=0x1 */
#define H25_RX_SOFT_RSTNf                       0x00000008 /* field,bit[3:3],RW,default=0x1 */
#define H25_RX_CDR_SOFT_RSTNf                   0x00000004 /* field,bit[2:2],RW,default=0x1 */
#define H25_RX_LOS_SOFT_RSTNf                   0x00000002 /* field,bit[1:1],RW,default=0x1 */
#define H25_RX_GRBX_SOFT_RSTNf                  0x00000001 /* field,bit[0:0],RW,default=0x1 */
#define H25_RX_CSR23_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_PRBS_ENf                         0x00800000 /* field,bit[23:23],RW,default=0x0 */
#define H25_RX_PRBS_CHK_MODEf                   0x00400000 /* field,bit[22:22],RW,default=0x0 */
#define H25_RX_PRBS_ERROR_READ_CLEARf           0x00200000 /* field,bit[21:21],RW,default=0x0 */
#define H25_RX_PRBS_PATT_SELf                   0x001f0000 /* field,bit[20:16],RW,default=0x00 */
#define H25_RX_PRBS_ERRCNT_EXPf                 0x0000f000 /* field,bit[15:12],RO,default=0x0 */
#define H25_RX_PRBS_ERRCNT_MTSf                 0x00000ffe /* field,bit[11:1],RO,default=0x000 */
#define H25_RX_PRBS_ERROR_STATUSf               0x00000001 /* field,bit[0:0],RO,default=0x0 */
#define H25_RX_CSR24_ALLf                       0xffffffff /* reg,default=0x01818000 */
#define H25_RX_DLOS_DETf                        0x80000000 /* field,bit[31],RO,default=0x0 */
#define H25_RX_LFLOS_DETf                       0x40000000 /* field,bit[30],RO,default=0x0 */
#define H25_RX_HFLOS_DETf                       0x20000000 /* field,bit[29],RO,default=0x0 */
#define H25_RX_OOBLOS_DETf                      0x10000000 /* field,bit[28],RO,default=0x0 */
#define H25_RX_LOS_DETf                         0x08000000 /* field,bit[27],RO,default=0x0 */
#define H25_RX_LOS_OOB_WINf                     0x07800000 /* field,bit[26:23],RW,default=0x3 */
#define H25_RX_LOS_OOB_WIN_THRf                 0x007fc000 /* field,bit[22:14],RW,default=0x006 */
#define H25_RX_LOS_ENf                          0x00002000 /* field,bit[13],RW,default=0x0 */
#define H25_RX_LOS_HFSIG_ENf                    0x00001000 /* field,bit[12],RW,default=0x0 */
#define H25_RX_LOS_DLOS_ENf                     0x00000800 /* field,bit[11],RW,default=0x0 */
#define H25_RX_LOS_OOB_ENf                      0x00000400 /* field,bit[10],RW,default=0x0 */
#define H25_RX_LOS_EIOS_ENDf                    0x00000200 /* field,bit[9],RW,default=0x0 */
#define H25_RX_LFLOS_HISTORYf                   0x00000100 /* field,bit[8],RO,default=0x0 */
#define H25_RX_LOS_MODEf                        0x000000c0 /* field,bit[7:6],RW,default=0x0 */
#define H25_RX_LOS_DLOS_WINf                    0x00000038 /* field,bit[5:3],RW,default=0x0 */
#define H25_RX_LOS_DLOS_THRf                    0x00000007 /* field,bit[2:0],RW,default=0x0 */
#define H25_RX_CSR25_ALLf                       0xffffffff /* reg,default=0x08002606 */
#define H25_RX_LOS_HFSIGDET_WIN1f               0x0f000000 /* field,bit[27:24],RW,default=0x8 */
#define H25_RX_LOS_HFSIGDET_WIN1_THRf           0x00ffe000 /* field,bit[23:13],RW,default=0x001 */
#define H25_RX_LOS_HFSIGDET_WIN2f               0x00001e00 /* field,bit[12:9],RW,default=0x3 */
#define H25_RX_LOS_HFSIGDET_WIN2_THRf           0x000001ff /* field,bit[8:0],RW,default=0x006 */
#define H25_RX_CSR26_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_GRBX_MPHYG1G2_ENf                0x00000008 /* field,bit[3],RW,default=0x0 */
#define H25_RX_GRBX_POLARITY_PIN_ENf            0x00000004 /* field,bit[2],RW,default=0x0 */
#define H25_RX_GRBX_POLARITYf                   0x00000002 /* field,bit[1],RW,default=0x0 */
#define H25_RX_GRBX_TX2RX_PARALPBK_ENf          0x00000001 /* field,bit[0],RW,default=0x0 */
#define H25_RX_CSR27_ALLf                       0xffffffff /* reg,default=0x00000011 */
#define H25_RX_POLARITY_STATUSf                 0x00002000 /* field,bit[13],RO,default=0x0 */
#define H25_RX_POLARITY_FROMPINf                0x00001000 /* field,bit[12],RO,default=0x0 */
#define H25_RX_PCS_RCV_EIOS_HISTORYf            0x00000800 /* field,bit[11],RWW,default=0x0 */
#define H25_RX_PCS_SYMBOL_UNLOCK_HISTORYf       0x00000400 /* field,bit[10],RWW,default=0x0 */
#define H25_RX_DC_AC_SELf                       0x00000200 /* field,bit[9],RW,default=0x0 */
#define H25_RX_DC_AC_SEL_FROMPINf               0x00000100 /* field,bit[8],RO,default=0x0 */
#define H25_RX_TERM_CTRL_50OHM_FROMPINf         0x00000080 /* field,bit[7],RO,default=0x0 */
#define H25_RX_PCS_SYMBOL_LOCKf                 0x00000040 /* field,bit[6],RO,default=0x0 */
#define H25_RX_PCS_RCV_EIOSf                    0x00000020 /* field,bit[5],RO,default=0x0 */
#define H25_RX_TERM_FLOATING_EN_50OHMf          0x00000010 /* field,bit[4],RW,default=0x1 */
#define H25_RX_TERM_CTRL_50OHM_PIN_ENf          0x00000008 /* field,bit[3],RW,default=0x0 */
#define H25_RX_DC_AC_SEL_PIN_ENf                0x00000004 /* field,bit[2],RW,default=0x0 */
#define H25_RX_TERM_CTRLf                       0x00000003 /* field,bit[1:0],RWW,default=0x1 */
#define H25_RX_CSR28_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_WIDTHf                           0x00380000 /* field,bit[21:19],RW,default=0x0 */
#define H25_RX_SDPI_DATA_VALIDf                 0x0007f800 /* field,bit[18:11],RW,default=0x00 */
#define H25_RX_CDR_CE_PHS_OFSTf                 0x000007f0 /* field,bit[10:4],RW,default=0x00 */
#define H25_RX_LFDATA_ENABLEf                   0x00000008 /* field,bit[3],RW,default=0x0 */
#define H25_RX_CDR_CE_PHS_ADJUST_REQf           0x00000004 /* field,bit[2],RWW,default=0x0 */
#define H25_RX_CDR_DCLK_DIV_COEFFf              0x00000003 /* field,bit[1:0],RW,default=0x0 */
#define H25_RX_CSR29_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_CDR_PPM_DET_UNLOCK_THf           0xfff00000 /* field,bit[31:20],RW,default=0x000 */
#define H25_RX_CDR_PPM_DET_TARGET_VALUEf        0x000fffff /* field,bit[19:0],RW,default=0x00000 */
#define H25_RX_CSR30_ALLf                       0xffffffff /* reg,default=0x00007E08 */
#define H25_RX_CDR_PPM_DET_REF_TIMERf           0x7fff8000 /* field,bit[30:15],RW,default=0x0000 */
#define H25_RX_CDR_F_INTG_SAT_ENf               0x00004000 /* field,bit[14],RW,default=0x1 */
#define H25_RX_CDR_F_INTG_SAT_HIGH_THf          0x00003e00 /* field,bit[13:9],RW,default=0x1F */
#define H25_RX_CDR_F_INTG_SAT_LOW_THf           0x000001f0 /* field,bit[8:4],RW,default=0x00 */
#define H25_RX_CDR_SSC_CANCEL_ENf               0x00000008 /* field,bit[3],RW,default=0x1 */
#define H25_RX_CDR_SSC_CANCEL_Kf                0x00000007 /* field,bit[2:0],RW,default=0x0 */
#define H25_RX_CSR31_ALLf                       0xffffffff /* reg,default=0x0000000C */
#define H25_RX_CDR_F_INTG_MSB_6BITf             0x0fc00000 /* field,bit[27:22],RO,default=0x00 */
#define H25_RX_CDR_F_INTG_PRESET_CODEf          0x003ffc00 /* field,bit[21:10],RW,default=0x000 */
#define H25_RX_CDR_TEST_MODE_ENf                0x00000200 /* field,bit[9],RW,default=0x0 */
#define H25_RX_CDR_CLOSED_LOOP_EN_IN_TEST_MODEf 0x00000100 /* field,bit[8],RW,default=0x0 */
#define H25_RX_CDR_PD_ON_IN_TEST_MODEf          0x00000080 /* field,bit[7],RW,default=0x0 */
#define H25_RX_CDR_F_INTG_CFG_IN_TEST_MODEf     0x00000040 /* field,bit[6],RW,default=0x0 */
#define H25_RX_CDR_KI_FINEf                     0x00000038 /* field,bit[5:3],RW,default=0x1 */
#define H25_RX_CDR_KI_COARSEf                   0x00000007 /* field,bit[2:0],RW,default=0x4 */
#define H25_RX_CSR32_ALLf                       0xffffffff /* reg,default=0x040401CE */
#define H25_RX_CDR_HARD_ENf                     0x40000000 /* field,bit[30],RO,default=0x0 */
#define H25_RX_CDR_HARD_EN_SELf                 0x20000000 /* field,bit[29],RW,default=0x0 */
#define H25_RX_CDR_HARD_EN_MASKf                0x10000000 /* field,bit[28],RW,default=0x0 */
#define H25_RX_CDR_SOFT_ENf                     0x08000000 /* field,bit[27],RW,default=0x0 */
#define H25_RX_CDR_AUTO_RELOCK_ENf              0x04000000 /* field,bit[26],RW,default=0x1 */
#define H25_RX_CDR_DYNAMIC_CTRL_STEP_TIMEf      0x03fc0000 /* field,bit[25:18],RW,default=0x01 */
#define H25_RX_CDR_COARSE_LOCK_TIMEf            0x0003ffc0 /* field,bit[17:6],RW,default=0x007 */
#define H25_RX_CDR_KP_FINEf                     0x00000038 /* field,bit[5:3],RW,default=0x1 */
#define H25_RX_CDR_KP_COARSEf                   0x00000007 /* field,bit[2:0],RW,default=0x6 */
#define H25_RX_CSR33_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_CDR_CM_PHS_ADJUST_DONEf          0x00020000 /* field,bit[17],RO,default=0x0 */
#define H25_RX_CDR_COMMON_PHS_ADJUST_REQf       0x00010000 /* field,bit[16],RWW,default=0x0 */
#define H25_RX_CDR_COMMON_PHS_OFSTf             0x0000fe00 /* field,bit[15:9],RW,default=0x00 */
#define H25_RX_CDR_CM_PHS_ADJUST_REQf           0x00000100 /* field,bit[8],RWW,default=0x0 */
#define H25_RX_CDR_CM_PHS_OFSTf                 0x000000ff /* field,bit[7:0],RWW,default=0x00 */
#define H25_RX_CSR34_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_CDR_RO_REFRESH_ENf               0x01000000 /* field,bit[24],RW,default=0x0 */
#define H25_RX_CDR_FSM_CURR_STATUSf             0x00e00000 /* field,bit[23:21],RO,default=0x0 */
#define H25_RX_CDR_MON_PHASE_CODE_BINf          0x001fc000 /* field,bit[20:14],RO,default=0x00 */
#define H25_RX_CDR_EDG_PHASE_CODE_BINf          0x00003f80 /* field,bit[13:7],RO,default=0x00 */
#define H25_RX_CDR_CEN_PHASE_CODE_BINf          0x0000007f /* field,bit[6:0],RO,default=0x00 */
#define H25_RX_CSR35_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_CDR_STUCK_DET_HIGH_THf           0x0fc00000 /* field,bit[27:22],RW,default=0x00 */
#define H25_RX_CDR_STUCK_DET_LOW_THf            0x003f0000 /* field,bit[21:16],RW,default=0x00 */
#define H25_RX_CDR_STUCK_DET_PERD_THf           0x0000fc00 /* field,bit[15:10],RW,default=0x00 */
#define H25_RX_CDR_STUCK_DET_PERDf              0x000003fc /* field,bit[9:2],RW,default=0x00 */
#define H25_RX_CDR_STUCK_DET_MODEf              0x00000002 /* field,bit[1],RW,default=0x0 */
#define H25_RX_CDR_STUCK_DET_ENf                0x00000001 /* field,bit[0],RW,default=0x0 */
#define H25_RX_CSR36_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_CDR_PPM_DET_UNLOCK_CNT_READ_CLEARf0x80000000 /* field,bit[31],RW,default=0x0 */
#define H25_RX_CDR_PPM_DET_UNLOCK_CNTf          0x78000000 /* field,bit[30:27],RO,default=0x0 */
#define H25_RX_CDR_PPM_DET_UNLOCK_FLAG_MASKf    0x04000000 /* field,bit[26],RW,default=0x0 */
#define H25_RX_CDR_PPM_DET_ENf                  0x02000000 /* field,bit[25],RW,default=0x0 */
#define H25_RX_CDR_PPM_DET_RESULTf              0x01ffffe0 /* field,bit[24:5],RO,default=0x00000 */
#define H25_RX_CDR_STUCK_DET_UNLOCK_CNT_READ_CLEARf0x00000010 /* field,bit[4],RW,default=0x0 */
#define H25_RX_CDR_STUCK_DET_UNLOCK_CNTf        0x0000000f /* field,bit[3:0],RO,default=0x0 */
#define H25_RX_CSR37_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_CDR_SJ_INJ_FREQ_CFGf             0x1fffe000 /* field,bit[28:13],RW,default=0x0000 */
#define H25_RX_CDR_SJ_INJ_AMP_CFGf              0x00001f00 /* field,bit[12:8],RW,default=0x00 */
#define H25_RX_CDR_SJ_INJ_ENf                   0x00000080 /* field,bit[7],RW,default=0x0 */
#define H25_RX_CDR_PPM_INJ_ENf                  0x00000040 /* field,bit[6],RW,default=0x0 */
#define H25_RX_CDR_PPM_INJ_AMP_CFGf             0x0000003f /* field,bit[5:0],RW,default=0x00 */
#define H25_RX_CSR38_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_WCLK_C2M_EARLYf                  0x00000800 /* field,bit[11],RO,default=0x0 */
#define H25_RX_WCLK_C2M_LATEf                   0x00000400 /* field,bit[10],RO,default=0x0 */
#define H25_RX_CM_COARSE_ALIGN_DONEf            0x00000200 /* field,bit[9],RO,default=0x0 */
#define H25_RX_CM_COARSE_ALIGN_MODEf            0x00000100 /* field,bit[8],RW,default=0x0 */
#define H25_RX_CM_POLARITYf                     0x00000080 /* field,bit[7],RW,default=0x0 */
#define H25_RX_CM_COARSE_ALIGN_STEPf            0x00000060 /* field,bit[6:5],RW,default=0x0 */
#define H25_RX_CM_COARSE_ALIGN_WAIT_TIMEf       0x0000001e /* field,bit[4:1],RW,default=0x0 */
#define H25_RX_CM_COARSE_ALIGN_ENf              0x00000001 /* field,bit[0],RW,default=0x0 */
#define H25_RX_CSR39_ALLf                       0xffffffff /* reg,default=0x00000012 */
#define H25_RX_TRP_DET_STATUSf                  0x00000040 /* field,bit[6],RWW,default=0x0 */
#define H25_RX_TRP_DET_THRf                     0x00000038 /* field,bit[5:3],RW,default=0x2 */
#define H25_RX_TRP_DET_WINf                     0x00000006 /* field,bit[2:1],RW,default=0x1 */
#define H25_RX_TRP_DET_ENf                      0x00000001 /* field,bit[0],RW,default=0x0 */
#define H25_RX_CSR40_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_CSR41_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_LMS_TAP1_POLARITYf               0x80000000 /* field,bit[31],RW,default=0x0 */
#define H25_RX_LMS_TAP2_POLARITYf               0x40000000 /* field,bit[30],RW,default=0x0 */
#define H25_RX_LMS_DLEV_POLARITYf               0x20000000 /* field,bit[29],RW,default=0x0 */
#define H25_RX_LMS_DLEV_LIMITf                  0x1fe00000 /* field,bit[28:21],RW,default=0x00 */
#define H25_RX_LMS_TAP1_LIMITf                  0x001fe000 /* field,bit[20:13],RW,default=0x00 */
#define H25_RX_LMS_TAP2_LIMITf                  0x00001f80 /* field,bit[12:7],RW,default=0x00 */
#define H25_RX_LMS_MUf                          0x00000078 /* field,bit[6:3],RW,default=0x0 */
#define H25_RX_LMS_ENf                          0x00000007 /* field,bit[2:0],RW,default=0x0 */
#define H25_RX_CSR42_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_LMS_EN_MODEf                     0x00040000 /* field,bit[18],RW,default=0x0 */
#define H25_RX_LMS_DLEV_TAP1_UPDATE_MODEf       0x00020000 /* field,bit[17],RW,default=0x0 */
#define H25_RX_DLEV_CLRf                        0x00010000 /* field,bit[16],RW,default=0x0 */
#define H25_RX_LMS_CONV_VTH0f                   0x0000f000 /* field,bit[15:12],RW,default=0x0 */
#define H25_RX_LMS_CONV_VTH1f                   0x00000f00 /* field,bit[11:8],RW,default=0x0 */
#define H25_RX_LMS_CONV_VTH2f                   0x000000f0 /* field,bit[7:4],RW,default=0x0 */
#define H25_RX_LMS_CONV_WINf                    0x0000000f /* field,bit[3:0],RW,default=0x0 */
#define H25_RX_CSR43_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_LMS_DONEf                        0x08000000 /* field,bit[27],RWW,default=0x0 */
#define H25_RX_DLEV_CONV_DONEf                  0x04000000 /* field,bit[26],RO,default=0x0 */
#define H25_RX_TAP1_CONV_DONEf                  0x02000000 /* field,bit[25],RO,default=0x0 */
#define H25_RX_TAP2_CONV_DONEf                  0x01000000 /* field,bit[24],RO,default=0x0 */
#define H25_RX_CEN_DLEVf                        0x00ff0000 /* field,bit[23:16],RWW,default=0x00 */
#define H25_RX_CEN_TAP1f                        0x0000ff80 /* field,bit[15:7],RWW,default=0x000 */
#define H25_RX_CEN_TAP2f                        0x0000007f /* field,bit[6:0],RWW,default=0x00 */
#define H25_RX_CSR44_ALLf                       0xffffffff /* reg,default=0x000000A8 */
#define H25_RX_EYESCAN_INIT_PHASE_OFFSETf       0xfe000000 /* field,bit[31:25],RW,default=0x00 */
#define H25_RX_EYESCAN_INIT_VOLTAGE_OFFSETf     0x01ff0000 /* field,bit[24:16],RW,default=0x000 */
#define H25_RX_EYESCAN_BITMASK_SELf             0x0000f000 /* field,bit[15:12],RW,default=0x0 */
#define H25_RX_EYESCAN_PATTERN0f                0x00000e00 /* field,bit[11:9],RW,default=0x0 */
#define H25_RX_EYESCAN_PATTERN1f                0x000001c0 /* field,bit[8:6],RW,default=0x2 */
#define H25_RX_EYESCAN_MASKf                    0x00000038 /* field,bit[5:3],RW,default=0x5 */
#define H25_RX_EYESCAN_MODEf                    0x00000006 /* field,bit[2:1],RW,default=0x0 */
#define H25_RX_EYESCAN_STARTf                   0x00000001 /* field,bit[0],RWW,default=0x0 */
#define H25_RX_CSR45_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_EYESCAN_WINf                     0x0f800000 /* field,bit[27:23],RW,default=0x00 */
#define H25_RX_EYESCAN_THRf                     0x007fffff /* field,bit[22:0],RW,default=0x000000 */
#define H25_RX_CSR46_ALLf                       0xffffffff /* reg,default=0x05400000 */
#define H25_RX_EYESCAN_MVISI_SELf               0xf8000000 /* field,bit[31:27],RW,default=0x00 */
#define H25_RX_EYESCAN_PATH_SELECTf             0x07800000 /* field,bit[26:23],RW,default=0xA */
#define H25_RX_EYESCAN_PHASE_AUTO_ENf           0x00400000 /* field,bit[22],RW,default=0x1 */
#define H25_RX_EYESCAN_CONTINE_ENf              0x00200000 /* field,bit[21],RW,default=0x0 */
#define H25_RX_EYESCAN_WAIT_MON_TIMERf          0x001e0000 /* field,bit[20:17],RW,default=0x0 */
#define H25_RX_EYESCAN_PATH_UPDATE_ENf          0x00010000 /* field,bit[16],RW,default=0x0 */
#define H25_RX_EYESCAN_PATTERN_UPDATE_ENf       0x00008000 /* field,bit[15],RW,default=0x0 */
#define H25_RX_EYESCAN_RECOVER_ENf              0x00004000 /* field,bit[14],RW,default=0x0 */
#define H25_RX_EYESCAN_LOS_THRf                 0x00003fe0 /* field,bit[13:5],RW,default=0x000 */
#define H25_RX_EYESCAN_CORNERGRDENf             0x00000010 /* field,bit[4],RW,default=0x0 */
#define H25_RX_EYESCAN_H0_POLARITYf             0x00000008 /* field,bit[3],RW,default=0x0 */
#define H25_RX_EYESCAN_H1_POLARITYf             0x00000004 /* field,bit[2],RW,default=0x0 */
#define H25_RX_EYESCAN_LOS_ENf                  0x00000002 /* field,bit[1],RW,default=0x0 */
#define H25_RX_EYESCAN_CLRf                     0x00000001 /* field,bit[0],RWW,default=0x0 */
#define H25_RX_CSR47_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_EYESCAN_PATTERN_UPDATE_MODEf     0x01000000 /* field,bit[24],RW,default=0x0 */
#define H25_RX_EYESCAN_FSM_CLR_ENf              0x00800000 /* field,bit[23],RW,default=0x0 */
#define H25_RX_EYESCAN_INIT_STEPf               0x00700000 /* field,bit[22:20],RW,default=0x0 */
#define H25_RX_EYESCAN_INIT_BYPASSf             0x00080000 /* field,bit[19],RW,default=0x0 */
#define H25_RX_EYESCAN_INIT_DIRf                0x00040000 /* field,bit[18],RW,default=0x0 */
#define H25_RX_EYESCAN_MAXf                     0x0003fe00 /* field,bit[17:9],RW,default=0x000 */
#define H25_RX_EYESCAN_MINf                     0x000001ff /* field,bit[8:0],RW,default=0x000 */
#define H25_RX_CSR48_ALLf                       0xffffffff /* reg,default=0x80000000 */
#define H25_RX_EYESCAN_DONEf                    0x80000000 /* field,bit[31],RO,default=0x1 */
#define H25_RX_EYESCAN_ERR_RATEf                0x7fffffff /* field,bit[30:0],RO,default=0x00000000 */
#define H25_RX_CSR49_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_EYESCAN_CORNER0f                 0x0003fe00 /* field,bit[17:9],RO,default=0x000 */
#define H25_RX_EYESCAN_CORNER1f                 0x000001ff /* field,bit[8:0],RO,default=0x000 */
#define H25_RX_CSR50_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_EYESCAN_ISIM3f                   0xffff0000 /* field,bit[31:16],RO,default=0x0000 */
#define H25_RX_EYESCAN_ISIM2f                   0x0000ffff /* field,bit[15:0],RO,default=0x0000 */
#define H25_RX_CSR51_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_EYESCAN_ISIM1f                   0xffff0000 /* field,bit[31:16],RO,default=0x0000 */
#define H25_RX_EYESCAN_ISI0f                    0x0000ffff /* field,bit[15:0],RO,default=0x0000 */
#define H25_RX_CSR52_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_EYESCAN_ISI1f                    0xffff0000 /* field,bit[31:16],RO,default=0x0000 */
#define H25_RX_EYESCAN_ISI2f                    0x0000ffff /* field,bit[15:0],RO,default=0x0000 */
#define H25_RX_CSR53_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_EYESCAN_ISI3f                    0xffff0000 /* field,bit[31:16],RO,default=0x0000 */
#define H25_RX_EYESCAN_ISI4f                    0x0000ffff /* field,bit[15:0],RO,default=0x0000 */
#define H25_RX_CSR54_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_EYESCAN_ISI5f                    0xffff0000 /* field,bit[31:16],RO,default=0x0000 */
#define H25_RX_EYESCAN_ISI6f                    0x0000ffff /* field,bit[15:0],RO,default=0x0000 */
#define H25_RX_CSR55_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_EYESCAN_ISI7f                    0xffff0000 /* field,bit[31:16],RO,default=0x0000 */
#define H25_RX_EYESCAN_ISI8f                    0x0000ffff /* field,bit[15:0],RO,default=0x0000 */
#define H25_RX_CSR56_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_EMCTRL_CURR_STf                  0x00070000 /* field,bit[18:16],RO,default=0x0 */
#define H25_RX_EYESCAN_MVISIf                   0x0000ffff /* field,bit[15:0],RO,default=0x0000 */
#define H25_RX_CSR57_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_EYESCAN_DFE_VTH_OFFSET_2f        0x0003fe00 /* field,bit[17:9],RWW,default=0x000 */
#define H25_RX_EYESCAN_DFE_VTH_OFFSET_1f        0x000001ff /* field,bit[8:0],RWW,default=0x000 */
#define H25_RX_CSR58_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_CALIB_PWM_HSDECT_DETE_BIT1_NUMf  0xffff0000 /* field,bit[31:16],RO,default=0x0000 */
#define H25_RX_CALIB_DETE_BIT1_NUMf             0x0000ffff /* field,bit[15:0],RO,default=0x0000 */
#define H25_RX_CSR59_ALLf                       0xffffffff /* reg,default=0x0007F000 */
#define H25_RX_CALIB_WARNINGf                   0x80000000 /* field,bit[31:31],RO,default=0x0 */
#define H25_RX_CALIB_DONEf                      0x40000000 /* field,bit[30:30],RO,default=0x0 */
#define H25_RX_CALIB_STATUSf                    0x38000000 /* field,bit[29:27],RO,default=0x0 */
#define H25_RX_CALIB_CODE_MINf                  0x07f80000 /* field,bit[26:19],RW,default=0x00 */
#define H25_RX_CALIB_CODE_MAXf                  0x0007f800 /* field,bit[18:11],RW,default=0xFE */
#define H25_RX_CALIB_MAX_MIN_CODE_SELf          0x00000400 /* field,bit[10:10],RW,default=0x0 */
#define H25_RX_CALIB_SELf                       0x000003c0 /* field,bit[9:6],RWW,default=0x0 */
#define H25_RX_CALIB_WINDOWf                    0x00000030 /* field,bit[5:4],RW,default=0x0 */
#define H25_RX_CALIB_DIRECTIONf                 0x00000008 /* field,bit[3:3],RW,default=0x0 */
#define H25_RX_CALIB_MODEf                      0x00000004 /* field,bit[2:2],RW,default=0x0 */
#define H25_RX_CALIB_DETE_STARTf                0x00000002 /* field,bit[1:1],RWW,default=0x0 */
#define H25_RX_CALIB_STARTf                     0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H25_RX_CSR60_ALLf                       0xffffffff /* reg,default=0x0000000A */
#define H25_RX_DFE_CEN_WAIT_TIMEf               0x00030000 /* field,bit[17:16],RW,default=0x0 */
#define H25_RX_CALIB_TIMER_EXPf                 0x00004000 /* field,bit[14:14],RW,default=0x0 */
#define H25_RX_CALIB_TIMERf                     0x00003fff /* field,bit[13:0],RW,default=0x000A */
#define H25_RX_CSR61_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RXDFE_CEN_I_PLUS_LAT_OFST_DACf      0x0000ff00 /* field,bit[15:8],RWW,default=0x00 */
#define H25_RXDFE_CEN_I_MINUS_LAT_OFST_DACf     0x000000ff /* field,bit[7:0],RWW,default=0x00 */
#define H25_RX_CSR62_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RXDFE_CEN_IB_PLUS_LAT_OFST_DACf     0xff000000 /* field,bit[31:24],RWW,default=0x00 */
#define H25_RXDFE_CEN_IB_MINUS_LAT_OFST_DACf    0x00ff0000 /* field,bit[23:16],RWW,default=0x00 */
#define H25_RXDFE_CEN_Q_PLUS_LAT_OFST_DACf      0x0000ff00 /* field,bit[15:8],RWW,default=0x00 */
#define H25_RXDFE_CEN_Q_MINUS_LAT_OFST_DACf     0x000000ff /* field,bit[7:0],RWW,default=0x00 */
#define H25_RX_CSR63_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RXDFE_CEN_QB_PLUS_LAT_OFST_DACf     0xff000000 /* field,bit[31:24],RWW,default=0x00 */
#define H25_RXDFE_CEN_QB_MINUS_LAT_OFST_DACf    0x00ff0000 /* field,bit[23:16],RWW,default=0x00 */
#define H25_RXDFE_EDG_I_LAT_OFST_DACf           0x0000ff00 /* field,bit[15:8],RWW,default=0x00 */
#define H25_RXDFE_EDG_IB_LAT_OFST_DACf          0x000000ff /* field,bit[7:0],RWW,default=0x00 */
#define H25_RX_CSR64_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RXDFE_EDG_Q_LAT_OFST_DACf           0xff000000 /* field,bit[31:24],RWW,default=0x00 */
#define H25_RXDFE_EDG_QB_LAT_OFST_DACf          0x00ff0000 /* field,bit[23:16],RWW,default=0x00 */
#define H25_RXDFE_MON_I_LAT_OFST_DACf           0x0000ff00 /* field,bit[15:8],RWW,default=0x00 */
#define H25_RXDFE_MON_IB_LAT_OFST_DACf          0x000000ff /* field,bit[7:0],RWW,default=0x00 */
#define H25_RX_CSR65_ALLf                       0xffffffff /* reg,default=0x0000152A */
#define H25_RXDFE_CEN_I_PLUS_LAT_OFST_DAC_CM_CODEf0x00003f80 /* field,bit[13:7],RW,default=0x2A */
#define H25_RXDFE_CEN_I_MINUS_LAT_OFST_DAC_CM_CODEf0x0000007f /* field,bit[6:0],RW,default=0x2A */
#define H25_RX_CSR66_ALLf                       0xffffffff /* reg,default=0x054A952A */
#define H25_RXDFE_CEN_IB_PLUS_LAT_OFST_DAC_CM_CODEf0x0fe00000 /* field,bit[27:21],RW,default=0x2A */
#define H25_RXDFE_CEN_IB_MINUS_LAT_OFST_DAC_CM_CODEf0x001fc000 /* field,bit[20:14],RW,default=0x2A */
#define H25_RXDFE_CEN_Q_PLUS_LAT_OFST_DAC_CM_CODEf0x00003f80 /* field,bit[13:7],RW,default=0x2A */
#define H25_RXDFE_CEN_Q_MINUS_LAT_OFST_DAC_CM_CODEf0x0000007f /* field,bit[6:0],RW,default=0x2A */
#define H25_RX_CSR67_ALLf                       0xffffffff /* reg,default=0x054A952A */
#define H25_RXDFE_CEN_QB_PLUS_LAT_OFST_DAC_CM_CODEf0x0fe00000 /* field,bit[27:21],RW,default=0x2A */
#define H25_RXDFE_CEN_QB_MINUS_LAT_OFST_DAC_CM_CODEf0x001fc000 /* field,bit[20:14],RW,default=0x2A */
#define H25_RXDFE_EDG_I_LAT_OFST_DAC_CM_CODEf   0x00003f80 /* field,bit[13:7],RW,default=0x2A */
#define H25_RXDFE_EDG_IB_LAT_OFST_DAC_CM_CODEf  0x0000007f /* field,bit[6:0],RW,default=0x2A */
#define H25_RX_CSR68_ALLf                       0xffffffff /* reg,default=0x054A952A */
#define H25_RXDFE_EGE_Q_LAT_OFST_DAC_CM_CODEf   0x0fe00000 /* field,bit[27:21],RW,default=0x2A */
#define H25_RXDFE_DGE_QB_LAT_OFST_DAC_CM_CODEf  0x001fc000 /* field,bit[20:14],RW,default=0x2A */
#define H25_RXDFE_MON_I_LAT_OFST_DAC_CM_CODEf   0x00003f80 /* field,bit[13:7],RW,default=0x2A */
#define H25_RXDFE_MON_IB_LAT_OFST_DAC_CM_CODEf  0x0000007f /* field,bit[6:0],RW,default=0x2A */
#define H25_RX_CSR69_ALLf                       0xffffffff /* reg,default=0x00005555 */
#define H25_RXDFE_CEN_VTHMf                     0x0000ff00 /* field,bit[15:8],RW,default=0x55 */
#define H25_RXDFE_CEN_VTHPf                     0x000000ff /* field,bit[7:0],RW,default=0x55 */
#define H25_RX_CSR70_ALLf                       0xffffffff /* reg,default=0x55555555 */
#define H25_RXDFE_MON_I_VTHP_CODEf              0xff000000 /* field,bit[31:24],RW,default=0x55 */
#define H25_RXDFE_MON_I_VTHM_CODEf              0x00ff0000 /* field,bit[23:16],RW,default=0x55 */
#define H25_RXDFE_MON_Q_VTHP_CODEf              0x0000ff00 /* field,bit[15:8],RW,default=0x55 */
#define H25_RXDFE_MON_Q_VTHM_CODEf              0x000000ff /* field,bit[7:0],RW,default=0x55 */
#define H25_RX_CSR71_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_CSR72_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_SOFT_INT_SOURCEf                 0x00000200 /* field,bit[9],RW,default=0x0 */
#define H25_RX_SDPI_ERROR_INT_SOURCEf           0x00000100 /* field,bit[8],RWW,default=0x0 */
#define H25_RX_EYESCAN_LOS_INT_SOURCEf          0x00000080 /* field,bit[7],RWW,default=0x0 */
#define H25_RX_FSM_WAIT_OUT_FLAG_INT_SOURCEf    0x00000040 /* field,bit[6],RWW,default=0x0 */
#define H25_RX_FSM_APB_SLVERR_INT_SOURCEf       0x00000020 /* field,bit[5],RWW,default=0x0 */
#define H25_RX_FSM_POINTER_ERROR_INT_SOURCEf    0x00000010 /* field,bit[4],RWW,default=0x0 */
#define H25_RX_FSM_CMD_ERROR_INT_SOURCEf        0x00000008 /* field,bit[3],RWW,default=0x0 */
#define H25_RX_CALIB_INT_SOURCEf                0x00000004 /* field,bit[2],RWW,default=0x0 */
#define H25_RX_CDR_STUCK_DET_UNLOCK_INT_SOURCEf 0x00000002 /* field,bit[1],RWW,default=0x0 */
#define H25_RX_CDR_PPM_DET_UNLOCK_INT_SOURCEf   0x00000001 /* field,bit[0],RWW,default=0x0 */
#define H25_RX_CSR73_ALLf                       0xffffffff /* reg,default=0x000003FF */
#define H25_RX_DTB_SELf                         0x00003c00 /* field,bit[13:10],RW,default=0x0 */
#define H25_RX_SOFT_INT_MASKf                   0x00000200 /* field,bit[9],RW,default=0x1 */
#define H25_RX_SDPI_ERROR_INT_MASKf             0x00000100 /* field,bit[8],RW,default=0x1 */
#define H25_RX_EYESCAN_LOS_INT_MASKf            0x00000080 /* field,bit[7],RW,default=0x1 */
#define H25_RX_FSM_WAIT_OUT_FLAG_INT_MASKf      0x00000040 /* field,bit[6],RW,default=0x1 */
#define H25_RX_FSM_APB_SLVERR_INT_MASKf         0x00000020 /* field,bit[5],RW,default=0x1 */
#define H25_RX_FSM_POINTER_ERROR_INT_MASKf      0x00000010 /* field,bit[4],RW,default=0x1 */
#define H25_RX_FSM_CMD_ERROR_INT_MASKf          0x00000008 /* field,bit[3],RW,default=0x1 */
#define H25_RX_CALIB_INT_MASKf                  0x00000004 /* field,bit[2],RW,default=0x1 */
#define H25_RX_CDR_STUCK_DET_UNLOCK_INT_MASKf   0x00000002 /* field,bit[1],RW,default=0x1 */
#define H25_RX_CDR_PPM_DET_UNLOCK_INT_MASKf     0x00000001 /* field,bit[0],RW,default=0x1 */
#define H25_RX_CSR74_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_SOFT_INTf                        0x00000200 /* field,bit[9],RO,default=0x0 */
#define H25_RX_SDPI_ERROR_INTf                  0x00000100 /* field,bit[8],RO,default=0x0 */
#define H25_RX_EYESCAN_LOS_INTf                 0x00000080 /* field,bit[7],RO,default=0x0 */
#define H25_RX_FSM_WAIT_OUT_FLAG_INTf           0x00000040 /* field,bit[6],RO,default=0x0 */
#define H25_RX_FSM_APB_SLVERR_INTf              0x00000020 /* field,bit[5],RO,default=0x0 */
#define H25_RX_FSM_POINTER_ERROR_INTf           0x00000010 /* field,bit[4],RO,default=0x0 */
#define H25_RX_FSM_CMD_ERROR_INTf               0x00000008 /* field,bit[3],RO,default=0x0 */
#define H25_RX_CALIB_INTf                       0x00000004 /* field,bit[2],RO,default=0x0 */
#define H25_RX_CDR_STUCK_DET_UNLOCK_INTf        0x00000002 /* field,bit[1],RO,default=0x0 */
#define H25_RX_CDR_PPM_DET_UNLOCK_INTf          0x00000001 /* field,bit[0],RO,default=0x0 */
#define H25_RX_CSR75_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_DIG_SPARE0f                      0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H25_RX_CSR76_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_DIG_SPARE1f                      0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H25_RX_CSR77_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_CSR78_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_CSR79_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_CSR80_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_SPAREf                           0x000000ff /* field,bit[7:0],RW,default=0x00 */
#define H25_RX_CSR81_ALLf                       0xffffffff /* reg,default=0x0000A800 */
#define H25_RXCTLE_BYPASS_ENf                   0x08000000 /* field,bit[27],RW,default=0x0 */
#define H25_RXDFE_TAP2_PWRDNBf                  0x04000000 /* field,bit[26],RW,default=0x0 */
#define H25_RXDFE_MON_VTH_PWRDNBf               0x02000000 /* field,bit[25],RW,default=0x0 */
#define H25_RXDFE_CEN_TAP1_PWRDNBf              0x01000000 /* field,bit[24],RW,default=0x0 */
#define H25_RXDFE_CM_COARSEALIGN_ENf            0x00800000 /* field,bit[23],RW,default=0x0 */
#define H25_RXCLKLDO_BLEED_ENf                  0x00400000 /* field,bit[22],RW,default=0x0 */
#define H25_RXCLKLDO_PGATE_PWRDNBf              0x00200000 /* field,bit[21],RW,default=0x0 */
#define H25_RXCLKLDO_PWRDNBf                    0x00100000 /* field,bit[20],RW,default=0x0 */
#define H25_RXATT_VCM_PWRDNBf                   0x00080000 /* field,bit[19],RW,default=0x0 */
#define H25_RXCTLE_ICONSTGM_PWRDNBf             0x00040000 /* field,bit[18],RW,default=0x0 */
#define H25_RXCTLE_PWRDNBf                      0x00020000 /* field,bit[17],RW,default=0x0 */
#define H25_RXCTLE_EQ1_PWRDNBf                  0x00010000 /* field,bit[16],RW,default=0x0 */
#define H25_RXCTLE_EQ1_NEGC_ENf                 0x00008000 /* field,bit[15],RW,default=0x1 */
#define H25_RXCTLE_EQ2_PWRDNBf                  0x00004000 /* field,bit[14],RW,default=0x0 */
#define H25_RXCTLE_EQ2_NEGC_ENf                 0x00002000 /* field,bit[13],RW,default=0x1 */
#define H25_RXCTLE_VGA1_PWRDNBf                 0x00001000 /* field,bit[12],RW,default=0x0 */
#define H25_RXCTLE_VGA1_NEGC_ENf                0x00000800 /* field,bit[11],RW,default=0x1 */
#define H25_RXCTLE_MIDBAND_PWRDNBf              0x00000400 /* field,bit[10],RW,default=0x0 */
#define H25_RXSUMMER_PWRDNBf                    0x00000200 /* field,bit[9],RW,default=0x0 */
#define H25_RXSUMMER_CM_COMP_PWRDNBf            0x00000100 /* field,bit[8],RW,default=0x0 */
#define H25_RXSUMMER_I_PWRDNBf                  0x00000080 /* field,bit[7],RW,default=0x0 */
#define H25_RXSUMMER_Q_PWRDNBf                  0x00000040 /* field,bit[6],RW,default=0x0 */
#define H25_RXDFE_LAT_OFST_DAC_PWRDNBf          0x00000020 /* field,bit[5],RW,default=0x0 */
#define H25_RXDFE_I_TAP_PWRDNBf                 0x00000010 /* field,bit[4],RW,default=0x0 */
#define H25_RXDFE_Q_TAP_PWRDNBf                 0x00000008 /* field,bit[3],RW,default=0x0 */
#define H25_RXCP_DIV_PWRDNBf                    0x00000004 /* field,bit[2],RW,default=0x0 */
#define H25_RXCP_QDIV_PWRDNBf                   0x00000002 /* field,bit[1],RW,default=0x0 */
#define H25_RXCP_QDIV_CEN_PWRDNBf               0x00000001 /* field,bit[0],RW,default=0x0 */
#define H25_RX_CSR82_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RXPI_CEN_PI_I_PWRDNBf               0x00100000 /* field,bit[20],RW,default=0x0 */
#define H25_RXPI_CEN_PREDRV_I_PWRDNBf           0x00080000 /* field,bit[19],RW,default=0x0 */
#define H25_RXPI_CEN_PICORE_I_PWRDNBf           0x00040000 /* field,bit[18],RW,default=0x0 */
#define H25_RXPI_CEN_CML2CMOS_I_PWRDNBf         0x00020000 /* field,bit[17],RW,default=0x0 */
#define H25_RXPI_CEN_PI_Q_PWRDNBf               0x00010000 /* field,bit[16],RW,default=0x0 */
#define H25_RXPI_CEN_PREDRV_Q_PWRDNBf           0x00008000 /* field,bit[15],RW,default=0x0 */
#define H25_RXPI_CEN_PICORE_Q_PWRDNBf           0x00004000 /* field,bit[14],RW,default=0x0 */
#define H25_RXPI_CEN_CML2CMOS_Q_PWRDNBf         0x00002000 /* field,bit[13],RW,default=0x0 */
#define H25_RXCP_QDIV_EDG_I_PWRDNBf             0x00001000 /* field,bit[12],RW,default=0x0 */
#define H25_RXPI_EDG_PI_I_PWRDNBf               0x00000800 /* field,bit[11],RW,default=0x0 */
#define H25_RXPI_EDG_PREDRV_I_PWRDNBf           0x00000400 /* field,bit[10],RW,default=0x0 */
#define H25_RXPI_EDG_PREDRV_HALF_I_PWRDNBf      0x00000200 /* field,bit[9],RW,default=0x0 */
#define H25_RXPI_EDG_PICORE_I_PWRDNBf           0x00000100 /* field,bit[8],RW,default=0x0 */
#define H25_RXPI_EDG_PICORE_HALF_I_PWRDNBf      0x00000080 /* field,bit[7],RW,default=0x0 */
#define H25_RXPI_EDG_CML2CMOS_I_PWRDNBf         0x00000040 /* field,bit[6],RW,default=0x0 */
#define H25_RXPI_EDG_CML2CMOS_HALF_I_PWRDNBf    0x00000020 /* field,bit[5],RW,default=0x0 */
#define H25_RXDFE_CEN_MINUS_LAT_CLKI_PWRDNBf    0x00000010 /* field,bit[4],RWW,default=0x0 */
#define H25_RXDFE_CEN_PLUS_LAT_CLKI_PWRDNBf     0x00000008 /* field,bit[3],RWW,default=0x0 */
#define H25_RXDFE_CEN_MINUS_LAT_CLKQ_PWRDNBf    0x00000004 /* field,bit[2],RWW,default=0x0 */
#define H25_RXDFE_CEN_PLUS_LAT_CLKQ_PWRDNBf     0x00000002 /* field,bit[1],RWW,default=0x0 */
#define H25_RXCDR_PDIV_PWRDNBf                  0x00000001 /* field,bit[0],RW,default=0x0 */
#define H25_RX_CSR83_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RXCP_QDIV_EDG_Q_PWRDNBf             0x00800000 /* field,bit[23],RW,default=0x0 */
#define H25_RXCP_QDIV_EDG_THREE_QUARTERS_Q_PWRDNBf0x00400000 /* field,bit[22],RW,default=0x0 */
#define H25_RXCP_QDIV_EDG_HALF_Q_PWRDNBf        0x00200000 /* field,bit[21],RW,default=0x0 */
#define H25_RXCP_QDIV_EDG_QUARTER_Q_PWRDNBf     0x00100000 /* field,bit[20],RW,default=0x0 */
#define H25_RXPI_EDG_PI_Q_PWRDNBf               0x00080000 /* field,bit[19],RW,default=0x0 */
#define H25_RXPI_EDG_PREDRV_Q_PWRDNBf           0x00040000 /* field,bit[18],RW,default=0x0 */
#define H25_RXPI_EDG_PREDRV_S5_Q_PWRDNBf        0x00020000 /* field,bit[17],RW,default=0x0 */
#define H25_RXPI_EDG_PREDRV_S4_Q_PWRDNBf        0x00010000 /* field,bit[16],RW,default=0x0 */
#define H25_RXPI_EDG_PREDRV_S3_Q_PWRDNBf        0x00008000 /* field,bit[15],RW,default=0x0 */
#define H25_RXPI_EDG_PREDRV_HALF_Q_PWRDNBf      0x00004000 /* field,bit[14],RW,default=0x0 */
#define H25_RXPI_EDG_PREDRV_S2_Q_PWRDNBf        0x00002000 /* field,bit[13],RW,default=0x0 */
#define H25_RXPI_EDG_PREDRV_S1_Q_PWRDNBf        0x00001000 /* field,bit[12],RW,default=0x0 */
#define H25_RXPI_EDG_PICORE_Q_PWRDNBf           0x00000800 /* field,bit[11],RW,default=0x0 */
#define H25_RXPI_EDG_PICORE_THREE_QUARTERS_Q_PWRDNBf0x00000400 /* field,bit[10],RW,default=0x0 */
#define H25_RXPI_EDG_PICORE_HALF_Q_PWRDNBf      0x00000200 /* field,bit[9],RW,default=0x0 */
#define H25_RXPI_EDG_CML2CMOS_Q_PWRDNBf         0x00000100 /* field,bit[8],RW,default=0x0 */
#define H25_RXPI_EDG_CML2CMOS_HALF_Q_PWRDNBf    0x00000080 /* field,bit[7],RW,default=0x0 */
#define H25_RXPI_EDG_CML2CMOS_QUARTER_Q_PWRDNBf 0x00000040 /* field,bit[6],RW,default=0x0 */
#define H25_RX_EDG_Q_PWRDNBf                    0x00000020 /* field,bit[5],RWW,default=0x0 */
#define H25_RX_EDG_QB_PWRDNBf                   0x00000010 /* field,bit[4],RWW,default=0x0 */
#define H25_RXDFE_EDG_LAT_CLKQ_PWRDNBf          0x00000008 /* field,bit[3],RW,default=0x0 */
#define H25_RXDEMUX_EDG_DIV_CLKQ_PWRDNBf        0x00000004 /* field,bit[2],RW,default=0x0 */
#define H25_RXDEMUX_EDG_Q_PWRDNBf               0x00000002 /* field,bit[1],RWW,default=0x0 */
#define H25_RXCDR_PD_EDG_Q_PWRDNBf              0x00000001 /* field,bit[0],RW,default=0x0 */
#define H25_RX_CSR84_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RX_CEN_I_PWRDNBf                    0x00002000 /* field,bit[13],RWW,default=0x0 */
#define H25_RX_CEN_IB_PWRDNBf                   0x00001000 /* field,bit[12],RWW,default=0x0 */
#define H25_RXDEMUX_CEN_DIV_CLKI_PWRDNBf        0x00000800 /* field,bit[11],RW,default=0x0 */
#define H25_RXDEMUX_CEN_I_PWRDNBf               0x00000400 /* field,bit[10],RW,default=0x0 */
#define H25_RX_CEN_Q_PWRDNBf                    0x00000200 /* field,bit[9],RWW,default=0x0 */
#define H25_RX_CEN_QB_PWRDNBf                   0x00000100 /* field,bit[8],RWW,default=0x0 */
#define H25_RXDEMUX_CEN_DIV_CLKQ_PWRDNBf        0x00000080 /* field,bit[7],RW,default=0x0 */
#define H25_RXDEMUX_CEN_Q_PWRDNBf               0x00000040 /* field,bit[6],RWW,default=0x0 */
#define H25_RX_EDG_I_PWRDNBf                    0x00000020 /* field,bit[5],RWW,default=0x0 */
#define H25_RX_EDG_IB_PWRDNBf                   0x00000010 /* field,bit[4],RWW,default=0x0 */
#define H25_RXDFE_EDG_LAT_CLKI_PWRDNBf          0x00000008 /* field,bit[3],RW,default=0x0 */
#define H25_RXDEMUX_EDG_DIV_CLKI_PWRDNBf        0x00000004 /* field,bit[2],RW,default=0x0 */
#define H25_RXDEMUX_EDG_I_PWRDNBf               0x00000002 /* field,bit[1],RWW,default=0x0 */
#define H25_RXCDR_PD_PWRDNBf                    0x00000001 /* field,bit[0],RW,default=0x0 */
#define H25_RX_CSR85_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RXDFE_CEN_LAT_PLUS_SELf             0x00800000 /* field,bit[23],RWW,default=0x0 */
#define H25_RXCP_QDIV_MON_PWRDNBf               0x00400000 /* field,bit[22],RW,default=0x0 */
#define H25_RXCP_QDIV_MON_THREE_QUARTERS_PWRDNBf0x00200000 /* field,bit[21],RW,default=0x0 */
#define H25_RXCP_QDIV_MON_HALF_PWRDNBf          0x00100000 /* field,bit[20],RW,default=0x0 */
#define H25_RXCP_QDIV_MON_QUARTER_PWRDNBf       0x00080000 /* field,bit[19],RW,default=0x0 */
#define H25_RXPI_MON_PI_I_PWRDNBf               0x00040000 /* field,bit[18],RW,default=0x0 */
#define H25_RXPI_MON_PREDRV_I_PWRDNBf           0x00020000 /* field,bit[17],RW,default=0x0 */
#define H25_RXPI_MON_PREDRV_S5_I_PWRDNBf        0x00010000 /* field,bit[16],RW,default=0x0 */
#define H25_RXPI_MON_PREDRV_S4_I_PWRDNBf        0x00008000 /* field,bit[15],RW,default=0x0 */
#define H25_RXPI_MON_PREDRV_S3_I_PWRDNBf        0x00004000 /* field,bit[14],RW,default=0x0 */
#define H25_RXPI_MON_PREDRV_HALF_I_PWRDNBf      0x00002000 /* field,bit[13],RW,default=0x0 */
#define H25_RXPI_MON_PREDRV_S2_I_PWRDNBf        0x00001000 /* field,bit[12],RW,default=0x0 */
#define H25_RXPI_MON_PREDRV_S1_I_PWRDNBf        0x00000800 /* field,bit[11],RW,default=0x0 */
#define H25_RXPI_MON_PICORE_I_PWRDNBf           0x00000400 /* field,bit[10],RW,default=0x0 */
#define H25_RXPI_MON_PICORE_THREE_QUARTERS_I_PWRDNBf0x00000200 /* field,bit[9],RW,default=0x0 */
#define H25_RXPI_MON_PICORE_HALF_I_PWRDNBf      0x00000100 /* field,bit[8],RW,default=0x0 */
#define H25_RXPI_MON_CML2CMOS_I_PWRDNBf         0x00000080 /* field,bit[7],RW,default=0x0 */
#define H25_RXPI_MON_CML2CMOS_HALF_I_PWRDNBf    0x00000040 /* field,bit[6],RW,default=0x0 */
#define H25_RXPI_MON_CML2CMOS_QUARTER_I_PWRDNBf 0x00000020 /* field,bit[5],RW,default=0x0 */
#define H25_RX_MON_I_PWRDNBf                    0x00000010 /* field,bit[4],RWW,default=0x0 */
#define H25_RX_MON_IB_PWRDNBf                   0x00000008 /* field,bit[3],RWW,default=0x0 */
#define H25_RXDFE_MON_LAT_CLKI_PWRDNBf          0x00000004 /* field,bit[2],RW,default=0x0 */
#define H25_RXDEMUX_MON_DIV_CLKI_PWRDNBf        0x00000002 /* field,bit[1],RW,default=0x0 */
#define H25_RXDEMUX_MON_I_PWRDNBf               0x00000001 /* field,bit[0],RWW,default=0x0 */
#define H25_RX_CSR86_ALLf                       0xffffffff /* reg,default=0x001BA38F */
#define H25_RXPI_INL_ADJUST_ENf                 0xf8000000 /* field,bit[31:27],RW,default=0x00 */
#define H25_RX_MODEf                            0x06000000 /* field,bit[26:25],RW,default=0x0 */
#define H25_RXCP_DIV_SELf                       0x01c00000 /* field,bit[24:22],RW,default=0x0 */
#define H25_RXCDR_PD_TYPEf                      0x00200000 /* field,bit[21],RW,default=0x0 */
#define H25_RXDEMUX_WORD_WIDTH_SELf             0x00180000 /* field,bit[20:19],RW,default=0x3 */
#define H25_RXHFSIGDET_LOW_VTH_SELf             0x00040000 /* field,bit[18:18],RW,default=0x0 */
#define H25_RXLFSIGDET_TYPE_SELf                0x00030000 /* field,bit[17:16],RW,default=0x3 */
#define H25_RXLFSIGDET_THR_Hf                   0x0000c000 /* field,bit[15:14],RW,default=0x2 */
#define H25_RXLFSIGDET_THR_Lf                   0x00003800 /* field,bit[13:11],RW,default=0x4 */
#define H25_RXPI_PREDRV_CTRLf                   0x000007c0 /* field,bit[10:6],RW,default=0x0E */
#define H25_RXPI_PREDRV_CAP_SELf                0x00000030 /* field,bit[5:4],RW,default=0x0 */
#define H25_RXPI_CORE_CTRLf                     0x0000000f /* field,bit[3:0],RW,default=0xF */
#define H25_RX_CSR87_ALLf                       0xffffffff /* reg,default=0x02C00000 */
#define H25_RX_CDR_ICLK_DIV_COEFFf              0x02000000 /* field,bit[25],RW,default=0x1 */
#define H25_RXPI_ACMODE_SELf                    0x01000000 /* field,bit[24],RW,default=0x0 */
#define H25_RXPI_BUF_RES_CTRLf                  0x00c00000 /* field,bit[23:22],RW,default=0x3 */
#define H25_RXPI_TGATE_CTRLf                    0x00300000 /* field,bit[21:20],RW,default=0x0 */
#define H25_RXPI_TAP_WEIGHT_CTRLf               0x000c0000 /* field,bit[19:18],RW,default=0x0 */
#define H25_RXDFE_CEN_CLKI_SKEWf                0x0003c000 /* field,bit[17:14],RW,default=0x0 */
#define H25_RXDFE_CEN_CLKQ_SKEWf                0x00003c00 /* field,bit[13:10],RW,default=0x0 */
#define H25_RXDFE_EDGE_CLKI_SKEWf               0x000003c0 /* field,bit[9:6],RW,default=0x0 */
#define H25_RXDFE_EDGE_CLKQ_SKEWf               0x0000003c /* field,bit[5:2],RW,default=0x0 */
#define H25_RXCTLE_LOWPWR_ENf                   0x00000002 /* field,bit[1],RW,default=0x0 */
#define H25_RXSUMMER_LOWPWR_ENf                 0x00000001 /* field,bit[0],RW,default=0x0 */
#define H25_RX_CSR88_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H25_RXCLKLDO_PGATE_BULK_SELf            0x00400000 /* field,bit[22],RW,default=0x0 */
#define H25_RX_CTB_MUX_PWRDNBf                  0x00200000 /* field,bit[21],RW,default=0x0 */
#define H25_RXCP_CLK_CTB_SELf                   0x001e0000 /* field,bit[20:17],RW,default=0x0 */
#define H25_RXCP_HSCLK_CTB_SELf                 0x00018000 /* field,bit[16:15],RW,default=0x0 */
#define H25_RXTOP_CTB_SELf                      0x00007000 /* field,bit[14:12],RW,default=0x0 */
#define H25_RX_JTAG_DMf                         0x00000010 /* field,bit[4],RO,default=0x0 */
#define H25_RX_JTAG_DPf                         0x00000008 /* field,bit[3],RO,default=0x0 */
#define H25_RX_LINESTATUS_DETf                  0x00000004 /* field,bit[2],RO,default=0x0 */
#define H25_RX_PWMDf                            0x00000002 /* field,bit[1],RO,default=0x0 */
#define H25_RX_PWMD_ENf                         0x00000001 /* field,bit[0],RW,default=0x0 */
#define H25_RX_CSR89_ALLf                       0xffffffff /* reg,default=0x04027702 */
#define H25_RXATT_BWC_ENf                       0x08000000 /* field,bit[27],RW,default=0x0 */
#define H25_RXATT_BWC_SELf                      0x07000000 /* field,bit[26:24],RW,default=0x4 */
#define H25_RXATT_GAIN_GRAYf                    0x00f00000 /* field,bit[23:20],RW,default=0x0 */
#define H25_RXATT_MUTE_ENf                      0x00080000 /* field,bit[19],RW,default=0x0 */
#define H25_RXATT_VCM_REF_SHORT_ENf             0x00040000 /* field,bit[18],RW,default=0x0 */
#define H25_RXATT_VCM_VREF_SELf                 0x00020000 /* field,bit[17],RW,default=0x1 */
#define H25_RXATT_VCM_VREF_STEP_SIZEf           0x00010000 /* field,bit[16],RW,default=0x0 */
#define H25_RXATT_VCM_VREFMf                    0x0000f000 /* field,bit[15:12],RW,default=0x7 */
#define H25_RXATT_VCM_VREFPf                    0x00000f00 /* field,bit[11:8],RW,default=0x7 */
#define H25_RXCLK2CS_ENf                        0x00000020 /* field,bit[5],RW,default=0x0 */
#define H25_RXCP_DIV_KJ_PWRDNBf                 0x00000010 /* field,bit[4],RW,default=0x0 */
#define H25_RXCP_IQDET_CLKI_PWRDNBf             0x00000008 /* field,bit[3],RW,default=0x0 */
#define H25_RXCP_IQDET_CLKQ_PWRDNBf             0x00000004 /* field,bit[2],RW,default=0x0 */
#define H25_RXCP_PWR_SELf                       0x00000002 /* field,bit[1],RW,default=0x1 */
#define H25_RXCP_RCV_AC_BYPASSf                 0x00000001 /* field,bit[0],RW,default=0x0 */
#define H25_RX_CSR90_ALLf                       0xffffffff /* reg,default=0x0F5100CC */
#define H25_RXCTLE_CONSTGM_BIAS_RTRIMf          0x1e000000 /* field,bit[28:25],RW,default=0x7 */
#define H25_RXCTLE_EQ1_HFBOOST_GRAYf            0x01c00000 /* field,bit[24:22],RW,default=0x5 */
#define H25_RXCTLE_EQ1_IND_BYPASSf              0x00200000 /* field,bit[21],RW,default=0x0 */
#define H25_RXCTLE_EQ1_LFBOOST_GRAYf            0x001e0000 /* field,bit[20:17],RW,default=0x8 */
#define H25_RXCTLE_EQ1_NEGC_GRAYf               0x0001c000 /* field,bit[16:14],RW,default=0x4 */
#define H25_RXCTLE_EQ1_OFST_GRAYf               0x00003e00 /* field,bit[13:9],RW,default=0x00 */
#define H25_RXCTLE_EQ1_RTRIMf                   0x000001e0 /* field,bit[8:5],RW,default=0x6 */
#define H25_RXCTLE_EQ1_SQUELCH_GRAYf            0x0000001e /* field,bit[4:1],RW,default=0x6 */
#define H25_RXCTLE_EQ2_IND_BYPASSf              0x00000001 /* field,bit[0],RW,default=0x0 */
#define H25_RX_CSR91_ALLf                       0xffffffff /* reg,default=0x1620199D */
#define H25_RXCTLE_EQ2_HFBOOST_GRAYf            0x1c000000 /* field,bit[28:26],RW,default=0x5 */
#define H25_RXCTLE_EQ2_LFBOOST_GRAYf            0x03c00000 /* field,bit[25:22],RW,default=0x8 */
#define H25_RXCTLE_EQ2_NEGC_GRAYf               0x00380000 /* field,bit[21:19],RW,default=0x4 */
#define H25_RXCTLE_EQ2_OFST_GRAYf               0x0007c000 /* field,bit[18:14],RW,default=0x00 */
#define H25_RXCTLE_EQ2_RTRIMf                   0x00003c00 /* field,bit[13:10],RW,default=0x6 */
#define H25_RXCTLE_EQ2_SQUELCH_GRAYf            0x000003c0 /* field,bit[9:6],RW,default=0x6 */
#define H25_RXCTLE_IBIAS_SELf                   0x00000038 /* field,bit[5:3],RW,default=0x3 */
#define H25_RXCTLE_IBIAS_TC_SELf                0x00000007 /* field,bit[2:0],RW,default=0x5 */
#define H25_RX_CSR92_ALLf                       0xffffffff /* reg,default=0x0192BE80 */
#define H25_RXCLK2EXTPLL_ENf                    0x08000000 /* field,bit[27:27],RW,default=0x0 */
#define H25_RXDFE_CEN_LAT_MINUS_SELf            0x04000000 /* field,bit[26:26],RW,default=0x0 */
#define H25_RXCTLE_VGA1_RTRIMf                  0x03c00000 /* field,bit[25:22],RW,default=0x6 */
#define H25_RXCTLE_LPBK_BUF_GAINf               0x00380000 /* field,bit[21:19],RW,default=0x2 */
#define H25_RXCTLE_LPBK_ENf                     0x00040000 /* field,bit[18],RW,default=0x0 */
#define H25_RXCTLE_MIDBAND_FREQ_GRAYf           0x00038000 /* field,bit[17:15],RW,default=0x5 */
#define H25_RXCTLE_MIDBAND_MFBOOST_GRAYf        0x00007000 /* field,bit[14:12],RW,default=0x3 */
#define H25_RXCTLE_VGA1_GAIN_GRAYf              0x00000e00 /* field,bit[11:9],RW,default=0x7 */
#define H25_RXCTLE_VGA1_IND_BYPASSf             0x00000100 /* field,bit[8],RW,default=0x0 */
#define H25_RXCTLE_VGA1_NEGC_GRAYf              0x000000e0 /* field,bit[7:5],RW,default=0x4 */
#define H25_RXCTLE_VGA1_OFST_GRAYf              0x0000001f /* field,bit[4:0],RW,default=0x00 */
#define H25_RX_CSR93_ALLf                       0xffffffff /* reg,default=0x152A152A */
#define H25_RXDFE_CEN_I_PLUS_LAT_OFST_DACPf     0x3f800000 /* field,bit[29:23],RO,default=0x2A */
#define H25_RXDFE_CEN_I_PLUS_LAT_OFST_DACMf     0x007f0000 /* field,bit[22:16],RO,default=0x2A */
#define H25_RXDFE_CEN_I_MINUS_LAT_OFST_DACPf    0x00003f80 /* field,bit[13:7],RO,default=0x2A */
#define H25_RXDFE_CEN_I_MINUS_LAT_OFST_DACMf    0x0000007f /* field,bit[6:0],RO,default=0x2A */
#define H25_RX_CSR94_ALLf                       0xffffffff /* reg,default=0x152A152A */
#define H25_RXDFE_CEN_IB_PLUS_LAT_OFST_DACPf    0x3f800000 /* field,bit[29:23],RO,default=0x2A */
#define H25_RXDFE_CEN_IB_PLUS_LAT_OFST_DACMf    0x007f0000 /* field,bit[22:16],RO,default=0x2A */
#define H25_RXDFE_CEN_IB_MINUS_LAT_OFST_DACPf   0x00003f80 /* field,bit[13:7],RO,default=0x2A */
#define H25_RXDFE_CEN_IB_MINUS_LAT_OFST_DACMf   0x0000007f /* field,bit[6:0],RO,default=0x2A */
#define H25_RX_CSR95_ALLf                       0xffffffff /* reg,default=0x152A152A */
#define H25_RXDFE_CEN_Q_PLUS_LAT_OFST_DACPf     0x3f800000 /* field,bit[29:23],RO,default=0x2A */
#define H25_RXDFE_CEN_Q_PLUS_LAT_OFST_DACMf     0x007f0000 /* field,bit[22:16],RO,default=0x2A */
#define H25_RXDFE_CEN_Q_MINUS_LAT_OFST_DACPf    0x00003f80 /* field,bit[13:7],RO,default=0x2A */
#define H25_RXDFE_CEN_Q_MINUS_LAT_OFST_DACMf    0x0000007f /* field,bit[6:0],RO,default=0x2A */
#define H25_RX_CSR96_ALLf                       0xffffffff /* reg,default=0x152A152A */
#define H25_RXDFE_CEN_QB_PLUS_LAT_OFST_DACPf    0x3f800000 /* field,bit[29:23],RO,default=0x2A */
#define H25_RXDFE_CEN_QB_PLUS_LAT_OFST_DACMf    0x007f0000 /* field,bit[22:16],RO,default=0x2A */
#define H25_RXDFE_CEN_QB_MINUS_LAT_OFST_DACPf   0x00003f80 /* field,bit[13:7],RO,default=0x2A */
#define H25_RXDFE_CEN_QB_MINUS_LAT_OFST_DACMf   0x0000007f /* field,bit[6:0],RO,default=0x2A */
#define H25_RX_CSR97_ALLf                       0xffffffff /* reg,default=0x152A152A */
#define H25_RXDFE_EDG_I_LAT_OFST_DACPf          0x3f800000 /* field,bit[29:23],RO,default=0x2A */
#define H25_RXDFE_EDG_I_LAT_OFST_DACMf          0x007f0000 /* field,bit[22:16],RO,default=0x2A */
#define H25_RXDFE_EDG_IB_LAT_OFST_DACMf         0x00003f80 /* field,bit[13:7],RO,default=0x2A */
#define H25_RXDFE_EDG_IB_LAT_OFST_DACPf         0x0000007f /* field,bit[6:0],RO,default=0x2A */
#define H25_RX_CSR98_ALLf                       0xffffffff /* reg,default=0x152A152A */
#define H25_RXDFE_EDG_Q_LAT_OFST_DACMf          0x3f800000 /* field,bit[29:23],RO,default=0x2A */
#define H25_RXDFE_EDG_Q_LAT_OFST_DACPf          0x007f0000 /* field,bit[22:16],RO,default=0x2A */
#define H25_RXDFE_EDG_QB_LAT_OFST_DACMf         0x00003f80 /* field,bit[13:7],RO,default=0x2A */
#define H25_RXDFE_EDG_QB_LAT_OFST_DACPf         0x0000007f /* field,bit[6:0],RO,default=0x2A */
#define H25_RX_CSR99_ALLf                       0xffffffff /* reg,default=0x152A152A */
#define H25_RXDFE_MON_I_LAT_OFST_DACMf          0x3f800000 /* field,bit[29:23],RO,default=0x2A */
#define H25_RXDFE_MON_I_LAT_OFST_DACPf          0x007f0000 /* field,bit[22:16],RO,default=0x2A */
#define H25_RXDFE_MON_IB_LAT_OFST_DACMf         0x00003f80 /* field,bit[13:7],RO,default=0x2A */
#define H25_RXDFE_MON_IB_LAT_OFST_DACPf         0x0000007f /* field,bit[6:0],RO,default=0x2A */
#define H25_RX_CSR100_ALLf                      0xffffffff /* reg,default=0x55555555 */
#define H25_RXDFE_CEN_VTHP1f                    0xff000000 /* field,bit[31:24],RO,default=0x55 */
#define H25_RXDFE_CEN_VTHM1f                    0x00ff0000 /* field,bit[23:16],RO,default=0x55 */
#define H25_RXDFE_CEN_VTHP2f                    0x0000ff00 /* field,bit[15:8],RO,default=0x55 */
#define H25_RXDFE_CEN_VTHM2f                    0x000000ff /* field,bit[7:0],RO,default=0x55 */
#define H25_RX_CSR101_ALLf                      0xffffffff /* reg,default=0x55555555 */
#define H25_RXDFE_MON_I_VTHPf                   0xff000000 /* field,bit[31:24],RO,default=0x55 */
#define H25_RXDFE_MON_I_VTHMf                   0x00ff0000 /* field,bit[23:16],RO,default=0x55 */
#define H25_RXDFE_MON_Q_VTHPf                   0x0000ff00 /* field,bit[15:8],RO,default=0x55 */
#define H25_RXDFE_MON_Q_VTHMf                   0x000000ff /* field,bit[7:0],RO,default=0x55 */
#define H25_RX_CSR102_ALLf                      0xffffffff /* reg,default=0x00C00000 */
#define H25_RXDFE_CEN_VTH_SW1f                  0x00800000 /* field,bit[23:23],RO,default=0x1 */
#define H25_RXDFE_CEN_VTH_SW2f                  0x00400000 /* field,bit[22:22],RO,default=0x1 */
#define H25_RXDFE_SALATCH_DPMf                  0x00300000 /* field,bit[21:20],RW,default=0x0 */
#define H25_RXCLKLDO_ATB_SELf                   0x00001c00 /* field,bit[12:10],RW,default=0x0 */
#define H25_RXDP_VSD_ATB_SELf                   0x00000380 /* field,bit[9:7],RW,default=0x0 */
#define H25_RXDP_VDIFF_ATB_SELf                 0x00000070 /* field,bit[6:4],RW,default=0x0 */
#define H25_RXCTLE_ATB_SELf                     0x0000000e /* field,bit[3:1],RW,default=0x0 */
#define H25_RXCP_IQDET_ATB_SELf                 0x00000001 /* field,bit[0],RW,default=0x0 */
#define H25_RX_CSR103_ALLf                      0xffffffff /* reg,default=0x00000000 */
#define H25_RXDFE_ATB_SELf                      0xf8000000 /* field,bit[31:27],RW,default=0x00 */
#define H25_RXDFE_OFST_DAC_ATB_SELf             0x07c00000 /* field,bit[26:22],RW,default=0x00 */
#define H25_RXSUMMER_ATB_SELf                   0x003c0000 /* field,bit[21:18],RW,default=0x0 */
#define H25_RXHFSIGDET_ATB_SELf                 0x00038000 /* field,bit[17:15],RW,default=0x0 */
#define H25_RXPI_ATB_SELf                       0x00007000 /* field,bit[14:12],RW,default=0x0 */
#define H25_RXTOP_ATB_SELf                      0x00000e00 /* field,bit[11:9],RW,default=0x0 */
#define H25_RXDP_OTBM_SELf                      0x000001c0 /* field,bit[8:6],RW,default=0x0 */
#define H25_RXDP_OTBP_SELf                      0x00000038 /* field,bit[5:3],RW,default=0x0 */
#define H25_RXCP_VGS_SENSOR_ATB_SELf            0x00000007 /* field,bit[2:0],RW,default=0x0 */
#define H25_RX_CSR104_ALLf                      0xffffffff /* reg,default=0x0008E3C0 */
#define H25_RXDFE_TAPINJ_TUNEf                  0x000c0000 /* field,bit[19:18],RW,default=0x2 */
#define H25_RXFDCLK_PWRDNBf                     0x00020000 /* field,bit[17:17],RW,default=0x0 */
#define H25_RXHFSIGDET_BUF_GAIN_GRAYf           0x0001e000 /* field,bit[16:13],RW,default=0x7 */
#define H25_RXHFSIGDET_BUF_MUTE_ENf             0x00001000 /* field,bit[12:12],RW,default=0x0 */
#define H25_RXHFSIGDET_LAT_CLK_ENf              0x00000800 /* field,bit[11:11],RW,default=0x0 */
#define H25_RXHFSIGDET_VTH_GRAYf                0x00000780 /* field,bit[10:7],RW,default=0x7 */
#define H25_RXHFSIGDET_VTH_HYS_ENf              0x00000040 /* field,bit[6:6],RW,default=0x1 */
#define H25_RXHFSIGDET_BUF_OFST_GRAYf           0x0000003e /* field,bit[5:1],RW,default=0x00 */
#define H25_RXHFSIGDET_DIV_PWRDNBf              0x00000001 /* field,bit[0],RW,default=0x0 */
#define H25_RX_CSR105_ALLf                      0xffffffff /* reg,default=0x00000010 */
#define H25_RXHFSIGDET_LAT_M0_OFST_GRAYf        0x78000000 /* field,bit[30:27],RW,default=0x0 */
#define H25_RXHFSIGDET_LAT_M180_OFST_GRAYf      0x07800000 /* field,bit[26:23],RW,default=0x0 */
#define H25_RXHFSIGDET_LAT_P0_OFST_GRAYf        0x00780000 /* field,bit[22:19],RW,default=0x0 */
#define H25_RXHFSIGDET_LAT_P180_OFST_GRAYf      0x00078000 /* field,bit[18:15],RW,default=0x0 */
#define H25_RXHFSIGDET_LAT_OFST_CAL_ENf         0x00004000 /* field,bit[14:14],RW,default=0x0 */
#define H25_RXHFSIGDET_LAT_OFST_CAL_SELf        0x00003000 /* field,bit[13:12],RW,default=0x0 */
#define H25_RXHFSIGDET_PWRDNBf                  0x00000800 /* field,bit[11],RW,default=0x0 */
#define H25_RXHFSIGDET_VTH_PWRDNBf              0x00000020 /* field,bit[5],RW,default=0x0 */
#define H25_RXJTAG_DET_TYPE_SELf                0x00000010 /* field,bit[4],RW,default=0x1 */
#define H25_RXJTAG_INITCLKf                     0x00000008 /* field,bit[3],RW,default=0x0 */
#define H25_RXJTAG_INITMf                       0x00000004 /* field,bit[2],RW,default=0x0 */
#define H25_RXJTAG_INITPf                       0x00000002 /* field,bit[1],RW,default=0x0 */
#define H25_RXLFSIGDET_PWRDNBf                  0x00000001 /* field,bit[0],RW,default=0x0 */
#define H25_RX_CSR106_ALLf                      0xffffffff /* reg,default=0x00022180 */
#define H25_RXSUMMER_AUX_OFST_ENf               0x00200000 /* field,bit[21],RW,default=0x0 */
#define H25_RXSUMMER_AUX_OFST_SELf              0x00100000 /* field,bit[20],RW,default=0x0 */
#define H25_RXSUMMER_AUX_OFST_SIGNf             0x00080000 /* field,bit[19],RW,default=0x0 */
#define H25_RXSUMMER_BIAS_SELf                  0x00060000 /* field,bit[18:17],RW,default=0x1 */
#define H25_RXSUMMER_BOOSTf                     0x00018000 /* field,bit[16:15],RW,default=0x0 */
#define H25_RXSUMMER_CM_COMP_SEL_GRAYf          0x00007c00 /* field,bit[14:10],RW,default=0x08 */
#define H25_RXSUMMER_GAINf                      0x00000380 /* field,bit[9:7],RW,default=0x3 */
#define H25_RXSUMMER_I_MUTE_ENf                 0x00000040 /* field,bit[6:6],RW,default=0x0 */
#define H25_RXSUMMER_I_OFST_GRAYf               0x0000003f /* field,bit[5:0],RW,default=0x00 */
#define H25_RX_CSR107_ALLf                      0xffffffff /* reg,default=0x00011000 */
#define H25_RXSUMMER_Q_MUTE_ENf                 0x00800000 /* field,bit[23],RW,default=0x0 */
#define H25_RXSUMMER_Q_OFST_GRAYf               0x007e0000 /* field,bit[22:17],RW,default=0x00 */
#define H25_RXSUMMER_RTRIMf                     0x0001e000 /* field,bit[16:13],RW,default=0x8 */
#define H25_RXTERM_CALf                         0x00001e00 /* field,bit[12:9],RW,default=0x8 */
#define H25_RXTERM_SELf                         0x00000180 /* field,bit[8:7],RW,default=0x0 */
#define H25_RX_FSM_CLK_ENf                      0x00000040 /* field,bit[6],RW,default=0x0 */
#define H25_RXCP_DIV_KJ_SELf                    0x00000020 /* field,bit[5],RW,default=0x0 */
#define H25_RXLFSIGDET_COMP_MUTE_ENf            0x00000010 /* field,bit[4],RW,default=0x0 */
#define H25_RXDFE_CEN_TAP1_ENf                  0x00000008 /* field,bit[3],RW,default=0x0 */
#define H25_RXJTAG_BYPASS_ENf                   0x00000004 /* field,bit[2],RW,default=0x0 */
#define H25_DFX_ENf                             0x00000002 /* field,bit[1],RW,default=0x0 */
#define H25_DFX_OUTf                            0x00000001 /* field,bit[0],RO,default=0x0 */

#define H25_ADAP_CSR0_ALLf                      0xffffffff /* reg,default=0x00000408 */
#define H25_BEACON_STATUS_LENf                  0x00003c00 /* field,bit[13:10],RW,default=0x1 */
#define H25_BEACON_SHT_LENf                     0x000003f8 /* field,bit[9:3],RW,default=0x01 */
#define H25_LANE_CS_SELf                        0x00000004 /* field,bit[2],RW,default=0x0 */
#define H25_ADAP_SDPI_ENf                       0x00000002 /* field,bit[1],RW,default=0x0 */
#define H25_LANE_MODEf                          0x00000001 /* field,bit[0],RW,default=0x0 */
#define H25_ADAP_CSR1_ALLf                      0xffffffff /* reg,default=0x00000000 */
#define H25_MUBS_CLR_ENf                        0x00000008 /* field,bit[3],RW,default=0x0 */
#define H25_TX_MARGIN_MBUS_ENf                  0x00000004 /* field,bit[2],RW,default=0x0 */
#define H25_TX_DEEMPH_MBUS_ENf                  0x00000002 /* field,bit[1],RW,default=0x0 */
#define H25_RX_LINK_TRAIN_MBUS_ENf              0x00000001 /* field,bit[0],RW,default=0x0 */
#define H25_ADAP_CSR2_ALLf                      0xffffffff /* reg,default=0x00000000 */
#define H25_MBUS_RXEQVALf                       0x40000000 /* field,bit[30:30],RWW,default=0x0 */
#define H25_MBUS_LT_FBTYPSELf                   0x30000000 /* field,bit[29:28],RWW,default=0x0 */
#define H25_MBUS_LT_REMOTE_REJECTf              0x08000000 /* field,bit[27:27],RWW,default=0x0 */
#define H25_MBUS_TX_MARGINf                     0x07000000 /* field,bit[26:24],RWW,default=0x0 */
#define H25_MBUS_LT_REMOTE_POST1_INITf          0x00fc0000 /* field,bit[23:18],RWW,default=0x00 */
#define H25_MBUS_LT_REMOTE_PRE1_INITf           0x0003f000 /* field,bit[17:12],RWW,default=0x00 */
#define H25_MBUS_RX_MARGIN_SAMPCNT_RESETf       0x00000800 /* field,bit[11:11],RWW,default=0x0 */
#define H25_MBUS_RX_MARGIN_ERRCNT_RESETf        0x00000400 /* field,bit[10:10],RWW,default=0x0 */
#define H25_MBUS_RX_MARGIN_TYPEf                0x00000200 /* field,bit[9:9],RWW,default=0x0 */
#define H25_MBUS_RX_MARGIN_STARTf               0x00000100 /* field,bit[8:8],RWW,default=0x0 */
#define H25_MBUS_RX_MARGIN_DIRf                 0x00000080 /* field,bit[7:7],RWW,default=0x0 */
#define H25_MBUS_RX_MARGIN_OFFSETf              0x0000007f /* field,bit[6:0],RWW,default=0x00 */
#define H25_ADAP_CSR3_ALLf                      0xffffffff /* reg,default=0x00000000 */
#define H25_MBUS_INVALID_REQUESTf               0x80000000 /* field,bit[31:31],RWW,default=0x0 */
#define H25_MBUS_RXEQ_IN_PROGRESSf              0x40000000 /* field,bit[30:30],RWW,default=0x0 */
#define H25_MBUS_REMOTE_LFf                     0x3f000000 /* field,bit[29:24],RWW,default=0x00 */
#define H25_MBUS_REMOTE_FSf                     0x00fc0000 /* field,bit[23:18],RWW,default=0x00 */
#define H25_MBUS_TX_DEEMPHf                     0x0003ffff /* field,bit[17:0],RWW,default=0x00000 */
#define H25_ADAP_CSR4_ALLf                      0xffffffff /* reg,default=0x00000000 */
#define H25_RXEYEDIAG_STAT_MBUSf                0xffff0000 /* field,bit[31:16],RWW,default=0x0000 */
#define H25_RX_MARGIN_ERRCNT_MBUSf              0x00007e00 /* field,bit[14:9],RWW,default=0x00 */
#define H25_RX_MARGIN_SAMPCNT_MBUSf             0x000001fc /* field,bit[8:2],RWW,default=0x00 */
#define H25_RX_MARGIN_STATUS_MBUSf              0x00000002 /* field,bit[1:1],RWW,default=0x0 */
#define H25_RX_MARGIN_NAK_MBUSf                 0x00000001 /* field,bit[0:0],RWW,default=0x0 */
#define H25_ADAP_CSR5_ALLf                      0xffffffff /* reg,default=0x00000000 */
#define H25_MSG_CPU_OP_ENf                      0x80000000 /* field,bit[31:31],RW,default=0x0 */
#define H25_MSG_OP_STARTf                       0x40000000 /* field,bit[30:30],RW,default=0x0 */
#define H25_MSG_OP_CODEf                        0x30000000 /* field,bit[29:28],RW,default=0x0 */
#define H25_MSG_OP_ADDRf                        0x0fff0000 /* field,bit[27:16],RW,default=0x000 */
#define H25_MSG_RD_DATAf                        0x0000ff00 /* field,bit[15:8],RO,default=0x00 */
#define H25_MSG_WR_DATAf                        0x000000ff /* field,bit[7:0],RW,default=0x00 */
#define H25_ADAP_CSR6_ALLf                      0xffffffff /* reg,default=0x00000000 */
#define H25_MBUS_TIMEOUTf                       0x00000100 /* field,bit[8],WC,default=0x0 */
#define H25_MBUS_STATUSf                        0x000000ff /* field,bit[7:0],RO,default=0x00 */
#define H25_ADAP_CSR7_ALLf                      0xffffffff /* reg,default=0x00000000 */
#define H25_TX_DETECTRX_RESULTf                 0x08000000 /* field,bit[27],RO,default=0x0 */
#define H25_TX_MARGIN_PIN_STATUSf               0x07000000 /* field,bit[26:24],RO,default=0x0 */
#define H25_TX_DEEMPH_PIN_STATUSf               0x00ffffc0 /* field,bit[23:6],RO,default=0x00000 */
#define H25_TX_DETECTRX_EN_PIN_STATUSf          0x00000020 /* field,bit[5],RO,default=0x0 */
#define H25_TX_CURR_SDPI_EVENT_IDf              0x0000001f /* field,bit[4:0],RO,default=0x00 */
#define H25_ADAP_CSR8_ALLf                      0xffffffff /* reg,default=0x00000000 */
#define H25_TX_SDPI_EVENT_CMDf                  0xffffffff /* field,bit[31:0],RO,default=0x00000000 */
#define H25_ADAP_CSR9_ALLf                      0xffffffff /* reg,default=0x00000000 */
#define H25_RX_SDPI_EVENT_STATUSf               0x7fff8000 /* field,bit[30:15],RO,default=0x0000 */
#define H25_RXEQ_COARSETUNE_START_PIN_STATUSf   0x00004000 /* field,bit[14],RO,default=0x0 */
#define H25_RXEQ_FINETUNE_START_PIN_STATUSf     0x00002000 /* field,bit[13],RO,default=0x0 */
#define H25_RX_TERM_FLOATING_PIN_STATUSf        0x00001000 /* field,bit[12],RO,default=0x0 */
#define H25_RX_LT_REMOTE_REJECTf                0x00000800 /* field,bit[11],RO,default=0x0 */
#define H25_RX_LT_FBTYPESELf                    0x00000600 /* field,bit[10:9],RO,default=0x0 */
#define H25_RXEYEDIAG_START_PIN_STATUSf         0x00000100 /* field,bit[8],RO,default=0x0 */
#define H25_RX_CURR_SDPI_EVENT_IDf              0x000000ff /* field,bit[7:0],RO,default=0x00 */
#define H25_ADAP_CSR10_ALLf                     0xffffffff /* reg,default=0x00000000 */
#define H25_RX_SDPI_EVENT_CMDf                  0xffffffff /* field,bit[31:0],RO,default=0x00000000 */
#define H25_ADAP_CSR11_ALLf                     0xffffffff /* reg,default=0x00000000 */
#define H25_SDS_RELOAD_OP_PINf                  0x02000000 /* field,bit[25],RO,default=0x0 */
#define H25_LANE_REFCLK_ACKf                    0x01000000 /* field,bit[24],RO,default=0x0 */
#define H25_RXTX_STATUSf                        0x00800000 /* field,bit[23],RO,default=0x0 */
#define H25_LANE_POWER_STATUSf                  0x00700000 /* field,bit[22:20],RO,default=0x0 */
#define H25_LANE_WIDTH_STATUSf                  0x000e0000 /* field,bit[19:17],RO,default=0x0 */
#define H25_LANE_RATE_STATUSf                   0x0001c000 /* field,bit[16:14],RO,default=0x0 */
#define H25_LOAD_REQ_PIN_STATUSf                0x00002000 /* field,bit[13],RO,default=0x0 */
#define H25_STORE_REQ_PIN_STATUSf               0x00001000 /* field,bit[12],RO,default=0x0 */
#define H25_PWR_L12_PIN_STATUSf                 0x00000800 /* field,bit[11],RO,default=0x0 */
#define H25_RX_EIDETECT_DISABLE_PIN_STATUSf     0x00000400 /* field,bit[10],RO,default=0x0 */
#define H25_L1SS_ACTIVE_PIN_STATUSf             0x00000200 /* field,bit[9],RO,default=0x0 */
#define H25_RXL0S_ENABLE_PIN_STATUSf            0x00000100 /* field,bit[8],RO,default=0x0 */
#define H25_POWERSTATUS_PIN_STATUSf             0x000000e0 /* field,bit[7:5],RO,default=0x0 */
#define H25_DATAWIDTH_PIN_STATUSf               0x00000018 /* field,bit[4:3],RO,default=0x0 */
#define H25_DATARATE_PIN_STATUSf                0x00000007 /* field,bit[2:0],RO,default=0x0 */
#define H25_ADAP_CSR12_ALLf                     0xffffffff /* reg,default=0x00707540 */
#define H25_TX_FSf                              0x00fc0000 /* field,bit[23:18],RW,default=0x1C */
#define H25_TX_FFE_6DBf                         0x0003ffff /* field,bit[17:0],RW,default=0x07540 */
#define H25_ADAP_CSR13_ALLf                     0xffffffff /* reg,default=0x003055C0 */
#define H25_TX_LFf                              0x00fc0000 /* field,bit[23:18],RW,default=0x0C */
#define H25_TX_FFE_3P5DBf                       0x0003ffff /* field,bit[17:0],RW,default=0x055C0 */
#define H25_ADAP_CSR14_ALLf                     0xffffffff /* reg,default=0x00000700 */
#define H25_TX_FFE_0DBf                         0x0003ffff /* field,bit[17:0],RW,default=0x00700 */
#define H25_ADAP_CSR15_ALLf                     0xffffffff /* reg,default=0x00000000 */
#define H25_TX_SDPI_CURR_REQf                   0x00001f00 /* field,bit[12:8],RO,default=0x00 */
#define H25_RX_SDPI_CURR_REQf                   0x000000ff /* field,bit[7:0],RO,default=0x00 */

/* API */
#define H25_TOPAPI_CSR0_ALLf                                        0xffffffff /* TOPAPICSR0(TOP */
#define H25_TOP_HALTSINGLESTEP_APIf                                 0x80000000 /* [31],RW,default=(0.0) */
#define H25_TOP_HALTSTATECHANGE_APIf                                0x40000000 /* [30],RW,default=(NA) */
#define H25_TOP_HALTIMMEDIATELY_APIf                                0x20000000 /* [29],RW,default=(0.0) */
#define H25_TOP_HALT_ID_APIf                                        0x1fe00000 /* [28:21],RW,default=(0.0) */
#define H25_TOP_CSR1_SPARE20TO1f                                    0x001ffffe /* [20:1],RW,default=(0.0) */
#define H25_CODE_CRC_EN_APIf                                        0x00000001 /* [0],RW,default=(0.0) */
#define H25_TOPAPI_CSR1_ALLf                                        0xffffffff /* TOPAPICSR1 */
#define H25_TOP_CSR0_SPARE31TO14f                                   0xffffc000 /* [31:14],RO,default=(0.0) */
#define H25_TOP_ERR_MSG_APIf                                        0x00003c00 /* [13:10],RO,default=(0.0) */
#define H25_TOP_WARNING_MSG_APIf                                    0x000003c0 /* [9:6],RO,default=(0.0) */
#define H25_CODE_CRC_STATUS_APIf                                    0x00000020 /* [5],RO,default=(0.0) */
#define H25_TOP_FSM_DONE_APIf                                       0x00000010 /* [4],RO,default=(1.0) */
#define H25_DS_SLICE_COUNT_APIf                                     0x0000000f /* [3:0],RO,default=(2.0) */
#define H25_CSAPI_CSR0_ALLf                                         0xffffffff /* CSAPICSR0 */
#define H25_CS_HALTSINGLESTEP_APIf                                  0x80000000 /* [31],RW,default=(0.0) */
#define H25_CS_HALTSTATECHANGE_APIf                                 0x40000000 /* [30],RW,default=(0.0) */
#define H25_CS_HALTIMMEDIATELY_APIf                                 0x20000000 /* [29],RW,default=(0.0) */
#define H25_CS0_CALIB_EN_APIf                                       0x10000000 /* [28],RW,default=(0.0) */
#define H25_CS1_CALIB_EN_APIf                                       0x08000000 /* [27],RW,default=(0.0) */
#define H25_CS_TEMPERATURE_UPDATE_EN_APIf                           0x04000000 /* [26],RW,default=(0.0) */
#define H25_CS_CSR0_SPARE25TO0f                                     0x03ffffff /* [25:0],RW,default=(0.0) */
#define H25_CSAPI_CSR1_ALLf                                         0xffffffff /* CSAPICSR1 */
#define H25_CS0_MCLK_SYS_DIV_APIf                                   0xc0000000 /* [31:30],RW,default=(0.0) */
#define H25_CS0_HSCLK_DIRECTION_APIf                                0x30000000 /* [29:28],RW,default=(0.0) */
#define H25_CS0_SSC_TYPE_APIf                                       0x0f800000 /* [27:23],RW,default=(0.0) */
#define H25_CS0_REFCLK_FREQ_SEL_APIf                                0x00780000 /* [22:19],RW,default=(0.0) */
#define H25_CS0_COMMON_REFCLK_MODE_EN_APIf                          0x00040000 /* [18],RW,default=(0.0) */
#define H25_CS0_MCLK_DIV_APIf                                       0x00030000 /* [17:16],RW,default=(0.0) */
#define H25_CS_CSR1_SPARE17TO0f                                     0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_CSAPI_CSR2_ALLf                                         0xffffffff /* CSAPICSR2 */
#define H25_CS_CSR2_SPARE31TO24f                                    0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_CS0_CALIB_BOOSTOSC_BYPASS_APIf                          0x00800000 /* [23],RW,default=(0.0) */
#define H25_CS0_CALIB_BOOSTLDO_BYPASS_APIf                          0x00400000 /* [22],RW,default=(0.0) */
#define H25_CS0_CALIB_RCVLDO_BYPASS_APIf                            0x00200000 /* [21],RW,default=(0.0) */
#define H25_CS0_CALIB_PFDLDO_BYPASS_APIf                            0x00100000 /* [20],RW,default=(0.0) */
#define H25_CS0_CALIB_DCOLDO_BYPASS_APIf                            0x00080000 /* [19],RW,default=(0.0) */
#define H25_CS0_CALIB_HSCLKLDO_BYPASS_APIf                          0x00040000 /* [18],RW,default=(0.0) */
#define H25_CS0_CALIB_TSENSOR_BYPASS_APIf                           0x00020000 /* [17],RW,default=(0.0) */
#define H25_CS0_CALIB_DCO_BYPASS_APIf                               0x00010000 /* [16],RW,default=(0.0) */
#define H25_CS0_CALIB_TXTERM_BYPASS_APIf                            0x00008000 /* [15],RW,default=(0.0) */
#define H25_CS0_CALIB_RXTERM_BYPASS_APIf                            0x00004000 /* [14],RW,default=(0.0) */
#define H25_CS0_CALIB_BANDGAP_BYPASS_APIf                           0x00002000 /* [13],RW,default=(0.0) */
#define H25_CS0_CALIB_LPF_BYPASS_APIf                               0x00001000 /* [12],RW,default=(0.0) */
#define H25_CS0_CALIB_GEN3PLL_BYPASS_APIf                           0x00000800 /* [11],RW,default=(0.0) */
#define H25_CS_CSR2_SPARE10TO0f                                     0x000007ff /* [10:0],RW,default=(0.0) */
#define H25_CSAPI_CSR3_ALLf                                         0xffffffff /* CSAPICSR3 */
#define H25_CS1_MCLK_SYS_DIV_APIf                                   0xc0000000 /* [31:30],RW,default=(0.0) */
#define H25_CS1_HSCLK_DIRECTION_APIf                                0x30000000 /* [29:28],RW,default=(0.0) */
#define H25_CS1_SSC_TYPE_APIf                                       0x0f800000 /* [27:23],RW,default=(0.0) */
#define H25_CS1_REFCLK_FREQ_SEL_APIf                                0x00780000 /* [22:19],RW,default=(0.0) */
#define H25_CS1_COMMON_REFCLK_MODE_EN_APIf                          0x00040000 /* [18],RW,default=(0.0) */
#define H25_CS1_MCLK_DIV_APIf                                       0x00030000 /* [17:16],RW,default=(0.0) */
#define H25_CS_CSR3_SPARE17TO0f                                     0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_CSAPI_CSR4_ALLf                                         0xffffffff /* CSAPICSR4 */
#define H25_CS_CSR4_SPARE31TO24f                                    0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_CS1_CALIB_BOOSTOSC_BYPASS_APIf                          0x00800000 /* [23],RW,default=(0.0) */
#define H25_CS1_CALIB_BOOSTLDO_BYPASS_APIf                          0x00400000 /* [22],RW,default=(0.0) */
#define H25_CS1_CALIB_RCVLDO_BYPASS_APIf                            0x00200000 /* [21],RW,default=(0.0) */
#define H25_CS1_CALIB_PFDLDO_BYPASS_APIf                            0x00100000 /* [20],RW,default=(0.0) */
#define H25_CS1_CALIB_DCOLDO_BYPASS_APIf                            0x00080000 /* [19],RW,default=(0.0) */
#define H25_CS1_CALIB_HSCLKLDO_BYPASS_APIf                          0x00040000 /* [18],RW,default=(0.0) */
#define H25_CS1_CALIB_TSENSOR_BYPASS_APIf                           0x00020000 /* [17],RW,default=(0.0) */
#define H25_CS1_CALIB_DCO_BYPASS_APIf                               0x00010000 /* [16],RW,default=(0.0) */
#define H25_CS_CSR4_SPARE15TO13f                                    0x0000e000 /* [15:13],RW,default=(0.0) */
#define H25_CS1_CALIB_LPF_BYPASS_APIf                               0x00001000 /* [12],RW,default=(0.0) */
#define H25_CS1_CALIB_GEN3PLL_BYPASS_APIf                           0x00000800 /* [11],RW,default=(0.0) */
#define H25_CS_CSR4_SPARE10TO0f                                     0x000007ff /* [10:0],RW,default=(0.0) */
#define H25_CSAPI_CSR5_ALLf                                         0xffffffff /* CSAPICSR5 */
#define H25_CS_TOP_FSM_APIf                                         0xf0000000 /* [31:28],RW,default=(0.0) */
#define H25_CS_SUB0_FSM_APIf                                        0x0f000000 /* [27:24],RW,default=(0.0) */
#define H25_CS_SUB1_FSM_APIf                                        0x00f00000 /* [23:20],RW,default=(0.0) */
#define H25_CS_TOP_PLL0_FSM_APIf                                    0x000e0000 /* [19:17],RW,default=(0.0) */
#define H25_CS_TOP_PLL1_FSM_APIf                                    0x0001c000 /* [16:14],RW,default=(0.0) */
#define H25_CS_SUB0_PLL0_FSM_APIf                                   0x00003c00 /* [13:10],RW,default=(0.0) */
#define H25_CS_SUB0_PLL1_FSM_APIf                                   0x000003c0 /* [9:6],RW,default=(0.0) */
#define H25_CS_CSR5_SPARE5TO1f                                      0x0000003e /* [5:1],RW,default=(0.0) */
#define H25_CS_DONE_STATUS_APIf                                     0x00000001 /* [0],RW,default=(0.0) */
#define H25_CSAPI_CSR6_ALLf                                         0xffffffff /* CSAPICSR6 */
#define H25_CS_CSR6_SPARE31TO24f                                    0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_CS_WARNING_MSG_APIf                                     0x00ff0000 /* [23:16],RO,default=(0.0) */
#define H25_CS_ERR_MSG_APIf                                         0x0000ff00 /* [15:8],RO,default=(0.0) */
#define H25_CS_DEAD_LOOP_COUNTER_APIf                               0x000000ff /* [7:0],RO,default=(0.0) */
#define H25_DSAPI_CSR0_ALLf                                         0xffffffff /* DSAPICSR0 */
#define H25_DS_HALTSINGLESTEP_APIf                                  0x80000000 /* [31],RW,default=(0.0) */
#define H25_DS_HALTSTATECHANGE_APIf                                 0x40000000 /* [30],RW,default=(0.0) */
#define H25_DS_HALTIMMEDIATELY_APIf                                 0x20000000 /* [29],RW,default=(0.0) */
#define H25_DS_SOFT_RESET_EN_APIf                                   0x10000000 /* [28],RW,default=(0.0) */
#define H25_DS_DFX_EN_APIf                                          0x08000000 /* [27],RW,default=(0.0) */
#define H25_DS_INIT_ADAPT_EN_APIf                                   0x04000000 /* [26],RW,default=(0.0) */
#define H25_DS_CONT_ADAPT_EN_APIf                                   0x02000000 /* [25],RW,default=(0.0) */
#define H25_DS_TX_TRAINING_EN_APIf                                  0x01000000 /* [24],RW,default=(0.0) */
#define H25_DS_DYN_DETECT_EN_APIf                                   0x00800000 /* [23],RW,default=(0.0) */
#define H25_DS_CALIB_EN_APIf                                        0x00400000 /* [22],RW,default=(0.0) */
#define H25_DS_DPM_EN_APIf                                          0x00200000 /* [21],RW,default=(0.0) */
#define H25_DS_CSR0_SPARE20TO0_APIf                                 0x001fffff /* [20:0],RW,default=(0.0) */
#define H25_DSAPI_CSR1_ALLf                                         0xffffffff /* DSAPICSR1 */
#define H25_DS_POWER_MODE_APIf                                      0xe0000000 /* [31:29],RW,default=(0.0) */
#define H25_DS_PIN_CTRL_ENB_APIf                                    0x10000000 /* [28],RW,default=(0.0) */
#define H25_DS_PCIE_LINK_MAPPING_APIf                               0x08000000 /* [27],RW,default=(0.0) */
#define H25_DS_FSM_SIGNAL_APIf                                      0x07800000 /* [26:23],RW,default=(0.0) */
#define H25_DS_RX_CDR_RELOCK_EN_APIf                                0x00400000 /* [22],RW,default=(0.0) */
#define H25_DS_CSR1_SPARE21TO0_APIf                                 0x003fffff /* [21:0],RW,default=(0.0) */
#define H25_DSAPI_CSR2_ALLf                                         0xffffffff /* DSAPICSR2 */
#define H25_DS_CSR2_SPARE31TO29_APIf                                0xe0000000 /* [31:29],RW,default=(0.0) */
#define H25_DSCALIB_TXLVCC_LDO_BYPASS_APIf                          0x10000000 /* [28],RW,default=(0.0) */
#define H25_DSCALIB_RXLVCC_LDO_BYPASS_APIf                          0x08000000 /* [27],RW,default=(0.0) */
#define H25_DSCALIB_DSBOOST_LDO_BYPASS_APIf                         0x04000000 /* [26],RW,default=(0.0) */
#define H25_DSCALIB_TXCLOCK_LDO_BYPASS_APIf                         0x02000000 /* [25],RW,default=(0.0) */
#define H25_DSCALIB_TXDRIVE_LDO_BYPASS_APIf                         0x01000000 /* [24],RW,default=(0.0) */
#define H25_DSCALIB_RXCLOCK_LDO_BYPASS_APIf                         0x00800000 /* [23],RW,default=(0.0) */
#define H25_DSCALIB_RXCTLE_INPUT_CM_BYPASS_APIf                     0x00400000 /* [22],RW,default=(0.0) */
#define H25_DSCALIB_RXCTLE_CONST_GM_BYPASS_APIf                     0x00200000 /* [21],RW,default=(0.0) */
#define H25_DSCALIB_RXCTLE1_CM_BYPASS_APIf                          0x00100000 /* [20],RW,default=(0.0) */
#define H25_DSCALIB_RXCTLE1_OFFSET_BYPASS_APIf                      0x00080000 /* [19],RW,default=(0.0) */
#define H25_DSCALIB_RXCTLE2_CM_BYPASS_APIf                          0x00040000 /* [18],RW,default=(0.0) */
#define H25_DSCALIB_RXCTLE2_OFFSET_BYPASS_APIf                      0x00020000 /* [17],RW,default=(0.0) */
#define H25_DSCALIB_RXAGC1_CM_BYPASS_APIf                           0x00010000 /* [16],RW,default=(0.0) */
#define H25_DSCALIB_RXAGC1_OFFSET_BYPASS_APIf                       0x00008000 /* [15],RW,default=(0.0) */
#define H25_DSCALIB_RXSUMMER_RLOAD_CM_BYPASS_APIf                   0x00004000 /* [14],RW,default=(0.0) */
#define H25_DSCALIB_RXSUMMER_TAP_CM_BYPASS_APIf                     0x00002000 /* [13],RW,default=(0.0) */
#define H25_DSCALIB_RXISUMMER_OFFSET_BYPASS_APIf                    0x00001000 /* [12],RW,default=(0.0) */
#define H25_DSCALIB_RXQSUMMER_OFFSET_BYPASS_APIf                    0x00000800 /* [11],RW,default=(0.0) */
#define H25_DSCALIB_RXCEN_LAT_CM_BYPASS_APIf                        0x00000400 /* [10],RW,default=(0.0) */
#define H25_DSCALIB_RXMON_LAT_CM_BYPASS_APIf                        0x00000200 /* [9],RW,default=(0.0) */
#define H25_DSCALIB_RXLATCH_CM_BYPASS_APIf                          0x00000100 /* [8],RW,default=(0.0) */
#define H25_DSCALIB_RXLATCH_OFFSET_BYPASS_APIf                      0x00000080 /* [7],RW,default=(0.0) */
#define H25_DSCALIB_RXIQ_OFFSET_BYPASS_APIf                         0x00000040 /* [6],RW,default=(0.0) */
#define H25_DSCALIB_TXDCD_BYPASS_APIf                               0x00000020 /* [5],RW,default=(0.0) */
#define H25_DSCALIB_LSDETECTOR_VREFGEN_BYPASS_APIf                  0x00000010 /* [4],RW,default=(0.0) */
#define H25_DSCALIB_HSDETECTOR_OFFSET_BYPASS_APIf                   0x00000008 /* [3],RW,default=(0.0) */
#define H25_DSCALIB_HSDETECTOR_GAIN_BYPASS_APIf                     0x00000004 /* [2],RW,default=(0.0) */
#define H25_DSCALIB_HSDETECTOR_LAT_OFFSET_BYPASS_APIf               0x00000002 /* [1],RW,default=(0.0) */
#define H25_DS_CSR2_SPARE0TO0_APIf                                  0x00000001 /* [0],RW,default=(0.0) */
#define H25_DSAPI_CSR3_ALLf                                         0xffffffff /* DSAPICSR3 */
#define H25_DS_CSR3_SPARE31TO12_APIf                                0xffffe000 /* [31:13],RW,default=(0.0) */
#define H25_DS_INIT_ADAPT_MODE_APIf                                 0x00001c00 /* [12:10],RW,default=(0.0) */
#define H25_DS_SIMU_INTERRUPT_TYPE_APIf                             0x000003c0 /* [9:6],RW,default=(0.0) */
#define H25_DS_ADAPT_START_METHOD_APIf                              0x00000030 /* [5:4],RW,default=(0.0) */
#define H25_DS_RXMARGIN_WIN_APIf                                    0x0000000f /* [3:0],RW,default=(0.0) */
#define H25_DS_CSR3_SPARE31TO25_APIf                                0xfe000000 /* [31:25],RW,default=(0.0) */
#define H25_DS_RX_BW_CFG_G1_APIf                                    0x01000000 /* [24],RW,default=(0.0) */
#define H25_DS_RX_ZERO_G1_APIf                                      0x00e00000 /* [23:21],RW,default=(0.0) */
#define H25_DS_RX_BOOST_G1_APIf                                     0x001c0000 /* [20:18],RW,default=(0.0) */
#define H25_DS_TX_DEEMPH_G1_APIf                                    0x0003ffff /* [17:0],RW,default=(0.0) */
#define H25_DSAPI_CSR4_ALLf                                         0xffffffff /* DSAPICSR4 */
#define H25_DS_ADAPT_LOS_THR_EN_APIf                                0x80000000 /* [31],RW,default=(0.0) */
#define H25_DS_ADAPT_HFLOS_PROT_EN_APIf                             0x40000000 /* [30],RW,default=(0.0) */
#define H25_DS_ADAPT_DLOS_PROT_EN_APIf                              0x20000000 /* [29],RW,default=(0.0) */
#define H25_DS_ADAPT_EYELOS_PROT_EN_APIf                            0x10000000 /* [28],RW,default=(0.0) */
#define H25_DS_ADAPT_PPLOS_PROT_EN_APIf                             0x08000000 /* [27],RW,default=(0.0) */
#define H25_DS_ADAPT_LFLOS_PROT_EN_APIf                             0x04000000 /* [26],RW,default=(0.0) */
#define H25_DS_ADAPT_PCS_SYMBOL_PROT_EN_APIf                        0x02000000 /* [25],RW,default=(0.0) */
#define H25_DS_ADAPT_PCS_EIOS_PROT_EN_APIf                          0x01000000 /* [24],RW,default=(0.0) */
#define H25_DS_ADAPT_CM_LATOFST_APIf                                0x00f00000 /* [23:20],RW,default=(0.0) */
#define H25_DS_ADAPT_CM_SKEW_APIf                                   0x000e0000 /* [19:17],RW,default=(0.0) */
#define H25_DS_ADAPT_CE_SKEW_APIf                                   0x0001c000 /* [16:14],RW,default=(0.0) */
#define H25_DS_ADAPT_DLEV_LMS_CONV_VTH_APIf                         0x00003c00 /* [13:10],RW,default=(0.0) */
#define H25_DS_ADAPT_DLEV_TARGET_APIf                               0x00000380 /* [9:7],RW,default=(0.0) */
#define H25_DS_ADAPT_TAP_LMS_CONV_VTH_APIf                          0x00000078 /* [6:3],RW,default=(0.0) */
#define H25_DS_ADAPT_FORCE_STOP_APIf                                0x00000004 /* [2:2],RW,default=(0.0) */
#define H25_DS_CSR4_SPARE1TO0_APIf                                  0x00000003 /* [1:0],RW,default=(0.0) */
#define H25_DS_CSR4_SPARE31TO25_APIf                                0xfe000000 /* [31:25],RW,default=(0.0) */
#define H25_DS_RX_BW_CFG_G2_APIf                                    0x01000000 /* [24],RW,default=(0.0) */
#define H25_DS_RX_ZERO_G2_APIf                                      0x00e00000 /* [23:21],RW,default=(0.0) */
#define H25_DS_RX_BOOST_G2_APIf                                     0x001c0000 /* [20:18],RW,default=(0.0) */
#define H25_DS_TX_DEEMPH_G2_APIf                                    0x0003ffff /* [17:0],RW,default=(0.0) */
#define H25_DSAPI_CSR5_ALLf                                         0xffffffff /* DSAPICSR5 */
#define H25_DS_INIT_ALGORITHM_SEL_APIf                              0x80000000 /* [31],RW,default=(0.0) */
#define H25_DS_INIT_EYE_SCAN_TYPE_APIf                              0x40000000 /* [30],RW,default=(0.0) */
#define H25_DS_CSR5_SPARE29TO29_APIf                                0x20000000 /* [29],RW,default=(0.0) */
#define H25_DS_INIT_EYE_WINDOW_APIf                                 0x1e000000 /* [28:25],RW,default=(0.0) */
#define H25_DS_INIT_EYE_AVG_NUM_APIf                                0x01c00000 /* [24:22],RW,default=(0.0) */
#define H25_DS_INIT_LMS_WINDOW_APIf                                 0x00380000 /* [21:19],RW,default=(0.0) */
#define H25_DS_INIT_CTLEOFST_BYPASS_APIf                            0x00040000 /* [18],RW,default=(0.0) */
#define H25_DS_INIT_MIDBAND_BYPASS_APIf                             0x00020000 /* [17],RW,default=(0.0) */
#define H25_DS_INIT_SQUELCH_BYPASS_APIf                             0x00010000 /* [16],RW,default=(0.0) */
#define H25_DS_INIT_ADAPT_ZERO_BYPASS_APIf                          0x00008000 /* [15],RW,default=(0.0) */
#define H25_DS_INIT_DFE_TAP5_BYPASS_APIf                            0x00004000 /* [14],RW,default=(0.0) */
#define H25_DS_INIT_DFE_TAP4_BYPASS_APIf                            0x00002000 /* [13],RW,default=(0.0) */
#define H25_DS_INIT_DFE_TAP3_BYPASS_APIf                            0x00001000 /* [12],RW,default=(0.0) */
#define H25_DS_INIT_DFE_TAP2_BYPASS_APIf                            0x00000800 /* [11],RW,default=(0.0) */
#define H25_DS_INIT_DFE_TAP1_BYPASS_APIf                            0x00000400 /* [10],RW,default=(0.0) */
#define H25_DS_INIT_CENTERING_COARSETUNE_BYPASS_APIf                0x00000200 /* [9],RW,default=(0.0) */
#define H25_DS_INIT_ADAPT_MON_LATCH_BYPASS_APIf                     0x00000100 /* [8],RW,default=(0.0) */
#define H25_DS_INIT_ADAPT_CEN_LATCH_BYPASS_APIf                     0x00000080 /* [7],RW,default=(0.0) */
#define H25_DS_INIT_SAS_6G_ADAPT_BYPASS_APIf                        0x00000040 /* [6],RW,default=(0.0) */
#define H25_DS_INIT_CENTERING_RATIO_APIf                            0x0000003c /* [5:2],RW,default=(0.0) */
#define H25_DS_INIT_CENTERING_FINETUNE_BYPASS_APIf                  0x00000002 /* [1],RW,default=(0.0) */
#define H25_DS_INIT_WINDOW_EN_APIf                                  0x00000001 /* [0],RW,default=(0.0) */
#define H25_DS_CSR5_SPARE31TO25_APIf                                0xfe000000 /* [31:25],RW,default=(0.0) */
#define H25_DS_RX_BW_CFG_G3_APIf                                    0x01000000 /* [24],RW,default=(0.0) */
#define H25_DS_RX_ZERO_G3_APIf                                      0x00e00000 /* [23:21],RW,default=(0.0) */
#define H25_DS_RX_BOOST_G3_APIf                                     0x001c0000 /* [20:18],RW,default=(0.0) */
#define H25_DS_TX_DEEMPH_G3_APIf                                    0x0003ffff /* [17:0],RW,default=(0.0) */
#define H25_DSAPI_CSR6_ALLf                                         0xffffffff /* DSAPICSR6 */
#define H25_DS_INIT_GAIN_BYPASS_APIf                                0x80000000 /* [31],RW,default=(0.0) */
#define H25_DS_INIT_COARSE_TBL_SEL_APIf                             0x40000000 /* [30],RW,default=(0.0) */
#define H25_DS_INIT_FINE_TBL_SEL_APIf                               0x30000000 /* [29:28],RW,default=(0.0) */
#define H25_DS_INIT_BOOST_ALGORITHM_SEL_APIf                        0x08000000 /* [27],RW,default=(0.0) */
#define H25_DS_INIT_CHANNEL_NUM_SEL_APIf                            0x04000000 /* [26],RW,default=(0.0) */
#define H25_DS_INIT_SQH_ADJ_BY_TEMP_APIf                            0x02000000 /* [25],RW,default=(0.0) */
#define H25_DS_CONT_ADAPT_TRIGGER_BOOST_TH1_APIf                    0x01fc0000 /* [24:18],RW,default=(0.0) */
#define H25_DS_CONT_ADAPT_TRIGGER_BOOST_TH2_APIf                    0x0003f800 /* [17:11],RW,default=(0.0) */
#define H25_DS_CONT_ADAPT_TRIGGER_BOOST_TH3_APIf                    0x000007c0 /* [10:6],RW,default=(0.0) */
#define H25_DS_CONT_ADAPT_TRIGGER_BOOST_TH4_APIf                    0x0000003e /* [5:1],RW,default=(0.0) */
#define H25_DS_INIT_EXCEPTION_RESTART_EN_APIf                       0x00000001 /* [0],RW,default=(0.0) */
#define H25_DS_CSR6_SPARE31TO25_APIf                                0xfe000000 /* [31:25],RW,default=(0.0) */
#define H25_DS_RX_BW_CFG_G4_APIf                                    0x01000000 /* [24],RW,default=(0.0) */
#define H25_DS_RX_ZERO_G4_APIf                                      0x00e00000 /* [23:21],RW,default=(0.0) */
#define H25_DS_RX_BOOST_G4_APIf                                     0x001c0000 /* [20:18],RW,default=(0.0) */
#define H25_DS_TX_DEEMPH_G4_APIf                                    0x0003ffff /* [17:0],RW,default=(0.0) */
#define H25_DSAPI_CSR7_ALLf                                         0xffffffff /* DSAPICSR7 */
#define H25_DS_CONT_RESTART_INIT_ADAPT_EN_APIf                      0x80000000 /* [31],RW,default=(0.0) */
#define H25_DS_CONT_ALGORITHM_SEL_APIf                              0x40000000 /* [30],RW,default=(0.0) */
#define H25_DS_CONT_EYE_WINDOW_APIf                                 0x3c000000 /* [29:26],RW,default=(0.0) */
#define H25_DS_CONT_EYE_AVG_NUM_APIf                                0x03800000 /* [25:23],RW,default=(0.0) */
#define H25_DS_CONT_LMS_WINDOW_APIf                                 0x00780000 /* [22:19],RW,default=(0.0) */
#define H25_DS_CONT_EXIT_LOWPWR_EQ_EN_APIf                          0x00040000 /* [18],RW,default=(0.0) */
#define H25_DS_CONT_LOS_PROT_CDR_BYPASS_APIf                        0x00020000 /* [17],RW,default=(0.0) */
#define H25_DS_CONT_GAIN_EN_APIf                                    0x00010000 /* [16],RW,default=(0.0) */
#define H25_DS_CONT_SQH_ADJ_BY_TEMP_APIf                            0x00008000 /* [15],RW,default=(0.0) */
#define H25_DS_CONT_SQH_ADJ_BY_TAP_APIf                             0x00004000 /* [14],RW,default=(0.0) */
#define H25_DS_CONT_CTLEVCM_BYPASS_APIf                             0x00002000 /* [13],RW,default=(0.0) */
#define H25_DS_CONT_TAP4_BYPASS_APIf                                0x00001000 /* [12],RW,default=(0.0) */
#define H25_DS_CONT_TAP3_BYPASS_APIf                                0x00000800 /* [11],RW,default=(0.0) */
#define H25_DS_CONT_TAP2_BYPASS_APIf                                0x00000400 /* [10],RW,default=(0.0) */
#define H25_DS_CONT_TAP1_BYPASS_APIf                                0x00000200 /* [9],RW,default=(0.0) */
#define H25_DS_CONT_CENTERING_BYPASS_APIf                           0x00000100 /* [8],RW,default=(0.0) */
#define H25_DS_CONT_CTLEOFST_BYPASS_APIf                            0x00000080 /* [7],RW,default=(0.0) */
#define H25_DS_CONT_TEMP_DIF_SEL_APIf                               0x00000060 /* [6:5],RW,default=(0.0) */
#define H25_DS_CONT_BST_ADJ_BY_TAP_APIf                             0x00000010 /* [4],RW,default=(0.0) */
#define H25_DS_CONT_BST_ADJ_BY_TEMP_APIf                            0x00000008 /* [3],RW,default=(0.0) */
#define H25_DS_CONT_RUN_INTERVAL_APIf                               0x00000007 /* [2:0],RW,default=(0.0) */
#define H25_DS_CSR7_SPARE31TO25_APIf                                0xfe000000 /* [31:25],RW,default=(0.0) */
#define H25_DS_RX_BW_CFG_G5_APIf                                    0x01000000 /* [24],RW,default=(0.0) */
#define H25_DS_RX_ZERO_G5_APIf                                      0x00e00000 /* [23:21],RW,default=(0.0) */
#define H25_DS_RX_BOOST_G5_APIf                                     0x001c0000 /* [20:18],RW,default=(0.0) */
#define H25_DS_TX_DEEMPH_G5_APIf                                    0x0003ffff /* [17:0],RW,default=(0.0) */
#define H25_DSAPI_CSR8_ALLf                                         0xffffffff /* DSAPICSR8 */
#define H25_DS_LT_FOM_ALGORITHM_SEL_APIf                            0x80000000 /* [31],RW,default=(0.0) */
#define H25_DS_LT_CTLEOFST_EN_APIf                                  0x40000000 /* [30],RW,default=(0.0) */
#define H25_DS_LT_GAIN_BYPASS_APIf                                  0x20000000 /* [29],RW,default=(0.0) */
#define H25_DS_LT_CENTERING_EN_APIf                                 0x10000000 /* [28],RW,default=(0.0) */
#define H25_DS_LT_FOM_TYPE_APIf                                     0x0c000000 /* [27:26],RW,default=(0.0) */
#define H25_DS_LT_DIR_ALGORITHM_SEL_APIf                            0x02000000 /* [25],RW,default=(0.0) */
#define H25_DS_LT_DIR_PRE1_PRESET_APIf                              0x01e00000 /* [24:21],RW,default=(0.0) */
#define H25_DS_LT_DIR_POST1_PRESET_APIf                             0x001e0000 /* [20:17],RW,default=(0.0) */
#define H25_DS_LT_DIR_PRE1_TH1_APIf                                 0x0001c000 /* [16:14],RW,default=(0.0) */
#define H25_DS_LT_DIR_PRE1_TH2_APIf                                 0x00003800 /* [13:11],RW,default=(0.0) */
#define H25_DS_LT_CHANNEL_NUM_SEL_APIf                              0x00000400 /* [10:10],RW,default=(0.0) */
#define H25_DS_LT_DFE_TAP1_BYPASS_APIf                              0x00000200 /* [9:9],RW,default=(0.0) */
#define H25_DS_CSR8_SPARE8TO0f                                      0x000001ff /* [8:0],RW,default=(0.0) */
#define H25_DSAPI_CSR9_ALLf                                         0xffffffff /* DSAPICSR9 */
#define H25_DS_LT_DIR_PRE2_TH1_APIf                                 0xe0000000 /* [31:29],RW,default=(0.0) */
#define H25_DS_LT_DIR_PRE2_TH2_APIf                                 0x1c000000 /* [28:26],RW,default=(0.0) */
#define H25_DS_LT_DIR_POST1_TH1_APIf                                0x03800000 /* [25:23],RW,default=(0.0) */
#define H25_DS_LT_DIR_POST1_TH2_APIf                                0x00700000 /* [22:20],RW,default=(0.0) */
#define H25_DS_LT_DIR_POST2_TH1_APIf                                0x000e0000 /* [19:17],RW,default=(0.0) */
#define H25_DS_LT_DIR_POST2_TH2_APIf                                0x0001c000 /* [16:14],RW,default=(0.0) */
#define H25_DS_DFX_MODE_APIf                                        0x00003c00 /* [13:10],RW,default=(0.0) */
#define H25_DS_CSR9_SPARE9TO0f                                      0x000003ff /* [9:0],RW,default=(0.0) */
#define H25_DSAPI_CSR10_ALLf                                        0xffffffff /* DSAPICSR10 */
#define H25_DS_TOP_FSM_APIf                                         0xf0000000 /* [31:28],RO,default=(0.0) */
#define H25_DS_SUB0_FSM_APIf                                        0x0ff00000 /* [27:20],RO,default=(0.0) */
#define H25_DS_SUB1_FSM_APIf                                        0x000f0000 /* [19:16],RO,default=(0.0) */
#define H25_DS_SUB2_FSM_APIf                                        0x0000f000 /* [15:12],RO,default=(0.0) */
#define H25_DS_SUB3_FSM_APIf                                        0x00000f00 /* [11:8],RO,default=(0.0) */
#define H25_DS_CSR10_SPARE7TO0f                                     0x000000ff /* [7:0],RO,default=(0.0) */
#define H25_DSAPI_CSR11_ALLf                                        0xffffffff /* DSAPICSR11 */
#define H25_DS_DONE_STATUS_APIf                                     0x80000000 /* [31],RO,default=(0.0) */
#define H25_DS_SOFT_RESET_STATUS_APIf                               0x40000000 /* [30],RO,default=(0.0) */
#define H25_DS_INIT_ADAPT_SUCCESS_STATUS_APIf                       0x20000000 /* [29],RO,default=(0.0) */
#define H25_DS_DFX_SUCCESS_STATUS_APIf                              0x10000000 /* [28],RO,default=(0.0) */
#define H25_DS_COARSETUNE_DONE_STATUS_APIf                          0x08000000 /* [27],RO,default=(0.0) */
#define H25_DS_FINETUNE_DONE_STATUS_APIf                            0x04000000 /* [26],RO,default=(0.0) */
#define H25_DS_LOS_DET_STATUS_APIf                                  0x02000000 /* [25],RO,default=(0.0) */
#define H25_DS_HFLOS_STATUS_APIf                                    0x01000000 /* [24],RO,default=(0.0) */
#define H25_DS_DLOS_STATUS_APIf                                     0x00800000 /* [23],RO,default=(0.0) */
#define H25_DS_EYELOS_STATUS_APIf                                   0x00400000 /* [22],RO,default=(0.0) */
#define H25_DS_PPLOS_STATUS_APIf                                    0x00200000 /* [21],RO,default=(0.0) */
#define H25_DS_LFLOS_STATUS_APIf                                    0x00100000 /* [20],RO,default=(0.0) */
#define H25_DS_PCS_SYMBOL_LOS_STATUS_APIf                           0x00080000 /* [19],RO,default=(0.0) */
#define H25_DS_PCS_EIOS_LOS_STATUS_APIf                             0x00040000 /* [18],RO,default=(0.0) */
#define H25_DS_COARSETUNE_PIN_EXCEPTION_APIf                        0x00020000 /* [17],RO,default=(0.0) */
#define H25_DS_FINETUNE_PIN_EXCEPTION_APIf                          0x00010000 /* [16],RO,default=(0.0) */
#define H25_DS_TX_TRAINING_SUCCESS_STATUS_APIf                      0x00008000 /* [15],RO,default=(0.0) */
#define H25_DS_CALIB_SUCCESS_STATUS_APIf                            0x00004000 /* [14],RO,default=(0.0) */
#define H25_DS_CONT_TEMP_RESTART_FINETUNE_DONE_STATUS_APIf          0x00002000 /* [13],RO,default=(0.0) */
#define H25_DS_CSR11_SPARE12TO0f                                    0x00001fff /* [12:0],RO,default=(0.0) */
#define H25_DSAPI_CSR12_ALLf                                        0xffffffff /* DSAPICSR12 */
#define H25_DS_CSR12_SPARE31TO24f                                   0xff000000 /* [31:24],RO,default=(0.0) */
#define H25_DS_DLEV_REG_VAL_APIf                                    0x00ff0000 /* [23:16],RO,default=(0.0) */
#define H25_DS_TAP1_REG_VAL_APIf                                    0x0000ff80 /* [15:7],RO,default=(0.0) */
#define H25_DS_TAP2_REG_VAL_APIf                                    0x0000007f /* [6:0],RO,default=(0.0) */
#define H25_DSAPI_CSR13_ALLf                                        0xffffffff /* DSAPICSR13 */
#define H25_DS_ERR_MSG_APIf                                         0xff000000 /* [31:24],RO,default=(0.0) */
#define H25_DS_WARNING_MSG_APIf                                     0x00ff0000 /* [23:16],RO,default=(0.0) */
#define H25_DS_WARNING_MSG_TOP_FSM_APIf                             0x0000f800 /* [15:11],RO,default=(0.0) */
#define H25_DS_CSR13_SPARE10TO0f                                    0x000007ff /* [10:0],RO,default=(0.0) */
#define H25_ABISTAPI_CSR0_ALLf                                      0xffffffff /* ABISTAPICSR0 */
#define H25_EN_TESTITEM_ABIST_APIf                                  0xffff0000 /* [31:16],RW,default=(0.0) */
#define H25_ABIST_MAX_DATARATE_APIf                                 0x0000f000 /* [15:12],RW,default=(0.0) */
#define H25_ABIST_CSR0_SPARE11TO0f                                  0x00000fff /* [11:0],RW,default=(0.0) */
#define H25_ABISTAPI_CSR1_ALLf                                      0xffffffff /* ABISTAPICSR1 */
#define H25_IS_TESTCHIP_ABIST_APIf                                  0x80000000 /* [31],RW,default=(0.0) */
#define H25_ABIST_LPBK_MODE_APIf                                    0x70000000 /* [30:28],RW,default=(0.0) */
#define H25_ABIST_TEST_MODE_APIf                                    0x08000000 /* [27],RW,default=(0.0) */
#define H25_ABIST_HVCC_MODE_APIf                                    0x07ff0000 /* [26:16],RW,default=(0.0) */
#define H25_DSTX_BYPASS_ABIST_APIf                                  0x0000ff00 /* [15:8],RW,default=(0.0) */
#define H25_DSRX_BYPASS_ABIST_APIf                                  0x000000ff /* [7:0],RW,default=(0.0) */
#define H25_ABISTAPI_CSR2_ALLf                                      0xffffffff /* ABISTAPICSR2 */
#define H25_ABIST_CSR2_SPARE31TO16f                                 0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_ABIST_CS_TEST_RESULT_APIf                               0x00ff0000 /* [23:16],RO,default=(0.0) */
#define H25_ABIST_RESULT_LEN_APIf                                   0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_ABISTAPI_CSR3_ALLf                                      0xffffffff /* ABISTAPICSR3 */
#define H25_SS_IS_EXIST_ABIST_APIf                                  0x80000000 /* [31],RW,default=(0.0) */
#define H25_ABIST_SUM_TEST_RESULT_APIf                              0x60000000 /* [30:29],RW,default=(0.0) */
#define H25_ABIST_CSR3_SPARE28TO24f                                 0x1f000000 /* [28:24],RO,default=(0.0) */
#define H25_ABIST_DS_TEST_RESULT_APIf                               0x00ff0000 /* [23:16],RW,default=(0.0) */
#define H25_ABIST_HVCC_VOLT_STAT_APIf                               0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_ABISTAPI_CSR4_ALLf                                      0xffffffff /* ABISTAPICSR4 */
#define H25_ABIST_DS_LANE_MAP_APIf                                  0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_ABISTAPI_CSR5_ALLf                                      0xffffffff /* ABISTAPICSR5 */
#define H25_ABIST_CSR5_SPARE31TO0f                                  0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_ABISTAPI_CSR6_ALLf                                      0xffffffff /* ABISTAPICSR6 */
#define H25_ABIST_CSR6_SPARE31TO0f                                  0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_ROMAPI_CSR0_ALLf                                        0xffffffff /* ROMAPICSR0(Rom */
#define H25_ROM_CS0_REFCLK_FREQ_SEL_APIf                            0xf0000000 /* [31:28],RW,default=(0.0) */
#define H25_ROM_MPHY_RATE_SEL_APIf                                  0x08000000 /* [27],RW,default=(0.0) */
#define H25_ROM_TOP_INIT_STATUS_APIf                                0x07800000 /* [26:23],RO,default=(0.0) */
#define H25_ROM_CSR0_SPARE26TO0f                                    0x07ffffff /* [26:0],RW,default=(0.0) */
#define H25_ROMAPI_CSR1_ALLf                                        0xffffffff /* ROMAPICSR1(Rom */
#define H25_ROM_CSR1_SPARE31TO0f                                    0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_ROMAPI_CSR2_ALLf                                        0xffffffff /* ROMAPICSR2(Rom */
#define H25_ROM_CSR2_SPARE31TO0f                                    0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_ROMAPI_CSR3_ALLf                                        0xffffffff /* ROMAPICSR3(Rom */
#define H25_ROM_CSR3_SPARE31TO0f                                    0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_ROMAPI_CSR4_ALLf                                        0xffffffff /* ROMAPICSR4(Rom */
#define H25_ROM_CSR4_SPARE31TO0f                                    0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_ROMAPI_CSR5_ALLf                                        0xffffffff /* ROMAPICSR5(Rom */
#define H25_ROM_CSR5_SPARE31TO0f                                    0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_ROMAPI_CSR6_ALLf                                        0xffffffff /* ROMAPICSR6(Rom */
#define H25_ROM_CSR6_SPARE31TO0f                                    0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_ROMAPI_CSR7_ALLf                                        0xffffffff /* ROMAPICSR7(Rom */
#define H25_ROM_CSR7_SPARE31TO0f                                    0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_MACROAPI_CSR0_ALLf                                      0xffffffff /* MACROAPICSR0(Macro */
#define H25_MACRO_TYPE_CONFIG_APIf                                  0xc0000000 /* [31:30],RW,default=(0.0) */
#define H25_MACRO_WITHOUT_EXTRESISTOR_APIf                          0x20000000 /* [29],RW,default=(0.0) */
#define H25_MACRO_PROT1_INIT_DATARATE_APIf                          0x1e000000 /* [28:25],RW,default=(0.0) */
#define H25_MACRO_PROT1_INIT_PWRMODE_APIf                           0x01000000 /* [24],RW,default=(0.0) */
#define H25_MACRO_PROT1_INIT_DATAWIDTH_APIf                         0x00e00000 /* [23:21],RW,default=(0.0) */
#define H25_MACRO_PROT2_INIT_DATARATE_APIf                          0x001e0000 /* [20:17],RW,default=(0.0) */
#define H25_MACRO_PROT2_INIT_PWRMODE_APIf                           0x00010000 /* [16],RW,default=(0.0) */
#define H25_MACRO_PROT2_INIT_DATAWIDTH_APIf                         0x0000e000 /* [15:13],RW,default=(0.0) */
#define H25_MACRO_INIT_LANE_DISABLE_APIf                            0x00001fe0 /* [12:5],RW,default=(0.0) */
#define H25_MACRO_INIT_TESTCHIP_EN_APIf                             0x00000010 /* [4],RW,default=(0.0) */
#define H25_MPHY_ENTERH8_TX_TERM_WAIT_TIME_APIf                     0x0000000e /* [3:1],RW,default=(0.0) */
#define H25_MACRO_MCK_CRG_MODE_APIf                                 0x00000001 /* [0],RW,default=(0.0) */
#define H25_MACROAPI_CSR1_ALLf                                      0xffffffff /* MACROAPICSR1(Macro */
#define H25_PCIE_DS_LINK_MODE_APIf                                  0x80000000 /* [31],RW,default=(0.0) */
#define H25_MPHY_LOW_POWER_WAIT_TIME_APIf                           0x78000000 /* [30:27],RW,default=(0.0) */
#define H25_MPHY_RXWCLK_OFF_WAIT_TIME_APIf                          0x07000000 /* [26:24],RW,default=(0.0) */
#define H25_USB_DS_RATE_MODE_APIf                                   0x00800000 /* [23],RW,default=(0.0) */
#define H25_TOP_INIT_STATUS_APIf                                    0x00780000 /* [22:19],RO,default=(0.0) */
#define H25_CALIB_STATUS_APIf                                       0x00040000 /* [18],RO,default=(0.0) */
#define H25_MACRO_PROCESS_VERSION_APIf                              0x0003c000 /* [17:14],RW,default=(0.0) */
#define H25_MACRO_MPHY_MODE_APIf                                    0x00002000 /* [13],RW,default=(0.0) */
#define H25_MACRO_MPHY_RELOAD_TIME_APIf                             0x00001c00 /* [12:10],RW,default=(0.0) */
#define H25_MACRO_MPHY_FT_LEAKAGE_APIf                              0x00000200 /* [9:9],RW,default=(0.0) */
#define H25_MACRO_CSR0_SPARE13TO0f                                  0x000001ff /* [8:0],RO,default=(0.0) */
#define H25_MACROAPI_CSR2_ALLf                                      0xffffffff /* MACROAPICSR2 */
#define H25_MACRO_SW_INIT_BYPASS_APIf                               0x80000000 /* [31],RW,default=(0.0) */
#define H25_MACRO_CSR2_SPARE30TO10f                                 0x7ffffc00 /* [30:10],RW,default=(0.0) */
#define H25_G_DPMSIGN_APIf                                          0x00000200 /* [9],RW,default=(0.0) */
#define H25_G_DPMVALUE_APIf                                         0x000001ff /* [8:0],RW,default=(0.0) */
#define H25_MACROAPI_CSR3_ALLf                                      0xffffffff /* MACROAPICSR3 */
#define H25_MACRO_CSR3_SPARE31TO19f                                 0xfff80000 /* [31:19],RW,default=(0.0) */
#define H25_MACRO_CS0_EFUSE_LCPLL_KP_FINEf                          0x0007f800 /* [18:11],RW,default=(0.0) */
#define H25_MACRO_CS0_EFUSE_LCPLL_KTDCf                             0x000007ff /* [10:0],RW,default=(0.0) */
#define H25_MACROAPI_CSR4_ALLf                                      0xffffffff /* MACROAPICSR4 */
#define H25_MACRO_CSR4_SPARE31TO19f                                 0xfff80000 /* [31:19],RW,default=(0.0) */
#define H25_MACRO_CS1_EFUSE_LCPLL_KP_FINEf                          0x0007f800 /* [18:11],RW,default=(0.0) */
#define H25_MACRO_CS1_EFUSE_LCPLL_KTDCf                             0x000007ff /* [10:0],RW,default=(0.0) */
#define H25_MACROAPI_CSR5_ALLf                                      0xffffffff /* MACROAPICSR5 */
#define H25_MACRO_CSR5_SPARE31TO0f                                  0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_MACROAPI_CSR6_ALLf                                      0xffffffff /* MACROAPICSR6 */
#define H25_MACRO_CSR6_SPARE31TO0f                                  0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_MACROAPI_CSR7_ALLf                                      0xffffffff /* MACROAPICSR7 */
#define H25_MACRO_FW_HEART_CNT_APIf                                 0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_TOPFSMAPI_CSR0_ALLf                                     0xffffffff /* TOPFSM */
#define H25_TOP_FSM_FUN_INPUT_PARA_32BIT0_APIf                      0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_INPUT_PARA_16BIT0_APIf                      0xffff0000 /* [31:16],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_INPUT_PARA_16BIT1_APIf                      0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_INPUT_PARA_8BIT0_APIf                       0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_INPUT_PARA_8BIT1_APIf                       0x00ff0000 /* [23:16],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_INPUT_PARA_8BIT2_APIf                       0x0000ff00 /* [15:8],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_INPUT_PARA_8BIT3_APIf                       0x000000ff /* [7:0],RW,default=(0.0) */
#define H25_TOPFSMAPI_CSR1_ALLf                                     0xffffffff /* TOPFSM */
#define H25_TOP_FSM_FUN_INPUT_PARA_32BIT1_APIf                      0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_INPUT_PARA_16BIT2_APIf                      0xffff0000 /* [31:16],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_INPUT_PARA_16BIT3_APIf                      0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_INPUT_PARA_8BIT4_APIf                       0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_INPUT_PARA_8BIT5_APIf                       0x00ff0000 /* [23:16],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_INPUT_PARA_8BIT6_APIf                       0x0000ff00 /* [15:8],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_INPUT_PARA_8BIT7_APIf                       0x000000ff /* [7:0],RW,default=(0.0) */
#define H25_TOPFSMAPI_CSR2_ALLf                                     0xffffffff /* TOPFSM */
#define H25_TOP_FSM_FUN_INPUT_PARA_32BIT2_APIf                      0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_INPUT_PARA_16BIT4_APIf                      0xffff0000 /* [31:16],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_INPUT_PARA_16BIT5_APIf                      0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_INPUT_PARA_8BIT8_APIf                       0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_INPUT_PARA_8BIT9_APIf                       0x00ff0000 /* [23:16],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_INPUT_PARA_8BIT10_APIf                      0x0000ff00 /* [15:8],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_INPUT_PARA_8BIT11_APIf                      0x000000ff /* [7:0],RW,default=(0.0) */
#define H25_TOPFSMAPI_CSR3_ALLf                                     0xffffffff /* TOPFSM */
#define H25_TOP_FSM_FUN_INPUT_PARA_32BIT3_APIf                      0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_INPUT_PARA_16BIT6_APIf                      0xffff0000 /* [31:16],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_INPUT_PARA_16BIT7_APIf                      0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_INPUT_PARA_8BIT12_APIf                      0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_INPUT_PARA_8BIT13_APIf                      0x00ff0000 /* [23:16],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_INPUT_PARA_8BIT14_APIf                      0x0000ff00 /* [15:8],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_INPUT_PARA_8BIT15_APIf                      0x000000ff /* [7:0],RW,default=(0.0) */
#define H25_TOPFSMAPI_CSR4_ALLf                                     0xffffffff /* TOPFSM */
#define H25_TOP_FSM_FUN_INPUT_PARA_32BIT4_APIf                      0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_INPUT_PARA_16BIT8_APIf                      0xffff0000 /* [31:16],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_INPUT_PARA_16BIT9_APIf                      0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_INPUT_PARA_8BIT16_APIf                      0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_INPUT_PARA_8BIT17_APIf                      0x00ff0000 /* [23:16],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_INPUT_PARA_8BIT18_APIf                      0x0000ff00 /* [15:8],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_INPUT_PARA_8BIT19_APIf                      0x000000ff /* [7:0],RW,default=(0.0) */
#define H25_TOPFSMAPI_CSR5_ALLf                                     0xffffffff /* TOPFSM */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_32BIT0_APIf                     0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_16BIT0_APIf                     0xffff0000 /* [31:16],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_16BIT1_APIf                     0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT0_APIf                      0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT1_APIf                      0x00ff0000 /* [23:16],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT2_APIf                      0x0000ff00 /* [15:8],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT3_APIf                      0x000000ff /* [7:0],RW,default=(0.0) */
#define H25_TOPFSMAPI_CSR6_ALLf                                     0xffffffff /* TOPFSM */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_32BIT1_APIf                     0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_16BIT2_APIf                     0xffff0000 /* [31:16],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_16BIT3_APIf                     0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT4_APIf                      0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT5_APIf                      0x00ff0000 /* [23:16],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT6_APIf                      0x0000ff00 /* [15:8],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT7_APIf                      0x000000ff /* [7:0],RW,default=(0.0) */
#define H25_TOPFSMAPI_CSR7_ALLf                                     0xffffffff /* TOPFSM */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_32BIT2_APIf                     0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_16BIT4_APIf                     0xffff0000 /* [31:16],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_16BIT5_APIf                     0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT8_APIf                      0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT9_APIf                      0x00ff0000 /* [23:16],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT10_APIf                     0x0000ff00 /* [15:8],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT11_APIf                     0x000000ff /* [7:0],RW,default=(0.0) */
#define H25_TOPFSMAPI_CSR8_ALLf                                     0xffffffff /* TOPFSM */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_32BIT3_APIf                     0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_16BIT6_APIf                     0xffff0000 /* [31:16],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_16BIT7_APIf                     0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT12_APIf                     0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT13_APIf                     0x00ff0000 /* [23:16],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT14_APIf                     0x0000ff00 /* [15:8],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT15_APIf                     0x000000ff /* [7:0],RW,default=(0.0) */
#define H25_TOPFSMAPI_CSR9_ALLf                                     0xffffffff /* TOPFSM */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_32BIT4_APIf                     0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_16BIT8_APIf                     0xffff0000 /* [31:16],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_16BIT9_APIf                     0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT16_APIf                     0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT17_APIf                     0x00ff0000 /* [23:16],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT18_APIf                     0x0000ff00 /* [15:8],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_OUTPUT_PARA_8BIT19_APIf                     0x000000ff /* [7:0],RW,default=(0.0) */
#define H25_TOPFSMAPI_CSR10_ALLf                                    0xffffffff /* TOPFSM */
#define H25_TOP_FSM_FUN_LOCAL_PARA_32BIT0_APIf                      0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_LOCAL_PARA_16BIT0_APIf                      0xffff0000 /* [31:16],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_LOCAL_PARA_16BIT1_APIf                      0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_LOCAL_PARA_8BIT0_APIf                       0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_LOCAL_PARA_8BIT1_APIf                       0x00ff0000 /* [23:16],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_LOCAL_PARA_8BIT2_APIf                       0x0000ff00 /* [15:8],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_LOCAL_PARA_8BIT3_APIf                       0x000000ff /* [7:0],RW,default=(0.0) */
#define H25_TOPFSMAPI_CSR11_ALLf                                    0xffffffff /* TOPFSM */
#define H25_TOP_FSM_FUN_LOCAL_PARA_32BIT1_APIf                      0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_LOCAL_PARA_16BIT2_APIf                      0xffff0000 /* [31:16],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_LOCAL_PARA_16BIT3_APIf                      0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_LOCAL_PARA_8BIT4_APIf                       0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_LOCAL_PARA_8BIT5_APIf                       0x00ff0000 /* [23:16],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_LOCAL_PARA_8BIT6_APIf                       0x0000ff00 /* [15:8],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_LOCAL_PARA_8BIT7_APIf                       0x000000ff /* [7:0],RW,default=(0.0) */
#define H25_TOPFSMAPI_CSR12_ALLf                                    0xffffffff /* TOPFSM */
#define H25_TOP_FSM_FUN_LOCAL_PARA_32BIT2_APIf                      0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_LOCAL_PARA_16BIT4_APIf                      0xffff0000 /* [31:16],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_LOCAL_PARA_16BIT5_APIf                      0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_LOCAL_PARA_8BIT8_APIf                       0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_LOCAL_PARA_8BIT9_APIf                       0x00ff0000 /* [23:16],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_LOCAL_PARA_8BIT10_APIf                      0x0000ff00 /* [15:8],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_LOCAL_PARA_8BIT11_APIf                      0x000000ff /* [7:0],RW,default=(0.0) */
#define H25_TOPFSMAPI_CSR13_ALLf                                    0xffffffff /* TOPFSM */
#define H25_TOP_FSM_FUN_LOCAL_PARA_32BIT3_APIf                      0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_LOCAL_PARA_16BIT6_APIf                      0xffff0000 /* [31:16],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_LOCAL_PARA_16BIT7_APIf                      0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_LOCAL_PARA_8BIT12_APIf                      0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_LOCAL_PARA_8BIT13_APIf                      0x00ff0000 /* [23:16],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_LOCAL_PARA_8BIT14_APIf                      0x0000ff00 /* [15:8],RW,default=(0.0) */
#define H25_TOP_FSM_FUN_LOCAL_PARA_8BIT15_APIf                      0x000000ff /* [7:0],RW,default=(0.0) */
#define H25_DSFSMAPI_CSR0_ALLf                                      0xffffffff /* DSFSM */
#define H25_DS_FSM_FUN_INPUT_PARA_32BIT0_APIf                       0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_DS_FSM_FUN_INPUT_PARA_16BIT0_APIf                       0xffff0000 /* [31:16],RW,default=(0.0) */
#define H25_DS_FSM_FUN_INPUT_PARA_16BIT1_APIf                       0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_DS_FSM_FUN_INPUT_PARA_8BIT0_APIf                        0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_DS_FSM_FUN_INPUT_PARA_8BIT1_APIf                        0x00ff0000 /* [23:16],RW,default=(0.0) */
#define H25_DS_FSM_FUN_INPUT_PARA_8BIT2_APIf                        0x0000ff00 /* [15:8],RW,default=(0.0) */
#define H25_DS_FSM_FUN_INPUT_PARA_8BIT3_APIf                        0x000000ff /* [7:0],RW,default=(0.0) */
#define H25_DSFSMAPI_CSR1_ALLf                                      0xffffffff /* DSFSM */
#define H25_DS_FSM_FUN_INPUT_PARA_32BIT1_APIf                       0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_DS_FSM_FUN_INPUT_PARA_16BIT2_APIf                       0xffff0000 /* [31:16],RW,default=(0.0) */
#define H25_DS_FSM_FUN_INPUT_PARA_16BIT3_APIf                       0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_DS_FSM_FUN_INPUT_PARA_8BIT4_APIf                        0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_DS_FSM_FUN_INPUT_PARA_8BIT5_APIf                        0x00ff0000 /* [23:16],RW,default=(0.0) */
#define H25_DS_FSM_FUN_INPUT_PARA_8BIT6_APIf                        0x0000ff00 /* [15:8],RW,default=(0.0) */
#define H25_DS_FSM_FUN_INPUT_PARA_8BIT7_APIf                        0x000000ff /* [7:0],RW,default=(0.0) */
#define H25_DSFSMAPI_CSR2_ALLf                                      0xffffffff /* DSFSM */
#define H25_DS_FSM_FUN_INPUT_PARA_32BIT2_APIf                       0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_DS_FSM_FUN_INPUT_PARA_16BIT4_APIf                       0xffff0000 /* [31:16],RW,default=(0.0) */
#define H25_DS_FSM_FUN_INPUT_PARA_16BIT5_APIf                       0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_DS_FSM_FUN_INPUT_PARA_8BIT8_APIf                        0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_DS_FSM_FUN_INPUT_PARA_8BIT9_APIf                        0x00ff0000 /* [23:16],RW,default=(0.0) */
#define H25_DS_FSM_FUN_INPUT_PARA_8BIT10_APIf                       0x0000ff00 /* [15:8],RW,default=(0.0) */
#define H25_DS_FSM_FUN_INPUT_PARA_8BIT11_APIf                       0x000000ff /* [7:0],RW,default=(0.0) */
#define H25_DSFSMAPI_CSR3_ALLf                                      0xffffffff /* DSFSM */
#define H25_DS_FSM_FUN_INPUT_PARA_32BIT3_APIf                       0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_DS_FSM_FUN_INPUT_PARA_16BIT6_APIf                       0xffff0000 /* [31:16],RW,default=(0.0) */
#define H25_DS_FSM_FUN_INPUT_PARA_16BIT7_APIf                       0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_DS_FSM_FUN_INPUT_PARA_8BIT12_APIf                       0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_DS_FSM_FUN_INPUT_PARA_8BIT13_APIf                       0x00ff0000 /* [23:16],RW,default=(0.0) */
#define H25_DS_FSM_FUN_INPUT_PARA_8BIT14_APIf                       0x0000ff00 /* [15:8],RW,default=(0.0) */
#define H25_DS_FSM_FUN_INPUT_PARA_8BIT15_APIf                       0x000000ff /* [7:0],RW,default=(0.0) */
#define H25_DSFSMAPI_CSR4_ALLf                                      0xffffffff /* DSFSM */
#define H25_DS_FSM_FUN_INPUT_PARA_32BIT4_APIf                       0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_DS_FSM_FUN_INPUT_PARA_16BIT8_APIf                       0xffff0000 /* [31:16],RW,default=(0.0) */
#define H25_DS_FSM_FUN_INPUT_PARA_16BIT9_APIf                       0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_DS_FSM_FUN_INPUT_PARA_8BIT16_APIf                       0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_DS_FSM_FUN_INPUT_PARA_8BIT17_APIf                       0x00ff0000 /* [23:16],RW,default=(0.0) */
#define H25_DS_FSM_FUN_INPUT_PARA_8BIT18_APIf                       0x0000ff00 /* [15:8],RW,default=(0.0) */
#define H25_DS_FSM_FUN_INPUT_PARA_8BIT19_APIf                       0x000000ff /* [7:0],RW,default=(0.0) */
#define H25_DSFSMAPI_CSR5_ALLf                                      0xffffffff /* DSFSM */
#define H25_DS_FSM_FUN_OUTPUT_PARA_32BIT0_APIf                      0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_DS_FSM_FUN_OUTPUT_PARA_16BIT0_APIf                      0xffff0000 /* [31:16],RW,default=(0.0) */
#define H25_DS_FSM_FUN_OUTPUT_PARA_16BIT1_APIf                      0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_DS_FSM_FUN_OUTPUT_PARA_8BIT0_APIf                       0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_DS_FSM_FUN_OUTPUT_PARA_8BIT1_APIf                       0x00ff0000 /* [23:16],RW,default=(0.0) */
#define H25_DS_FSM_FUN_OUTPUT_PARA_8BIT2_APIf                       0x0000ff00 /* [15:8],RW,default=(0.0) */
#define H25_DS_FSM_FUN_OUTPUT_PARA_8BIT3_APIf                       0x000000ff /* [7:0],RW,default=(0.0) */
#define H25_DSFSMAPI_CSR6_ALLf                                      0xffffffff /* DSFSM */
#define H25_DS_FSM_FUN_OUTPUT_PARA_32BIT1_APIf                      0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_DS_FSM_FUN_OUTPUT_PARA_16BIT2_APIf                      0xffff0000 /* [31:16],RW,default=(0.0) */
#define H25_DS_FSM_FUN_OUTPUT_PARA_16BIT3_APIf                      0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_DS_FSM_FUN_OUTPUT_PARA_8BIT4_APIf                       0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_DS_FSM_FUN_OUTPUT_PARA_8BIT5_APIf                       0x00ff0000 /* [23:16],RW,default=(0.0) */
#define H25_DS_FSM_FUN_OUTPUT_PARA_8BIT6_APIf                       0x0000ff00 /* [15:8],RW,default=(0.0) */
#define H25_DS_FSM_FUN_OUTPUT_PARA_8BIT7_APIf                       0x000000ff /* [7:0],RW,default=(0.0) */
#define H25_DSFSMAPI_CSR7_ALLf                                      0xffffffff /* DSFSM */
#define H25_DS_FSM_FUN_OUTPUT_PARA_32BIT2_APIf                      0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_DS_FSM_FUN_OUTPUT_PARA_16BIT4_APIf                      0xffff0000 /* [31:16],RW,default=(0.0) */
#define H25_DS_FSM_FUN_OUTPUT_PARA_16BIT5_APIf                      0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_DS_FSM_FUN_OUTPUT_PARA_8BIT8_APIf                       0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_DS_FSM_FUN_OUTPUT_PARA_8BIT9_APIf                       0x00ff0000 /* [23:16],RW,default=(0.0) */
#define H25_DS_FSM_FUN_OUTPUT_PARA_8BIT10_APIf                      0x0000ff00 /* [15:8],RW,default=(0.0) */
#define H25_DS_FSM_FUN_OUTPUT_PARA_8BIT11_APIf                      0x000000ff /* [7:0],RW,default=(0.0) */
#define H25_DSFSMAPI_CSR8_ALLf                                      0xffffffff /* DSFSM */
#define H25_DS_FSM_FUN_OUTPUT_PARA_32BIT3_APIf                      0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_DS_FSM_FUN_OUTPUT_PARA_16BIT6_APIf                      0xffff0000 /* [31:16],RW,default=(0.0) */
#define H25_DS_FSM_FUN_OUTPUT_PARA_16BIT7_APIf                      0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_DS_FSM_FUN_OUTPUT_PARA_8BIT12_APIf                      0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_DS_FSM_FUN_OUTPUT_PARA_8BIT13_APIf                      0x00ff0000 /* [23:16],RW,default=(0.0) */
#define H25_DS_FSM_FUN_OUTPUT_PARA_8BIT14_APIf                      0x0000ff00 /* [15:8],RW,default=(0.0) */
#define H25_DS_FSM_FUN_OUTPUT_PARA_8BIT15_APIf                      0x000000ff /* [7:0],RW,default=(0.0) */
#define H25_DSFSMAPI_CSR9_ALLf                                      0xffffffff /* DSFSM */
#define H25_DS_FSM_FUN_OUTPUT_PARA_32BIT4_APIf                      0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_DS_FSM_FUN_OUTPUT_PARA_16BIT8_APIf                      0xffff0000 /* [31:16],RW,default=(0.0) */
#define H25_DS_FSM_FUN_OUTPUT_PARA_16BIT9_APIf                      0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_DS_FSM_FUN_OUTPUT_PARA_8BIT16_APIf                      0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_DS_FSM_FUN_OUTPUT_PARA_8BIT17_APIf                      0x00ff0000 /* [23:16],RW,default=(0.0) */
#define H25_DS_FSM_FUN_OUTPUT_PARA_8BIT18_APIf                      0x0000ff00 /* [15:8],RW,default=(0.0) */
#define H25_DS_FSM_FUN_OUTPUT_PARA_8BIT19_APIf                      0x000000ff /* [7:0],RW,default=(0.0) */
#define H25_DSFSMAPI_CSR10_ALLf                                     0xffffffff /* DSFSM */
#define H25_DS_FSM_FUN_LOCAL_PARA_32BIT0_APIf                       0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_DS_FSM_FUN_LOCAL_PARA_16BIT0_APIf                       0xffff0000 /* [31:16],RW,default=(0.0) */
#define H25_DS_FSM_FUN_LOCAL_PARA_16BIT1_APIf                       0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_DS_FSM_FUN_LOCAL_PARA_8BIT0_APIf                        0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_DS_FSM_FUN_LOCAL_PARA_8BIT1_APIf                        0x00ff0000 /* [23:16],RW,default=(0.0) */
#define H25_DS_FSM_FUN_LOCAL_PARA_8BIT2_APIf                        0x0000ff00 /* [15:8],RW,default=(0.0) */
#define H25_DS_FSM_FUN_LOCAL_PARA_8BIT3_APIf                        0x000000ff /* [7:0],RW,default=(0.0) */
#define H25_DSFSMAPI_CSR11_ALLf                                     0xffffffff /* DSFSM */
#define H25_DS_FSM_FUN_LOCAL_PARA_32BIT1_APIf                       0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_DS_FSM_FUN_LOCAL_PARA_16BIT2_APIf                       0xffff0000 /* [31:16],RW,default=(0.0) */
#define H25_DS_FSM_FUN_LOCAL_PARA_16BIT3_APIf                       0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_DS_FSM_FUN_LOCAL_PARA_8BIT4_APIf                        0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_DS_FSM_FUN_LOCAL_PARA_8BIT5_APIf                        0x00ff0000 /* [23:16],RW,default=(0.0) */
#define H25_DS_FSM_FUN_LOCAL_PARA_8BIT6_APIf                        0x0000ff00 /* [15:8],RW,default=(0.0) */
#define H25_DS_FSM_FUN_LOCAL_PARA_8BIT7_APIf                        0x000000ff /* [7:0],RW,default=(0.0) */
#define H25_DSFSMAPI_CSR12_ALLf                                     0xffffffff /* DSFSM */
#define H25_DS_FSM_FUN_LOCAL_PARA_32BIT2_APIf                       0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_DS_FSM_FUN_LOCAL_PARA_16BIT4_APIf                       0xffff0000 /* [31:16],RW,default=(0.0) */
#define H25_DS_FSM_FUN_LOCAL_PARA_16BIT5_APIf                       0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_DS_FSM_FUN_LOCAL_PARA_8BIT8_APIf                        0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_DS_FSM_FUN_LOCAL_PARA_8BIT9_APIf                        0x00ff0000 /* [23:16],RW,default=(0.0) */
#define H25_DS_FSM_FUN_LOCAL_PARA_8BIT10_APIf                       0x0000ff00 /* [15:8],RW,default=(0.0) */
#define H25_DS_FSM_FUN_LOCAL_PARA_8BIT11_APIf                       0x000000ff /* [7:0],RW,default=(0.0) */
#define H25_DSFSMAPI_CSR13_ALLf                                     0xffffffff /* DSFSM */
#define H25_DS_FSM_FUN_LOCAL_PARA_32BIT3_APIf                       0xffffffff /* [31:0],RW,default=(0.0) */
#define H25_DS_FSM_FUN_LOCAL_PARA_16BIT6_APIf                       0xffff0000 /* [31:16],RW,default=(0.0) */
#define H25_DS_FSM_FUN_LOCAL_PARA_16BIT7_APIf                       0x0000ffff /* [15:0],RW,default=(0.0) */
#define H25_DS_FSM_FUN_LOCAL_PARA_8BIT12_APIf                       0xff000000 /* [31:24],RW,default=(0.0) */
#define H25_DS_FSM_FUN_LOCAL_PARA_8BIT13_APIf                       0x00ff0000 /* [23:16],RW,default=(0.0) */
#define H25_DS_FSM_FUN_LOCAL_PARA_8BIT14_APIf                       0x0000ff00 /* [15:8],RW,default=(0.0) */
#define H25_DS_FSM_FUN_LOCAL_PARA_8BIT15_APIf                       0x000000ff /* [7:0],RW,default=(0.0) */

#endif
