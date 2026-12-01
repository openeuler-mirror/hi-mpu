// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file contain all reg param
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#ifndef HILINK_REG_DATA_MACRO_H10_H
#define HILINK_REG_DATA_MACRO_H10_H

#include "hilink_reg_data_comm_h10.h"
#include "hilink_reg_mask_macro_h10_part1.h"
#include "hilink_reg_mask_macro_h10_part2.h"
#include "hilink_reg_mask_macro_h10_part3.h"
#include "hilink_reg_mask_macro_h10_part4.h"
#include "hilink_reg_mask_macro_h10_part5.h"

#define CS_REG_OFFSET              0
#define DS_REG_OFFSET              0x200U
#define CSAPI_REG_OFFSET           0
#define DSAPI_REG_OFFSET           0x820U

#define    H10_CP_CSR0r    ((CS_REG_OFFSET << 20) + CP_BASE + 0x0000) /* reg  default(0x00200060) */
#define    H10_CP_CSR1r    ((CS_REG_OFFSET << 20) + CP_BASE + 0x0004) /* reg  default(0x00000000) */
#define    H10_CP_CSR2r    ((CS_REG_OFFSET << 20) + CP_BASE + 0x0008) /* reg  default(0x00000000) */
#define    H10_CP_CSR3r    ((CS_REG_OFFSET << 20) + CP_BASE + 0x000C) /* reg  default(0x00000000) */
#define    H10_CP_CSR4r    ((CS_REG_OFFSET << 20) + CP_BASE + 0x0010) /* reg  default(0x00000000) */
#define    H10_CP_CSR5r    ((CS_REG_OFFSET << 20) + CP_BASE + 0x0014) /* reg  default(0x00000000) */
#define    H10_CP_CSR6r    ((CS_REG_OFFSET << 20) + CP_BASE + 0x0018) /* reg  default(0x00000000) */
#define    H10_CP_CSR7r    ((CS_REG_OFFSET << 20) + CP_BASE + 0x001C) /* reg  default(0x00000000) */
#define    H10_CP_CSR8r    ((CS_REG_OFFSET << 20) + CP_BASE + 0x0020) /* reg  default(0x04000000) */
#define    H10_CP_CSR9r    ((CS_REG_OFFSET << 20) + CP_BASE + 0x0024) /* reg  default(0x00000000) */
#define    H10_CP_CSR10r   ((CS_REG_OFFSET << 20) + CP_BASE + 0x0028) /* reg  default(0x00000000) */
#define    H10_CP_CSR11r   ((CS_REG_OFFSET << 20) + CP_BASE + 0x002C) /* reg  default(0x00000000) */
#define    H10_CP_CSR12r   ((CS_REG_OFFSET << 20) + CP_BASE + 0x0030) /* reg  default(0x00007FF9) */
#define    H10_CP_CSR13r   ((CS_REG_OFFSET << 20) + CP_BASE + 0x0034) /* reg  default(0x00000000) */
#define    H10_CP_CSR14r   ((CS_REG_OFFSET << 20) + CP_BASE + 0x0038) /* reg  default(0x0C000000) */
#define    H10_CP_CSR15r   ((CS_REG_OFFSET << 20) + CP_BASE + 0x003C) /* reg  default(0x00000000) */
#define    H10_CP_CSR16r   ((CS_REG_OFFSET << 20) + CP_BASE + 0x0040) /* reg  default(0x00000000) */
#define    H10_CP_CSR17r   ((CS_REG_OFFSET << 20) + CP_BASE + 0x0044) /* reg  default(0x00000000) */
#define    H10_CP_CSR18r   ((CS_REG_OFFSET << 20) + CP_BASE + 0x0048) /* reg  default(0x00000000) */
#define    H10_CP_CSR19r   ((CS_REG_OFFSET << 20) + CP_BASE + 0x004C) /* reg  default(0x01000000) */
#define    H10_CP_CSR20r   ((CS_REG_OFFSET << 20) + CP_BASE + 0x0050) /* reg  default(0x01000000) */
#define    H10_CP_CSR21r   ((CS_REG_OFFSET << 20) + CP_BASE + 0x0054) /* reg  default(0x00000000) */
#define    H10_CP_CSR22r   ((CS_REG_OFFSET << 20) + CP_BASE + 0x0058) /* reg  default(0x00000000) */
#define    H10_CP_CSR23r   ((CS_REG_OFFSET << 20) + CP_BASE + 0x005C) /* reg  default(0x00000000) */
#define    H10_CP_CSR24r   ((CS_REG_OFFSET << 20) + CP_BASE + 0x0060) /* reg  default(0x00000000) */
#define    H10_CP_CSR25r   ((CS_REG_OFFSET << 20) + CP_BASE + 0x0064) /* reg  default(0x00000000) */
#define    H10_CP_CSR26r   ((CS_REG_OFFSET << 20) + CP_BASE + 0x0068) /* reg  default(0x00000000) */
#define    H10_CP_CSR27r   ((CS_REG_OFFSET << 20) + CP_BASE + 0x006C) /* reg  default(0x00000005) */
#define    H10_CP_CSR28r   ((CS_REG_OFFSET << 20) + CP_BASE + 0x0070) /* reg  default(0x00000005) */
#define    H10_CP_CSR29r   ((CS_REG_OFFSET << 20) + CP_BASE + 0x0074) /* reg  default(0x00000000) */
#define    H10_CP_CSR30r   ((CS_REG_OFFSET << 20) + CP_BASE + 0x0078) /* reg  default(0x00000000) */
#define    H10_CP_CSR31r   ((CS_REG_OFFSET << 20) + CP_BASE + 0x007C) /* reg  default(0x00000000) */
#define    H10_CP_CSR32r   ((CS_REG_OFFSET << 20) + CP_BASE + 0x0080) /* reg  default(0x00000000) */
#define    H10_CP_CSR33r   ((CS_REG_OFFSET << 20) + CP_BASE + 0x0084) /* reg  default(0x00000000) */
#define    H10_CP_CSR34r   ((CS_REG_OFFSET << 20) + CP_BASE + 0x0088) /* reg  default(0x00000000) */
#define    H10_CP_CSR35r   ((CS_REG_OFFSET << 20) + CP_BASE + 0x008C) /* reg  default(0x00000000) */
#define    H10_CP_CSR36r   ((CS_REG_OFFSET << 20) + CP_BASE + 0x0090) /* reg  default(0x00000000) */
#define    H10_CP_CSR37r   ((CS_REG_OFFSET << 20) + CP_BASE + 0x0094) /* reg  default(0x00000000) */
#define    H10_CP_CSR38r   ((CS_REG_OFFSET << 20) + CP_BASE + 0x0098) /* reg  default(0x00000000) */
#define    H10_CP_CSR40r   ((CS_REG_OFFSET << 20) + CP_BASE + 0x009C) /* reg  default(0x00000000) */
#define    H10_CS_CSR0r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0000) /* reg  default(0x00000002) */
#define    H10_CS_CSR1r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0004) /* reg  default(0x00C8C000) */
#define    H10_CS_CSR2r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0008) /* reg  default(0x040D6000) */
#define    H10_CS_CSR3r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x000C) /* reg  default(0x00000008) */
#define    H10_CS_CSR4r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0010) /* reg  default(0x00360408) */
#define    H10_CS_CSR5r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0014) /* reg  default(0x0036040B) */
#define    H10_CS_CSR6r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0018) /* reg  default(0x81A80000) */
#define    H10_CS_CSR7r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x001C) /* reg  default(0x00000000) */
#define    H10_CS_CSR8r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0020) /* reg  default(0x006B6000) */
#define    H10_CS_CSR9r    ((CS_REG_OFFSET << 20) + CS_BASE + 0x0024) /* reg  default(0x00000000) */
#define    H10_CS_CSR10r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0028) /* reg  default(0x00000000) */
#define    H10_CS_CSR11r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x002C) /* reg  default(0x00000000) */
#define    H10_CS_CSR12r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0030) /* reg  default(0x00000001) */
#define    H10_CS_CSR13r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0034) /* reg  default(0x00000000) */
#define    H10_CS_CSR14r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0038) /* reg  default(0x000026B3) */
#define    H10_CS_CSR15r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x003C) /* reg  default(0x00618401) */
#define    H10_CS_CSR16r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0040) /* reg  default(0x00600401) */
#define    H10_CS_CSR17r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0044) /* reg  default(0x00000000) */
#define    H10_CS_CSR18r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0048) /* reg  default(0x00018B80) */
#define    H10_CS_CSR19r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x004C) /* reg  default(0x00018B80) */
#define    H10_CS_CSR20r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0050) /* reg  default(0x00000000) */
#define    H10_CS_CSR21r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0054) /* reg  default(0x00000000) */
#define    H10_CS_CSR22r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0058) /* reg  default(0x00000000) */
#define    H10_CS_CSR23r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x005C) /* reg  default(0x00000000) */
#define    H10_CS_CSR24r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0060) /* reg  default(0x00000000) */
#define    H10_CS_CSR25r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0064) /* reg  default(0x10820204) */
#define    H10_CS_CSR26r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0068) /* reg  default(0x005037FD) */
#define    H10_CS_CSR27r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x006C) /* reg  default(0x087FC031) */
#define    H10_CS_CSR28r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0070) /* reg  default(0x0014FA45) */
#define    H10_CS_CSR29r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0074) /* reg  default(0x19000000) */
#define    H10_CS_CSR30r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0078) /* reg  default(0x00000000) */
#define    H10_CS_CSR31r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x007C) /* reg  default(0x00000000) */
#define    H10_CS_CSR32r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0080) /* reg  default(0x01C00100) */
#define    H10_CS_CSR33r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0084) /* reg  default(0x08000100) */
#define    H10_CS_CSR34r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0088) /* reg  default(0x00640A00) */
#define    H10_CS_CSR35r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x008C) /* reg  default(0x00000000) */
#define    H10_CS_CSR36r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0090) /* reg  default(0x00060060) */
#define    H10_CS_CSR37r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0094) /* reg  default(0x00000000) */
#define    H10_CS_CSR38r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0098) /* reg  default(0x00000000) */
#define    H10_CS_CSR39r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x009C) /* reg  default(0x00000000) */
#define    H10_CS_CSR40r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x00A0) /* reg  default(0x00000000) */
#define    H10_CS_CSR41r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x00A4) /* reg  default(0x00000000) */
#define    H10_CS_CSR42r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x00A8) /* reg  default(0x01854068) */
#define    H10_CS_CSR43r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x00AC) /* reg  default(0x00000000) */
#define    H10_CS_CSR44r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x00B0) /* reg  default(0x00000000) */
#define    H10_CS_CSR45r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x00B4) /* reg  default(0x00000000) */
#define    H10_CS_CSR46r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x00B8) /* reg  default(0x003C0402) */
#define    H10_CS_CSR47r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x00BC) /* reg  default(0x003C0402) */
#define    H10_CS_CSR48r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x00C0) /* reg  default(0x00000529) */
#define    H10_CS_CSR49r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x00C4) /* reg  default(0x0C66028F) */
#define    H10_CS_CSR50r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x00C8) /* reg  default(0x00000004) */
#define    H10_CS_CSR51r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x00CC) /* reg  default(0x003FA010) */
#define    H10_CS_CSR52r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x00D0) /* reg  default(0x00000000) */
#define    H10_CS_CSR53r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x00D4) /* reg  default(0x00000000) */
#define    H10_CS_CSR54r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x00D8) /* reg  default(0x00004055) */
#define    H10_CS_CSR55r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x00DC) /* reg  default(0x0004E890) */
#define    H10_CS_CSR56r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x00E0) /* reg  default(0x0F010100) */
#define    H10_CS_CSR57r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x00E4) /* reg  default(0x00000000) */
#define    H10_CS_CSR58r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x00E8) /* reg  default(0x00186186) */
#define    H10_CS_CSR59r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x00EC) /* reg  default(0x00000000) */
#define    H10_CS_CSR60r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x00F0) /* reg  default(0x10820204) */
#define    H10_CS_CSR61r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x00F4) /* reg  default(0x005037FD) */
#define    H10_CS_CSR62r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x00F8) /* reg  default(0x087FC031) */
#define    H10_CS_CSR63r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x00FC) /* reg  default(0x00159045) */
#define    H10_CS_CSR64r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0100) /* reg  default(0x14000000) */
#define    H10_CS_CSR65r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0104) /* reg  default(0x00000000) */
#define    H10_CS_CSR66r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0108) /* reg  default(0x00000000) */
#define    H10_CS_CSR67r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x010C) /* reg  default(0x01C00100) */
#define    H10_CS_CSR68r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0110) /* reg  default(0x08000100) */
#define    H10_CS_CSR69r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0114) /* reg  default(0x00640A00) */
#define    H10_CS_CSR70r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0118) /* reg  default(0x00000000) */
#define    H10_CS_CSR71r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x011C) /* reg  default(0x00060060) */
#define    H10_CS_CSR72r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0120) /* reg  default(0x00000000) */
#define    H10_CS_CSR73r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0124) /* reg  default(0x00000000) */
#define    H10_CS_CSR74r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0128) /* reg  default(0x00000000) */
#define    H10_CS_CSR75r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x012C) /* reg  default(0x00000000) */
#define    H10_CS_CSR76r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0130) /* reg  default(0x00000000) */
#define    H10_CS_CSR77r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0134) /* reg  default(0x01853068) */
#define    H10_CS_CSR78r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0138) /* reg  default(0x00000000) */
#define    H10_CS_CSR79r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x013C) /* reg  default(0x00000000) */
#define    H10_CS_CSR80r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0140) /* reg  default(0x00000000) */
#define    H10_CS_CSR81r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0144) /* reg  default(0x003C0402) */
#define    H10_CS_CSR82r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0148) /* reg  default(0x003C0402) */
#define    H10_CS_CSR83r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x014C) /* reg  default(0x00000421) */
#define    H10_CS_CSR84r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0150) /* reg  default(0x0C66028F) */
#define    H10_CS_CSR85r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0154) /* reg  default(0x00000004) */
#define    H10_CS_CSR86r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0158) /* reg  default(0x003FA010) */
#define    H10_CS_CSR87r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x015C) /* reg  default(0x00000000) */
#define    H10_CS_CSR88r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0160) /* reg  default(0x00000000) */
#define    H10_CS_CSR89r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0164) /* reg  default(0x00004055) */
#define    H10_CS_CSR90r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0168) /* reg  default(0x0004E890) */
#define    H10_CS_CSR91r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x016C) /* reg  default(0x0F010100) */
#define    H10_CS_CSR92r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0170) /* reg  default(0x00000000) */
#define    H10_CS_CSR93r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0174) /* reg  default(0x00000000) */
#define    H10_CS_CSR94r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0178) /* reg  default(0x00008090) */
#define    H10_CS_CSR95r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x017C) /* reg  default(0x00008090) */
#define    H10_CS_CSR96r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0180) /* reg  default(0x05000000) */
#define    H10_CS_CSR97r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0184) /* reg  default(0x00007878) */
#define    H10_CS_CSR98r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x0188) /* reg  default(0x05000000) */
#define    H10_CS_CSR99r   ((CS_REG_OFFSET << 20) + CS_BASE + 0x018C) /* reg  default(0x00008090) */
#define    H10_CS_CSR100r  ((CS_REG_OFFSET << 20) + CS_BASE + 0x0190) /* reg  default(0x00008090) */
#define    H10_CS_CSR101r  ((CS_REG_OFFSET << 20) + CS_BASE + 0x0194) /* reg  default(0x06400000) */
#define    H10_CS_CSR102r  ((CS_REG_OFFSET << 20) + CS_BASE + 0x0198) /* reg  default(0x00007878) */
#define    H10_CS_CSR103r  ((CS_REG_OFFSET << 20) + CS_BASE + 0x019C) /* reg  default(0x06400000) */
#define    H10_CS_CSR104r  ((CS_REG_OFFSET << 20) + CS_BASE + 0x01A0) /* reg  default(0x00000000) */
#define    H10_CS_CSR105r  ((CS_REG_OFFSET << 20) + CS_BASE + 0x01A4) /* reg  default(0x00883F80) */
#define    H10_CS_CSR106r  ((CS_REG_OFFSET << 20) + CS_BASE + 0x01A8) /* reg  default(0x00000100) */
#define    H10_CS_CSR107r  ((CS_REG_OFFSET << 20) + CS_BASE + 0x01AC) /* reg  default(0x00000000) */
#define    H10_CS_CSR108r  ((CS_REG_OFFSET << 20) + CS_BASE + 0x01B0) /* reg  default(0x00190000) */
#define    H10_CS_CSR109r  ((CS_REG_OFFSET << 20) + CS_BASE + 0x01B4) /* reg  default(0x00000500) */
#define    H10_CS_CSR110r  ((CS_REG_OFFSET << 20) + CS_BASE + 0x01B8) /* reg  default(0x00000000) */
#define    H10_CS_CSR111r  ((CS_REG_OFFSET << 20) + CS_BASE + 0x01BC) /* reg  default(0x00000000) */
#define    H10_CS_CSR112r  ((CS_REG_OFFSET << 20) + CS_BASE + 0x01C0) /* reg  default(0x00000000) */
#define    H10_CS_CSR113r  ((CS_REG_OFFSET << 20) + CS_BASE + 0x01C4) /* reg  default(0x00000421) */
#define    H10_CS_CSR114r  ((CS_REG_OFFSET << 20) + CS_BASE + 0x01C8) /* reg  default(0x0C660333) */
#define    H10_CS_CSR115r  ((CS_REG_OFFSET << 20) + CS_BASE + 0x01CC) /* reg  default(0x00000421) */
#define    H10_CS_CSR116r  ((CS_REG_OFFSET << 20) + CS_BASE + 0x01D0) /* reg  default(0x0C660333) */
#define    H10_CS_CSR117r  ((CS_REG_OFFSET << 20) + CS_BASE + 0x01D4) /* reg  default(0x14000000) */
#define    H10_CS_CSR118r  ((CS_REG_OFFSET << 20) + CS_BASE + 0x01D8) /* reg  default(0x14000000) */
#define    H10_CS_CSR119r  ((CS_REG_OFFSET << 20) + CS_BASE + 0x01DC) /* reg  default(0x04000602) */
#define    H10_CS_CSR120r  ((CS_REG_OFFSET << 20) + CS_BASE + 0x01E0) /* reg  default(0x00008200) */
#define    H10_CS_CSR121r  ((CS_REG_OFFSET << 20) + CS_BASE + 0x01E4) /* reg  default(0x138803E8) */
#define    H10_CS_CSR122r  ((CS_REG_OFFSET << 20) + CS_BASE + 0x01E8) /* reg  default(0x00000002) */
#define    H10_CS_CSR123r  ((CS_REG_OFFSET << 20) + CS_BASE + 0x01EC) /* reg  default(0x00000000) */
#define    H10_CS_CSR124r  ((CS_REG_OFFSET << 20) + CS_BASE + 0x01F0) /* reg  default(0x00008200) */
#define    H10_CS_CSR125r  ((CS_REG_OFFSET << 20) + CS_BASE + 0x01F4) /* reg  default(0x138803E8) */
#define    H10_CS_CSR126r  ((CS_REG_OFFSET << 20) + CS_BASE + 0x01F8) /* reg  default(0x00000002) */
#define    H10_CS_CSR127r  ((CS_REG_OFFSET << 20) + CS_BASE + 0x01FC) /* reg  default(0x00000000) */
#define    H10_TX_CSR0r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x0000) /* reg  default(0x00000008) */
#define    H10_TX_CSR1r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x0004) /* reg  default(0x00000000) */
#define    H10_TX_CSR2r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x0008) /* reg  default(0x00000000) */
#define    H10_TX_CSR3r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x000C) /* reg  default(0x00000000) */
#define    H10_TX_CSR4r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x0010) /* reg  default(0x00000000) */
#define    H10_TX_CSR5r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x0014) /* reg  default(0x00000000) */
#define    H10_TX_CSR6r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x0018) /* reg  default(0x00000000) */
#define    H10_TX_CSR7r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x001C) /* reg  default(0x00000000) */
#define    H10_TX_CSR8r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x0020) /* reg  default(0x04000000) */
#define    H10_TX_CSR9r    ((DS_REG_OFFSET << 20) + TX_BASE + 0x0024) /* reg  default(0x00000000) */
#define    H10_TX_CSR10r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x0028) /* reg  default(0x00000000) */
#define    H10_TX_CSR11r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x002C) /* reg  default(0x00000000) */
#define    H10_TX_CSR12r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x0030) /* reg  default(0x00000000) */
#define    H10_TX_CSR13r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x0034) /* reg  default(0x00000000) */
#define    H10_TX_CSR14r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x0038) /* reg  default(0x00DA4D3C) */
#define    H10_TX_CSR15r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x003C) /* reg  default(0x00000000) */
#define    H10_TX_CSR16r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x0040) /* reg  default(0x00000007) */
#define    H10_TX_CSR17r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x0044) /* reg  default(0x00000018) */
#define    H10_TX_CSR18r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x0048) /* reg  default(0x00780000) */
#define    H10_TX_CSR19r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x004C) /* reg  default(0x00000001) */
#define    H10_TX_CSR20r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x0050) /* reg  default(0x7FFFFFB0) */
#define    H10_TX_CSR21r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x0054) /* reg  default(0x00000035) */
#define    H10_TX_CSR22r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x0058) /* reg  default(0x00048000) */
#define    H10_TX_CSR23r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x005C) /* reg  default(0x00000000) */
#define    H10_TX_CSR24r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x0060) /* reg  default(0x000008FF) */
#define    H10_TX_CSR25r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x0064) /* reg  default(0x000201E0) */
#define    H10_TX_CSR26r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x0068) /* reg  default(0x00000000) */
#define    H10_TX_CSR27r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x006C) /* reg  default(0x00000000) */
#define    H10_TX_CSR28r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x0070) /* reg  default(0x00000000) */
#define    H10_TX_CSR29r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x0074) /* reg  default(0x00000000) */
#define    H10_TX_CSR30r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x0078) /* reg  default(0x00004000) */
#define    H10_TX_CSR31r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x007C) /* reg  default(0x000060C0) */
#define    H10_TX_CSR32r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x0080) /* reg  default(0x03E80064) */
#define    H10_TX_CSR33r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x0084) /* reg  default(0x03E803E8) */
#define    H10_TX_CSR34r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x0088) /* reg  default(0x00000000) */
#define    H10_TX_CSR35r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x008C) /* reg  default(0x00000000) */
#define    H10_TX_CSR36r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x0090) /* reg  default(0x0F004500) */
#define    H10_TX_CSR37r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x0094) /* reg  default(0x10004500) */
#define    H10_TX_CSR38r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x0098) /* reg  default(0x10404500) */
#define    H10_TX_CSR39r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x009C) /* reg  default(0x00000000) */
#define    H10_TX_CSR40r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x00A0) /* reg  default(0x00000000) */
#define    H10_TX_CSR41r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x00A4) /* reg  default(0x00000000) */
#define    H10_TX_CSR42r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x00A8) /* reg  default(0x00000000) */
#define    H10_TX_CSR43r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x00AC) /* reg  default(0x00000000) */
#define    H10_TX_CSR44r   ((DS_REG_OFFSET << 20) + TX_BASE + 0x00B0) /* reg  default(0x00000030) */
#define    H10_RX_CSR0r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0000) /* reg  default(0x00000000) */
#define    H10_RX_CSR1r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0004) /* reg  default(0x00000000) */
#define    H10_RX_CSR2r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0008) /* reg  default(0x00000000) */
#define    H10_RX_CSR3r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x000C) /* reg  default(0x00000000) */
#define    H10_RX_CSR4r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0010) /* reg  default(0x00000000) */
#define    H10_RX_CSR5r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0014) /* reg  default(0x00000000) */
#define    H10_RX_CSR6r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0018) /* reg  default(0x00000000) */
#define    H10_RX_CSR7r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x001C) /* reg  default(0x00000000) */
#define    H10_RX_CSR8r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0020) /* reg  default(0x04000000) */
#define    H10_RX_CSR9r    ((DS_REG_OFFSET << 20) + RX_BASE + 0x0024) /* reg  default(0x00000000) */
#define    H10_RX_CSR10r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x0028) /* reg  default(0x00000000) */
#define    H10_RX_CSR11r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x002C) /* reg  default(0x00000000) */
#define    H10_RX_CSR12r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x0030) /* reg  default(0x00000000) */
#define    H10_RX_CSR13r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x0034) /* reg  default(0x00000000) */
#define    H10_RX_CSR14r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x0038) /* reg  default(0x00000000) */
#define    H10_RX_CSR15r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x003C) /* reg  default(0x00000000) */
#define    H10_RX_CSR16r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x0040) /* reg  default(0x003DF450) */
#define    H10_RX_CSR17r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x0044) /* reg  default(0x00000000) */
#define    H10_RX_CSR18r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x0048) /* reg  default(0x081020E1) */
#define    H10_RX_CSR19r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x004C) /* reg  default(0x0C1000F3) */
#define    H10_RX_CSR20r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x0050) /* reg  default(0x0002A096) */
#define    H10_RX_CSR21r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x0054) /* reg  default(0x00000000) */
#define    H10_RX_CSR22r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x0058) /* reg  default(0x81020400) */
#define    H10_RX_CSR23r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x005C) /* reg  default(0x81020400) */
#define    H10_RX_CSR24r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x0060) /* reg  default(0x81020400) */
#define    H10_RX_CSR25r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x0064) /* reg  default(0x81020408) */
#define    H10_RX_CSR26r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x0068) /* reg  default(0x00000052) */
#define    H10_RX_CSR27r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x006C) /* reg  default(0x0000BD2C) */
#define    H10_RX_CSR28r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x0070) /* reg  default(0x20020200) */
#define    H10_RX_CSR29r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x0074) /* reg  default(0x04100C89) */
#define    H10_RX_CSR30r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x0078) /* reg  default(0x00030000) */
#define    H10_RX_CSR31r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x007C) /* reg  default(0x00000000) */
#define    H10_RX_CSR32r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x0080) /* reg  default(0x00000030) */
#define    H10_RX_CSR33r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x0084) /* reg  default(0x00009308) */
#define    H10_RX_CSR34r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x0088) /* reg  default(0x00001000) */
#define    H10_RX_CSR35r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x008C) /* reg  default(0x000000C0) */
#define    H10_RX_CSR36r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x0090) /* reg  default(0x00000000) */
#define    H10_RX_CSR37r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x0094) /* reg  default(0x00000009) */
#define    H10_RX_CSR38r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x0098) /* reg  default(0x00000000) */
#define    H10_RX_CSR39r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x009C) /* reg  default(0x00000000) */
#define    H10_RX_CSR40r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x00A0) /* reg  default(0x00000000) */
#define    H10_RX_CSR41r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x00A4) /* reg  default(0x00000000) */
#define    H10_RX_CSR42r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x00A8) /* reg  default(0x00000000) */
#define    H10_RX_CSR43r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x00AC) /* reg  default(0x00000000) */
#define    H10_RX_CSR44r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x00B0) /* reg  default(0x00000000) */
#define    H10_RX_CSR45r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x00B4) /* reg  default(0x00000000) */
#define    H10_RX_CSR46r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x00B8) /* reg  default(0x000000D8) */
#define    H10_RX_CSR47r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x00BC) /* reg  default(0x00000000) */
#define    H10_RX_CSR48r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x00C0) /* reg  default(0x0300FF0F) */
#define    H10_RX_CSR49r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x00C4) /* reg  default(0x00000032) */
#define    H10_RX_CSR50r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x00C8) /* reg  default(0x00000000) */
#define    H10_RX_CSR51r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x00CC) /* reg  default(0x00000000) */
#define    H10_RX_CSR52r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x00D0) /* reg  default(0x00000000) */
#define    H10_RX_CSR53r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x00D4) /* reg  default(0x00000000) */
#define    H10_RX_CSR54r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x00D8) /* reg  default(0x00000000) */
#define    H10_RX_CSR55r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x00DC) /* reg  default(0x00000000) */
#define    H10_RX_CSR56r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x00E0) /* reg  default(0x00000000) */
#define    H10_RX_CSR57r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x00E4) /* reg  default(0x00000000) */
#define    H10_RX_CSR58r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x00E8) /* reg  default(0x00000000) */
#define    H10_RX_CSR59r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x00EC) /* reg  default(0x00000000) */
#define    H10_RX_CSR60r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x00F0) /* reg  default(0x00001200) */
#define    H10_RX_CSR61r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x00F4) /* reg  default(0x00000000) */
#define    H10_RX_CSR62r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x00F8) /* reg  default(0x00000000) */
#define    H10_RX_CSR63r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x00FC) /* reg  default(0x00000000) */
#define    H10_RX_CSR64r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x0100) /* reg  default(0x03E800FE) */
#define    H10_RX_CSR65r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x0104) /* reg  default(0x7F7F7F7F) */
#define    H10_RX_CSR66r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x0108) /* reg  default(0x7F7F7F7F) */
#define    H10_RX_CSR67r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x010C) /* reg  default(0x00000000) */
#define    H10_RX_CSR68r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x0110) /* reg  default(0x00000000) */
#define    H10_RX_CSR69r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x0114) /* reg  default(0x00000000) */
#define    H10_RX_CSR70r   ((DS_REG_OFFSET << 20) + RX_BASE + 0x0118) /* reg  default(0x00000000) */

/* API */
#define H10_DSAPI_CSR0r     ((DSAPI_REG_OFFSET << 20) + DSAPI_BASE + 0x0)
#define H10_DSAPI_CSR1r     ((DSAPI_REG_OFFSET << 20) + DSAPI_BASE + 0x4)
#define H10_DSAPI_CSR2r     ((DSAPI_REG_OFFSET << 20) + DSAPI_BASE + 0x8)
#define H10_DSAPI_CSR3r     ((DSAPI_REG_OFFSET << 20) + DSAPI_BASE + 0xc)
#define H10_DSAPI_CSR4r     ((DSAPI_REG_OFFSET << 20) + DSAPI_BASE + 0x10)
#define H10_DSAPI_CSR5r     ((DSAPI_REG_OFFSET << 20) + DSAPI_BASE + 0x14)
#define H10_DSAPI_CSR6r     ((DSAPI_REG_OFFSET << 20) + DSAPI_BASE + 0x18)
#define H10_DSAPI_CSR7r     ((DSAPI_REG_OFFSET << 20) + DSAPI_BASE + 0x1c)
#define H10_TOPAPI_CSR0r    ((CSAPI_REG_OFFSET << 20) + TOPAPI_BASE + 0x0)
#define H10_TOPAPI_CSR1r    ((CSAPI_REG_OFFSET << 20) + TOPAPI_BASE + 0x4)
#define H10_CSAPI_CSR0r     ((CSAPI_REG_OFFSET << 20) + CSAPI_BASE + 0x0)
#define H10_CSAPI_CSR1r     ((CSAPI_REG_OFFSET << 20) + CSAPI_BASE + 0x4)
#define H10_CSAPI_CSR2r     ((CSAPI_REG_OFFSET << 20) + CSAPI_BASE + 0x8)
#define H10_ABISTAPI_CSR0r  ((CSAPI_REG_OFFSET << 20) + ABISTAPI_BASE + 0x0)
#define H10_ABISTAPI_CSR1r  ((CSAPI_REG_OFFSET << 20) + ABISTAPI_BASE + 0x4)
#define H10_ABISTAPI_CSR2r  ((CSAPI_REG_OFFSET << 20) + ABISTAPI_BASE + 0x8)
#define H10_ABISTAPI_CSR3r  ((CSAPI_REG_OFFSET << 20) + ABISTAPI_BASE + 0xc)
#define H10_ABISTAPI_CSR4r  ((CSAPI_REG_OFFSET << 20) + ABISTAPI_BASE + 0x10)
#define H10_ABISTAPI_CSR5r  ((CSAPI_REG_OFFSET << 20) + ABISTAPI_BASE + 0x14)
#define H10_ABISTAPI_CSR6r  ((CSAPI_REG_OFFSET << 20) + ABISTAPI_BASE + 0x18)
#define H10_MACROAPI_CSR0r      ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x0)
#define H10_MACROAPI_CSR1r      ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x4)
#define H10_MACROAPI_CSR2r      ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x8)
#define H10_MACROAPI_CSR3r      ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0xc)
#define H10_MACROAPI_CSR4r      ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x10)
#define H10_MACROAPI_CSR5r      ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x14)
#define H10_MACROAPI_CSR6r      ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x18)
#define H10_MACROAPI_CSR7r      ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x1c)
#define H10_MACROAPI_CSR8r      ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x20)
#define H10_MACROAPI_CSR9r      ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x24)
#define H10_MACROAPI_CSR10r     ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x28)
#define H10_MACROAPI_CSR11r     ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x2c)
#define H10_MACROAPI_CSR12r     ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x30)
#define H10_MACROAPI_CSR13r     ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x34)
#define H10_MACROAPI_CSR14r     ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x38)
#define H10_MACROAPI_CSR15r     ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x3c)
#define H10_MACROAPI_CSR16r     ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x40)
#define H10_MACROAPI_CSR17r     ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x44)
#define H10_MACROAPI_CSR18r     ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x48)
#define H10_MACROAPI_CSR19r     ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x4c)
#define H10_MACROAPI_CSR20r     ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x50)
#define H10_MACROAPI_CSR21r     ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x54)
#define H10_MACROAPI_CSR22r     ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x58)
#define H10_MACROAPI_CSR23r     ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x5c)
#define H10_MACROAPI_CSR24r     ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x60)
#define H10_MACROAPI_CSR25r     ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x64)
#define H10_MACROAPI_CSR26r     ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x68)
#define H10_MACROAPI_CSR27r     ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x6c)
#define H10_MACROAPI_CSR28r     ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x70)
#define H10_MACROAPI_CSR29r     ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x74)
#define H10_MACROAPI_CSR30r     ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x78)
#define H10_MACROAPI_CSR31r     ((CSAPI_REG_OFFSET << 20) + MACROAPI_BASE + 0x7c)

#endif
