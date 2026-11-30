// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file contain all reg param
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#ifndef HILINK_REG_DATA_MACRO_H25_H
#define HILINK_REG_DATA_MACRO_H25_H

#include "hilink_reg_data_comm_h25.h"
#include "hilink_reg_mask_macro_h25_part1.h"
#include "hilink_reg_mask_macro_h25_part2.h"
#include "hilink_reg_mask_macro_h25_part3.h"
#include "hilink_reg_mask_macro_h25_part4.h"
#include "hilink_reg_mask_macro_h25_part5.h"
#include "hilink_reg_mask_macro_h25_part6.h"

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

#endif
