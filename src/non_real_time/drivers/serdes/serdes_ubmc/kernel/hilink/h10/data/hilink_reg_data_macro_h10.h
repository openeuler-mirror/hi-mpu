// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file contain all reg param
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#ifndef HILINK_REG_DATA_MACRO_H10_H
#define HILINK_REG_DATA_MACRO_H10_H

#include "hilink_reg_data_comm_h10.h"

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

/* filed mask */
#define H10_CP_CSR0_ALLf                        0xffffffff /* reg,default=0x00200060 */
#define H10_PMA_TYPEf                           0x00380000 /* field,bit[21:19],RO,default=0x4 */
#define H10_MACRO_RATEf                         0x00070000 /* field,bit[18:16],RO,default=0x0 */
#define H10_MACRO_TYPEf                         0x0000fc00 /* field,bit[15:10],RO,default=0x00 */
#define H10_MACRO_FOUNDRYf                      0x00000300 /* field,bit[9:8],RO,default=0x0 */
#define H10_MACRO_TECHNODEf                     0x000000e0 /* field,bit[7:5],RO,default=0x3 */
#define H10_MACRO_CPDIGREVf                     0x0000001f /* field,bit[4:0],RO,default=0x00 */
#define H10_CP_CSR1_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H10_TOP_FSM_OPERAND_Lf                  0xffff0000 /* field,bit[31:16],RWW,default=0x0000 */
#define H10_TOP_FSM_OPERAND_Rf                  0x0000ffff /* field,bit[15:0],RWW,default=0x0000 */
#define H10_CP_CSR2_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H10_TOP_FSM_SRAM_OFST_ADDRf             0x03ffc000 /* field,bit[25:14],RW,default=0x000 */
#define H10_TOP_FSM_CSR_OFST_ADDRf              0x00003fff /* field,bit[13:0],RO,default=0x0000 */
#define H10_CP_CSR3_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H10_TOP_FSM_TIMER_EXPf                  0x78000000 /* field,bit[30:27],RW,default=0x0 */
#define H10_TOP_FSM_TIMER_BASEf                 0x07ffe000 /* field,bit[26:13],RW,default=0x0000 */
#define H10_TOP_FSM_STARTf                      0x00001000 /* field,bit[12:12],RWW,default=0x0 */
#define H10_TOP_FSM_START_ADDRf                 0x00000fff /* field,bit[11:0],RW,default=0x000 */
#define H10_CP_CSR4_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H10_TOP_FSM_CALC_RESULTf                0xffffffff /* field,bit[31:0],RO,default=0x00000000 */
#define H10_CP_CSR5_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H10_TOP_FSM_OPERATE_DATAf               0xffffffff /* field,bit[31:0],RO,default=0x00000000 */
#define H10_CP_CSR6_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H10_TOP_FSM_OPERATE_ADDRf               0xfffc0000 /* field,bit[31:18],RO,default=0x0000 */
#define H10_TOP_FSM_CMD_POINTERf                0x00000fff /* field,bit[11:0],RO,default=0x000 */
#define H10_CP_CSR7_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H10_TOP_FSM_OPERATE_MASKf               0xffc00000 /* field,bit[31:22],RO,default=0x000 */
#define H10_TOP_FSM_OPERAND_SELf                0x00200000 /* field,bit[21:21],RO,default=0x0 */
#define H10_TOP_FSM_OPERATORf                   0x001e0000 /* field,bit[20:17],RO,default=0x0 */
#define H10_TOP_FSM_DONEf                       0x00010000 /* field,bit[16:16],RO,default=0x0 */
#define H10_TOP_FSM_CMDf                        0x0000ff00 /* field,bit[15:8],RO,default=0x00 */
#define H10_TOP_FSM_STATUSf                     0x00000030 /* field,bit[5:4],RO,default=0x0 */
#define H10_TOP_FSM_POINTER_ERRORf              0x00000008 /* field,bit[3:3],RC,default=0x0 */
#define H10_TOP_FSM_CMD_ERRORf                  0x00000004 /* field,bit[2:2],RC,default=0x0 */
#define H10_TOP_FSM_APB_SLVERRf                 0x00000001 /* field,bit[0:0],RC,default=0x0 */
#define H10_CP_CSR8_ALLf                        0xffffffff /* reg,default=0x04000000 */
#define H10_TOP_FSM_HOLD_ENf                    0x04000000 /* field,bit[26:26],RWW,default=0x1 */
#define H10_TOP_FSM_STEP_DEBUGf                 0x02000000 /* field,bit[25:25],RW,default=0x0 */
#define H10_TOP_FSM_CLRf                        0x01000000 /* field,bit[24:24],RW,default=0x0 */
#define H10_TOP_FSM_STACK_ADDR1f                0x00fff000 /* field,bit[23:12],RO,default=0x000 */
#define H10_TOP_FSM_STACK_ADDR0f                0x00000fff /* field,bit[11:0],RO ,default=0x000 */
#define H10_CP_CSR9_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H10_TOP_FSM_STACK_ADDR3f                0x00fff000 /* field,bit[23:12],RO,default=0x000 */
#define H10_TOP_FSM_STACK_ADDR2f                0x00000fff /* field,bit[11:0],RO ,default=0x000 */
#define H10_CP_CSR10_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_TOP_FSM_VARIABLE_Af                 0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H10_CP_CSR11_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_TOP_FSM_VARIABLE_Bf                 0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H10_CP_CSR12_ALLf                       0xffffffff /* reg,default=0x00007FF9 */
#define H10_SRAM_MAX_ADDRf                      0x00007ff8 /* field,bit[14:3],RW,default=0xFFF */
#define H10_CORE_FREQf                          0x00000007 /* field,bit[2:0],RW,default=0x1 */
#define H10_CP_CSR13_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_ITFMG_LANEX_RATE_FSM_REQ_ENf        0xff000000 /* field,bit[31:24],RW,default=0x00 */
#define H10_ITFMG_LANEX_POWERDOWN_FSM_REQ_ENf   0x00ff0000 /* field,bit[23:16],RW,default=0x00 */
#define H10_ITFMG_LANEX_RATE_PIN_ENf            0x0000ff00 /* field,bit[15:8],RW,default=0x00 */
#define H10_ITFMG_LANEX_POWERDOWN_PIN_ENf       0x000000ff /* field,bit[7:0],RW,default=0x00 */
#define H10_CP_CSR14_ALLf                       0xffffffff /* reg,default=0x0C000000 */
#define H10_ALL_SLICE_PLLA_REQf                 0x08000000 /* field,bit[27:27],RO,default=0x1 */
#define H10_ALL_SLICE_PLLB_REQf                 0x04000000 /* field,bit[26:26],RO,default=0x1 */
#define H10_ITFMG_LANEX_LINK_MASKf              0x03fc0000 /* field,bit[25:18],RW,default=0x00 */
#define H10_ITFMG_LANEX_WIDTH_PIN_ENf           0x0003fc00 /* field,bit[17:10],RW,default=0x00 */
#define H10_ITFMG_LANEX_PHY_MODE_PIN_ENf        0x000003fc /* field,bit[9:2],RW,default=0x00 */
#define H10_ITFMG_TXRX_FSM_ACKf                 0x00000002 /* field,bit[1:1],RO,default=0x0 */
#define H10_ITFMG_TXRX_FSM_REQ_ENf              0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H10_CP_CSR15_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_ITFMG_LANE0_POWERDOWNf              0xf0000000 /* field,bit[31:28],RW,default=0x0 */
#define H10_ITFMG_LANE1_POWERDOWNf              0x0f000000 /* field,bit[27:24],RW,default=0x0 */
#define H10_ITFMG_LANE2_POWERDOWNf              0x00f00000 /* field,bit[23:20],RW,default=0x0 */
#define H10_ITFMG_LANE3_POWERDOWNf              0x000f0000 /* field,bit[19:16],RW,default=0x0 */
#define H10_ITFMG_LANE4_POWERDOWNf              0x0000f000 /* field,bit[15:12],RW,default=0x0 */
#define H10_ITFMG_LANE5_POWERDOWNf              0x00000f00 /* field,bit[11:8],RW,default=0x0 */
#define H10_ITFMG_LANE6_POWERDOWNf              0x000000f0 /* field,bit[7:4],RW,default=0x0 */
#define H10_ITFMG_LANE7_POWERDOWNf              0x0000000f /* field,bit[3:0],RW,default=0x0 */
#define H10_CP_CSR16_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_ITFMG_LANE0_POWERDOWN_STATUSf       0xf0000000 /* field,bit[31:28],RO,default=0x0 */
#define H10_ITFMG_LANE1_POWERDOWN_STATUSf       0x0f000000 /* field,bit[27:24],RO,default=0x0 */
#define H10_ITFMG_LANE2_POWERDOWN_STATUSf       0x00f00000 /* field,bit[23:20],RO,default=0x0 */
#define H10_ITFMG_LANE3_POWERDOWN_STATUSf       0x000f0000 /* field,bit[19:16],RO,default=0x0 */
#define H10_ITFMG_LANE4_POWERDOWN_STATUSf       0x0000f000 /* field,bit[15:12],RO,default=0x0 */
#define H10_ITFMG_LANE5_POWERDOWN_STATUSf       0x00000f00 /* field,bit[11:8],RO,default=0x0 */
#define H10_ITFMG_LANE6_POWERDOWN_STATUSf       0x000000f0 /* field,bit[7:4],RO,default=0x0 */
#define H10_ITFMG_LANE7_POWERDOWN_STATUSf       0x0000000f /* field,bit[3:0],RO,default=0x0 */
#define H10_CP_CSR17_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_ITFMG_LANE0_POWERDOWN_PIN_STATUSf   0xf0000000 /* field,bit[31:28],RO,default=0x0 */
#define H10_ITFMG_LANE1_POWERDOWN_PIN_STATUSf   0x0f000000 /* field,bit[27:24],RO,default=0x0 */
#define H10_ITFMG_LANE2_POWERDOWN_PIN_STATUSf   0x00f00000 /* field,bit[23:20],RO,default=0x0 */
#define H10_ITFMG_LANE3_POWERDOWN_PIN_STATUSf   0x000f0000 /* field,bit[19:16],RO,default=0x0 */
#define H10_ITFMG_LANE4_POWERDOWN_PIN_STATUSf   0x0000f000 /* field,bit[15:12],RO,default=0x0 */
#define H10_ITFMG_LANE5_POWERDOWN_PIN_STATUSf   0x00000f00 /* field,bit[11:8],RO,default=0x0 */
#define H10_ITFMG_LANE6_POWERDOWN_PIN_STATUSf   0x000000f0 /* field,bit[7:4],RO,default=0x0 */
#define H10_ITFMG_LANE7_POWERDOWN_PIN_STATUSf   0x0000000f /* field,bit[3:0],RO,default=0x0 */
#define H10_CP_CSR18_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_ITFMG_LANE_RATE_ALLf                0x00ffffff /* field,bit[23:0],RW,default=0x0 */
#define H10_ITFMG_LANE0_RATEf                   0x00e00000 /* field,bit[23:21],RW,default=0x0 */
#define H10_ITFMG_LANE1_RATEf                   0x001c0000 /* field,bit[20:18],RW,default=0x0 */
#define H10_ITFMG_LANE2_RATEf                   0x00038000 /* field,bit[17:15],RW,default=0x0 */
#define H10_ITFMG_LANE3_RATEf                   0x00007000 /* field,bit[14:12],RW,default=0x0 */
#define H10_ITFMG_LANE4_RATEf                   0x00000e00 /* field,bit[11:9],RW,default=0x0 */
#define H10_ITFMG_LANE5_RATEf                   0x000001c0 /* field,bit[8:6],RW,default=0x0 */
#define H10_ITFMG_LANE6_RATEf                   0x00000038 /* field,bit[5:3],RW,default=0x0 */
#define H10_ITFMG_LANE7_RATEf                   0x00000007 /* field,bit[2:0],RW,default=0x0 */
#define H10_CP_CSR19_ALLf                       0xffffffff /* reg,default=0x01000000 */
#define H10_ITFMG_LANE0_RATE_STATUSf            0x00e00000 /* field,bit[23:21],RO,default=0x0 */
#define H10_ITFMG_LANE1_RATE_STATUSf            0x001c0000 /* field,bit[20:18],RO,default=0x0 */
#define H10_ITFMG_LANE2_RATE_STATUSf            0x00038000 /* field,bit[17:15],RO,default=0x0 */
#define H10_ITFMG_LANE3_RATE_STATUSf            0x00007000 /* field,bit[14:12],RO,default=0x0 */
#define H10_ITFMG_LANE4_RATE_STATUSf            0x00000e00 /* field,bit[11:9],RO,default=0x0 */
#define H10_ITFMG_LANE5_RATE_STATUSf            0x000001c0 /* field,bit[8:6],RO,default=0x0 */
#define H10_ITFMG_LANE6_RATE_STATUSf            0x00000038 /* field,bit[5:3],RO,default=0x0 */
#define H10_ITFMG_LANE7_RATE_STATUSf            0x00000007 /* field,bit[2:0],RO,default=0x0 */
#define H10_CP_CSR20_ALLf                       0xffffffff /* reg,default=0x01000000 */
#define H10_ITFMG_LANE0_RATE_PIN_STATUSf        0x00e00000 /* field,bit[23:21],RO,default=0x0 */
#define H10_ITFMG_LANE1_RATE_PIN_STATUSf        0x001c0000 /* field,bit[20:18],RO,default=0x0 */
#define H10_ITFMG_LANE2_RATE_PIN_STATUSf        0x00038000 /* field,bit[17:15],RO,default=0x0 */
#define H10_ITFMG_LANE3_RATE_PIN_STATUSf        0x00007000 /* field,bit[14:12],RO,default=0x0 */
#define H10_ITFMG_LANE4_RATE_PIN_STATUSf        0x00000e00 /* field,bit[11:9],RO,default=0x0 */
#define H10_ITFMG_LANE5_RATE_PIN_STATUSf        0x000001c0 /* field,bit[8:6],RO,default=0x0 */
#define H10_ITFMG_LANE6_RATE_PIN_STATUSf        0x00000038 /* field,bit[5:3],RO,default=0x0 */
#define H10_ITFMG_LANE7_RATE_PIN_STATUSf        0x00000007 /* field,bit[2:0],RO,default=0x0 */
#define H10_CP_CSR21_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_ITFMG_LANE_WIDTH_ALLf               0x0000ffff /* field,bit[15:0],RW,default=0x0 */
#define H10_ITFMG_LANE0_WIDTHf                  0x0000c000 /* field,bit[15:14],RW,default=0x0 */
#define H10_ITFMG_LANE1_WIDTHf                  0x00003000 /* field,bit[13:12],RW,default=0x0 */
#define H10_ITFMG_LANE2_WIDTHf                  0x00000c00 /* field,bit[11:10],RW,default=0x0 */
#define H10_ITFMG_LANE3_WIDTHf                  0x00000300 /* field,bit[9:8],RW,default=0x0 */
#define H10_ITFMG_LANE4_WIDTHf                  0x000000c0 /* field,bit[7:6],RW,default=0x0 */
#define H10_ITFMG_LANE5_WIDTHf                  0x00000030 /* field,bit[5:4],RW,default=0x0 */
#define H10_ITFMG_LANE6_WIDTHf                  0x0000000c /* field,bit[3:2],RW,default=0x0 */
#define H10_ITFMG_LANE7_WIDTHf                  0x00000003 /* field,bit[1:0],RW,default=0x0 */
#define H10_CP_CSR22_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_ITFMG_LANE0_WIDTH_STATUSf           0xc0000000 /* field,bit[31:30],RO,default=0x0 */
#define H10_ITFMG_LANE1_WIDTH_STATUSf           0x30000000 /* field,bit[29:28],RO,default=0x0 */
#define H10_ITFMG_LANE2_WIDTH_STATUSf           0x0c000000 /* field,bit[27:26],RO,default=0x0 */
#define H10_ITFMG_LANE3_WIDTH_STATUSf           0x03000000 /* field,bit[25:24],RO,default=0x0 */
#define H10_ITFMG_LANE4_WIDTH_STATUSf           0x00c00000 /* field,bit[23:22],RO,default=0x0 */
#define H10_ITFMG_LANE5_WIDTH_STATUSf           0x00300000 /* field,bit[21:20],RO,default=0x0 */
#define H10_ITFMG_LANE6_WIDTH_STATUSf           0x000c0000 /* field,bit[19:18],RO,default=0x0 */
#define H10_ITFMG_LANE7_WIDTH_STATUSf           0x00030000 /* field,bit[17:16],RO,default=0x0 */
#define H10_ITFMG_LANE0_WIDTH_PIN_STATUSf       0x0000c000 /* field,bit[15:14],RO,default=0x0 */
#define H10_ITFMG_LANE1_WIDTH_PIN_STATUSf       0x00003000 /* field,bit[13:12],RO,default=0x0 */
#define H10_ITFMG_LANE2_WIDTH_PIN_STATUSf       0x00000c00 /* field,bit[11:10],RO,default=0x0 */
#define H10_ITFMG_LANE3_WIDTH_PIN_STATUSf       0x00000300 /* field,bit[9:8],RO,default=0x0 */
#define H10_ITFMG_LANE4_WIDTH_PIN_STATUSf       0x000000c0 /* field,bit[7:6],RO,default=0x0 */
#define H10_ITFMG_LANE5_WIDTH_PIN_STATUSf       0x00000030 /* field,bit[5:4],RO,default=0x0 */
#define H10_ITFMG_LANE6_WIDTH_PIN_STATUSf       0x0000000c /* field,bit[3:2],RO,default=0x0 */
#define H10_ITFMG_LANE7_WIDTH_PIN_STATUSf       0x00000003 /* field,bit[1:0],RO,default=0x0 */
#define H10_CP_CSR23_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_ITFMG_LANE0_PHY_MODEf               0xf0000000 /* field,bit[31:28],RW,default=0x0 */
#define H10_ITFMG_LANE1_PHY_MODEf               0x0f000000 /* field,bit[27:24],RW,default=0x0 */
#define H10_ITFMG_LANE2_PHY_MODEf               0x00f00000 /* field,bit[23:20],RW,default=0x0 */
#define H10_ITFMG_LANE3_PHY_MODEf               0x000f0000 /* field,bit[19:16],RW,default=0x0 */
#define H10_ITFMG_LANE4_PHY_MODEf               0x0000f000 /* field,bit[15:12],RW,default=0x0 */
#define H10_ITFMG_LANE5_PHY_MODEf               0x00000f00 /* field,bit[11:8],RW,default=0x0 */
#define H10_ITFMG_LANE6_PHY_MODEf               0x000000f0 /* field,bit[7:4],RW,default=0x0 */
#define H10_ITFMG_LANE7_PHY_MODEf               0x0000000f /* field,bit[3:0],RW,default=0x0 */
#define H10_CP_CSR24_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_ITFMG_LANE0_PHY_MODE_PIN_STATUSf    0xf0000000 /* field,bit[31:28],RO,default=0x0 */
#define H10_ITFMG_LANE1_PHY_MODE_PIN_STATUSf    0x0f000000 /* field,bit[27:24],RO,default=0x0 */
#define H10_ITFMG_LANE2_PHY_MODE_PIN_STATUSf    0x00f00000 /* field,bit[23:20],RO,default=0x0 */
#define H10_ITFMG_LANE3_PHY_MODE_PIN_STATUSf    0x000f0000 /* field,bit[19:16],RO,default=0x0 */
#define H10_ITFMG_LANE4_PHY_MODE_PIN_STATUSf    0x0000f000 /* field,bit[15:12],RO,default=0x0 */
#define H10_ITFMG_LANE5_PHY_MODE_PIN_STATUSf    0x00000f00 /* field,bit[11:8],RO,default=0x0 */
#define H10_ITFMG_LANE6_PHY_MODE_PIN_STATUSf    0x000000f0 /* field,bit[7:4],RO,default=0x0 */
#define H10_ITFMG_LANE7_PHY_MODE_PIN_STATUSf    0x0000000f /* field,bit[3:0],RO,default=0x0 */
#define H10_CP_CSR25_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_ITFMG_LANE0_PHY_MODE_STATUSf        0xf0000000 /* field,bit[31:28],RO,default=0x0 */
#define H10_ITFMG_LANE1_PHY_MODE_STATUSf        0x0f000000 /* field,bit[27:24],RO,default=0x0 */
#define H10_ITFMG_LANE2_PHY_MODE_STATUSf        0x00f00000 /* field,bit[23:20],RO,default=0x0 */
#define H10_ITFMG_LANE3_PHY_MODE_STATUSf        0x000f0000 /* field,bit[19:16],RO,default=0x0 */
#define H10_ITFMG_LANE4_PHY_MODE_STATUSf        0x0000f000 /* field,bit[15:12],RO,default=0x0 */
#define H10_ITFMG_LANE5_PHY_MODE_STATUSf        0x00000f00 /* field,bit[11:8],RO,default=0x0 */
#define H10_ITFMG_LANE6_PHY_MODE_STATUSf        0x000000f0 /* field,bit[7:4],RO,default=0x0 */
#define H10_ITFMG_LANE7_PHY_MODE_STATUSf        0x0000000f /* field,bit[3:0],RO,default=0x0 */
#define H10_CP_CSR26_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_ITFMG_PLL_FSM_REQ_ENf               0x01000000 /* field,bit[24:24],RW,default=0x0 */
#define H10_ITFMG_TOP_FSM_RATE_SW_ADDRf         0x00fff000 /* field,bit[23:12],RW,default=0x000 */
#define H10_ITFMG_TOP_FSM_PWR_SW_ADDRf          0x00000fff /* field,bit[11:0],RW,default=0x000 */
#define H10_CP_CSR27_ALLf                       0xffffffff /* reg,default=0x00000005 */
#define H10_PCS_WAIT_TIMER_THf                  0x00000007 /* field,bit[2:0],RW,default=0x5 */
#define H10_CP_CSR28_ALLf                       0xffffffff /* reg,default=0x00000005 */
#define H10_MCU_CLK_ENf                         0x00000008 /* field,bit[3:3],RW,default=0x0 */
#define H10_TOP_FSM_CLK_ENf                     0x00000004 /* field,bit[2:2],RW,default=0x1 */
#define H10_MCU_SOFT_RSTNf                      0x00000002 /* field,bit[1:1],RW,default=0x0 */
#define H10_TOP_FSM_SOFT_RSTNf                  0x00000001 /* field,bit[0:0],RW,default=0x1 */
#define H10_CP_CSR29_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_TX7_SOFT_INT_STATUSf                0x80000000 /* field,bit[31],WC,default=0x0 */
#define H10_TX7_FSM_INTf                        0x40000000 /* field,bit[30],WC,default=0x0 */
#define H10_TX7_FFE_INTf                        0x20000000 /* field,bit[29],WC,default=0x0 */
#define H10_TX6_SOFT_INT_STATUSf                0x10000000 /* field,bit[28],WC,default=0x0 */
#define H10_TX6_FSM_INTf                        0x08000000 /* field,bit[27],WC,default=0x0 */
#define H10_TX6_FFE_INTf                        0x04000000 /* field,bit[26],WC,default=0x0 */
#define H10_TX5_SOFT_INT_STATUSf                0x02000000 /* field,bit[25],WC,default=0x0 */
#define H10_TX5_FSM_INTf                        0x01000000 /* field,bit[24],WC,default=0x0 */
#define H10_TX5_FFE_INTf                        0x00800000 /* field,bit[23],WC,default=0x0 */
#define H10_TX4_SOFT_INT_STATUSf                0x00400000 /* field,bit[22],WC,default=0x0 */
#define H10_TX4_FSM_INTf                        0x00200000 /* field,bit[21],WC,default=0x0 */
#define H10_TX4_FFE_INTf                        0x00100000 /* field,bit[20],WC,default=0x0 */
#define H10_TX3_SOFT_INT_STATUSf                0x00080000 /* field,bit[19],WC,default=0x0 */
#define H10_TX3_FSM_INTf                        0x00040000 /* field,bit[18],WC,default=0x0 */
#define H10_TX3_FFE_INTf                        0x00020000 /* field,bit[17],WC,default=0x0 */
#define H10_TX2_SOFT_INT_STATUSf                0x00010000 /* field,bit[16],WC,default=0x0 */
#define H10_TX2_FSM_INTf                        0x00008000 /* field,bit[15],WC,default=0x0 */
#define H10_TX2_FFE_INTf                        0x00004000 /* field,bit[14],WC,default=0x0 */
#define H10_TX1_SOFT_INT_STATUSf                0x00002000 /* field,bit[13],WC,default=0x0 */
#define H10_TX1_FSM_INTf                        0x00001000 /* field,bit[12],WC,default=0x0 */
#define H10_TX1_FFE_INTf                        0x00000800 /* field,bit[11],WC,default=0x0 */
#define H10_TX0_SOFT_INT_STATUSf                0x00000400 /* field,bit[10],WC,default=0x0 */
#define H10_TX0_FSM_INTf                        0x00000200 /* field,bit[9],WC,default=0x0 */
#define H10_TX0_FFE_INTf                        0x00000100 /* field,bit[8],WC,default=0x0 */
#define H10_CP_SOFT_INT_STATUSf                 0x00000080 /* field,bit[7],WC,default=0x0 */
#define H10_CP_FSM_INTf                         0x00000040 /* field,bit[6],WC,default=0x0 */
#define H10_CS_SOFT_INT_STATUSf                 0x00000020 /* field,bit[5],WC,default=0x0 */
#define H10_CS_PLLB_AFC_FAIL_INTf               0x00000010 /* field,bit[4],WC,default=0x0 */
#define H10_CS_PLLA_AFC_FAIL_INTf               0x00000008 /* field,bit[3],WC,default=0x0 */
#define H10_CS_PLLB_LOCK2UNLOCK_INTf            0x00000004 /* field,bit[2],WC,default=0x0 */
#define H10_CS_PLLA_LOCK2UNLOCK_INTf            0x00000002 /* field,bit[1],WC,default=0x0 */
#define H10_CS_CALIB_GCAL_INTf                  0x00000001 /* field,bit[0],WC,default=0x0 */
#define H10_CP_CSR30_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RX7_SOFT_INT_STATUSf                0x80000000 /* field,bit[31],WC,default=0x0 */
#define H10_RX7_CALIB_INTf                      0x40000000 /* field,bit[30],WC,default=0x0 */
#define H10_RX7_EYE_INTf                        0x20000000 /* field,bit[29],WC,default=0x0 */
#define H10_RX7_FSM_INTf                        0x10000000 /* field,bit[28],WC,default=0x0 */
#define H10_RX6_SOFT_INT_STATUSf                0x08000000 /* field,bit[27],WC,default=0x0 */
#define H10_RX6_CALIB_INTf                      0x04000000 /* field,bit[26],WC,default=0x0 */
#define H10_RX6_EYE_INTf                        0x02000000 /* field,bit[25],WC,default=0x0 */
#define H10_RX6_FSM_INTf                        0x01000000 /* field,bit[24],WC,default=0x0 */
#define H10_RX5_SOFT_INT_STATUSf                0x00800000 /* field,bit[23],WC,default=0x0 */
#define H10_RX5_CALIB_INTf                      0x00400000 /* field,bit[22],WC,default=0x0 */
#define H10_RX5_EYE_INTf                        0x00200000 /* field,bit[21],WC,default=0x0 */
#define H10_RX5_FSM_INTf                        0x00100000 /* field,bit[20],WC,default=0x0 */
#define H10_RX4_SOFT_INT_STATUSf                0x00080000 /* field,bit[19],WC,default=0x0 */
#define H10_RX4_CALIB_INTf                      0x00040000 /* field,bit[18],WC,default=0x0 */
#define H10_RX4_EYE_INTf                        0x00020000 /* field,bit[17],WC,default=0x0 */
#define H10_RX4_FSM_INTf                        0x00010000 /* field,bit[16],WC,default=0x0 */
#define H10_RX3_SOFT_INT_STATUSf                0x00008000 /* field,bit[15],WC,default=0x0 */
#define H10_RX3_CALIB_INTf                      0x00004000 /* field,bit[14],WC,default=0x0 */
#define H10_RX3_EYE_INTf                        0x00002000 /* field,bit[13],WC,default=0x0 */
#define H10_RX3_FSM_INTf                        0x00001000 /* field,bit[12],WC,default=0x0 */
#define H10_RX2_SOFT_INT_STATUSf                0x00000800 /* field,bit[11],WC,default=0x0 */
#define H10_RX2_CALIB_INTf                      0x00000400 /* field,bit[10],WC,default=0x0 */
#define H10_RX2_EYE_INTf                        0x00000200 /* field,bit[9],WC,default=0x0 */
#define H10_RX2_FSM_INTf                        0x00000100 /* field,bit[8],WC,default=0x0 */
#define H10_RX1_SOFT_INT_STATUSf                0x00000080 /* field,bit[7],WC,default=0x0 */
#define H10_RX1_CALIB_INTf                      0x00000040 /* field,bit[6],WC,default=0x0 */
#define H10_RX1_EYE_INTf                        0x00000020 /* field,bit[5],WC,default=0x0 */
#define H10_RX1_FSM_INTf                        0x00000010 /* field,bit[4],WC,default=0x0 */
#define H10_RX0_SOFT_INT_STATUSf                0x00000008 /* field,bit[3],WC,default=0x0 */
#define H10_RX0_CALIB_INTf                      0x00000004 /* field,bit[2],WC,default=0x0 */
#define H10_RX0_EYE_INTf                        0x00000002 /* field,bit[1],WC,default=0x0 */
#define H10_RX0_FSM_INTf                        0x00000001 /* field,bit[0],WC,default=0x0 */
#define H10_CP_CSR31_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_MCU_WDOG_INTf                       0x00000001 /* field,bit[0],WC,default=0x0 */
#define H10_CP_CSR32_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_TX7_SOFT_INT_MASKf                  0x80000000 /* field,bit[31],RW,default=0x0 */
#define H10_TX7_FSM_INT_MASKf                   0x40000000 /* field,bit[30],RW,default=0x0 */
#define H10_TX7_FFE_INT_MASKf                   0x20000000 /* field,bit[29],RW,default=0x0 */
#define H10_TX6_SOFT_INT_MASKf                  0x10000000 /* field,bit[28],RW,default=0x0 */
#define H10_TX6_FSM_INT_MASKf                   0x08000000 /* field,bit[27],RW,default=0x0 */
#define H10_TX6_FFE_INT_MASKf                   0x04000000 /* field,bit[26],RW,default=0x0 */
#define H10_TX5_SOFT_INT_MASKf                  0x02000000 /* field,bit[25],RW,default=0x0 */
#define H10_TX5_FSM_INT_MASKf                   0x01000000 /* field,bit[24],RW,default=0x0 */
#define H10_TX5_FFE_INT_MASKf                   0x00800000 /* field,bit[23],RW,default=0x0 */
#define H10_TX4_SOFT_INT_MASKf                  0x00400000 /* field,bit[22],RW,default=0x0 */
#define H10_TX4_FSM_INT_MASKf                   0x00200000 /* field,bit[21],RW,default=0x0 */
#define H10_TX4_FFE_INT_MASKf                   0x00100000 /* field,bit[20],RW,default=0x0 */
#define H10_TX3_SOFT_INT_MASKf                  0x00080000 /* field,bit[19],RW,default=0x0 */
#define H10_TX3_FSM_INT_MASKf                   0x00040000 /* field,bit[18],RW,default=0x0 */
#define H10_TX3_FFE_INT_MASKf                   0x00020000 /* field,bit[17],RW,default=0x0 */
#define H10_TX2_SOFT_INT_MASKf                  0x00010000 /* field,bit[16],RW,default=0x0 */
#define H10_TX2_FSM_INT_MASKf                   0x00008000 /* field,bit[15],RW,default=0x0 */
#define H10_TX2_FFE_INT_MASKf                   0x00004000 /* field,bit[14],RW,default=0x0 */
#define H10_TX1_SOFT_INT_MASKf                  0x00002000 /* field,bit[13],RW,default=0x0 */
#define H10_TX1_FSM_INT_MASKf                   0x00001000 /* field,bit[12],RW,default=0x0 */
#define H10_TX1_FFE_INT_MASKf                   0x00000800 /* field,bit[11],RW,default=0x0 */
#define H10_TX0_SOFT_INT_MASKf                  0x00000400 /* field,bit[10],RW,default=0x0 */
#define H10_TX0_FSM_INT_MASKf                   0x00000200 /* field,bit[9],RW,default=0x0 */
#define H10_TX0_FFE_INT_MASKf                   0x00000100 /* field,bit[8],RW,default=0x0 */
#define H10_CP_SOFT_INT_MASKf                   0x00000080 /* field,bit[7],RW,default=0x0 */
#define H10_CP_FSM_INT_MASKf                    0x00000040 /* field,bit[6],RW,default=0x0 */
#define H10_CS_SOFT_INT_MASKf                   0x00000020 /* field,bit[5],RW,default=0x0 */
#define H10_CS_PLLB_AFC_FAIL_INT_MASKf          0x00000010 /* field,bit[4],RW,default=0x0 */
#define H10_CS_PLLA_AFC_FAIL_INT_MASKf          0x00000008 /* field,bit[3],RW,default=0x0 */
#define H10_CS_PLLB_LOCK2UNLOCK_INT_MASKf       0x00000004 /* field,bit[2],RW,default=0x0 */
#define H10_CS_PLLA_LOCK2UNLOCK_INT_MASKf       0x00000002 /* field,bit[1],RW,default=0x0 */
#define H10_CS_CALIB_GCAL_INT_MASKf             0x00000001 /* field,bit[0],RW,default=0x0 */
#define H10_CP_CSR33_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RX7_SOFT_INT_MASKf                  0x80000000 /* field,bit[31],RW,default=0x0 */
#define H10_RX7_CALIB_INT_MASKf                 0x40000000 /* field,bit[30],RW,default=0x0 */
#define H10_RX7_EYE_INT_MASKf                   0x20000000 /* field,bit[29],RW,default=0x0 */
#define H10_RX7_FSM_INT_MASKf                   0x10000000 /* field,bit[28],RW,default=0x0 */
#define H10_RX6_SOFT_INT_MASKf                  0x08000000 /* field,bit[27],RW,default=0x0 */
#define H10_RX6_CALIB_INT_MASKf                 0x04000000 /* field,bit[26],RW,default=0x0 */
#define H10_RX6_EYE_INT_MASKf                   0x02000000 /* field,bit[25],RW,default=0x0 */
#define H10_RX6_FSM_INT_MASKf                   0x01000000 /* field,bit[24],RW,default=0x0 */
#define H10_RX5_SOFT_INT_MASKf                  0x00800000 /* field,bit[23],RW,default=0x0 */
#define H10_RX5_CALIB_INT_MASKf                 0x00400000 /* field,bit[22],RW,default=0x0 */
#define H10_RX5_EYE_INT_MASKf                   0x00200000 /* field,bit[21],RW,default=0x0 */
#define H10_RX5_FSM_INT_MASKf                   0x00100000 /* field,bit[20],RW,default=0x0 */
#define H10_RX4_SOFT_INT_MASKf                  0x00080000 /* field,bit[19],RW,default=0x0 */
#define H10_RX4_CALIB_INT_MASKf                 0x00040000 /* field,bit[18],RW,default=0x0 */
#define H10_RX4_EYE_INT_MASKf                   0x00020000 /* field,bit[17],RW,default=0x0 */
#define H10_RX4_FSM_INT_MASKf                   0x00010000 /* field,bit[16],RW,default=0x0 */
#define H10_RX3_SOFT_INT_MASKf                  0x00008000 /* field,bit[15],RW,default=0x0 */
#define H10_RX3_CALIB_INT_MASKf                 0x00004000 /* field,bit[14],RW,default=0x0 */
#define H10_RX3_EYE_INT_MASKf                   0x00002000 /* field,bit[13],RW,default=0x0 */
#define H10_RX3_FSM_INT_MASKf                   0x00001000 /* field,bit[12],RW,default=0x0 */
#define H10_RX2_SOFT_INT_MASKf                  0x00000800 /* field,bit[11],RW,default=0x0 */
#define H10_RX2_CALIB_INT_MASKf                 0x00000400 /* field,bit[10],RW,default=0x0 */
#define H10_RX2_EYE_INT_MASKf                   0x00000200 /* field,bit[9],RW,default=0x0 */
#define H10_RX2_FSM_INT_MASKf                   0x00000100 /* field,bit[8],RW,default=0x0 */
#define H10_RX1_SOFT_INT_MASKf                  0x00000080 /* field,bit[7],RW,default=0x0 */
#define H10_RX1_CALIB_INT_MASKf                 0x00000040 /* field,bit[6],RW,default=0x0 */
#define H10_RX1_EYE_INT_MASKf                   0x00000020 /* field,bit[5],RW,default=0x0 */
#define H10_RX1_FSM_INT_MASKf                   0x00000010 /* field,bit[4],RW,default=0x0 */
#define H10_RX0_SOFT_INT_MASKf                  0x00000008 /* field,bit[3],RW,default=0x0 */
#define H10_RX0_CALIB_INT_MASKf                 0x00000004 /* field,bit[2],RW,default=0x0 */
#define H10_RX0_EYE_INT_MASKf                   0x00000002 /* field,bit[1],RW,default=0x0 */
#define H10_RX0_FSM_INT_MASKf                   0x00000001 /* field,bit[0],RW,default=0x0 */
#define H10_CP_CSR34_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_MCU_WDOG_INT_MASKf                  0x00000001 /* field,bit[0],RW,default=0x0 */
#define H10_CP_CSR35_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_CP_SOFT_INTf                        0x00000002 /* field,bit[1:1],RW,default=0x0 */
#define H10_PMA_INTf                            0x00000001 /* field,bit[0:0],RO,default=0x0 */
#define H10_CP_CSR36_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_CP_DIG_SPARE0f                      0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H10_CP_CSR37_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_CP_DIG_SPARE1f                      0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H10_CP_CSR38_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_CP_DIG_SPARE2f                      0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H10_CP_CSR40_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_TOP_ITFMG_CURR_MASTERf              0x001fffff /* field,bit[20:0],RO,default=0x000000 */
#define H10_CS_CSR0_ALLf                        0xffffffff /* reg,default=0x00000002 */
#define H10_ATB_PIN_SELf                        0x0e000000 /* field,bit[27:25],RW,default=0x0 */
#define H10_BGBUF_SRCFOLLOW_SELf                0x00200000 /* field,bit[21:21],RW,default=0x0 */
#define H10_CS_ANA_IDf                          0x00007e00 /* field,bit[14:9],RO,default=0x00 */
#define H10_CS_SPARE1f                          0x000001fe /* field,bit[8:1],RW,default=0x01 */
#define H10_CS_TXDRV_SLICE_ENf                  0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H10_CS_CSR1_ALLf                        0xffffffff /* reg,default=0x00C8C000 */
#define H10_CS_SPAREXf                          0xff000000 /* field,bit[31:24],RW,default=0x00 */
#define H10_CS_TXDRV_DN_CALf                    0x00f00000 /* field,bit[23:20],RW,default=0xC */
#define H10_CS_TXDRV_SLICE_OPENf                0x00080000 /* field,bit[19:19],RW,default=0x1 */
#define H10_CS_TXDRV_SLICE_SHORTf               0x00040000 /* field,bit[18:18],RW,default=0x0 */
#define H10_CS_TXDRV_UPB_CALf                   0x0003c000 /* field,bit[17:14],RW,default=0x3 */
#define H10_CSBIASMST_ATB_SELf                  0x000003f0 /* field,bit[9:4],RW,default=0x00 */
#define H10_CSBIASMST_ICC_IGENBPSf              0x0000000c /* field,bit[3:2],RW,default=0x0 */
#define H10_CS_CSR2_ALLf                        0xffffffff /* reg,default=0x040D6000 */
#define H10_CSBIASMST_ICV_IGENBPSf              0xc0000000 /* field,bit[31:30],RW,default=0x0 */
#define H10_CSBIASMST_SPAREf                    0x38000000 /* field,bit[29:27],RW,default=0x0 */
#define H10_CSBIASMST_VBG_BYPASSBf              0x04000000 /* field,bit[26:26],RW,default=0x1 */
#define H10_CSBIASMST_VBG_CHOPCLK_MODEf         0x02000000 /* field,bit[25:25],RW,default=0x0 */
#define H10_CSBIASMST_VBG_DEMCLK_MODEf          0x01000000 /* field,bit[24:24],RW,default=0x0 */
#define H10_CSBIASMST_VBG_ENB_CHOPf             0x00800000 /* field,bit[23:23],RW,default=0x0 */
#define H10_CSBIASMST_VBG_ENB_DEMf              0x00400000 /* field,bit[22:22],RW,default=0x0 */
#define H10_CSBIASMST_VBG_FORCE_STUPf           0x00200000 /* field,bit[21:21],RW,default=0x0 */
#define H10_CSBIASMST_VBG_LEVEL_DECf            0x001c0000 /* field,bit[20:18],RW,default=0x3 */
#define H10_CSBIASMST_VBG_RSTBf                 0x00010000 /* field,bit[16:16],RW,default=0x1 */
#define H10_CSBIASMST_VBG_TCADJ_DECf            0x0000e000 /* field,bit[15:13],RW,default=0x3 */
#define H10_CS_CSR3_ALLf                        0xffffffff /* reg,default=0x00000008 */
#define H10_CSREG_PLLA_VREFGEN_CONTROLf         0x80000000 /* field,bit[31:31],RW,default=0x0 */
#define H10_CSREG_PLLB_VREFGEN_CONTROLf         0x00200000 /* field,bit[21:21],RW,default=0x0 */
#define H10_CTB_CTRLf                           0x001f0000 /* field,bit[20:16],RW,default=0x00 */
#define H10_CTB_LOCAL_SELf                      0x00008000 /* field,bit[15:15],RW,default=0x0 */
#define H10_HVCC_HVCC12_ATB_CTRLf               0x00000030 /* field,bit[5:4],RW,default=0x0 */
#define H10_PLL_SELf                            0x0000000c /* field,bit[3:2],RW,default=0x2 */
#define H10_CS_CSR4_ALLf                        0xffffffff /* reg,default=0x00360408 */
#define H10_PLLA_MDIV66_SELf                    0x30000000 /* field,bit[29:28],RW,default=0x0 */
#define H10_PLLA_KA_DIVf                        0x0c000000 /* field,bit[27:26],RW,default=0x0 */
#define H10_PLLA_KB_DIVf                        0x01e00000 /* field,bit[24:21],RW,default=0x1 */
#define H10_PLLA_KF_DIVf                        0x00100000 /* field,bit[20:20],RW,default=0x1 */
#define H10_PLLA_KSf                            0x000c0000 /* field,bit[19:18],RW,default=0x1 */
#define H10_PLLA_KS66Bf                         0x00030000 /* field,bit[17:16],RW,default=0x2 */
#define H10_PLLA_MDIV_SELf                      0x00003000 /* field,bit[13:12],RW,default=0x0 */
#define H10_PLLA_REFDIV_SELf                    0x00000c00 /* field,bit[11:10],RW,default=0x1 */
#define H10_PLLA_TDC_ALLHIf                     0x00000200 /* field,bit[9:9],RW,default=0x0 */
#define H10_PLLA_TDC_REF_DLY_SELf               0x00000018 /* field,bit[4:3],RW,default=0x1 */
#define H10_PLLA_TDC_TEST_MODEf                 0x00000004 /* field,bit[2:2],RW,default=0x0 */
#define H10_CS_CSR5_ALLf                        0xffffffff /* reg,default=0x0036040B */
#define H10_PLLB_MDIV66_SELf                    0x30000000 /* field,bit[29:28],RW,default=0x0 */
#define H10_PLLB_KA_DIVf                        0x0c000000 /* field,bit[27:26],RW,default=0x0 */
#define H10_PLLB_KB_DIVf                        0x01e00000 /* field,bit[24:21],RW,default=0x1 */
#define H10_PLLB_KF_DIVf                        0x00100000 /* field,bit[20:20],RW,default=0x1 */
#define H10_PLLB_KSf                            0x000c0000 /* field,bit[19:18],RW,default=0x1 */
#define H10_PLLB_KS66Bf                         0x00030000 /* field,bit[17:16],RW,default=0x2 */
#define H10_PLLB_MDIV_SELf                      0x00003000 /* field,bit[13:12],RW,default=0x0 */
#define H10_PLLB_REFDIV_SELf                    0x00000c00 /* field,bit[11:10],RW,default=0x1 */
#define H10_PLLB_TDC_ALLHIf                     0x00000200 /* field,bit[9:9],RW,default=0x0 */
#define H10_PLLB_TDC_REF_DLY_SELf               0x00000018 /* field,bit[4:3],RW,default=0x1 */
#define H10_PLLB_TDC_TEST_MODEf                 0x00000004 /* field,bit[2:2],RW,default=0x0 */
#define H10_REFCLK2PLLA_SELf                    0x00000002 /* field,bit[1:1],RW,default=0x1 */
#define H10_REFCLK2PLLB_SELf                    0x00000001 /* field,bit[0:0],RW,default=0x1 */
#define H10_CS_CSR6_ALLf                        0xffffffff /* reg,default=0x81A80000 */
#define H10_RXTERM_CAL_ENBf                     0x80000000 /* field,bit[31:31],RW,default=0x1 */
#define H10_SSADC_ABS_MEAS_ENBf                 0x40000000 /* field,bit[30:30],RW,default=0x0 */
#define H10_SSADC_OUT_GATINGf                   0x20000000 /* field,bit[29:29],RW,default=0x0 */
#define H10_SSADC_TSENSOR_PMOS_MIRROR_SELf      0x0e000000 /* field,bit[27:25],RW,default=0x0 */
#define H10_SSADC_TSENSOR_TESTMODEBf            0x01000000 /* field,bit[24:24],RW,default=0x1 */
#define H10_SSADC_TSENSOR_TST_ENBf              0x00800000 /* field,bit[23:23],RW,default=0x1 */
#define H10_SSADC_TSENSOR_VBE_LOW_ENBf          0x00400000 /* field,bit[22:22],RW,default=0x0 */
#define H10_SSADC_TST_ENBf                      0x00200000 /* field,bit[21:21],RW,default=0x1 */
#define H10_SSADC_VCM_CTRLf                     0x00180000 /* field,bit[20:19],RW,default=0x1 */
#define H10_SSATB_TSENSOR_VBESELf               0x00060000 /* field,bit[18:17],RW,default=0x0 */
#define H10_TXTERM_CAL_ICCN_PWRDNBf             0x00010000 /* field,bit[16:16],RW,default=0x0 */
#define H10_TXTERM_CAL_ICCP_PWRDNBf             0x00008000 /* field,bit[15:15],RW,default=0x0 */
#define H10_CS_CSR7_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H10_HSCLK0_2N_PWRDNBf                   0x10000000 /* field,bit[28],RW,default=0x0 */
#define H10_HSCLK1_2N_PWRDNBf                   0x08000000 /* field,bit[27],RW,default=0x0 */
#define H10_PLLB_MDIV66B_PWRDNBf                0x04000000 /* field,bit[26],RW,default=0x0 */
#define H10_PLLA_MDIV66B_PWRDNBf                0x02000000 /* field,bit[25],RW,default=0x0 */
#define H10_CSREG_HTOL_PWRDNBf                  0x01000000 /* field,bit[24],RW,default=0x0 */
#define H10_CTB_PWRDNBf                         0x00800000 /* field,bit[23],RW,default=0x0 */
#define H10_SSADC_PWRDNBf                       0x00400000 /* field,bit[22],RW,default=0x0 */
#define H10_VBG_BUFDRV_PWRDNBf                  0x00200000 /* field,bit[21],RW,default=0x0 */
#define H10_HSCLK0_PGATE2_PWRDNBf               0x00100000 /* field,bit[20],RW,default=0x0 */
#define H10_HSCLK0_PGATE1_PWRDNBf               0x00080000 /* field,bit[19],RW,default=0x0 */
#define H10_HSCLK0_2S_PWRDNBf                   0x00040000 /* field,bit[18],RW,default=0x0 */
#define H10_PLLA_HSCLK_PWRDNBf                  0x00020000 /* field,bit[17],RW,default=0x0 */
#define H10_HSCLK1_PGATE2_PWRDNBf               0x00010000 /* field,bit[16],RW,default=0x0 */
#define H10_HSCLK1_PGATE1_PWRDNBf               0x00008000 /* field,bit[15],RW,default=0x0 */
#define H10_HSCLK1_2S_PWRDNBf                   0x00004000 /* field,bit[14],RW,default=0x0 */
#define H10_PLLB_HSCLK_PWRDNBf                  0x00002000 /* field,bit[13],RW,default=0x0 */
#define H10_PLLB_MDIV_PWRDNBf                   0x00001000 /* field,bit[12],RW,default=0x0 */
#define H10_CSREG_PLLB_PFD_PWRDNBf              0x00000800 /* field,bit[11],RW,default=0x0 */
#define H10_PLLB_KA_PWRDNBf                     0x00000400 /* field,bit[10],RW,default=0x0 */
#define H10_CSREG_PLLB_DCO_PWRDNBf              0x00000200 /* field,bit[9],RW,default=0x0 */
#define H10_PLLA_MDIV_PWRDNBf                   0x00000100 /* field,bit[8],RW,default=0x0 */
#define H10_CSREG_PLLA_PFD_PWRDNBf              0x00000080 /* field,bit[7],RW,default=0x0 */
#define H10_PLLA_KA_PWRDNBf                     0x00000040 /* field,bit[6],RW,default=0x0 */
#define H10_CSREG_PLLA_DCO_PWRDNBf              0x00000020 /* field,bit[5],RW,default=0x0 */
#define H10_CSREG_PLLB_REF_PWRDNBf              0x00000010 /* field,bit[4],RW,default=0x0 */
#define H10_CSREG_PLLA_REF_PWRDNBf              0x00000008 /* field,bit[3],RW,default=0x0 */
#define H10_CSBIASMST_ICV_PWRDNBf               0x00000004 /* field,bit[2],RW,default=0x0 */
#define H10_CSBIASMST_ICC_PWRDNBf               0x00000002 /* field,bit[1],RW,default=0x0 */
#define H10_CSBIASMST_VBG_PWRDNBf               0x00000001 /* field,bit[0],RW,default=0x0 */
#define H10_CS_CSR8_ALLf                        0xffffffff /* reg,default=0x006B6000 */
#define H10_REFCLK_OUT_SELf                     0x80000000 /* field,bit[31:31],RW,default=0x0 */
#define H10_PLLA_REFCLK_OUT_PWRDNBf             0x40000000 /* field,bit[30:30],RW,default=0x0 */
#define H10_PLLB_REFCLK_OUT_PWRDNBf             0x20000000 /* field,bit[29:29],RW,default=0x0 */
#define H10_BIASMST_BUFOFT_GRAYf                0x1f000000 /* field,bit[28:24],RW,default=0x00 */
#define H10_CSREG_PLLB_VREF_SELf                0x00f80000 /* field,bit[23:19],RW,default=0x0D */
#define H10_CSREG_PLLA_VREF_SELf                0x0007c000 /* field,bit[18:14],RW,default=0x0D */
#define H10_BIASMST_BUFCAL_ENBf                 0x00002000 /* field,bit[13],RW,default=0x1 */
#define H10_ATB_ADC_SELf                        0x00001c00 /* field,bit[12:10],RW,default=0x0 */
#define H10_ATB_TOP_SELf                        0x00000380 /* field,bit[9:7],RW,default=0x0 */
#define H10_CSREG_ATB_CTRLf                     0x00000070 /* field,bit[6:4],RW,default=0x0 */
#define H10_CSATB_SELf                          0x0000000f /* field,bit[3:0],RW,default=0x0 */
#define H10_CS_CSR9_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H10_CS_CSR10_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_CS_CSR11_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_CS_CSR12_ALLf                       0xffffffff /* reg,default=0x00000001 */
#define H10_CS_SOFT_INTf                        0x00000002 /* field,bit[1],RW,default=0x0 */
#define H10_AUX_CLK_ENf                         0x00000001 /* field,bit[0],RW,default=0x1 */
#define H10_CS_CSR13_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RX0_LOS_TRIGGERf                    0x00000100 /* field,bit[8],RO,default=0x0 */
#define H10_RX1_LOS_TRIGGERf                    0x00000080 /* field,bit[7],RO,default=0x0 */
#define H10_RX2_LOS_TRIGGERf                    0x00000040 /* field,bit[6],RO,default=0x0 */
#define H10_RX3_LOS_TRIGGERf                    0x00000020 /* field,bit[5],RO,default=0x0 */
#define H10_RX4_LOS_TRIGGERf                    0x00000010 /* field,bit[4],RO,default=0x0 */
#define H10_RX5_LOS_TRIGGERf                    0x00000008 /* field,bit[3],RO,default=0x0 */
#define H10_RX6_LOS_TRIGGERf                    0x00000004 /* field,bit[2],RO,default=0x0 */
#define H10_RX7_LOS_TRIGGERf                    0x00000002 /* field,bit[1],RO,default=0x0 */
#define H10_VBGBUF_OFST_TRIGGERf                0x00000001 /* field,bit[0],RO,default=0x0 */
#define H10_CS_CSR14_ALLf                       0xffffffff /* reg,default=0x000026B3 */
#define H10_ADC_CLK_DIV_RATIOf                  0x0001fc00 /* field,bit[16:10],RW,default=0x09 */
#define H10_CORE_SRC_MCLK_DIVf                  0x00000200 /* field,bit[9],RW,default=0x1 */
#define H10_CALIB_CLK_ENf                       0x00000100 /* field,bit[8],RW,default=0x0 */
#define H10_CS_LCD_CLK_ENf                      0x00000080 /* field,bit[7],RW,default=0x1 */
#define H10_CORE_SRC_MCLK_SELf                  0x00000040 /* field,bit[6],RW,default=0x0 */
#define H10_PMA_MCLKB_SELf                      0x00000020 /* field,bit[5],RW,default=0x1 */
#define H10_PMA_MCLKA_SELf                      0x00000010 /* field,bit[4],RW,default=0x1 */
#define H10_CORECLK_SELf                        0x0000000c /* field,bit[3:2],RW,default=0x0 */
#define H10_CS_SOFT_RST_Nf                      0x00000002 /* field,bit[1],RW,default=0x1 */
#define H10_CALIB_SOFT_RST_Nf                   0x00000001 /* field,bit[0],RW,default=0x1 */
#define H10_CS_CSR15_ALLf                       0xffffffff /* reg,default=0x00618401 */
#define H10_PLLA_CKD_HS_PRE_DIVf                0x00400000 /* field,bit[22],RW,default=0x1 */
#define H10_PLLA_REFCLK_DIV_RATIOf              0x00380000 /* field,bit[21:19],RW,default=0x4 */
#define H10_PLLA_MD_DIV_RATIOf                  0x00078000 /* field,bit[18:15],RW,default=0x3 */
#define H10_PLLA_MCLK_POSTDIVf                  0x00004000 /* field,bit[14],RW,default=0x0 */
#define H10_PLLA_CKD_HS_DIVf                    0x00002000 /* field,bit[13],RW,default=0x0 */
#define H10_PLLA_CKD_LS_ENf                     0x00001000 /* field,bit[12],RW,default=0x0 */
#define H10_PLLA_SSC_CLK_ENf                    0x00000800 /* field,bit[11],RW,default=0x0 */
#define H10_PLLA_AFC_CLK_ENf                    0x00000400 /* field,bit[10],RW,default=0x1 */
#define H10_PLLA_LLD_CLK_ENf                    0x00000200 /* field,bit[9],RW,default=0x0 */
#define H10_PLLA_CKV_ENf                        0x00000100 /* field,bit[8],RW,default=0x0 */
#define H10_PLLA_CKV_GATEf                      0x00000080 /* field,bit[7],RW,default=0x0 */
#define H10_PLLA_REFCLKD_ENf                    0x00000040 /* field,bit[6],RW,default=0x0 */
#define H10_PLLA_REFCLKD_GATEf                  0x00000020 /* field,bit[5],RW,default=0x0 */
#define H10_PLLA_MCLK66B_ENf                    0x00000010 /* field,bit[4],RW,default=0x0 */
#define H10_PLLA_MCLK66B_GATEf                  0x00000008 /* field,bit[3],RW,default=0x0 */
#define H10_PLLA_MCLK_ENf                       0x00000004 /* field,bit[2],RW,default=0x0 */
#define H10_PLLA_MCLK_GATEf                     0x00000002 /* field,bit[1],RW,default=0x0 */
#define H10_PLLA_ADPLL_SOFT_RST_Nf              0x00000001 /* field,bit[0],RW,default=0x1 */
#define H10_CS_CSR16_ALLf                       0xffffffff /* reg,default=0x00600401 */
#define H10_PLLB_CKD_HS_PRE_DIVf                0x00400000 /* field,bit[22],RW,default=0x1 */
#define H10_PLLB_REFCLK_DIV_RATIOf              0x00380000 /* field,bit[21:19],RW,default=0x4 */
#define H10_PLLB_MD_DIV_RATIOf                  0x00078000 /* field,bit[18:15],RW,default=0x0 */
#define H10_PLLB_MCLK_POSTDIVf                  0x00004000 /* field,bit[14],RW,default=0x0 */
#define H10_PLLB_CKD_HS_DIVf                    0x00002000 /* field,bit[13],RW,default=0x0 */
#define H10_PLLB_CKD_LS_ENf                     0x00001000 /* field,bit[12],RW,default=0x0 */
#define H10_PLLB_SSC_CLK_ENf                    0x00000800 /* field,bit[11],RW,default=0x0 */
#define H10_PLLB_AFC_CLK_ENf                    0x00000400 /* field,bit[10],RW,default=0x1 */
#define H10_PLLB_LLD_CLK_ENf                    0x00000200 /* field,bit[9],RW,default=0x0 */
#define H10_PLLB_CKV_ENf                        0x00000100 /* field,bit[8],RW,default=0x0 */
#define H10_PLLB_CKV_GATEf                      0x00000080 /* field,bit[7],RW,default=0x0 */
#define H10_PLLB_REFCLKD_ENf                    0x00000040 /* field,bit[6],RW,default=0x0 */
#define H10_PLLB_REFCLKD_GATEf                  0x00000020 /* field,bit[5],RW,default=0x0 */
#define H10_PLLB_MCLK66B_ENf                    0x00000010 /* field,bit[4],RW,default=0x0 */
#define H10_PLLB_MCLK66B_GATEf                  0x00000008 /* field,bit[3],RW,default=0x0 */
#define H10_PLLB_MCLK_ENf                       0x00000004 /* field,bit[2],RW,default=0x0 */
#define H10_PLLB_MCLK_GATEf                     0x00000002 /* field,bit[1],RW,default=0x0 */
#define H10_PLLB_ADPLL_SOFT_RST_Nf              0x00000001 /* field,bit[0],RW,default=0x1 */
#define H10_CS_CSR17_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_PLLB_ADPLL_LOCK_SELf                0x00000004 /* field,bit[2],RW,default=0x0 */
#define H10_PLLA_ADPLL_LOCK_SELf                0x00000002 /* field,bit[1],RW,default=0x0 */
#define H10_PMA_REFCLK_REQ_Nf                   0x00000001 /* field,bit[0],RW,default=0x0 */
#define H10_CS_CSR18_ALLf                       0xffffffff /* reg,default=0x00018B80 */
#define H10_PLLA_TDC_CODE_MODEf                 0x00010000 /* field,bit[16],RW,default=0x1 */
#define H10_PLLA_TDC_COARSE_CALf                0x0000f000 /* field,bit[15:12],RW,default=0x8 */
#define H10_PLLA_DTC_CALIB_MODEf                0x00000800 /* field,bit[11],RW,default=0x1 */
#define H10_PLLA_DTC_COARSE_CALf                0x00000780 /* field,bit[10:7],RW,default=0x7 */
#define H10_PLLA_DTCf                           0x0000007f /* field,bit[6:0],RW,default=0x00 */
#define H10_CS_CSR19_ALLf                       0xffffffff /* reg,default=0x00018B80 */
#define H10_PLLB_TDC_CODE_MODEf                 0x00010000 /* field,bit[16],RW,default=0x1 */
#define H10_PLLB_TDC_COARSE_CALf                0x0000f000 /* field,bit[15:12],RW,default=0x8 */
#define H10_PLLB_DTC_CALIB_MODEf                0x00000800 /* field,bit[11],RW,default=0x1 */
#define H10_PLLB_DTC_COARSE_CALf                0x00000780 /* field,bit[10:7],RW,default=0x7 */
#define H10_PLLB_DTCf                           0x0000007f /* field,bit[6:0],RW,default=0x00 */
#define H10_CS_CSR20_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_CS_CSR21_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_CS_CSR22_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_CS_CSR23_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_CS_CSR24_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_CS_CSR25_ALLf                       0xffffffff /* reg,default=0x10820204 */
#define H10_PLLA_ADPLL_FREQ_INDEXf              0x20000000 /* field,bit[29],RW,default=0x0 */
#define H10_CSREG_PLLA_FAST_STARTUPf            0x10000000 /* field,bit[28],RW,default=0x1 */
#define H10_PLLA_ADPLL_ENf                      0x08000000 /* field,bit[27],RW,default=0x0 */
#define H10_PLLA_KCAL_CNT_THf                   0x07f00000 /* field,bit[26:20],RW,default=0x08 */
#define H10_PLLA_ACQ_LOCK_CNT_THf               0x000fc000 /* field,bit[19:14],RW,default=0x08 */
#define H10_PLLA_DCAL_CNT_THf                   0x00003f80 /* field,bit[13:7],RW,default=0x04 */
#define H10_PLLA_PACQ_CNT_THf                   0x0000007f /* field,bit[6:0],RW,default=0x04 */
#define H10_CS_CSR26_ALLf                       0xffffffff /* reg,default=0x005037FD */
#define H10_PLLA_PPM_MODEf                      0x06000000 /* field,bit[26:25],RW,default=0x0 */
#define H10_PLLA_SSC_STARTf                     0x01000000 /* field,bit[24],RW,default=0x0 */
#define H10_PLLA_UNLOCK_FLAGf                   0x00800000 /* field,bit[23],RO,default=0x0 */
#define H10_PLLA_UNLOCK2INIT_FLAGf              0x00400000 /* field,bit[22],RO,default=0x1 */
#define H10_PLLA_START_LOCKf                    0x00200000 /* field,bit[21],RO,default=0x0 */
#define H10_PLLA_CURR_STATEf                    0x001e0000 /* field,bit[20:17],RO,default=0x8 */
#define H10_PLLA_ACQ_LOCKf                      0x00010000 /* field,bit[16],RO,default=0x0 */
#define H10_PLLA_SSC_GENf                       0x00008000 /* field,bit[15],RO,default=0x0 */
#define H10_PLLA_FAST_LOCK_MODEf                0x00004000 /* field,bit[14],RW,default=0x0 */
#define H10_PLLA_DTC_BYPASSf                    0x00002000 /* field,bit[13],RW,default=0x1 */
#define H10_PLLA_PACQ_ENf                       0x00001000 /* field,bit[12],RW,default=0x1 */
#define H10_PLLA_DCAL_ENf                       0x00000800 /* field,bit[11],RW,default=0x0 */
#define H10_PLLA_PHS_ERR_FLAG_GEN_MODEf         0x00000400 /* field,bit[10],RW,default=0x1 */
#define H10_PLLA_LOCK_PHE_THf                   0x000003fc /* field,bit[9:2],RW,default=0xFF */
#define H10_PLLA_SSC_ENf                        0x00000002 /* field,bit[1],RW,default=0x0 */
#define H10_PLLA_SSC4KCAL_ENf                   0x00000001 /* field,bit[0],RW,default=0x1 */
#define H10_CS_CSR27_ALLf                       0xffffffff /* reg,default=0x087FC031 */
#define H10_PLLA_PHE_OFST_PCALf                 0x1fc00000 /* field,bit[28:22],RW,default=0x21 */
#define H10_PLLA_LARGE_TDEV_THf                 0x003fc000 /* field,bit[21:14],RW,default=0xFF */
#define H10_PLLA_PHE_OFSTf                      0x0000007f /* field,bit[6:0],RW,default=0x31 */
#define H10_CS_CSR28_ALLf                       0xffffffff /* reg,default=0x0014FA45 */
#define H10_PLLA_FCW_DITHER_FDIV_DKCALf         0x00e00000 /* field,bit[23:21],RW,default=0x0 */
#define H10_PLLA_FCW_DITHER_FDIV_FINEf          0x001c0000 /* field,bit[20:18],RW,default=0x5 */
#define H10_PLLA_KTDCf                          0x0003ff80 /* field,bit[17:7],RW,default=0x1F4 */
#define H10_PLLA_FCW_DITHER_BYPASSf             0x00000040 /* field,bit[6],RW,default=0x1 */
#define H10_PLLA_FCW_DITHER_BIT_DKCALf          0x00000038 /* field,bit[5:3],RW,default=0x0 */
#define H10_PLLA_FCW_DITHER_BIT_FINEf           0x00000007 /* field,bit[2:0],RW,default=0x5 */
#define H10_CS_CSR29_ALLf                       0xffffffff /* reg,default=0x19000000 */
#define H10_PLLA_FCW_CFG1f                      0xffffffff /* field,bit[31:0],RW,default=0x19000000 */
#define H10_CS_CSR30_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_PLLA_KEEP_LOOP_INITf                0x08000000 /* field,bit[27],RO,default=0x0 */
#define H10_PLLA_LARGE_TDEVf                    0x04000000 /* field,bit[26],RO,default=0x0 */
#define H10_PLLA_LARGE_FERRf                    0x02000000 /* field,bit[25],RO,default=0x0 */
#define H10_PLLA_PFD_TDEV_OUT_DISABLEf          0x01000000 /* field,bit[24],RO,default=0x0 */
#define H10_PLLA_FCW_ACCUM_Ff                   0x00ffc000 /* field,bit[23:14],RO,default=0x000 */
#define H10_PLLA_REG_FDWf                       0x00003fc0 /* field,bit[13:6],RO,default=0x00 */
#define H10_PLLA_REG_PHEf                       0x0000003f /* field,bit[5:0],RO,default=0x00 */
#define H10_CS_CSR31_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_PLLA_TDEV_If                        0x00ff0000 /* field,bit[23:16],RO,default=0x00 */
#define H10_PLLA_TDEV_Ff                        0x0000ffff /* field,bit[15:0],RO,default=0x0000 */
#define H10_CS_CSR32_ALLf                       0xffffffff /* reg,default=0x01C00100 */
#define H10_PLLA_KDTC_UPDATE_SRC_DCALf          0x01000000 /* field,bit[24],RW,default=0x1 */
#define H10_PLLA_KDTC_UPDATE_SRC_KCALf          0x00800000 /* field,bit[23],RW,default=0x1 */
#define H10_PLLA_KDTC_UPDATE_SRC_FINEf          0x00400000 /* field,bit[22],RW,default=0x1 */
#define H10_PLLA_KDTC_UPDATE_OFST_DCALf         0x00300000 /* field,bit[21:20],RW,default=0x0 */
#define H10_PLLA_KDTC_UPDATE_OFST_KCALf         0x000c0000 /* field,bit[19:18],RW,default=0x0 */
#define H10_PLLA_KDTC_UPDATE_OFST_FINEf         0x00030000 /* field,bit[17:16],RW,default=0x0 */
#define H10_PLLA_KDTC_UPDATE_MU_DCALf           0x0000ffff /* field,bit[15:0],RW,default=0x0100 */
#define H10_CS_CSR33_ALLf                       0xffffffff /* reg,default=0x08000100 */
#define H10_PLLA_KDTC_UPDATE_MU_KCALf           0xffff0000 /* field,bit[31:16],RW,default=0x0800 */
#define H10_PLLA_KDTC_UPDATE_MU_FINEf           0x0000ffff /* field,bit[15:0],RW,default=0x0100 */
#define H10_CS_CSR34_ALLf                       0xffffffff /* reg,default=0x00640A00 */
#define H10_PLLA_LARGE_FERR_THf                 0xffe00000 /* field,bit[31:21],RW,default=0x003 */
#define H10_PLLA_KDTC_UPDATE_MODEf              0x00180000 /* field,bit[20:19],RW,default=0x0 */
#define H10_PLLA_TDEV_COMPENSATE_K_UPDATE_SRCf  0x00040000 /* field,bit[18],RW,default=0x1 */
#define H10_PLLA_TDEV_COMPENSATE_K_UPDATE_OFSTf 0x00030000 /* field,bit[17:16],RW,default=0x0 */
#define H10_PLLA_TDEV_COMPENSATE_K_UPDATE_MUf   0x0000ffff /* field,bit[15:0],RW,default=0x0A00 */
#define H10_CS_CSR35_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_CS_CSR36_ALLf                       0xffffffff /* reg,default=0x00060060 */
#define H10_PLLA_PHE_OVERBOUND_CNTf             0x07c00000 /* field,bit[26:22],RO,default=0x00 */
#define H10_PLLA_PHE_OVERBOUND_THf              0x003e0000 /* field,bit[21:17],RW,default=0x03 */
#define H10_PLLA_PHE_OVERBOUND_CNT_ENf          0x00010000 /* field,bit[16],RW,default=0x0 */
#define H10_PLLA_PHE_OVERBOUND_CNT_CLRf         0x00008000 /* field,bit[15],RW,default=0x0 */
#define H10_PLLA_PHE_UNDERBOUND_CNTf            0x00007c00 /* field,bit[14:10],RO,default=0x00 */
#define H10_PLLA_PHE_UNDERBOUND_THf             0x000003e0 /* field,bit[9:5],RW,default=0x03 */
#define H10_PLLA_PHE_UNDERBOUND_CNT_ENf         0x00000010 /* field,bit[4],RW,default=0x0 */
#define H10_PLLA_PHE_UNDERBOUND_CNT_CLRf        0x00000008 /* field,bit[3],RW,default=0x0 */
#define H10_PLLA_TDC_CAL_ENf                    0x00000004 /* field,bit[2],RW,default=0x0 */
#define H10_PLLA_DTC_CAL_ENf                    0x00000002 /* field,bit[1],RW,default=0x0 */
#define H10_PLLA_TDEV_COMPENSATE_ENf            0x00000001 /* field,bit[0],RW,default=0x0 */
#define H10_CS_CSR37_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_PLLA_DCAL_CODE_UPDATE_ENf           0x10000000 /* field,bit[28],RO,default=0x0 */
#define H10_PLLA_DTC_K_UPDATE_ENf               0x08000000 /* field,bit[27],RO,default=0x0 */
#define H10_PLLA_DTC_DECODER_ENf                0x04000000 /* field,bit[26],RO,default=0x0 */
#define H10_PLLA_TDEV_COMPENSATE_K_UPDATE_ENf   0x02000000 /* field,bit[25],RO,default=0x0 */
#define H10_PLLA_KDTC_UPDATE_XVALf              0x01ffe000 /* field,bit[24:13],RO,default=0x000 */
#define H10_PLLA_KDTC_UPDATE_ERRf               0x00001fff /* field,bit[12:0],RO,default=0x0000 */
#define H10_CS_CSR38_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_PLLA_DTC_K_2DECODERf                0x01fffc00 /* field,bit[24:10],RO,default=0x0000 */
#define H10_PLLA_TDEV_COMPENSATE_K_UPDATE_XVALf 0x000003ff /* field,bit[9:0],RO,default=0x000 */
#define H10_CS_CSR39_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_PLLA_TDEV_COMPENSATE_K_UPDATE_ERRf  0x3ffff000 /* field,bit[29:12],RO,default=0x00000 */
#define H10_PLLA_TDEV_COMPENSATE_Kf             0x00000fff /* field,bit[11:0],RO,default=0x000 */
#define H10_CS_CSR40_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_PLLA_TDEV_COMPENSATEf               0x00007fff /* field,bit[14:0],RO,default=0x0000 */
#define H10_CS_CSR41_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_PLLA_DTC_CAL_CODE_OUTPUTf           0x00780000 /* field,bit[22:19],RO,default=0x0 */
#define H10_PLLA_TDC_CAL_CODEf                  0x00078000 /* field,bit[18:15],RO,default=0x0 */
#define H10_PLLA_DTC_CODE_INTf                  0x00007f00 /* field,bit[14:8],RO,default=0x00 */
#define H10_PLLA_DTC_CODE_Ff                    0x000000ff /* field,bit[7:0],RO,default=0x00 */
#define H10_CS_CSR42_ALLf                       0xffffffff /* reg,default=0x01854068 */
#define H10_PLLA_KP_COARSEf                     0x0ff00000 /* field,bit[27:20],RW,default=0x18 */
#define H10_PLLA_KI_COARSEf                     0x000f0000 /* field,bit[19:16],RW,default=0x5 */
#define H10_PLLA_KP_FINEf                       0x0000ff00 /* field,bit[15:8],RW,default=0x40 */
#define H10_PLLA_KI_FINEf                       0x000000f0 /* field,bit[7:4],RW,default=0x6 */
#define H10_PLLA_MASH_DITHER_BYPASSf            0x00000008 /* field,bit[3],RW,default=0x1 */
#define H10_PLLA_TMODEf                         0x00000007 /* field,bit[2:0],RW,default=0x0 */
#define H10_CS_CSR43_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_PLLA_TDEV_KPf                       0x01ffffff /* field,bit[24:0],RO,default=0x0000000 */
#define H10_CS_CSR44_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_PLLA_TDEV_KI_ACCUMf                 0x01ffffff /* field,bit[24:0],RO,default=0x0000000 */
#define H10_CS_CSR45_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_PLLA_LPF_CODEf                      0x07fffe00 /* field,bit[26:9],RO,default=0x00000 */
#define H10_PLLA_ABANK_CODEf                    0x000001ff /* field,bit[8:0],RO,default=0x000 */
#define H10_CS_CSR46_ALLf                       0xffffffff /* reg,default=0x003C0402 */
#define H10_PLLA_TMODE_LPF_INT_CODE_0f          0x07fc0000 /* field,bit[26:18],RW,default=0x00F */
#define H10_PLLA_TMODE_LPF_INT_CODE_1f          0x0003fe00 /* field,bit[17:9],RW,default=0x002 */
#define H10_PLLA_TMODE_LPF_FRAC_CODE_0f         0x000001ff /* field,bit[8:0],RW,default=0x002 */
#define H10_CS_CSR47_ALLf                       0xffffffff /* reg,default=0x003C0402 */
#define H10_PLLA_TMODE_LPF_FRAC_CODE_1f         0x07fc0000 /* field,bit[26:18],RW,default=0x00F */
#define H10_PLLA_TMODE_RC_CODE_0f               0x0003fe00 /* field,bit[17:9],RW,default=0x002 */
#define H10_PLLA_TMODE_RC_CODE_1f               0x000001ff /* field,bit[8:0],RW,default=0x002 */
#define H10_CS_CSR48_ALLf                       0xffffffff /* reg,default=0x00000529 */
#define H10_PLLA_SSC_STEP_SIZE_CFG1f            0x00ffffff /* field,bit[23:0],RW,default=0x000529 */
#define H10_CS_CSR49_ALLf                       0xffffffff /* reg,default=0x0C66028F */
#define H10_PLLA_SSC_PERD_NCYCLE_CFG1f          0x0fff0000 /* field,bit[27:16],RW,default=0xC66 */
#define H10_PLLA_SSC_FCW_RECIPROCAL_CFG1f       0x000003ff /* field,bit[9:0],RW,default=0x28F */
#define H10_CS_CSR50_ALLf                       0xffffffff /* reg,default=0x00000004 */
#define H10_PLLA_SSC_MODEf                      0x0000000c /* field,bit[3:2],RW,default=0x1 */
#define H10_PLLA_SSC_DN_MODEf                   0x00000003 /* field,bit[1:0],RW,default=0x0 */
#define H10_CS_CSR51_ALLf                       0xffffffff /* reg,default=0x003FA010 */
#define H10_PLLA_MAX_PBANK_CODEf                0x003f8000 /* field,bit[21:15],RW,default=0x7F */
#define H10_PLLA_AFC_DIFF_THf                   0x00007000 /* field,bit[14:12],RW,default=0x2 */
#define H10_PLLA_P_CNTf                         0x00000c00 /* field,bit[11:10],RW,default=0x0 */
#define H10_PLLA_AFC_WAIT_TIMEf                 0x000003f8 /* field,bit[9:3],RW,default=0x02 */
#define H10_PLLA_OBSV_PBANK_SELf                0x00000007 /* field,bit[2:0],RW,default=0x0 */
#define H10_CS_CSR52_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_PLLA_OBSV_PBANKf                    0x007f0000 /* field,bit[22:16],RO,default=0x00 */
#define H10_PLLA_OBSV_PBANK_TRANSITION_CNTf     0x0000f000 /* field,bit[15:12],RO,default=0x0 */
#define H10_PLLA_OBSV_DIFF_ABS_FIRST_S1f        0x00000fff /* field,bit[11:0],RO,default=0x000 */
#define H10_CS_CSR53_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_PLLA_AFC_DONEf                      0x00002000 /* field,bit[13],RO,default=0x0 */
#define H10_PLLA_AFC_FAILf                      0x00001000 /* field,bit[12],RO,default=0x0 */
#define H10_PLLA_OBSV_DIFF_ABS_FIRST_S2f        0x00000fff /* field,bit[11:0],RO,default=0x000 */
#define H10_CS_CSR54_ALLf                       0xffffffff /* reg,default=0x00004055 */
#define H10_PLLA_TSEN_BYPASSf                   0x00020000 /* field,bit[17],RW,default=0x0 */
#define H10_PLLA_TSEN_PARA_Kf                   0x0001fc00 /* field,bit[16:10],RW,default=0x10 */
#define H10_PLLA_TSEN_PARA_Bf                   0x000003ff /* field,bit[9:0],RW,default=0x055 */
#define H10_CS_CSR55_ALLf                       0xffffffff /* reg,default=0x0004E890 */
#define H10_PLLA_TSEN_PARA_OFFSETf              0x0ff80000 /* field,bit[27:19],RW,default=0x000 */
#define H10_PLLA_TSEN_TEMP_INf                  0x0007fe00 /* field,bit[18:9],RW,default=0x274 */
#define H10_PLLA_TCAL_ABANK_CODEf               0x000001ff /* field,bit[8:0],RO,default=0x090 */
#define H10_CS_CSR56_ALLf                       0xffffffff /* reg,default=0x0F010100 */
#define H10_PLLA_PACQ2INIT_ENf                  0x08000000 /* field,bit[27],RW,default=0x1 */
#define H10_PLLA_ACQ2INIT_ENf                   0x04000000 /* field,bit[26],RW,default=0x1 */
#define H10_PLLA_UNLOCK2ACQ_ENf                 0x02000000 /* field,bit[25],RW,default=0x1 */
#define H10_PLLA_UNLOCK2INIT_ENf                0x01000000 /* field,bit[24],RW,default=0x1 */
#define H10_PLLA_LARGE_TDEV_GEN_MODEf           0x00800000 /* field,bit[23],RW,default=0x0 */
#define H10_PLLA_UNLOCK2INIT_CNT_THf            0x007f8000 /* field,bit[22:15],RW,default=0x02 */
#define H10_PLLA_UNLOCK2INIT_CNTf               0x00007c00 /* field,bit[14:10],RO,default=0x00 */
#define H10_PLLA_TDC_CAL_Kf                     0x000003c0 /* field,bit[9:6],RW,default=0x4 */
#define H10_PLLA_TDC_CAL_BIASf                  0x0000003e /* field,bit[5:1],RW,default=0x00 */
#define H10_PLLA_ADPLL_RO_REFRESHf              0x00000001 /* field,bit[0],RW,default=0x0 */
#define H10_CS_CSR57_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_PLLA_UNLOCK2INIT_FLAG_GEN_SRCf      0x80000000 /* field,bit[31:31],RW,default=0x0 */
#define H10_PLLA_UNLOCK2INIT_CNT_ENf            0x40000000 /* field,bit[30],RW,default=0x0 */
#define H10_PLLA_UNLOCK2INIT_CNT_CLRf           0x20000000 /* field,bit[29],RW,default=0x0 */
#define H10_PLLA_UNLOCK2ACQ_CNTf                0x1f000000 /* field,bit[28:24],RO,default=0x00 */
#define H10_PLLA_UNLOCK2ACQ_CNT_ENf             0x00800000 /* field,bit[23],RW,default=0x0 */
#define H10_PLLA_UNLOCK2ACQ_CNT_CLRf            0x00400000 /* field,bit[22],RW,default=0x0 */
#define H10_PLLA_ACQ2INIT_CNTf                  0x003e0000 /* field,bit[21:17],RO,default=0x00 */
#define H10_PLLA_ACQ2INIT_CNT_ENf               0x00010000 /* field,bit[16],RW,default=0x0 */
#define H10_PLLA_ACQ2INIT_CNT_CLRf              0x00008000 /* field,bit[15],RW,default=0x0 */
#define H10_PLLA_PACQ2INIT_CNTf                 0x00007c00 /* field,bit[14:10],RO,default=0x00 */
#define H10_PLLA_PACQ2INIT_CNT_ENf              0x00000200 /* field,bit[9],RW,default=0x0 */
#define H10_PLLA_PACQ2INIT_CNT_CLRf             0x00000100 /* field,bit[8],RW,default=0x0 */
#define H10_PLLA_ADPLL_LOCKf                    0x00000080 /* field,bit[7],RO,default=0x0 */
#define H10_PLLA_LOCK2UNLOCK_CNTf               0x0000007c /* field,bit[6:2],RO,default=0x00 */
#define H10_PLLA_LOCK2UNLOCK_CNT_ENf            0x00000002 /* field,bit[1],RW,default=0x0 */
#define H10_PLLA_LOCK2UNLOCK_CNT_CLRf           0x00000001 /* field,bit[0],RW,default=0x0 */
#define H10_CS_CSR58_ALLf                       0xffffffff /* reg,default=0x00186186 */
#define H10_PLLB_KP_FINE_SSCf                   0x00ff0000 /* field,bit[23:16],RW,default=0x18 */
#define H10_PLLB_KI_FINE_SSCf                   0x0000f000 /* field,bit[15:12],RW,default=0x6 */
#define H10_PLLA_KP_FINE_SSCf                   0x00000ff0 /* field,bit[11:4],RW,default=0x18 */
#define H10_PLLA_KI_FINE_SSCf                   0x0000000f /* field,bit[3:0],RW,default=0x6 */
#define H10_CS_CSR59_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_CS_CSR60_ALLf                       0xffffffff /* reg,default=0x10820204 */
#define H10_PLLB_ADPLL_FREQ_INDEXf              0x20000000 /* field,bit[29],RW,default=0x0 */
#define H10_CSREG_PLLB_FAST_STARTUPf            0x10000000 /* field,bit[28],RW,default=0x1 */
#define H10_PLLB_ADPLL_ENf                      0x08000000 /* field,bit[27],RW,default=0x0 */
#define H10_PLLB_KCAL_CNT_THf                   0x07f00000 /* field,bit[26:20],RW,default=0x08 */
#define H10_PLLB_ACQ_LOCK_CNT_THf               0x000fc000 /* field,bit[19:14],RW,default=0x08 */
#define H10_PLLB_DCAL_CNT_THf                   0x00003f80 /* field,bit[13:7],RW,default=0x04 */
#define H10_PLLB_PACQ_CNT_THf                   0x0000007f /* field,bit[6:0],RW,default=0x04 */
#define H10_CS_CSR61_ALLf                       0xffffffff /* reg,default=0x005037FD */
#define H10_PLLB_PPM_MODEf                      0x06000000 /* field,bit[26:25],RW,default=0x0 */
#define H10_PLLB_SSC_STARTf                     0x01000000 /* field,bit[24],RW,default=0x0 */
#define H10_PLLB_UNLOCK_FLAGf                   0x00800000 /* field,bit[23],RO,default=0x0 */
#define H10_PLLB_UNLOCK2INIT_FLAGf              0x00400000 /* field,bit[22],RO,default=0x1 */
#define H10_PLLB_START_LOCKf                    0x00200000 /* field,bit[21],RO,default=0x0 */
#define H10_PLLB_CURR_STATEf                    0x001e0000 /* field,bit[20:17],RO,default=0x8 */
#define H10_PLLB_ACQ_LOCKf                      0x00010000 /* field,bit[16],RO,default=0x0 */
#define H10_PLLB_SSC_GENf                       0x00008000 /* field,bit[15],RO,default=0x0 */
#define H10_PLLB_FAST_LOCK_MODEf                0x00004000 /* field,bit[14],RW,default=0x0 */
#define H10_PLLB_DTC_BYPASSf                    0x00002000 /* field,bit[13],RW,default=0x1 */
#define H10_PLLB_PACQ_ENf                       0x00001000 /* field,bit[12],RW,default=0x1 */
#define H10_PLLB_DCAL_ENf                       0x00000800 /* field,bit[11],RW,default=0x0 */
#define H10_PLLB_PHS_ERR_FLAG_GEN_MODEf         0x00000400 /* field,bit[10],RW,default=0x1 */
#define H10_PLLB_LOCK_PHE_THf                   0x000003fc /* field,bit[9:2],RW,default=0xFF */
#define H10_PLLB_SSC_ENf                        0x00000002 /* field,bit[1],RW,default=0x0 */
#define H10_PLLB_SSC4KCAL_ENf                   0x00000001 /* field,bit[0],RW,default=0x1 */
#define H10_CS_CSR62_ALLf                       0xffffffff /* reg,default=0x087FC031 */
#define H10_PLLB_PHE_OFST_PCALf                 0x1fc00000 /* field,bit[28:22],RW,default=0x21 */
#define H10_PLLB_LARGE_TDEV_THf                 0x003fc000 /* field,bit[21:14],RW,default=0xFF */
#define H10_PLLB_PHE_OFSTf                      0x0000007f /* field,bit[6:0],RW,default=0x31 */
#define H10_CS_CSR63_ALLf                       0xffffffff /* reg,default=0x00159045 */
#define H10_PLLB_FCW_DITHER_FDIV_DKCALf         0x00e00000 /* field,bit[23:21],RW,default=0x0 */
#define H10_PLLB_FCW_DITHER_FDIV_FINEf          0x001c0000 /* field,bit[20:18],RW,default=0x5 */
#define H10_PLLB_KTDCf                          0x0003ff80 /* field,bit[17:7],RW,default=0x320 */
#define H10_PLLB_FCW_DITHER_BYPASSf             0x00000040 /* field,bit[6],RW,default=0x1 */
#define H10_PLLB_FCW_DITHER_BIT_DKCALf          0x00000038 /* field,bit[5:3],RW,default=0x0 */
#define H10_PLLB_FCW_DITHER_BIT_FINEf           0x00000007 /* field,bit[2:0],RW,default=0x5 */
#define H10_CS_CSR64_ALLf                       0xffffffff /* reg,default=0x14000000 */
#define H10_PLLB_FCW_CFG1f                      0xffffffff /* field,bit[31:0],RW,default=0x14000000 */
#define H10_CS_CSR65_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_PLLB_KEEP_LOOP_INITf                0x08000000 /* field,bit[27],RO,default=0x0 */
#define H10_PLLB_LARGE_TDEVf                    0x04000000 /* field,bit[26],RO,default=0x0 */
#define H10_PLLB_LARGE_FERRf                    0x02000000 /* field,bit[25],RO,default=0x0 */
#define H10_PLLB_PFD_TDEV_OUT_DISABLEf          0x01000000 /* field,bit[24],RO,default=0x0 */
#define H10_PLLB_FCW_ACCUM_Ff                   0x00ffc000 /* field,bit[23:14],RO,default=0x000 */
#define H10_PLLB_REG_FDWf                       0x00003fc0 /* field,bit[13:6],RO,default=0x00 */
#define H10_PLLB_REG_PHEf                       0x0000003f /* field,bit[5:0],RO,default=0x00 */
#define H10_CS_CSR66_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_PLLB_TDEV_If                        0x00ff0000 /* field,bit[23:16],RO,default=0x00 */
#define H10_PLLB_TDEV_Ff                        0x0000ffff /* field,bit[15:0],RO,default=0x0000 */
#define H10_CS_CSR67_ALLf                       0xffffffff /* reg,default=0x01C00100 */
#define H10_PLLB_KDTC_UPDATE_SRC_DCALf          0x01000000 /* field,bit[24],RW,default=0x1 */
#define H10_PLLB_KDTC_UPDATE_SRC_KCALf          0x00800000 /* field,bit[23],RW,default=0x1 */
#define H10_PLLB_KDTC_UPDATE_SRC_FINEf          0x00400000 /* field,bit[22],RW,default=0x1 */
#define H10_PLLB_KDTC_UPDATE_OFST_DCALf         0x00300000 /* field,bit[21:20],RW,default=0x0 */
#define H10_PLLB_KDTC_UPDATE_OFST_KCALf         0x000c0000 /* field,bit[19:18],RW,default=0x0 */
#define H10_PLLB_KDTC_UPDATE_OFST_FINEf         0x00030000 /* field,bit[17:16],RW,default=0x0 */
#define H10_PLLB_KDTC_UPDATE_MU_DCALf           0x0000ffff /* field,bit[15:0],RW,default=0x0100 */
#define H10_CS_CSR68_ALLf                       0xffffffff /* reg,default=0x08000100 */
#define H10_PLLB_KDTC_UPDATE_MU_KCALf           0xffff0000 /* field,bit[31:16],RW,default=0x0800 */
#define H10_PLLB_KDTC_UPDATE_MU_FINEf           0x0000ffff /* field,bit[15:0],RW,default=0x0100 */
#define H10_CS_CSR69_ALLf                       0xffffffff /* reg,default=0x00640A00 */
#define H10_PLLB_LARGE_FERR_THf                 0xffe00000 /* field,bit[31:21],RW,default=0x003 */
#define H10_PLLB_KDTC_UPDATE_MODEf              0x00180000 /* field,bit[20:19],RW,default=0x0 */
#define H10_PLLB_TDEV_COMPENSATE_K_UPDATE_SRCf  0x00040000 /* field,bit[18],RW,default=0x1 */
#define H10_PLLB_TDEV_COMPENSATE_K_UPDATE_OFSTf 0x00030000 /* field,bit[17:16],RW,default=0x0 */
#define H10_PLLB_TDEV_COMPENSATE_K_UPDATE_MUf   0x0000ffff /* field,bit[15:0],RW,default=0x0A00 */
#define H10_CS_CSR70_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_CS_CSR71_ALLf                       0xffffffff /* reg,default=0x00060060 */
#define H10_PLLB_PHE_OVERBOUND_CNTf             0x07c00000 /* field,bit[26:22],RO,default=0x00 */
#define H10_PLLB_PHE_OVERBOUND_THf              0x003e0000 /* field,bit[21:17],RW,default=0x03 */
#define H10_PLLB_PHE_OVERBOUND_CNT_ENf          0x00010000 /* field,bit[16],RW,default=0x0 */
#define H10_PLLB_PHE_OVERBOUND_CNT_CLRf         0x00008000 /* field,bit[15],RW,default=0x0 */
#define H10_PLLB_PHE_UNDERBOUND_CNTf            0x00007c00 /* field,bit[14:10],RO,default=0x00 */
#define H10_PLLB_PHE_UNDERBOUND_THf             0x000003e0 /* field,bit[9:5],RW,default=0x03 */
#define H10_PLLB_PHE_UNDERBOUND_CNT_ENf         0x00000010 /* field,bit[4],RW,default=0x0 */
#define H10_PLLB_PHE_UNDERBOUND_CNT_CLRf        0x00000008 /* field,bit[3],RW,default=0x0 */
#define H10_PLLB_TDC_CAL_ENf                    0x00000004 /* field,bit[2],RW,default=0x0 */
#define H10_PLLB_DTC_CAL_ENf                    0x00000002 /* field,bit[1],RW,default=0x0 */
#define H10_PLLB_TDEV_COMPENSATE_ENf            0x00000001 /* field,bit[0],RW,default=0x0 */
#define H10_CS_CSR72_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_PLLB_DCAL_CODE_UPDATE_ENf           0x10000000 /* field,bit[28],RO,default=0x0 */
#define H10_PLLB_DTC_K_UPDATE_ENf               0x08000000 /* field,bit[27],RO,default=0x0 */
#define H10_PLLB_DTC_DECODER_ENf                0x04000000 /* field,bit[26],RO,default=0x0 */
#define H10_PLLB_TDEV_COMPENSATE_K_UPDATE_ENf   0x02000000 /* field,bit[25],RO,default=0x0 */
#define H10_PLLB_KDTC_UPDATE_XVALf              0x01ffe000 /* field,bit[24:13],RO,default=0x000 */
#define H10_PLLB_KDTC_UPDATE_ERRf               0x00001fff /* field,bit[12:0],RO,default=0x0000 */
#define H10_CS_CSR73_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_PLLB_DTC_K_2DECODERf                0x01fffc00 /* field,bit[24:10],RO,default=0x0000 */
#define H10_PLLB_TDEV_COMPENSATE_K_UPDATE_XVALf 0x000003ff /* field,bit[9:0],RO,default=0x000 */
#define H10_CS_CSR74_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_PLLB_TDEV_COMPENSATE_K_UPDATE_ERRf  0x3ffff000 /* field,bit[29:12],RO,default=0x00000 */
#define H10_PLLB_TDEV_COMPENSATE_Kf             0x00000fff /* field,bit[11:0],RO,default=0x000 */
#define H10_CS_CSR75_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_PLLB_TDEV_COMPENSATEf               0x00007fff /* field,bit[14:0],RO,default=0x0000 */
#define H10_CS_CSR76_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_PLLB_DTC_CAL_CODE_OUTPUTf           0x00780000 /* field,bit[22:19],RO,default=0x0 */
#define H10_PLLB_TDC_CAL_CODEf                  0x00078000 /* field,bit[18:15],RO,default=0x0 */
#define H10_PLLB_DTC_CODE_INTf                  0x00007f00 /* field,bit[14:8],RO,default=0x00 */
#define H10_PLLB_DTC_CODE_Ff                    0x000000ff /* field,bit[7:0],RO,default=0x00 */
#define H10_CS_CSR77_ALLf                       0xffffffff /* reg,default=0x01853068 */
#define H10_PLLB_KP_COARSEf                     0x0ff00000 /* field,bit[27:20],RW,default=0x18 */
#define H10_PLLB_KI_COARSEf                     0x000f0000 /* field,bit[19:16],RW,default=0x5 */
#define H10_PLLB_KP_FINEf                       0x0000ff00 /* field,bit[15:8],RW,default=0x30 */
#define H10_PLLB_KI_FINEf                       0x000000f0 /* field,bit[7:4],RW,default=0x6 */
#define H10_PLLB_MASH_DITHER_BYPASSf            0x00000008 /* field,bit[3],RW,default=0x1 */
#define H10_PLLB_TMODEf                         0x00000007 /* field,bit[2:0],RW,default=0x0 */
#define H10_CS_CSR78_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_PLLB_TDEV_KPf                       0x01ffffff /* field,bit[24:0],RO,default=0x0000000 */
#define H10_CS_CSR79_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_PLLB_TDEV_KI_ACCUMf                 0x01ffffff /* field,bit[24:0],RO,default=0x0000000 */
#define H10_CS_CSR80_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_PLLB_LPF_CODEf                      0x07fffe00 /* field,bit[26:9],RO,default=0x00000 */
#define H10_PLLB_ABANK_CODEf                    0x000001ff /* field,bit[8:0],RO,default=0x000 */
#define H10_CS_CSR81_ALLf                       0xffffffff /* reg,default=0x003C0402 */
#define H10_PLLB_TMODE_LPF_INT_CODE_0f          0x07fc0000 /* field,bit[26:18],RW,default=0x00F */
#define H10_PLLB_TMODE_LPF_INT_CODE_1f          0x0003fe00 /* field,bit[17:9],RW,default=0x002 */
#define H10_PLLB_TMODE_LPF_FRAC_CODE_0f         0x000001ff /* field,bit[8:0],RW,default=0x002 */
#define H10_CS_CSR82_ALLf                       0xffffffff /* reg,default=0x003C0402 */
#define H10_PLLB_TMODE_LPF_FRAC_CODE_1f         0x07fc0000 /* field,bit[26:18],RW,default=0x00F */
#define H10_PLLB_TMODE_RC_CODE_0f               0x0003fe00 /* field,bit[17:9],RW,default=0x002 */
#define H10_PLLB_TMODE_RC_CODE_1f               0x000001ff /* field,bit[8:0],RW,default=0x002 */
#define H10_CS_CSR83_ALLf                       0xffffffff /* reg,default=0x00000421 */
#define H10_PLLB_SSC_STEP_SIZE_CFG1f            0x00ffffff /* field,bit[23:0],RW,default=0x000421 */
#define H10_CS_CSR84_ALLf                       0xffffffff /* reg,default=0x0C66028F */
#define H10_PLLB_SSC_PERD_NCYCLE_CFG1f          0x0fff0000 /* field,bit[27:16],RW,default=0xC66 */
#define H10_PLLB_SSC_FCW_RECIPROCAL_CFG1f       0x000003ff /* field,bit[9:0],RW,default=0x28F */
#define H10_CS_CSR85_ALLf                       0xffffffff /* reg,default=0x00000004 */
#define H10_PLLB_SSC_MODEf                      0x0000000c /* field,bit[3:2],RW,default=0x1 */
#define H10_PLLB_SSC_DN_MODEf                   0x00000003 /* field,bit[1:0],RW,default=0x0 */
#define H10_CS_CSR86_ALLf                       0xffffffff /* reg,default=0x003FA010 */
#define H10_PLLB_MAX_PBANK_CODEf                0x003f8000 /* field,bit[21:15],RW,default=0x7F */
#define H10_PLLB_AFC_DIFF_THf                   0x00007000 /* field,bit[14:12],RW,default=0x2 */
#define H10_PLLB_P_CNTf                         0x00000c00 /* field,bit[11:10],RW,default=0x0 */
#define H10_PLLB_AFC_WAIT_TIMEf                 0x000003f8 /* field,bit[9:3],RW,default=0x02 */
#define H10_PLLB_OBSV_PBANK_SELf                0x00000007 /* field,bit[2:0],RW,default=0x0 */
#define H10_CS_CSR87_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_PLLB_OBSV_PBANKf                    0x007f0000 /* field,bit[22:16],RO,default=0x00 */
#define H10_PLLB_OBSV_PBANK_TRANSITION_CNTf     0x0000f000 /* field,bit[15:12],RO,default=0x0 */
#define H10_PLLB_OBSV_DIFF_ABS_FIRST_S1f        0x00000fff /* field,bit[11:0],RO,default=0x000 */
#define H10_CS_CSR88_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_PLLB_AFC_DONEf                      0x00002000 /* field,bit[13],RO,default=0x0 */
#define H10_PLLB_AFC_FAILf                      0x00001000 /* field,bit[12],RO,default=0x0 */
#define H10_PLLB_OBSV_DIFF_ABS_FIRST_S2f        0x00000fff /* field,bit[11:0],RO,default=0x000 */
#define H10_CS_CSR89_ALLf                       0xffffffff /* reg,default=0x00004055 */
#define H10_PLLB_TSEN_BYPASSf                   0x00020000 /* field,bit[17],RW,default=0x0 */
#define H10_PLLB_TSEN_PARA_Kf                   0x0001fc00 /* field,bit[16:10],RW,default=0x10 */
#define H10_PLLB_TSEN_PARA_Bf                   0x000003ff /* field,bit[9:0],RW,default=0x055 */
#define H10_CS_CSR90_ALLf                       0xffffffff /* reg,default=0x0004E890 */
#define H10_PLLB_TSEN_PARA_OFFSETf              0x0ff80000 /* field,bit[27:19],RW,default=0x000 */
#define H10_PLLB_TSEN_TEMP_INf                  0x0007fe00 /* field,bit[18:9],RW,default=0x274 */
#define H10_PLLB_TCAL_ABANK_CODEf               0x000001ff /* field,bit[8:0],RO,default=0x090 */
#define H10_CS_CSR91_ALLf                       0xffffffff /* reg,default=0x0F010100 */
#define H10_PLLB_PACQ2INIT_ENf                  0x08000000 /* field,bit[27],RW,default=0x1 */
#define H10_PLLB_ACQ2INIT_ENf                   0x04000000 /* field,bit[26],RW,default=0x1 */
#define H10_PLLB_UNLOCK2ACQ_ENf                 0x02000000 /* field,bit[25],RW,default=0x1 */
#define H10_PLLB_UNLOCK2INIT_ENf                0x01000000 /* field,bit[24],RW,default=0x1 */
#define H10_PLLB_LARGE_TDEV_GEN_MODEf           0x00800000 /* field,bit[23],RW,default=0x0 */
#define H10_PLLB_UNLOCK2INIT_CNT_THf            0x007f8000 /* field,bit[22:15],RW,default=0x02 */
#define H10_PLLB_UNLOCK2INIT_CNTf               0x00007c00 /* field,bit[14:10],RO,default=0x00 */
#define H10_PLLB_TDC_CAL_Kf                     0x000003c0 /* field,bit[9:6],RW,default=0x4 */
#define H10_PLLB_TDC_CAL_BIASf                  0x0000003e /* field,bit[5:1],RW,default=0x00 */
#define H10_PLLB_ADPLL_RO_REFRESHf              0x00000001 /* field,bit[0],RW,default=0x0 */
#define H10_CS_CSR92_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_PLLB_UNLOCK2INIT_FLAG_GEN_SRCf      0x80000000 /* field,bit[31:31],RW,default=0x0 */
#define H10_PLLB_UNLOCK2INIT_CNT_ENf            0x40000000 /* field,bit[30],RW,default=0x0 */
#define H10_PLLB_UNLOCK2INIT_CNT_CLRf           0x20000000 /* field,bit[29],RW,default=0x0 */
#define H10_PLLB_UNLOCK2ACQ_CNTf                0x1f000000 /* field,bit[28:24],RO,default=0x00 */
#define H10_PLLB_UNLOCK2ACQ_CNT_ENf             0x00800000 /* field,bit[23],RW,default=0x0 */
#define H10_PLLB_UNLOCK2ACQ_CNT_CLRf            0x00400000 /* field,bit[22],RW,default=0x0 */
#define H10_PLLB_ACQ2INIT_CNTf                  0x003e0000 /* field,bit[21:17],RO,default=0x00 */
#define H10_PLLB_ACQ2INIT_CNT_ENf               0x00010000 /* field,bit[16],RW,default=0x0 */
#define H10_PLLB_ACQ2INIT_CNT_CLRf              0x00008000 /* field,bit[15],RW,default=0x0 */
#define H10_PLLB_PACQ2INIT_CNTf                 0x00007c00 /* field,bit[14:10],RO,default=0x00 */
#define H10_PLLB_PACQ2INIT_CNT_ENf              0x00000200 /* field,bit[9],RW,default=0x0 */
#define H10_PLLB_PACQ2INIT_CNT_CLRf             0x00000100 /* field,bit[8],RW,default=0x0 */
#define H10_PLLB_ADPLL_LOCKf                    0x00000080 /* field,bit[7],RO,default=0x0 */
#define H10_PLLB_LOCK2UNLOCK_CNTf               0x0000007c /* field,bit[6:2],RO,default=0x00 */
#define H10_PLLB_LOCK2UNLOCK_CNT_ENf            0x00000002 /* field,bit[1],RW,default=0x0 */
#define H10_PLLB_LOCK2UNLOCK_CNT_CLRf           0x00000001 /* field,bit[0],RW,default=0x0 */
#define H10_CS_CSR93_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_CS_CSR94_ALLf                       0xffffffff /* reg,default=0x00008090 */
#define H10_PLLA_PBANK_CODE_CFG2f               0x0000fe00 /* field,bit[15:9],RWW,default=0x40 */
#define H10_PLLA_ABANK_CODE_CFG2f               0x000001ff /* field,bit[8:0],RWW,default=0x090 */
#define H10_CS_CSR95_ALLf                       0xffffffff /* reg,default=0x00008090 */
#define H10_PLLA_PBANK_CODE_CFG1f               0x0000fe00 /* field,bit[15:9],RWW,default=0x40 */
#define H10_PLLA_ABANK_CODE_CFG1f               0x000001ff /* field,bit[8:0],RWW,default=0x090 */
#define H10_CS_CSR96_ALLf                       0xffffffff /* reg,default=0x05000000 */
#define H10_PLLA_DTC_K_2DECODER_CFG1f           0x07fff000 /* field,bit[26:12],RWW,default=0x5000 */
#define H10_PLLA_TDEV_COMPENSATE_K_CFG1f        0x00000fff /* field,bit[11:0],RWW,default=0x000 */
#define H10_CS_CSR97_ALLf                       0xffffffff /* reg,default=0x00007878 */
#define H10_PLLA_DTC_CAL_CODE_OUTPUT_CFG2f      0x0000f000 /* field,bit[15:12],RWW,default=0x7 */
#define H10_PLLA_TDC_CAL_CODE_CFG2f             0x00000f00 /* field,bit[11:8],RWW,default=0x8 */
#define H10_PLLA_DTC_CAL_CODE_OUTPUT_CFG1f      0x000000f0 /* field,bit[7:4],RWW,default=0x7 */
#define H10_PLLA_TDC_CAL_CODE_CFG1f             0x0000000f /* field,bit[3:0],RWW,default=0x8 */
#define H10_CS_CSR98_ALLf                       0xffffffff /* reg,default=0x05000000 */
#define H10_PLLA_DTC_K_2DECODER_CFG2f           0x07fff000 /* field,bit[26:12],RWW,default=0x5000 */
#define H10_PLLA_TDEV_COMPENSATE_K_CFG2f        0x00000fff /* field,bit[11:0],RWW,default=0x000 */
#define H10_CS_CSR99_ALLf                       0xffffffff /* reg,default=0x00008090 */
#define H10_PLLB_PBANK_CODE_CFG2f               0x0000fe00 /* field,bit[15:9],RWW,default=0x40 */
#define H10_PLLB_ABANK_CODE_CFG2f               0x000001ff /* field,bit[8:0],RWW,default=0x090 */
#define H10_CS_CSR100_ALLf                      0xffffffff /* reg,default=0x00008090 */
#define H10_PLLB_PBANK_CODE_CFG1f               0x0000fe00 /* field,bit[15:9],RWW,default=0x40 */
#define H10_PLLB_ABANK_CODE_CFG1f               0x000001ff /* field,bit[8:0],RWW,default=0x090 */
#define H10_CS_CSR101_ALLf                      0xffffffff /* reg,default=0x06400000 */
#define H10_PLLB_DTC_K_2DECODER_CFG1f           0x07fff000 /* field,bit[26:12],RWW,default=0x6400 */
#define H10_PLLB_TDEV_COMPENSATE_K_CFG1f        0x00000fff /* field,bit[11:0],RWW,default=0x000 */
#define H10_CS_CSR102_ALLf                      0xffffffff /* reg,default=0x00007878 */
#define H10_PLLB_DTC_CAL_CODE_OUTPUT_CFG2f      0x0000f000 /* field,bit[15:12],RWW,default=0x7 */
#define H10_PLLB_TDC_CAL_CODE_CFG2f             0x00000f00 /* field,bit[11:8],RWW,default=0x8 */
#define H10_PLLB_DTC_CAL_CODE_OUTPUT_CFG1f      0x000000f0 /* field,bit[7:4],RWW,default=0x7 */
#define H10_PLLB_TDC_CAL_CODE_CFG1f             0x0000000f /* field,bit[3:0],RWW,default=0x8 */
#define H10_CS_CSR103_ALLf                      0xffffffff /* reg,default=0x06400000 */
#define H10_PLLB_DTC_K_2DECODER_CFG2f           0x07fff000 /* field,bit[26:12],RWW,default=0x6400 */
#define H10_PLLB_TDEV_COMPENSATE_K_CFG2f        0x00000fff /* field,bit[11:0],RWW,default=0x000 */
#define H10_CS_CSR104_ALLf                      0xffffffff /* reg,default=0x00000000 */
#define H10_CS_CSR105_ALLf                      0xffffffff /* reg,default=0x00883F80 */
#define H10_GCALIB_CLRf                         0x20000000 /* field,bit[29],RW,default=0x0 */
#define H10_GCALIB_CODE_FORMATf                 0x18000000 /* field,bit[28:27],RW,default=0x0 */
#define H10_CALIB_STARTf                        0x04000000 /* field,bit[26],RWW,default=0x0 */
#define H10_GCALIB_DIRECTIONf                   0x02000000 /* field,bit[25],RW,default=0x0 */
#define H10_GCALIB_TRANS_MAXf                   0x01e00000 /* field,bit[24:21],RW,default=0x4 */
#define H10_GCALIB_INIT_CTRL_CODEf              0x001fc000 /* field,bit[20:14],RWW,default=0x20 */
#define H10_GCALIB_CTRL_CODE_MAXf               0x00003f80 /* field,bit[13:7],RW,default=0x7F */
#define H10_GCALIB_CTRL_CODE_MINf               0x0000007f /* field,bit[6:0],RW,default=0x00 */
#define H10_CS_CSR106_ALLf                      0xffffffff /* reg,default=0x00000100 */
#define H10_CALIB_TRIGGER_SELf                  0x03c00000 /* field,bit[25:22],RW,default=0x0 */
#define H10_GCALIB_DONEf                        0x00200000 /* field,bit[21],RO,default=0x0 */
#define H10_CTRL_CODE_GET_TYPEf                 0x001c0000 /* field,bit[20:18],RW,default=0x0 */
#define H10_GCALIB_CODE_WARNINGf                0x00020000 /* field,bit[17],RO,default=0x0 */
#define H10_ADC_START_MEASUREMENTf              0x00010000 /* field,bit[16],RWW,default=0x0 */
#define H10_DECIMATION_FACTOR_SELf              0x0000c000 /* field,bit[15:14],RW,default=0x0 */
#define H10_ADC_CONVERSION_MODEf                0x00002000 /* field,bit[13],RW,default=0x0 */
#define H10_ADC_FILTER_ORDERf                   0x00001000 /* field,bit[12],RW,default=0x0 */
#define H10_ADC_REFERENCE_VALUEf                0x00000fff /* field,bit[11:0],RW,default=0x100 */
#define H10_CS_CSR107_ALLf                      0xffffffff /* reg,default=0x00000000 */
#define H10_ADC_DEADBAND_SELf                   0x0c000000 /* field,bit[27:26],RW,default=0x0 */
#define H10_DECIMATION_READYf                   0x02000000 /* field,bit[25],RO,default=0x0 */
#define H10_DECIMATION_DATAf                    0x01ffe000 /* field,bit[24:13],RO,default=0x000 */
#define H10_ADC_COMPARE_STATUSf                 0x00001000 /* field,bit[12],RO,default=0x0 */
#define H10_ADC_COMPSTATUS_DEADBAND_Pf          0x00000800 /* field,bit[11],RO,default=0x0 */
#define H10_ADC_COMPSTATUS_DEADBAND_Mf          0x00000400 /* field,bit[10],RO,default=0x0 */
#define H10_CS_CSR108_ALLf                      0xffffffff /* reg,default=0x00190000 */
#define H10_CS_TIMER_EXPf                       0x10000000 /* field,bit[28],RW,default=0x0 */
#define H10_CS_TIMER_BASEf                      0x0fffc000 /* field,bit[27:14],RW,default=0x0064 */
#define H10_CS_TIMER_STARTf                     0x00000002 /* field,bit[1],RWW,default=0x0 */
#define H10_CS_TIMER_CLRf                       0x00000001 /* field,bit[0],RW,default=0x0 */
#define H10_CS_CSR109_ALLf                      0xffffffff /* reg,default=0x00000500 */
#define H10_CS_RD_REFRESHf                      0x00080000 /* field,bit[19],RW,default=0x0 */
#define H10_ADC_TIMER_CLRf                      0x00040000 /* field,bit[18],RW,default=0x0 */
#define H10_ADC_TIMER_BASEf                     0x0003fff0 /* field,bit[17:4],RW,default=0x0050 */
#define H10_ADC_TIMER_EXPf                      0x00000008 /* field,bit[3],RW,default=0x0 */
#define H10_CS_CSR110_ALLf                      0xffffffff /* reg,default=0x00000000 */
#define H10_CS_SPARE_OUTf                       0x0000000c /* field,bit[3:2],RW,default=0x0 */
#define H10_CS_SPARE_INf                        0x00000003 /* field,bit[1:0],RO,default=0x0 */
#define H10_CS_CSR111_ALLf                      0xffffffff /* reg,default=0x00000000 */
#define H10_CS_CSR112_ALLf                      0xffffffff /* reg,default=0x00000000 */
#define H10_CS_CSR113_ALLf                      0xffffffff /* reg,default=0x00000421 */
#define H10_PLLA_SSC_STEP_SIZE_CFG2f            0x00ffffff /* field,bit[23:0],RW,default=0x000421 */
#define H10_CS_CSR114_ALLf                      0xffffffff /* reg,default=0x0C660333 */
#define H10_PLLA_SSC_PERD_NCYCLE_CFG2f          0x0fff0000 /* field,bit[27:16],RW,default=0xC66 */
#define H10_PLLA_SSC_FCW_RECIPROCAL_CFG2f       0x000003ff /* field,bit[9:0],RW,default=0x333 */
#define H10_CS_CSR115_ALLf                      0xffffffff /* reg,default=0x00000421 */
#define H10_PLLB_SSC_STEP_SIZE_CFG2f            0x00ffffff /* field,bit[23:0],RW,default=0x000421 */
#define H10_CS_CSR116_ALLf                      0xffffffff /* reg,default=0x0C660333 */
#define H10_PLLB_SSC_PERD_NCYCLE_CFG2f          0x0fff0000 /* field,bit[27:16],RW,default=0xC66 */
#define H10_PLLB_SSC_FCW_RECIPROCAL_CFG2f       0x000003ff /* field,bit[9:0],RW,default=0x333 */
#define H10_CS_CSR117_ALLf                      0xffffffff /* reg,default=0x14000000 */
#define H10_PLLA_FCW_CFG2f                      0xffffffff /* field,bit[31:0],RW,default=0x14000000 */
#define H10_CS_CSR118_ALLf                      0xffffffff /* reg,default=0x14000000 */
#define H10_PLLB_FCW_CFG2f                      0xffffffff /* field,bit[31:0],RW,default=0x14000000 */
#define H10_CS_CSR119_ALLf                      0xffffffff /* reg,default=0x04000602 */
#define H10_LCD_HIS_STATUSf                     0x08000000 /* field,bit[27],RO,default=0x0 */
#define H10_LCD_WAIT_THRf                       0x07000000 /* field,bit[26:24],RW,default=0x4 */
#define H10_LCD_HIS_CLRf                        0x00800000 /* field,bit[23],RW,default=0x0 */
#define H10_LCD_ONESHOT_MODEf                   0x00400000 /* field,bit[22],RW,default=0x0 */
#define H10_LCD_STATUSf                         0x00200000 /* field,bit[21],RO,default=0x0 */
#define H10_LCD_DONEf                           0x00100000 /* field,bit[20],RO,default=0x0 */
#define H10_LCD_OVERRIDEf                       0x00080000 /* field,bit[19],RW,default=0x0 */
#define H10_LCD_STARTf                          0x00040000 /* field,bit[18],RW,default=0x0 */
#define H10_LCD_THf                             0x0003f000 /* field,bit[17:12],RW,default=0x00 */
#define H10_LCD_FB_CNT_LVf                      0x00000e00 /* field,bit[11:9],RW,default=0x3 */
#define H10_LCD_FB_DIV_RATIOf                   0x000001ff /* field,bit[8:0],RW,default=0x002 */
#define H10_CS_CSR120_ALLf                      0xffffffff /* reg,default=0x00008200 */
#define H10_PLLA_LLD_LCK_THRESHOLDf             0x0007e000 /* field,bit[18:13],RW,default=0x04 */
#define H10_PLLA_LLD_WAIT_THRESHOLDf            0x00001ff8 /* field,bit[12:3],RW,default=0x040 */
#define H10_PLLA_LLD_STARTf                     0x00000004 /* field,bit[2:2],RW,default=0x0 */
#define H10_PLLA_LLD_ONCEf                      0x00000002 /* field,bit[1:1],RW,default=0x0 */
#define H10_PLLA_LLD_CLRf                       0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H10_CS_CSR121_ALLf                      0xffffffff /* reg,default=0x138803E8 */
#define H10_PLLA_LLD_FB_CNT_LVf                 0xffff0000 /* field,bit[31:16],RW,default=0x1388 */
#define H10_PLLA_LLD_REF_CNT_LVf                0x0000ffff /* field,bit[15:0],RW,default=0x03E8 */
#define H10_CS_CSR122_ALLf                      0xffffffff /* reg,default=0x00000002 */
#define H10_PLLA_LLD_HISTORY_CLRf               0x00400000 /* field,bit[22],RW,default=0x0 */
#define H10_PLLA_LLD_HISTORY_STATUSf            0x00200000 /* field,bit[21],RO,default=0x0 */
#define H10_PLLA_LLD_FB_FREQf                   0x001fffe0 /* field,bit[20:5],RO,default=0x0000 */
#define H10_PLLA_LLD_FD_STATEf                  0x00000018 /* field,bit[4:3],RO,default=0x0 */
#define H10_PLLA_LLD_CMP_STATUSf                0x00000004 /* field,bit[2:2],RO,default=0x0 */
#define H10_PLLA_LLD_LCK_STATUSf                0x00000002 /* field,bit[1:1],RO,default=0x1 */
#define H10_PLLA_LLD_DONEf                      0x00000001 /* field,bit[0:0],RO,default=0x0 */
#define H10_CS_CSR123_ALLf                      0xffffffff /* reg,default=0x00000000 */
#define H10_PLLA_LLD_REF_FREQf                  0xffff0000 /* field,bit[31:16],RO,default=0x0000 */
#define H10_PLLA_LLD_DIFF_FREQf                 0x0000ffff /* field,bit[15:0],RO,default=0x0000 */
#define H10_CS_CSR124_ALLf                      0xffffffff /* reg,default=0x00008200 */
#define H10_PLLB_LLD_LCK_THRESHOLDf             0x0007e000 /* field,bit[18:13],RW,default=0x04 */
#define H10_PLLB_LLD_WAIT_THRESHOLDf            0x00001ff8 /* field,bit[12:3],RW,default=0x040 */
#define H10_PLLB_LLD_STARTf                     0x00000004 /* field,bit[2:2],RW,default=0x0 */
#define H10_PLLB_LLD_ONCEf                      0x00000002 /* field,bit[1:1],RW,default=0x0 */
#define H10_PLLB_LLD_CLRf                       0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H10_CS_CSR125_ALLf                      0xffffffff /* reg,default=0x138803E8 */
#define H10_PLLB_LLD_FB_CNT_LVf                 0xffff0000 /* field,bit[31:16],RW,default=0x1388 */
#define H10_PLLB_LLD_REF_CNT_LVf                0x0000ffff /* field,bit[15:0],RW,default=0x03E8 */
#define H10_CS_CSR126_ALLf                      0xffffffff /* reg,default=0x00000002 */
#define H10_PLLB_LLD_HISTORY_CLRf               0x00400000 /* field,bit[22],RW,default=0x0 */
#define H10_PLLB_LLD_HISTORY_STATUSf            0x00200000 /* field,bit[21],RO,default=0x0 */
#define H10_PLLB_LLD_FB_FREQf                   0x001fffe0 /* field,bit[20:5],RO,default=0x0000 */
#define H10_PLLB_LLD_FD_STATEf                  0x00000018 /* field,bit[4:3],RO,default=0x0 */
#define H10_PLLB_LLD_CMP_STATUSf                0x00000004 /* field,bit[2:2],RO,default=0x0 */
#define H10_PLLB_LLD_LCK_STATUSf                0x00000002 /* field,bit[1:1],RO,default=0x1 */
#define H10_PLLB_LLD_DONEf                      0x00000001 /* field,bit[0:0],RO,default=0x0 */
#define H10_CS_CSR127_ALLf                      0xffffffff /* reg,default=0x00000000 */
#define H10_PLLB_LLD_REF_FREQf                  0xffff0000 /* field,bit[31:16],RO,default=0x0000 */
#define H10_PLLB_LLD_DIFF_FREQf                 0x0000ffff /* field,bit[15:0],RO,default=0x0000 */
#define H10_TX_CSR0_ALLf                        0xffffffff /* reg,default=0x00000008 */
#define H10_TX_SLICE_IDf                        0x000001c0 /* field,bit[8:6],RO,default=0x0 */
#define H10_TXRX_ANA_IDf                        0x0000003f /* field,bit[5:0],RO,default=0x08 */
#define H10_TX_CSR1_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H10_TX_FSM_OPERAND_Lf                   0xffff0000 /* field,bit[31:16],RWW,default=0x0000 */
#define H10_TX_FSM_OPERAND_Rf                   0x0000ffff /* field,bit[15:0],RWW,default=0x0000 */
#define H10_TX_CSR2_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H10_TX_FSM_SRAM_OFST_ADDRf              0x03ffc000 /* field,bit[25:14],RW,default=0x000 */
#define H10_TX_FSM_CSR_OFST_ADDRf               0x00003fff /* field,bit[13:0],RO,default=0x0000 */
#define H10_TX_CSR3_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H10_TX_FSM_TIMER_EXPf                   0x78000000 /* field,bit[30:27],RW,default=0x0 */
#define H10_TX_FSM_TIMER_BASEf                  0x07ffe000 /* field,bit[26:13],RW,default=0x0000 */
#define H10_TX_FSM_STARTf                       0x00001000 /* field,bit[12:12],RWW,default=0x0 */
#define H10_TX_FSM_START_ADDRf                  0x00000fff /* field,bit[11:0],RW,default=0x000 */
#define H10_TX_CSR4_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H10_TX_FSM_CALC_RESULTf                 0xffffffff /* field,bit[31:0],RO,default=0x00000000 */
#define H10_TX_CSR5_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H10_TX_FSM_OPERATE_DATAf                0xffffffff /* field,bit[31:0],RO,default=0x00000000 */
#define H10_TX_CSR6_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H10_TX_FSM_OPERATE_ADDRf                0xfffc0000 /* field,bit[31:18],RO,default=0x0000 */
#define H10_TX_FSM_CMD_POINTERf                 0x00000fff /* field,bit[11:0],RO,default=0x000 */
#define H10_TX_CSR7_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H10_TX_FSM_OPERATE_MASKf                0xffc00000 /* field,bit[31:22],RO,default=0x000 */
#define H10_TX_FSM_OPERAND_SELf                 0x00200000 /* field,bit[21:21],RO,default=0x0 */
#define H10_TX_FSM_OPERATORf                    0x001e0000 /* field,bit[20:17],RO,default=0x0 */
#define H10_TX_FSM_DONEf                        0x00010000 /* field,bit[16:16],RO,default=0x0 */
#define H10_TX_FSM_CMDf                         0x0000ff00 /* field,bit[15:8],RO,default=0x00 */
#define H10_TX_FSM_STATUSf                      0x00000030 /* field,bit[5:4],RO,default=0x0 */
#define H10_TX_FSM_POINTER_ERRORf               0x00000008 /* field,bit[3:3],RC,default=0x0 */
#define H10_TX_FSM_CMD_ERRORf                   0x00000004 /* field,bit[2:2],RC,default=0x0 */
#define H10_TX_FSM_APB_SLVERRf                  0x00000001 /* field,bit[0:0],RC,default=0x0 */
#define H10_TX_CSR8_ALLf                        0xffffffff /* reg,default=0x04000000 */
#define H10_TX_FSM_HOLD_ENf                     0x04000000 /* field,bit[26:26],RWW,default=0x1 */
#define H10_TX_FSM_STEP_DEBUGf                  0x02000000 /* field,bit[25:25],RW,default=0x0 */
#define H10_TX_FSM_CLRf                         0x01000000 /* field,bit[24:24],RW,default=0x0 */
#define H10_TX_FSM_STACK_ADDR1f                 0x00fff000 /* field,bit[23:12],RO,default=0x000 */
#define H10_TX_FSM_STACK_ADDR0f                 0x00000fff /* field,bit[11:0],RO ,default=0x000 */
#define H10_TX_CSR9_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H10_TX_FSM_STACK_ADDR3f                 0x00fff000 /* field,bit[23:12],RO,default=0x000 */
#define H10_TX_FSM_STACK_ADDR2f                 0x00000fff /* field,bit[11:0],RO ,default=0x000 */
#define H10_TX_CSR10_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_TX_FSM_VARIABLE_Af                  0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H10_TX_CSR11_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_TX_FSM_VARIABLE_Bf                  0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H10_TX_CSR12_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_TX_FSM_TOP_FSM_REQf                 0x00001000 /* field,bit[12:12],RW,default=0x0 */
#define H10_TX_FSM_TOP_FSM_ADDRf                0x00000fff /* field,bit[11:0],RW,default=0x000 */
#define H10_TX_CSR13_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_TX_CSR14_ALLf                       0xffffffff /* reg,default=0x00DA4D3C */
#define H10_RXREG_CLK_VREF_SELf                 0x01f00000 /* field,bit[24:20],RW,default=0x0D */
#define H10_TXREG_DRV_CTRLf                     0x000c0000 /* field,bit[19:18],RW,default=0x2 */
#define H10_TXREG_DRV_VREF_SELf                 0x0003e000 /* field,bit[17:13],RW,default=0x12 */
#define H10_TXREG_CLK_VREF_SELf                 0x00001f00 /* field,bit[12:8],RW,default=0x0D */
#define H10_TXDRV_UPB_CALf                      0x000000f0 /* field,bit[7:4],RW,default=0x3 */
#define H10_TXDRV_DN_CALf                       0x0000000f /* field,bit[3:0],RW,default=0xC */
#define H10_TX_CSR15_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_TXDRV_DETRX_PWRDNBf                 0x01000000 /* field,bit[24:24],RWW,default=0x0 */
#define H10_TXDP_LPBK_PATH_PWRDNBf              0x00800000 /* field,bit[23:23],RW,default=0x0 */
#define H10_TXDP_LPBK_LOCAL_PWRDNBf             0x00400000 /* field,bit[22:22],RW,default=0x0 */
#define H10_TXCP_CTB_LOCAL_PWRDNBf              0x00200000 /* field,bit[21:21],RWW,default=0x0 */
#define H10_TXCP_CTBCLKDIST_PWRDNBf             0x00100000 /* field,bit[20:20],RW,default=0x0 */
#define H10_TXCP_JITTERGEN_PWRDNBf              0x00080000 /* field,bit[19:19],RW,default=0x0 */
#define H10_TXREG_HTOL_PWRDNBf                  0x00040000 /* field,bit[18:18],RW,default=0x0 */
#define H10_TXDRV_VN_SLEW_PWRDNBf               0x00020000 /* field,bit[17:17],RW,default=0x0 */
#define H10_TXDRV_VP_SLEW_PWRDNBf               0x00010000 /* field,bit[16:16],RW,default=0x0 */
#define H10_TXDRV_POST_TAP_PWRDNBf              0x00008000 /* field,bit[15:15],RWW,default=0x0 */
#define H10_TXDRV_POST_EXTRA_TAP_PWRDNBf        0x00004000 /* field,bit[14:14],RWW,default=0x0 */
#define H10_TXDRV_PRE_TAP_PWRDNBf               0x00002000 /* field,bit[13:13],RWW,default=0x0 */
#define H10_TXDRV_PWRDNBf                       0x00001000 /* field,bit[12:12],RW,default=0x0 */
#define H10_TXCP_CLKTREE_PWRDNBf                0x00000800 /* field,bit[11:11],RW,default=0x0 */
#define H10_TXCP_DSCLK_PWRDNBf                  0x00000400 /* field,bit[10:10],RW,default=0x0 */
#define H10_TXCP_HSCLK1RCV_PWRDNBf              0x00000200 /* field,bit[9:9],RW,default=0x0 */
#define H10_TXCP_HSCLK0RCV_PWRDNBf              0x00000100 /* field,bit[8:8],RW,default=0x0 */
#define H10_TXREG_CLK_LOAD_PWRDNBf              0x00000080 /* field,bit[7:7],RW,default=0x0 */
#define H10_TXREG_DRV_LOAD_PWRDNBf              0x00000040 /* field,bit[6:6],RW,default=0x0 */
#define H10_TXREG_DRV_PWRDNBf                   0x00000020 /* field,bit[5:5],RW,default=0x0 */
#define H10_TXREG_CLK_PWRDNBf                   0x00000010 /* field,bit[4:4],RW,default=0x0 */
#define H10_TXREG_DRV_REF_PWRDNBf               0x00000008 /* field,bit[3:3],RW,default=0x0 */
#define H10_TXREG_CLK_REF_PWRDNBf               0x00000004 /* field,bit[2:2],RW,default=0x0 */
#define H10_RXREG_CLK_REF_PWRDNBf               0x00000002 /* field,bit[1:1],RW,default=0x0 */
#define H10_TXBIAS_PWRDNBf                      0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H10_TX_CSR16_ALLf                       0xffffffff /* reg,default=0x00000007 */
#define H10_TXDRV_SLEW_ICCPf                    0x00018000 /* field,bit[16:15],RW,default=0x0 */
#define H10_TXDRV_SLEW_ICCNf                    0x00006000 /* field,bit[14:13],RW,default=0x0 */
#define H10_TXDRV_VN_SLEWf                      0x00001c00 /* field,bit[12:10],RW,default=0x0 */
#define H10_TXDRV_VP_SLEWf                      0x00000380 /* field,bit[9:7],RW,default=0x0 */
#define H10_TXDRV_IDLE_CTRLf                    0x0000007e /* field,bit[6:1],RW,default=0x03 */
#define H10_TXDRV_SUPPLY_SELf                   0x00000001 /* field,bit[0:0],RW,default=0x1 */
#define H10_TX_CSR17_ALLf                       0xffffffff /* reg,default=0x00000018 */
#define H10_TX_LANE_WIDTH_PINf                  0x00000180 /* field,bit[8:7],RO,default=0x0 */
#define H10_TX_LANE_WIDTHf                      0x00000070 /* field,bit[6:4],RW,default=0x1 */
#define H10_TXCP_DIV_SELf                       0x0000000e /* field,bit[3:1],RW,default=0x4 */
#define H10_TXCP_CLK_SELf                       0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H10_TX_CSR18_ALLf                       0xffffffff /* reg,default=0x00780000 */
#define H10_TXCP_MODEf                          0x06000000 /* field,bit[26:25],RWW,default=0x0 */
#define H10_TXDRV_POST_SELf                     0x01f80000 /* field,bit[24:19],RWW,default=0x0F */
#define H10_TXDRV_PRE_SELf                      0x0007e000 /* field,bit[18:13],RWW,default=0x00 */
#define H10_TXDP_LPBK_SELf                      0x00001000 /* field,bit[12:12],RW,default=0x0 */
#define H10_TXCP_WORDCLK_SELf                   0x00000800 /* field,bit[11:11],RW,default=0x0 */
#define H10_RXCP_CTB_LOCALSELf                  0x00000400 /* field,bit[10:10],RW,default=0x0 */
#define H10_TXCP_CTB_LOCALSELf                  0x00000200 /* field,bit[9:9],RW,default=0x0 */
#define H10_TXCP_CKTREE_AC_BYPASSf              0x00000100 /* field,bit[8:8],RW,default=0x0 */
#define H10_TXCP_RCV_AC_BYPASSf                 0x00000080 /* field,bit[7:7],RW,default=0x0 */
#define H10_TXDRV_HIZ_CTRLf                     0x00000040 /* field,bit[6:6],RW,default=0x0 */
#define H10_TXDRV_IDLE_LOWPOWER_SELf            0x00000020 /* field,bit[5:5],RW,default=0x0 */
#define H10_TXDRV_POST_TAP_POLARITY_SELf        0x00000010 /* field,bit[4:4],RW,default=0x0 */
#define H10_TXDRV_PRE_TAP_POLARITY_SELf         0x00000008 /* field,bit[3:3],RW,default=0x0 */
#define H10_TXDRV_CBOOSTf                       0x00000007 /* field,bit[2:0],RW,default=0x0 */
#define H10_TX_CSR19_ALLf                       0xffffffff /* reg,default=0x00000001 */
#define H10_TXDRV_ENf                           0xffffff00 /* field,bit[31:8],RWW,default=0x000000 */
#define H10_TXDRV_POST_EXTRA_SELf               0x000000fc /* field,bit[7:2],RWW,default=0x00 */
#define H10_TXDRV_DETRX_LEVELf                  0x00000003 /* field,bit[1:0],RW,default=0x1 */
#define H10_TX_CSR20_ALLf                       0xffffffff /* reg,default=0x7FFFFFB0 */
#define H10_TXDRV_OCf                           0x7fffff80 /* field,bit[30:7],RWW,default=0xFFFFFF */
#define H10_TXDRV_IDLE_DLYf                     0x00000070 /* field,bit[6:4],RW,default=0x3 */
#define H10_TXDRV_DETRX_MODEf                   0x0000000e /* field,bit[3:1],RWW,default=0x0 */
#define H10_TXDRV_DETRX_RESULT_SELf             0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H10_TX_CSR21_ALLf                       0xffffffff /* reg,default=0x00000035 */
#define H10_TXDRV_SCf                           0x3fffffc0 /* field,bit[29:6],RWW,default=0x000000 */
#define H10_TXREG_CLK_BLEEDBf                   0x00000020 /* field,bit[5:5],RW,default=0x1 */
#define H10_TXREG_CLK_CTRLf                     0x00000018 /* field,bit[4:3],RW,default=0x2 */
#define H10_TXREG_CLK_BIASf                     0x00000006 /* field,bit[2:1],RW,default=0x2 */
#define H10_TXREG_DRV_BLEEDBf                   0x00000001 /* field,bit[0:0],RW,default=0x1 */
#define H10_TX_CSR22_ALLf                       0xffffffff /* reg,default=0x00048000 */
#define H10_TXREG_DRV_BIASf                     0x00060000 /* field,bit[18:17],RW,default=0x2 */
#define H10_TXREG_VREF_ICV_SELBf                0x00010000 /* field,bit[16:16],RW,default=0x0 */
#define H10_TXBIAS_TESTMODEBf                   0x00008000 /* field,bit[15:15],RW,default=0x1 */
#define H10_TXATB_REG_CLKf                      0x00007000 /* field,bit[14:12],RW,default=0x0 */
#define H10_TXATB_REG_DRVf                      0x00000e00 /* field,bit[11:9],RW,default=0x0 */
#define H10_TXATB_DRVf                          0x000001c0 /* field,bit[8:6],RW,default=0x0 */
#define H10_TXATB_TOPf                          0x00000038 /* field,bit[5:3],RW,default=0x0 */
#define H10_TXATB_BIASf                         0x00000007 /* field,bit[2:0],RW,default=0x0 */
#define H10_TX_CSR23_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_TX_SPAREf                           0x0000ff00 /* field,bit[15:8],RW,default=0x00 */
#define H10_TXCS_SPAREf                         0x000000ff /* field,bit[7:0],RW,default=0x00 */
#define H10_TX_CSR24_ALLf                       0xffffffff /* reg,default=0x000008FF */
#define H10_TX_LANE_STATUSf                     0x00008000 /* field,bit[15:15],RW,default=0x0 */
#define H10_TX_MCLK_ENf                         0x00004000 /* field,bit[14:14],RW,default=0x0 */
#define H10_TX_WCLK_GATEf                       0x00002000 /* field,bit[13:13],RW,default=0x0 */
#define H10_TX_WCLK_ENf                         0x00001000 /* field,bit[12:12],RW,default=0x0 */
#define H10_TX_FFE_CLK_ENf                      0x00000800 /* field,bit[11:11],RW,default=0x1 */
#define H10_TX_PRBS_CLK_ENf                     0x00000400 /* field,bit[10:10],RW,default=0x0 */
#define H10_TX_JTTR_CLK_ENf                     0x00000200 /* field,bit[9:9],RW,default=0x0 */
#define H10_TX_FSM_CLK_ENf                      0x00000100 /* field,bit[8:8],RW,default=0x0 */
#define H10_TX_PA_GRBX_SOFT_RSTNf               0x00000080 /* field,bit[7:7],RW,default=0x1 */
#define H10_TX_FFE_SOFT_RSTNf                   0x00000040 /* field,bit[6:6],RW,default=0x1 */
#define H10_TX_DTCT_SOFT_RSTNf                  0x00000020 /* field,bit[5:5],RW,default=0x1 */
#define H10_TX_BCN_LFPS_SOFT_RSTNf              0x00000010 /* field,bit[4:4],RW,default=0x1 */
#define H10_TX_PRBS_SOFT_RSTNf                  0x00000008 /* field,bit[3:3],RW,default=0x1 */
#define H10_TX_JTTR_SOFT_RSTNf                  0x00000004 /* field,bit[2:2],RW,default=0x1 */
#define H10_TX_FSM_SOFT_RSTNf                   0x00000002 /* field,bit[1:1],RW,default=0x1 */
#define H10_TX_SOFT_RSTNf                       0x00000001 /* field,bit[0:0],RW,default=0x1 */
#define H10_TX_CSR25_ALLf                       0xffffffff /* reg,default=0x000201E0 */
#define H10_TXCP_CLKSLIP_SELf                   0x00100000 /* field,bit[20],RW,default=0x0 */
#define H10_TXCP_CLKSLIPf                       0x00080000 /* field,bit[19],RW,default=0x0 */
#define H10_TX_IDLE_NEGEDGE_DLYf                0x00060000 /* field,bit[18:17],RW,default=0x1 */
#define H10_TX_PA_SYNC_MODEf                    0x00010000 /* field,bit[16:16],RW,default=0x0 */
#define H10_TX_PA_SYNC_STARTf                   0x00008000 /* field,bit[15:15],RWW,default=0x0 */
#define H10_TX_PA_WAIT_TIMEf                    0x00006000 /* field,bit[14:13],RW,default=0x0 */
#define H10_TX_PA_CHECK_LENf                    0x00001800 /* field,bit[12:11],RW,default=0x0 */
#define H10_TX_PA_ADJ_TIMESf                    0x000007c0 /* field,bit[10:6],RW,default=0x07 */
#define H10_TX_IDLE_POSEDGE_DLYf                0x00000030 /* field,bit[5:4],RW,default=0x2 */
#define H10_TX_POLARITY_ENf                     0x00000008 /* field,bit[3:3],RW,default=0x0 */
#define H10_TX_BIT_ORDER_ENf                    0x00000004 /* field,bit[2:2],RW,default=0x0 */
#define H10_TX_TX2RX_PARLPBK_ENf                0x00000002 /* field,bit[1:1],RW,default=0x0 */
#define H10_TX_RX2TX_PARLPBK_ENf                0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H10_TX_CSR26_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_TX_PRBS_ENf                         0x00001000 /* field,bit[12:12],RW,default=0x0 */
#define H10_TX_PRBS_ERR_INJ_ENf                 0x00000800 /* field,bit[11:11],RW,default=0x0 */
#define H10_TX_PRBS_ERR_INJ_ONCEf               0x00000400 /* field,bit[10:10],RW,default=0x0 */
#define H10_TX_PRBS_ERR_INJ_POSITIONf           0x000003e0 /* field,bit[9:5],RW,default=0x00 */
#define H10_TX_PRBS_PATT_SELf                   0x0000001f /* field,bit[4:0],RW,default=0x00 */
#define H10_TX_CSR27_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_TX_PRBS_CUST_PATT_Lf                0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H10_TX_CSR28_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_TX_PRBS_CUST_PATT_Mf                0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H10_TX_CSR29_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_TX_PRBS_CUST_PATT_Hf                0x0000ffff /* field,bit[15:0],RW,default=0x0000 */
#define H10_TX_CSR30_ALLf                       0xffffffff /* reg,default=0x00004000 */
#define H10_TX_LFPS_CTRL_MODEf                  0x01000000 /* field,bit[24],RW,default=0x0 */
#define H10_TX_BCN_LFPS_LENf                    0x00ffe000 /* field,bit[23:13],RW,default=0x002 */
#define H10_TX_BCN_LFPS_DATAf                   0x00001000 /* field,bit[12:12],RW,default=0x0 */
#define H10_TX_BCN_LFPS_DATA_ENf                0x00000800 /* field,bit[11:11],RW,default=0x0 */
#define H10_TX_SHT_LENf                         0x000007ff /* field,bit[10:0],RW,default=0x000 */
#define H10_TX_CSR31_ALLf                       0xffffffff /* reg,default=0x000060C0 */
#define H10_TX_LOCALFSf                         0x0000fc00 /* field,bit[15:10],RW,default=0x18 */
#define H10_TX_LOCALLFf                         0x000003f0 /* field,bit[9:4],RW,default=0x0C */
#define H10_TX_FFE_ERR0f                        0x00000004 /* field,bit[2:2],RO,default=0x0 */
#define H10_TX_FFE_ERR1f                        0x00000002 /* field,bit[1:1],RO,default=0x0 */
#define H10_TX_FFE_ERR2f                        0x00000001 /* field,bit[0:0],RO,default=0x0 */
#define H10_TX_CSR32_ALLf                       0xffffffff /* reg,default=0x03E80064 */
#define H10_TX_DTCT_T1f                         0x1fff0000 /* field,bit[28:16],RW,default=0x03E8 */
#define H10_TX_DTCT_T2f                         0x000007ff /* field,bit[10:0],RW,default=0x064 */
#define H10_TX_CSR33_ALLf                       0xffffffff /* reg,default=0x03E803E8 */
#define H10_TX_DETECTRX_READYf                  0x20000000 /* field,bit[29:29],RO,default=0x0 */
#define H10_TX_DETECTRX_RESULTf                 0x10000000 /* field,bit[28:28],RO,default=0x0 */
#define H10_TX_DTCT_T3f                         0x07ff0000 /* field,bit[26:16],RW,default=0x3E8 */
#define H10_TX_DTCT_T4f                         0x00001fff /* field,bit[12:0],RW,default=0x03E8 */
#define H10_TX_CSR34_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_TX_SOFT_INTf                        0x00004000 /* field,bit[14:14],RW,default=0x0 */
#define H10_TX_JITTER_ENf                       0x00002000 /* field,bit[13:13],RW,default=0x0 */
#define H10_TX_JITTER_DELAYLINE_CTRLf           0x00001f80 /* field,bit[12:7],RW,default=0x00 */
#define H10_TX_JITTER_AMP_SELf                  0x00000078 /* field,bit[6:3],RW,default=0x0 */
#define H10_TX_JITTER_FREQ_SELf                 0x00000007 /* field,bit[2:0],RW,default=0x0 */
#define H10_TX_CSR35_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_ITFMG_TX_MARGIN_PIN_ENf             0x00000800 /* field,bit[11:11],RW,default=0x0 */
#define H10_ITFMG_TX_DEEMPH_PIN_ENf             0x00000400 /* field,bit[10:10],RW,default=0x0 */
#define H10_ITFMG_TX_DETECTRX_PIN_ENf           0x00000200 /* field,bit[9:9],RW,default=0x0 */
#define H10_ITFMG_TX_ELECIDLE_PIN_ENf           0x00000100 /* field,bit[8:8],RW,default=0x0 */
#define H10_ITFMG_TX_LFPS_EN_PIN_ENf            0x00000080 /* field,bit[7:7],RW,default=0x0 */
#define H10_ITFMG_TX_MARGIN_FSM_REQ_ENf         0x00000040 /* field,bit[6:6],RW,default=0x0 */
#define H10_ITFMG_TX_DEEMPH_FSM_REQ_ENf         0x00000020 /* field,bit[5:5],RW,default=0x0 */
#define H10_ITFMG_TX_DETECTRX_FSM_REQ_ENf       0x00000010 /* field,bit[4:4],RW,default=0x0 */
#define H10_ITFMG_TX_ELECIDLE_FSM_REQ_ENf       0x00000008 /* field,bit[3:3],RW,default=0x0 */
#define H10_ITFMG_TX_LFPS_EN_FSM_REQ_ENf        0x00000004 /* field,bit[2:2],RW,default=0x0 */
#define H10_ITFMG_TX_RATE_FSM_REQ_ENf           0x00000002 /* field,bit[1:1],RW,default=0x0 */
#define H10_ITFMG_TX_POWERDOWN_FSM_REQ_ENf      0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H10_TX_CSR36_ALLf                       0xffffffff /* reg,default=0x0F004500 */
#define H10_TX_ALL_SLICE_PLLA_REQf              0x08000000 /* field,bit[27:27],RO,default=0x1 */
#define H10_TX_ALL_SLICE_PLLB_REQf              0x04000000 /* field,bit[26:26],RO,default=0x1 */
#define H10_TX_PLLB_REQf                        0x02000000 /* field,bit[25:25],RW,default=0x1 */
#define H10_TX_PLLA_REQf                        0x01000000 /* field,bit[24:24],RW,default=0x1 */
#define H10_ITFMG_TX_LFPS_ENf                   0x00800000 /* field,bit[23:23],RW,default=0x0 */
#define H10_ITFMG_TX_ELECIDLEf                  0x00400000 /* field,bit[22:22],RW,default=0x0 */
#define H10_ITFMG_TX_DETECTRXf                  0x00200000 /* field,bit[21:21],RW,default=0x0 */
#define H10_ITFMG_TX_MARGINf                    0x001c0000 /* field,bit[20:18],RW,default=0x0 */
#define H10_ITFMG_TX_DEEMPHf                    0x0003ffff /* field,bit[17:0],RW,default=0x04500 */
#define H10_TX_CSR37_ALLf                       0xffffffff /* reg,default=0x10004500 */
#define H10_ITFMG_TX_POWERDOWN_STATUSf          0x78000000 /* field,bit[30:27],RO,default=0x2 */
#define H10_ITFMG_TX_RATE_STATUSf               0x07000000 /* field,bit[26:24],RO,default=0x0 */
#define H10_ITFMG_TX_LFPS_EN_STATUSf            0x00800000 /* field,bit[23:23],RO,default=0x0 */
#define H10_ITFMG_TX_ELECIDLE_STATUSf           0x00400000 /* field,bit[22:22],RO,default=0x0 */
#define H10_ITFMG_TX_DETECTRX_STATUSf           0x00200000 /* field,bit[21:21],RO,default=0x0 */
#define H10_ITFMG_TX_MARGIN_STATUSf             0x001c0000 /* field,bit[20:18],RO,default=0x0 */
#define H10_ITFMG_TX_DEEMPH_STATUSf             0x0003ffff /* field,bit[17:0],RO,default=0x04500 */
#define H10_TX_CSR38_ALLf                       0xffffffff /* reg,default=0x10404500 */
#define H10_TX_LANE_POWERDOWN_PINf              0x78000000 /* field,bit[30:27],RO,default=0x2 */
#define H10_ITFMG_TX_RATE_TOP_STATUSf           0x07000000 /* field,bit[26:24],RO,default=0x0 */
#define H10_ITFMG_TX_LFPS_EN_PIN_STATUSf        0x00800000 /* field,bit[23:23],RO,default=0x0 */
#define H10_ITFMG_TX_ELECIDLE_PIN_STATUSf       0x00400000 /* field,bit[22:22],RO,default=0x1 */
#define H10_ITFMG_TX_DETECTRX_PIN_STATUSf       0x00200000 /* field,bit[21:21],RO,default=0x0 */
#define H10_ITFMG_TX_MARGIN_PIN_STATUSf         0x001c0000 /* field,bit[20:18],RO,default=0x0 */
#define H10_ITFMG_TX_DEEMPH_PIN_STATUSf         0x0003ffff /* field,bit[17:0],RO,default=0x04500 */
#define H10_TX_CSR39_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_TX_ITFMG_CURR_MASTERf               0x00ff0000 /* field,bit[23:16],RO,default=0x00 */
#define H10_TX_LANE_PHY_MODE_PINf               0x0000f000 /* field,bit[15:12],RO,default=0x0 */
#define H10_ITFMG_TX_FSM_PWR_SW_ADDRf           0x00000fff /* field,bit[11:0],RW,default=0x000 */
#define H10_TX_CSR40_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_ITFMG_TX_FSM_RATE_SW_ADDRf          0x00fff000 /* field,bit[23:12],RW,default=0x000 */
#define H10_ITFMG_TX_FSM_ITFMG_ADDRf            0x00000fff /* field,bit[11:0],RW,default=0x000 */
#define H10_TX_CSR41_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_PMA_TX_SPARE_INf                    0x0000000c /* field,bit[3:2],RO,default=0x0 */
#define H10_PAM_TX_SPARE_OUTf                   0x00000003 /* field,bit[1:0],RW,default=0x0 */
#define H10_TX_CSR42_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_TX_DIG_SPARE0f                      0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H10_TX_CSR43_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_TX_DIG_SPARE1f                      0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H10_TX_CSR44_ALLf                       0xffffffff /* reg,default=0x00000030 */
#define H10_TXTX_AUX_SPAREf                     0x00001c00 /* field,bit[12:10],RW,default=0x0 */
#define H10_TXTX_AUX_RX_VCM_ENf                 0x00000200 /* field,bit[9:9],RW,default=0x0 */
#define H10_TXTX_AUX_POLARITY_CTRLf             0x00000100 /* field,bit[8:8],RW,default=0x0 */
#define H10_TXTX_AUX_RX_HYS_SELf                0x000000c0 /* field,bit[7:6],RW,default=0x0 */
#define H10_TXTX_AUX_TX_AMP_CTRLf               0x00000020 /* field,bit[5:5],RW,default=0x1 */
#define H10_TXTX_AUX_TXDP_IN_PIN_ENf            0x00000010 /* field,bit[4:4],RW,default=0x1 */
#define H10_TXTX_AUX_TXDP_INf                   0x00000008 /* field,bit[3:3],RW,default=0x0 */
#define H10_TXTX_AUX_RX_ENf                     0x00000004 /* field,bit[2:2],RW,default=0x0 */
#define H10_TXTX_AUX_TX_ENf                     0x00000002 /* field,bit[1:1],RW,default=0x0 */
#define H10_TXTX_AUX_PWRDNBf                    0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H10_RX_CSR0_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H10_RX_SLICE_IDf                        0x00000007 /* field,bit[2:0],RO,default=0x0 */
#define H10_RX_CSR1_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H10_RX_FSM_OPERAND_Lf                   0xffff0000 /* field,bit[31:16],RWW,default=0x0000 */
#define H10_RX_FSM_OPERAND_Rf                   0x0000ffff /* field,bit[15:0],RWW,default=0x0000 */
#define H10_RX_CSR2_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H10_RX_FSM_SRAM_OFST_ADDRf              0x03ffc000 /* field,bit[25:14],RW,default=0x000 */
#define H10_RX_FSM_CSR_OFST_ADDRf               0x00003fff /* field,bit[13:0],RO,default=0x0000 */
#define H10_RX_CSR3_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H10_RX_FSM_TIMER_EXPf                   0x78000000 /* field,bit[30:27],RW,default=0x0 */
#define H10_RX_FSM_TIMER_BASEf                  0x07ffe000 /* field,bit[26:13],RW,default=0x0000 */
#define H10_RX_FSM_STARTf                       0x00001000 /* field,bit[12:12],RWW,default=0x0 */
#define H10_RX_FSM_START_ADDRf                  0x00000fff /* field,bit[11:0],RW,default=0x000 */
#define H10_RX_CSR4_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H10_RX_FSM_CALC_RESULTf                 0xffffffff /* field,bit[31:0],RO,default=0x00000000 */
#define H10_RX_CSR5_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H10_RX_FSM_OPERATE_DATAf                0xffffffff /* field,bit[31:0],RO,default=0x00000000 */
#define H10_RX_CSR6_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H10_RX_FSM_OPERATE_ADDRf                0xfffc0000 /* field,bit[31:18],RO,default=0x0000 */
#define H10_RX_FSM_CMD_POINTERf                 0x00000fff /* field,bit[11:0],RO,default=0x000 */
#define H10_RX_CSR7_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H10_RX_FSM_OPERATE_MASKf                0xffc00000 /* field,bit[31:22],RO,default=0x000 */
#define H10_RX_FSM_OPERAND_SELf                 0x00200000 /* field,bit[21:21],RO,default=0x0 */
#define H10_RX_FSM_OPERATORf                    0x001e0000 /* field,bit[20:17],RO,default=0x0 */
#define H10_RX_FSM_DONEf                        0x00010000 /* field,bit[16:16],RO,default=0x0 */
#define H10_RX_FSM_CMDf                         0x0000ff00 /* field,bit[15:8],RO,default=0x00 */
#define H10_RX_FSM_STATUSf                      0x00000030 /* field,bit[5:4],RO,default=0x0 */
#define H10_RX_FSM_POINTER_ERRORf               0x00000008 /* field,bit[3:3],RC,default=0x0 */
#define H10_RX_FSM_CMD_ERRORf                   0x00000004 /* field,bit[2:2],RC,default=0x0 */
#define H10_RX_FSM_APB_SLVERRf                  0x00000001 /* field,bit[0:0],RC,default=0x0 */
#define H10_RX_CSR8_ALLf                        0xffffffff /* reg,default=0x04000000 */
#define H10_RX_FSM_HOLD_ENf                     0x04000000 /* field,bit[26:26],RWW,default=0x1 */
#define H10_RX_FSM_STEP_DEBUGf                  0x02000000 /* field,bit[25:25],RW,default=0x0 */
#define H10_RX_FSM_CLRf                         0x01000000 /* field,bit[24:24],RW,default=0x0 */
#define H10_RX_FSM_STACK_ADDR1f                 0x00fff000 /* field,bit[23:12],RO,default=0x000 */
#define H10_RX_FSM_STACK_ADDR0f                 0x00000fff /* field,bit[11:0],RO ,default=0x000 */
#define H10_RX_CSR9_ALLf                        0xffffffff /* reg,default=0x00000000 */
#define H10_RX_FSM_STACK_ADDR3f                 0x00fff000 /* field,bit[23:12],RO,default=0x000 */
#define H10_RX_FSM_STACK_ADDR2f                 0x00000fff /* field,bit[11:0],RO ,default=0x000 */
#define H10_RX_CSR10_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RX_FSM_VARIABLE_Af                  0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H10_RX_CSR11_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RX_FSM_VARIABLE_Bf                  0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H10_RX_CSR12_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RX_FSM_TOP_FSM_REQf                 0x00001000 /* field,bit[12:12],RW,default=0x0 */
#define H10_RX_FSM_TOP_FSM_ADDRf                0x00000fff /* field,bit[11:0],RW,default=0x000 */
#define H10_RX_CSR13_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RX_CSR14_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RXPI_EDGE_CML2CMOS_PWRDNBf          0x00020000 /* field,bit[17],RW,default=0x0 */
#define H10_RXPI_EDGE_PICORE_PWRDNBf            0x00010000 /* field,bit[16],RW,default=0x0 */
#define H10_RXPI_EDGE_PREDRV_PWRDNBf            0x00008000 /* field,bit[15],RW,default=0x0 */
#define H10_RXPI_EDGE_PI_PWRDNBf                0x00004000 /* field,bit[14],RW,default=0x0 */
#define H10_RXCTLE_STG3_ODD_PWRDNBf             0x00002000 /* field,bit[13],RW,default=0x0 */
#define H10_RXCTLE_STG3_EVEN_PWRDNBf            0x00001000 /* field,bit[12],RW,default=0x0 */
#define H10_RXCTLE_STG2_PWRDNBf                 0x00000800 /* field,bit[11],RW,default=0x0 */
#define H10_RXCTLE_STG1_PWRDNBf                 0x00000400 /* field,bit[10],RW,default=0x0 */
#define H10_RXCTLE_STG3_BIAS_PWRDNBf            0x00000200 /* field,bit[9],RW,default=0x0 */
#define H10_RXCTLE_STG2_BIAS_PWRDNBf            0x00000100 /* field,bit[8],RW,default=0x0 */
#define H10_RXCTLE_STG1_BIAS_PWRDNBf            0x00000080 /* field,bit[7],RW,default=0x0 */
#define H10_RXCTLE_PWRDNBf                      0x00000040 /* field,bit[6],RW,default=0x0 */
#define H10_RXCTLE_VCMREF_PWRDNBf               0x00000020 /* field,bit[5],RW,default=0x0 */
#define H10_RXPI_QDIV_PWRDNBf                   0x00000010 /* field,bit[4],RW,default=0x0 */
#define H10_RXCP_DSCLK_PWRDNBf                  0x00000008 /* field,bit[3],RW,default=0x0 */
#define H10_RXCP_HSCLK1RCV_PWRDNBf              0x00000004 /* field,bit[2],RW,default=0x0 */
#define H10_RXCP_HSCLK0RCV_PWRDNBf              0x00000002 /* field,bit[1],RW,default=0x0 */
#define H10_RXREG_CLK_LOAD_PWRDNBf              0x00000001 /* field,bit[0],RW,default=0x0 */
#define H10_RX_CSR15_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RXCTLE_OFFSET_DAC_PWRDNBf           0x08000000 /* field,bit[27],RW,default=0x0 */
#define H10_RXCTLE_LPBK_PWRDNBf                 0x04000000 /* field,bit[26],RW,default=0x0 */
#define H10_RXDP_LPBK_PATH_PWRDNBf              0x02000000 /* field,bit[25],RW,default=0x0 */
#define H10_RXCP_WDIV66B_PWRDNBf                0x01000000 /* field,bit[24],RW,default=0x0 */
#define H10_RXLOSDET_PWRDNBf                    0x00800000 /* field,bit[23],RW,default=0x0 */
#define H10_RXLFPSDET_PWRDNBf                   0x00400000 /* field,bit[22],RW,default=0x0 */
#define H10_RXJTAG_PWRDNBf                      0x00200000 /* field,bit[21],RW,default=0x0 */
#define H10_RXDP_MON_SLICERIB_PWRDNBf           0x00100000 /* field,bit[20],RW,default=0x0 */
#define H10_RXDP_MON_SLICERI_PWRDNBf            0x00080000 /* field,bit[19],RW,default=0x0 */
#define H10_RXDP_MON_DEMUX_PWRDNBf              0x00040000 /* field,bit[18],RW,default=0x0 */
#define H10_RXPI_MON_CML2CMOS_PWRDNBf           0x00020000 /* field,bit[17],RW,default=0x0 */
#define H10_RXPI_MON_PICORE_PWRDNBf             0x00010000 /* field,bit[16],RW,default=0x0 */
#define H10_RXPI_MON_PREDRV_PWRDNBf             0x00008000 /* field,bit[15],RW,default=0x0 */
#define H10_RXPI_MON_PI_PWRDNBf                 0x00004000 /* field,bit[14],RW,default=0x0 */
#define H10_RXPI_QDIV_MON_PWRDNBf               0x00002000 /* field,bit[13],RW,default=0x0 */
#define H10_RXDP_EDGE_DEMUX_PWRDNBf             0x00001000 /* field,bit[12],RW,default=0x0 */
#define H10_RXDP_EDGE_SLICERIB_PWRDNBf          0x00000800 /* field,bit[11],RW,default=0x0 */
#define H10_RXDP_EDGE_SLICERI_PWRDNBf           0x00000400 /* field,bit[10],RW,default=0x0 */
#define H10_RXDP_CENTER_DEMUX_PWRDNBf           0x00000200 /* field,bit[9],RW,default=0x0 */
#define H10_RXDP_CENTER_SLICERIB_PWRDNBf        0x00000100 /* field,bit[8],RW,default=0x0 */
#define H10_RXDP_CENTER_SLICERI_PWRDNBf         0x00000080 /* field,bit[7],RW,default=0x0 */
#define H10_RXCP_WDIV_PWRDNBf                   0x00000040 /* field,bit[6],RW,default=0x0 */
#define H10_RXPI_CENTER_CML2CMOS_PWRDNBf        0x00000020 /* field,bit[5],RW,default=0x0 */
#define H10_RXPI_CENTER_PICORE_PWRDNBf          0x00000010 /* field,bit[4],RW,default=0x0 */
#define H10_RXPI_CENTER_PREDRV_PWRDNBf          0x00000008 /* field,bit[3],RW,default=0x0 */
#define H10_RXPI_CENTER_PI_PWRDNBf              0x00000004 /* field,bit[2],RW,default=0x0 */
#define H10_RXFE_VCMREF_PWRDNBf                 0x00000002 /* field,bit[1],RW,default=0x0 */
#define H10_RXREG_CLK_PWRDNBf                   0x00000001 /* field,bit[0],RW,default=0x0 */
#define H10_RX_CSR16_ALLf                       0xffffffff /* reg,default=0x003DF450 */
#define H10_RXCP_CLK_SELf                       0x00800000 /* field,bit[23:23],RW,default=0x0 */
#define H10_RXPI_CML2CMOS_RES_CTRLf             0x00600000 /* field,bit[22:21],RW,default=0x1 */
#define H10_RXPI_CORE_INL_ADJUST_ENBf           0x001f0000 /* field,bit[20:16],RW,default=0x1D */
#define H10_RXPI_CORE_SR_CTRLf                  0x0000f000 /* field,bit[15:12],RW,default=0xF */
#define H10_RXPI_TAP_WEIGHT_CTRLf               0x00000c00 /* field,bit[11:10],RW,default=0x1 */
#define H10_RXPI_PREDRV_CAP_SELf                0x00000300 /* field,bit[9:8],RW,default=0x0 */
#define H10_RXPI_PREDRVf                        0x000000f8 /* field,bit[7:3],RW,default=0x0A */
#define H10_RXCP_DIV_SELf                       0x00000007 /* field,bit[2:0],RW,default=0x0 */
#define H10_RX_CSR17_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RXCS_SPAREf                         0x00007800 /* field,bit[14:11],RW,default=0x0 */
#define H10_RX_SPAREf                           0x00000780 /* field,bit[10:7],RW,default=0x0 */
#define H10_RXCP_CTB_PI_CLK_PM_SELf             0x00000010 /* field,bit[4:4],RW,default=0x0 */
#define H10_RXCP_CTB_PI_CLK_SELf                0x0000000c /* field,bit[3:2],RW,default=0x0 */
#define H10_RXCP_CTBSRC_SELf                    0x00000003 /* field,bit[1:0],RW,default=0x0 */
#define H10_RX_CSR18_ALLf                       0xffffffff /* reg,default=0x081020E1 */
#define H10_RXCTLE_OFFSET_DACMf                 0x0fe00000 /* field,bit[27:21],RW,default=0x40 */
#define H10_RXCTLE_OFFSET_DACPf                 0x001fc000 /* field,bit[20:14],RW,default=0x40 */
#define H10_RXTERM_CALf                         0x00003c00 /* field,bit[13:10],RW,default=0x8 */
#define H10_RXLOSDET_THRf                       0x000003e0 /* field,bit[9:5],RW,default=0x07 */
#define H10_RXLOSDET_CALCODEf                   0x0000001f /* field,bit[4:0],RW,default=0x01 */
#define H10_RX_CSR19_ALLf                       0xffffffff /* reg,default=0x0C1000F3 */
#define H10_RXCTLE_LATCH_OFFSETCAL_ENBf         0x08000000 /* field,bit[27:27],RW,default=0x1 */
#define H10_RXCTLE_LATCH_OFFSETMEAS_ENBf        0x04000000 /* field,bit[26:26],RW,default=0x1 */
#define H10_RXCTLE_BYPASSf                      0x02000000 /* field,bit[25:25],RW,default=0x0 */
#define H10_RXCTLE_AUX_GAIN_CTLRf               0x01800000 /* field,bit[24:23],RW,default=0x0 */
#define H10_RXCTLE_AUX_LOW_CURRENT_SELf         0x00400000 /* field,bit[22:22],RW,default=0x0 */
#define H10_RXCTLE_VCMREF_SELf                  0x00300000 /* field,bit[21:20],RW,default=0x1 */
#define H10_RXCTLE_GAIN_CTLRf                   0x000f0000 /* field,bit[19:16],RW,default=0x0 */
#define H10_RXCTLE_BOOST_CTLCf                  0x0000f000 /* field,bit[15:12],RW,default=0x0 */
#define H10_RXCTLE_BOOST_CTLRf                  0x00000f00 /* field,bit[11:8],RW,default=0x0 */
#define H10_RXLOSDET_CONFIGf                    0x000000f0 /* field,bit[7:4],RW,default=0xF */
#define H10_RXLOSDET_HYSf                       0x0000000c /* field,bit[3:2],RW,default=0x0 */
#define H10_RXLOSDET_CALDAC_ENBf                0x00000002 /* field,bit[1:1],RW,default=0x1 */
#define H10_RXLOSDET_CAL_ENBf                   0x00000001 /* field,bit[0:0],RW,default=0x1 */
#define H10_RX_CSR20_ALLf                       0xffffffff /* reg,default=0x0002A096 */
#define H10_RXCP_CTB_WORDCLK_66B_SELf           0x04000000 /* field,bit[26:26],RW,default=0x0 */
#define H10_RXDP_DFETAP1_FORCE_MODEf            0x02000000 /* field,bit[25:25],RWW,default=0x0 */
#define H10_RXDP_DFETAP1_D1_SELf                0x01000000 /* field,bit[24:24],RWW,default=0x0 */
#define H10_RXFE_HPF_MUTEf                      0x00800000 /* field,bit[23:23],RW,default=0x0 */
#define H10_RXFE_HPF_CTLCf                      0x00600000 /* field,bit[22:21],RW,default=0x0 */
#define H10_RXFE_HPF_CTLRf                      0x00180000 /* field,bit[20:19],RW,default=0x0 */
#define H10_RXFE_VCMREFM_SELf                   0x00060000 /* field,bit[18:17],RW,default=0x1 */
#define H10_RXFE_VCMREFP_SELf                   0x00018000 /* field,bit[16:15],RW,default=0x1 */
#define H10_RXLFPSDET_THRf                      0x00003000 /* field,bit[13:12],RW,default=0x2 */
#define H10_RXTERM_EXTENSIONf                   0x00000600 /* field,bit[10:9],RW,default=0x0 */
#define H10_RXPI_CML2CMOS_AC_BYPASSf            0x00000100 /* field,bit[8:8],RW,default=0x0 */
#define H10_RXPI_PREDRV_LOWPWR_ENBf             0x00000080 /* field,bit[7:7],RW,default=0x1 */
#define H10_RXCP_CLK_AC_BYPASSf                 0x00000040 /* field,bit[6:6],RW,default=0x0 */
#define H10_RXREG_CLK_BIASf                     0x00000018 /* field,bit[4:3],RW,default=0x2 */
#define H10_RXREG_CLK_BLEEDBf                   0x00000004 /* field,bit[2:2],RW,default=0x1 */
#define H10_RXREG_CLK_CTRLf                     0x00000003 /* field,bit[1:0],RW,default=0x2 */
#define H10_RX_CSR21_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RXATB_LOSDETf                       0x00400000 /* field,bit[22:22],RW,default=0x0 */
#define H10_RXATB_CTLE_DOUTf                    0x00380000 /* field,bit[21:19],RW,default=0x0 */
#define H10_RXATB_RXFEf                         0x00070000 /* field,bit[18:16],RW,default=0x0 */
#define H10_RXATB_EDGE_HVCC_INTf                0x0000e000 /* field,bit[15:13],RW,default=0x0 */
#define H10_RXATB_CENTER_HVCC_INTf              0x00001c00 /* field,bit[12:10],RW,default=0x0 */
#define H10_RXATB_TOP_HVCC_INTf                 0x000003c0 /* field,bit[9:6],RW,default=0x0 */
#define H10_RXATB_REG_CLKf                      0x00000038 /* field,bit[5:3],RW,default=0x0 */
#define H10_RXATB_TOPf                          0x00000007 /* field,bit[2:0],RW,default=0x0 */
#define H10_RX_CSR22_ALLf                       0xffffffff /* reg,default=0x81020400 */
#define H10_RXDP_CENTER_LATCHI_OFFSETM_D0f      0xfe000000 /* field,bit[31:25],RO,default=0x40 */
#define H10_RXDP_CENTER_LATCHI_OFFSETM_D1f      0x01fc0000 /* field,bit[24:18],RO,default=0x40 */
#define H10_RXDP_CENTER_LATCHI_OFFSETP_D0f      0x0003f800 /* field,bit[17:11],RO,default=0x40 */
#define H10_RXDP_CENTER_LATCHI_OFFSETP_D1f      0x000007f0 /* field,bit[10:4],RO,default=0x40 */
#define H10_RX_CSR23_ALLf                       0xffffffff /* reg,default=0x81020400 */
#define H10_RXDP_CENTER_LATCHIB_OFFSETM_D0f     0xfe000000 /* field,bit[31:25],RO,default=0x40 */
#define H10_RXDP_CENTER_LATCHIB_OFFSETM_D1f     0x01fc0000 /* field,bit[24:18],RO,default=0x40 */
#define H10_RXDP_CENTER_LATCHIB_OFFSETP_D0f     0x0003f800 /* field,bit[17:11],RO,default=0x40 */
#define H10_RXDP_CENTER_LATCHIB_OFFSETP_D1f     0x000007f0 /* field,bit[10:4],RO,default=0x40 */
#define H10_RX_CSR24_ALLf                       0xffffffff /* reg,default=0x81020400 */
#define H10_RXDP_EDGE_LATCHI_OFFSETMf           0xfe000000 /* field,bit[31:25],RO,default=0x40 */
#define H10_RXDP_EDGE_LATCHI_OFFSETPf           0x01fc0000 /* field,bit[24:18],RO,default=0x40 */
#define H10_RXDP_EDGE_LATCHIB_OFFSETMf          0x0003f800 /* field,bit[17:11],RO,default=0x40 */
#define H10_RXDP_EDGE_LATCHIB_OFFSETPf          0x000007f0 /* field,bit[10:4],RO,default=0x40 */
#define H10_RX_CSR25_ALLf                       0xffffffff /* reg,default=0x81020408 */
#define H10_RXDP_MON_LATCHI_OFFSETMf            0xfe000000 /* field,bit[31:25],RO,default=0x40 */
#define H10_RXDP_MON_LATCHI_OFFSETPf            0x01fc0000 /* field,bit[24:18],RO,default=0x40 */
#define H10_RXDP_MON_LATCHIB_OFFSETMf           0x0003f800 /* field,bit[17:11],RO,default=0x40 */
#define H10_RXDP_MON_LATCHIB_OFFSETPf           0x000007f0 /* field,bit[10:4],RO,default=0x40 */
#define H10_RX_A2D_TIELOf                       0x00000008 /* field,bit[3:3],RW,default=0x1 */
#define H10_RXJTAG_OUT_Pf                       0x00000004 /* field,bit[2:2],RO,default=0x0 */
#define H10_RXJTAG_OUT_Mf                       0x00000002 /* field,bit[1:1],RO,default=0x0 */
#define H10_RX_CSR26_ALLf                       0xffffffff /* reg,default=0x00000052 */
#define H10_RXJTAG_ACMODE_ENBf                  0x00000040 /* field,bit[6:6],RW,default=0x1 */
#define H10_RXJTAG_SELf                         0x00000020 /* field,bit[5:5],RW,default=0x0 */
#define H10_RXJTAG_THRf                         0x00000018 /* field,bit[4:3],RW,default=0x2 */
#define H10_RXJTAG_INITCLKf                     0x00000004 /* field,bit[2:2],RW,default=0x0 */
#define H10_RXJTAG_INITPf                       0x00000002 /* field,bit[1:1],RW,default=0x1 */
#define H10_RXJTAG_INITMf                       0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H10_RX_CSR27_ALLf                       0xffffffff /* reg,default=0x0000BD2C */
#define H10_RX_LOS_EIOS_ENDf                    0x00080000 /* field,bit[19:19],RW,default=0x0 */
#define H10_RX_LFLOS_HISTORYf                   0x00040000 /* field,bit[18:18],RO,default=0x0 */
#define H10_RX_RX2TX_PARLPBK_ENf                0x00020000 /* field,bit[17:17],RW,default=0x0 */
#define H10_RX_TX2RX_PARLPBK_ENf                0x00010000 /* field,bit[16:16],RW,default=0x0 */
#define H10_RX_LOS_SOFT_RSTNf                   0x00008000 /* field,bit[15:15],RW,default=0x1 */
#define H10_RX_LOS_CLK_ENf                      0x00004000 /* field,bit[14:14],RW,default=0x0 */
#define H10_RX_EYEMON_SOFT_RSTNf                0x00002000 /* field,bit[13:13],RW,default=0x1 */
#define H10_RX_PRBS_SOFT_RSTNf                  0x00001000 /* field,bit[12:12],RW,default=0x1 */
#define H10_RX_CALIB_SOFT_RSTNf                 0x00000800 /* field,bit[11:11],RW,default=0x1 */
#define H10_RX_FSM_SOFT_RSTNf                   0x00000400 /* field,bit[10:10],RW,default=0x1 */
#define H10_RX_FSM_CLK_ENf                      0x00000200 /* field,bit[9:9],RW,default=0x0 */
#define H10_RX_CDR_CLK_ENf                      0x00000100 /* field,bit[8:8],RW,default=0x1 */
#define H10_RX_PRBS_CLK_ENf                     0x00000040 /* field,bit[6:6],RW,default=0x0 */
#define H10_RX_OCLK_ENf                         0x00000020 /* field,bit[5:5],RW,default=0x1 */
#define H10_RX_CALIB_CLK_ENf                    0x00000010 /* field,bit[4:4],RW,default=0x0 */
#define H10_RX_SOFT_RSTNf                       0x00000008 /* field,bit[3:3],RW,default=0x1 */
#define H10_RX_CDR_SOFT_RSTNf                   0x00000004 /* field,bit[2:2],RW,default=0x1 */
#define H10_RX_WCLK_GATEf                       0x00000002 /* field,bit[1:1],RW,default=0x0 */
#define H10_RX_WCLK_ENf                         0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H10_RX_CSR28_ALLf                       0xffffffff /* reg,default=0x20020200 */
#define H10_RX_LANE_WIDTHf                      0xe0000000 /* field,bit[31:29],RW,default=0x1 */
#define H10_RX_CDR_CEPHS_OFFSETf                0x1f800000 /* field,bit[28:23],RW,default=0x00 */
#define H10_RX_DATA_RATE_MODEf                  0x00400000 /* field,bit[22:22],RW,default=0x0 */
#define H10_RX_CDR_FINTG_RESET_TIMERf           0x003c0000 /* field,bit[21:18],RW,default=0x0 */
#define H10_RX_CDR_STUCK_PERIODICf              0x0003e000 /* field,bit[17:13],RW,default=0x10 */
#define H10_RX_CDR_COARSE_TIMERf                0x00001ffe /* field,bit[12:1],RW ,default=0x100 */
#define H10_RX_CDR_ENf                          0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H10_RX_CSR29_ALLf                       0xffffffff /* reg,default=0x04100C89 */
#define H10_RX_CDR_STUCK_LOW_THf                0x3f000000 /* field,bit[29:24],RW,default=0x04 */
#define H10_RX_CDR_STUCK_HIGH_THf               0x00fc0000 /* field,bit[23:18],RW,default=0x04 */
#define H10_RX_CDR_HIGH_FINTG_THf               0x00000fc0 /* field,bit[11:6],RW,default=0x32 */
#define H10_RX_CDR_LOW_FINTG_THf                0x0000003f /* field,bit[5:0],RW,default=0x09 */
#define H10_RX_CSR30_ALLf                       0xffffffff /* reg,default=0x00030000 */
#define H10_RX_CDR_SSC_CANCEL_Kf                0x00070000 /* field,bit[18:16],RW,default=0x3 */
#define H10_RX_CDR_LOCK_DET_REF_TIMERf          0x0000ffff /* field,bit[15:0],RW,default=0x0000 */
#define H10_RX_CSR31_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RX_CDR_LOCK_DET_LOW_THf             0xffff0000 /* field,bit[31:16],RW,default=0x0000 */
#define H10_RX_CDR_LOCK_DET_HIGH_THf            0x0000ffff /* field,bit[15:0],RW,default=0x0000 */
#define H10_RX_CSR32_ALLf                       0xffffffff /* reg,default=0x00000030 */
#define H10_RX_CDRFREEZE_ENf                    0x40000000 /* field,bit[30:30],RW,default=0x0 */
#define H10_RX_BITSLIPf                         0x10000000 /* field,bit[28:28],RW,default=0x0 */
#define H10_RX_CONST_PPM_DATAf                  0x0fc00000 /* field,bit[27:22],RW,default=0x00 */
#define H10_RX_CDR_CONST_PPM_INJ_ENf            0x00200000 /* field,bit[21:21],RW,default=0x0 */
#define H10_RX_CDR_STUCK_ENf                    0x00000020 /* field,bit[5:5],RW,default=0x1 */
#define H10_RX_CDR_SSC_CANCEL_ENf               0x00000010 /* field,bit[4:4],RW,default=0x1 */
#define H10_RX_CDR_PPM_DET_ENf                  0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H10_RX_CSR33_ALLf                       0xffffffff /* reg,default=0x00009308 */
#define H10_RX_CDR_EPHS_DELTA_DONEf             0x80000000 /* field,bit[31:31],RO,default=0x0 */
#define H10_RX_CDR_EPHS_DELTAf                  0x7f000000 /* field,bit[30:24],RW,default=0x00 */
#define H10_RX_CDR_EPHS_DELTA_ACTIONf           0x00800000 /* field,bit[23:23],RW,default=0x0 */
#define H10_RX_CDR_KATTNf                       0x00060000 /* field,bit[18:17],RW,default=0x0 */
#define H10_RX_CDR_FREQ_GAIN_COARSEf            0x0001c000 /* field,bit[16:14],RW,default=0x2 */
#define H10_RX_CDR_FREQ_GAIN_FINEf              0x00003800 /* field,bit[13:11],RW,default=0x2 */
#define H10_RX_CDR_PHS_GAIN_COARSEf             0x00000780 /* field,bit[10:7],RW,default=0x6 */
#define H10_RX_CDR_PHS_GAIN_FINEf               0x00000078 /* field,bit[6:3],RW,default=0x1 */
#define H10_RX_FINTG_RST_VALUE_COARSEf          0x00000007 /* field,bit[2:0],RW,default=0x0 */
#define H10_RX_CSR34_ALLf                       0xffffffff /* reg,default=0x00001000 */
#define H10_RX_CDR_STUCK_MODEf                  0x00001000 /* field,bit[12:12],RW,default=0x1 */
#define H10_RX_CDR_MEPHS_OFFSETf                0x00000fc0 /* field,bit[11:6],RW,default=0x00 */
#define H10_RX_CSR35_ALLf                       0xffffffff /* reg,default=0x000000C0 */
#define H10_RX_MEPHS_OFFSET_ADJUST_DONEf        0x00000080 /* field,bit[7:7],RO,default=0x1 */
#define H10_RX_CEPHS_OFFSET_ADJUST_DONEf        0x00000040 /* field,bit[6:6],RO,default=0x1 */
#define H10_RX_CDR_MON_PHASEf                   0x0000003f /* field,bit[5:0],RO,default=0x00 */
#define H10_RX_CSR36_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RX_CDR_FINTGf                       0x07ffc000 /* field,bit[26:14],RO,default=0x0000 */
#define H10_RX_CDR_CENTER_PHASEf                0x00003f00 /* field,bit[13:8],RO,default=0x00 */
#define H10_RX_CDR_EDGE_PHASEf                  0x000000fc /* field,bit[7:2],RO,default=0x00 */
#define H10_RX_CDR_COARSE_LOCK_STf              0x00000002 /* field,bit[1:1],RO,default=0x0 */
#define H10_RX_CDR_RD_DATA_UPDATEf              0x00000001 /* field,bit[0:0],RWW,default=0x0 */
#define H10_RX_CSR37_ALLf                       0xffffffff /* reg,default=0x00000009 */
#define H10_RX_OCLK_DIVf                        0x0000001c /* field,bit[4:2],RO,default=0x2 */
#define H10_RX2TX_CLK_DIVf                      0x00000003 /* field,bit[1:0],RO,default=0x1 */
#define H10_RX_CSR38_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RX_POLARITY_ENf                     0x00000004 /* field,bit[2:2],RW,default=0x0 */
#define H10_RX_BITORDER_ENf                     0x00000002 /* field,bit[1:1],RW,default=0x0 */
#define H10_RX_CSR39_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RX_PRBS_ENf                         0x00000040 /* field,bit[6:6],RW,default=0x0 */
#define H10_RX_PRBS_CHK_MODEf                   0x00000020 /* field,bit[5:5],RW,default=0x0 */
#define H10_RX_PRBS_PATT_SELf                   0x0000001f /* field,bit[4:0],RW,default=0x00 */
#define H10_RX_CSR40_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_PRBS_ERROR_READ_CLEAR_PULSEf        0x00010000 /* field,bit[16:16],RWW,default=0x0 */
#define H10_PRBS_ERRCNT_EXPf                    0x0000f000 /* field,bit[15:12],RO,default=0x0 */
#define H10_PRBS_ERRCNT_MTSf                    0x00000ffe /* field,bit[11:1],RO,default=0x000 */
#define H10_PRBS_ERROR_STATUSf                  0x00000001 /* field,bit[0:0],RO,default=0x0 */
#define H10_RX_CSR41_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RX_CDR_HISTORIC_STUCKf              0x00000004 /* field,bit[2:2],RC,default=0x0 */
#define H10_RX_CDR_HISTORIC_UNLOCKf             0x00000002 /* field,bit[1:1],RC,default=0x0 */
#define H10_RX_CDR_LOCKf                        0x00000001 /* field,bit[0:0],RO,default=0x0 */
#define H10_RX_CSR42_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_ITFMG_RX_TERMINATIONf               0x80000000 /* field,bit[31:31],RW,default=0x0 */
#define H10_ITFMG_RX_STANDBYf                   0x40000000 /* field,bit[30:30],RW,default=0x0 */
#define H10_ITFMG_RX_EQ_IN_PROGRASSf            0x20000000 /* field,bit[29:29],RW,default=0x0 */
#define H10_ITFMG_RX_EYEDIAG_STARTf             0x10000000 /* field,bit[28:28],RW,default=0x0 */
#define H10_ITFMG_RX_EQ_TRAININGf               0x08000000 /* field,bit[27:27],RW,default=0x0 */
#define H10_ITFMG_RX_PCS_RCV_EIOSf              0x04000000 /* field,bit[26:26],RW,default=0x0 */
#define H10_ITFMG_RX_TERMINATION_PIN_ENf        0x02000000 /* field,bit[25:25],RW,default=0x0 */
#define H10_ITFMG_RX_STANDBY_PIN_ENf            0x01000000 /* field,bit[24:24],RW,default=0x0 */
#define H10_ITFMG_RX_EQ_IN_PROGRASS_PIN_ENf     0x00800000 /* field,bit[23:23],RW,default=0x0 */
#define H10_ITFMG_RX_EYEDIAG_START_PIN_ENf      0x00400000 /* field,bit[22:22],RW,default=0x0 */
#define H10_ITFMG_RX_EQ_TRAINING_PIN_ENf        0x00200000 /* field,bit[21:21],RW,default=0x0 */
#define H10_ITFMG_RX_PCS_RCV_EIOS_PIN_ENf       0x00100000 /* field,bit[20:20],RW,default=0x0 */
#define H10_ITFMG_RX_RATE_FSM_REQ_ENf           0x00080000 /* field,bit[19:19],RW,default=0x0 */
#define H10_ITFMG_RX_POWERDOWN_FSM_REQ_ENf      0x00040000 /* field,bit[18:18],RW,default=0x0 */
#define H10_ITFMG_RX_TERMINATION_FSM_REQ_ENf    0x00020000 /* field,bit[17:17],RW,default=0x0 */
#define H10_ITFMG_RX_STANDBY_FSM_REQ_ENf        0x00010000 /* field,bit[16:16],RW,default=0x0 */
#define H10_ITFMG_RX_EQ_IN_PROGRASS_FSM_REQ_ENf 0x00008000 /* field,bit[15:15],RW,default=0x0 */
#define H10_ITFMG_RX_EYEDIAG_START_FSM_REQ_ENf  0x00004000 /* field,bit[14:14],RW,default=0x0 */
#define H10_ITFMG_RX_EQ_TRAINING_FSM_REQ_ENf    0x00002000 /* field,bit[13:13],RW,default=0x0 */
#define H10_ITFMG_RX_PCS_RCV_EIOS_FSM_REQ_ENf   0x00001000 /* field,bit[12:12],RW,default=0x0 */
#define H10_ITFMG_RX_TERMINATION_STATUSf        0x00000800 /* field,bit[11:11],RO,default=0x0 */
#define H10_ITFMG_RX_TERMINATION_PIN_STATUSf    0x00000400 /* field,bit[10:10],RO,default=0x0 */
#define H10_ITFMG_RX_STANDBY_STATUSf            0x00000200 /* field,bit[9:9],RO,default=0x0 */
#define H10_ITFMG_RX_STANDBY_PIN_STATUSf        0x00000100 /* field,bit[8:8],RO,default=0x0 */
#define H10_ITFMG_RX_EQ_IN_PROGRASS_STATUSf     0x00000080 /* field,bit[7:7],RO,default=0x0 */
#define H10_ITFMG_RX_EQ_IN_PROGRASS_PIN_STATUSf 0x00000040 /* field,bit[6:6],RO,default=0x0 */
#define H10_ITFMG_RX_EYEDIAG_START_STATUSf      0x00000020 /* field,bit[5:5],RO,default=0x0 */
#define H10_ITFMG_RX_EYEDIAG_START_PIN_STATUSf  0x00000010 /* field,bit[4:4],RO,default=0x0 */
#define H10_ITFMG_RX_EQ_TRAINING_STATUSf        0x00000008 /* field,bit[3:3],RO,default=0x0 */
#define H10_ITFMG_RX_EQ_TRAINING_PIN_STATUSf    0x00000004 /* field,bit[2:2],RO,default=0x0 */
#define H10_ITFMG_RX_PCS_RCV_EIOS_STATUSf       0x00000002 /* field,bit[1:1],RO,default=0x0 */
#define H10_ITFMG_RX_PCS_RCV_EIOS_PIN_STATUSf   0x00000001 /* field,bit[0:0],RO,default=0x0 */
#define H10_RX_CSR43_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_ITFMG_RX_FSM_RATE_SW_ADDRf          0x03ffc000 /* field,bit[25:14],RW,default=0x000 */
#define H10_RX_PHY_MODE_STATUSf                 0x00003c00 /* field,bit[13:10],RO,default=0x0 */
#define H10_RX_WIDTH_STATUSf                    0x00000180 /* field,bit[8:7],RO,default=0x0 */
#define H10_RX_RATE_STATUSf                     0x00000070 /* field,bit[6:4],RO,default=0x0 */
#define H10_RX_POWERDOWN_STATUSf                0x0000000f /* field,bit[3:0],RO,default=0x0 */
#define H10_RX_CSR44_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_ITFMG_RX_FSM_PWR_SW_ADDRf           0x00fff000 /* field,bit[23:12],RW,default=0x000 */
#define H10_ITFMG_RX_FSM_ITFMG_ADDRf            0x00000fff /* field,bit[11:0],RW,default=0x000 */
#define H10_RX_CSR45_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RX_SPARE_OUT_PINf                   0x0000000c /* field,bit[3:2],RW,default=0x0 */
#define H10_RX_SPARE_IN_PINf                    0x00000003 /* field,bit[1:0],RO,default=0x0 */
#define H10_RX_CSR46_ALLf                       0xffffffff /* reg,default=0x000000D8 */
#define H10_RX_ITFMG_CURR_MASTERf               0x0001ff00 /* field,bit[16:8],RO,default=0x000 */
#define H10_RX_ALL_SLICE_PLLA_REQf              0x00000080 /* field,bit[7:7],RO,default=0x1 */
#define H10_RX_ALL_SLICE_PLLB_REQf              0x00000040 /* field,bit[6:6],RO,default=0x1 */
#define H10_RX_ADAPT_ENf                        0x00000020 /* field,bit[5:5],RWW,default=0x0 */
#define H10_RX_PLLB_REQf                        0x00000010 /* field,bit[4:4],RW,default=0x1 */
#define H10_RX_PLLA_REQf                        0x00000008 /* field,bit[3:3],RW,default=0x1 */
#define H10_RX_EYE_READYf                       0x00000004 /* field,bit[2:2],RW,default=0x0 */
#define H10_RX_LANE_STATUSf                     0x00000002 /* field,bit[1:1],RW,default=0x0 */
#define H10_RX_STANDBY_STATUSf                  0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H10_RX_CSR47_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RX_CSR48_ALLf                       0xffffffff /* reg,default=0x0300FF0F */
#define H10_RX_EYE_STARTf                       0x08000000 /* field,bit[27:27],RWW,default=0x0 */
#define H10_RX_EYE_SCAN_MODEf                   0x06000000 /* field,bit[26:25],RW,default=0x1 */
#define H10_RX_EYE_SCAN_WIN_MODEf               0x01000000 /* field,bit[24:24],RW,default=0x1 */
#define H10_RX_EYE_SCAN_WINf                    0x00ffff00 /* field,bit[23:8],RW,default=0x00FF */
#define H10_RX_FOM_POINT_ENf                    0x000000ff /* field,bit[7:0],RW,default=0x0F */
#define H10_RX_CSR49_ALLf                       0xffffffff /* reg,default=0x00000032 */
#define H10_RX_EYE_SCAN_BER_THRf                0x003fffff /* field,bit[21:0],RW,default=0x000032 */
#define H10_RX_CSR50_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RX_MON_PHASE_OFFSET_4f              0x3f000000 /* field,bit[29:24],RW,default=0x00 */
#define H10_RX_MON_PHASE_OFFSET_3f              0x00fc0000 /* field,bit[23:18],RW,default=0x00 */
#define H10_RX_MON_PHASE_OFFSET_2f              0x0003f000 /* field,bit[17:12],RW,default=0x00 */
#define H10_RX_MON_PHASE_OFFSET_1f              0x00000fc0 /* field,bit[11:6],RW,default=0x00 */
#define H10_RX_MON_PHASE_OFFSET_0f              0x0000003f /* field,bit[5:0],RW,default=0x00 */
#define H10_RX_CSR51_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RX_MON_PHASE_OFFSET_7f              0x0003f000 /* field,bit[17:12],RW,default=0x00 */
#define H10_RX_MON_PHASE_OFFSET_6f              0x00000fc0 /* field,bit[11:6],RW,default=0x00 */
#define H10_RX_MON_PHASE_OFFSET_5f              0x0000003f /* field,bit[5:0],RW,default=0x00 */
#define H10_RX_CSR52_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RX_MON_VOLTAGE_OFFSET_3f            0xff000000 /* field,bit[31:24],RW,default=0x00 */
#define H10_RX_MON_VOLTAGE_OFFSET_2f            0x00ff0000 /* field,bit[23:16],RW,default=0x00 */
#define H10_RX_MON_VOLTAGE_OFFSET_1f            0x0000ff00 /* field,bit[15:8],RW,default=0x00 */
#define H10_RX_MON_VOLTAGE_OFFSET_0f            0x000000ff /* field,bit[7:0],RW,default=0x00 */
#define H10_RX_CSR53_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RX_MON_VOLTAGE_OFFSET_7f            0xff000000 /* field,bit[31:24],RW,default=0x00 */
#define H10_RX_MON_VOLTAGE_OFFSET_6f            0x00ff0000 /* field,bit[23:16],RW,default=0x00 */
#define H10_RX_MON_VOLTAGE_OFFSET_5f            0x0000ff00 /* field,bit[15:8],RW,default=0x00 */
#define H10_RX_MON_VOLTAGE_OFFSET_4f            0x000000ff /* field,bit[7:0],RW,default=0x00 */
#define H10_RX_CSR54_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RX_EYE_SCAN_PATTERN_7f              0x00e00000 /* field,bit[23:21],RW,default=0x0 */
#define H10_RX_EYE_SCAN_PATTERN_6f              0x001c0000 /* field,bit[20:18],RW,default=0x0 */
#define H10_RX_EYE_SCAN_PATTERN_5f              0x00038000 /* field,bit[17:15],RW,default=0x0 */
#define H10_RX_EYE_SCAN_PATTERN_4f              0x00007000 /* field,bit[14:12],RW,default=0x0 */
#define H10_RX_EYE_SCAN_PATTERN_3f              0x00000e00 /* field,bit[11:9],RW,default=0x0 */
#define H10_RX_EYE_SCAN_PATTERN_2f              0x000001c0 /* field,bit[8:6],RW,default=0x0 */
#define H10_RX_EYE_SCAN_PATTERN_1f              0x00000038 /* field,bit[5:3],RW,default=0x0 */
#define H10_RX_EYE_SCAN_PATTERN_0f              0x00000007 /* field,bit[2:0],RW,default=0x0 */
#define H10_RX_CSR55_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RX_EYE_SCAN_PATTERN_MASK_7f         0x00e00000 /* field,bit[23:21],RW,default=0x0 */
#define H10_RX_EYE_SCAN_PATTERN_MASK_6f         0x001c0000 /* field,bit[20:18],RW,default=0x0 */
#define H10_RX_EYE_SCAN_PATTERN_MASK_5f         0x00038000 /* field,bit[17:15],RW,default=0x0 */
#define H10_RX_EYE_SCAN_PATTERN_MASK_4f         0x00007000 /* field,bit[14:12],RW,default=0x0 */
#define H10_RX_EYE_SCAN_PATTERN_MASK_3f         0x00000e00 /* field,bit[11:9],RW,default=0x0 */
#define H10_RX_EYE_SCAN_PATTERN_MASK_2f         0x000001c0 /* field,bit[8:6],RW,default=0x0 */
#define H10_RX_EYE_SCAN_PATTERN_MASK_1f         0x00000038 /* field,bit[5:3],RW,default=0x0 */
#define H10_RX_EYE_SCAN_PATTERN_MASK_0f         0x00000007 /* field,bit[2:0],RW,default=0x0 */
#define H10_RX_CSR56_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RX_EYEMON_DONEf                     0x02000000 /* field,bit[25:25],RO,default=0x0 */
#define H10_RX_EYEMON_ERRORf                    0x01000000 /* field,bit[24:24],RO,default=0x0 */
#define H10_RX_EQ_FIG_MERITf                    0x00ff0000 /* field,bit[23:16],RO,default=0x00 */
#define H10_RX_EYE_TOPf                         0x0000ff00 /* field,bit[15:8],RO,default=0x00 */
#define H10_RX_EYE_DOWNf                        0x000000ff /* field,bit[7:0],RO,default=0x00 */
#define H10_RX_CSR57_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RX_EYESCAN_ERROR_RATEf              0x003fffff /* field,bit[21:0],RO,default=0x000000 */
#define H10_RX_CSR58_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RX_CSR59_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RX_CSR60_ALLf                       0xffffffff /* reg,default=0x00001200 */
#define H10_RX_LOS_RCf                          0x00001000 /* field,bit[12:12],RC,default=0x1 */
#define H10_RX_LOSDET_SIGf                      0x00000800 /* field,bit[11:11],RO,default=0x0 */
#define H10_RX_LFPSDET_SIGf                     0x00000400 /* field,bit[10:10],RO,default=0x0 */
#define H10_RX_DIG_LOS_RESULTf                  0x00000200 /* field,bit[9:9],RO,default=0x1 */
#define H10_RX_LOS_MODEf                        0x00000180 /* field,bit[8:7],RW,default=0x0 */
#define H10_RX_LOS_THSDf                        0x00000070 /* field,bit[6:4],RW,default=0x0 */
#define H10_RX_LOS_WINDOWf                      0x0000000e /* field,bit[3:1],RW,default=0x0 */
#define H10_RX_LOS_ENf                          0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H10_RX_CSR61_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RX_CALIB_DETE_CDATAIB_BIT1_NUMf     0xffff0000 /* field,bit[31:16],RO,default=0x0000 */
#define H10_RX_CALIB_DETE_CDATAI_BIT1_NUMf      0x0000ffff /* field,bit[15:0],RO,default=0x0000 */
#define H10_RX_CSR62_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RX_CALIB_DETE_EMDATAI_BIT1_NUMf     0xffff0000 /* field,bit[31:16],RO,default=0x0000 */
#define H10_RX_CALIB_DETE_EMDATAIB_BIT1_NUMf    0x0000ffff /* field,bit[15:0],RO,default=0x0000 */
#define H10_RX_CSR63_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RX_CALIB_DONEf                      0x00000400 /* field,bit[10:10],RO,default=0x0 */
#define H10_RX_CALIB_WARNINGf                   0x00000200 /* field,bit[9:9],RO,default=0x0 */
#define H10_RX_CALIB_STATUSf                    0x000001c0 /* field,bit[8:6],RO,default=0x0 */
#define H10_RX_CALIB_DIRECTIONf                 0x00000020 /* field,bit[5:5],RW,default=0x0 */
#define H10_RX_CALIB_STARTf                     0x00000010 /* field,bit[4:4],RW,default=0x0 */
#define H10_RX_CALIB_DETE_STARTf                0x00000008 /* field,bit[3:3],RWW,default=0x0 */
#define H10_RX_CALIB_WINDOWf                    0x00000006 /* field,bit[2:1],RW,default=0x0 */
#define H10_RX_CSR64_ALLf                       0xffffffff /* reg,default=0x03E800FE */
#define H10_RX_CALIB_TIMERf                     0x3fff0000 /* field,bit[29:16],RW,default=0x03E8 */
#define H10_RX_CALIB_CODE_MINf                  0x0000ff00 /* field,bit[15:8],RW,default=0x00 */
#define H10_RX_CALIB_CODE_MAXf                  0x000000ff /* field,bit[7:0],RW,default=0xFE */
#define H10_RX_CSR65_ALLf                       0xffffffff /* reg,default=0x7F7F7F7F */
#define H10_RX_EDG_LATCHIBf                     0xff000000 /* field,bit[31:24],RWW,default=0x7F */
#define H10_RX_EDG_LATCHIf                      0x00ff0000 /* field,bit[23:16],RWW,default=0x7F */
#define H10_RX_CEN_LATCHIB_D0f                  0x0000ff00 /* field,bit[15:8],RWW,default=0x7F */
#define H10_RX_CEN_LATCHI_D0f                   0x000000ff /* field,bit[7:0],RWW,default=0x7F */
#define H10_RX_CSR66_ALLf                       0xffffffff /* reg,default=0x7F7F7F7F */
#define H10_RX_MON_LATCHIBf                     0xff000000 /* field,bit[31:24],RWW,default=0x7F */
#define H10_RX_MON_LATCHIf                      0x00ff0000 /* field,bit[23:16],RWW,default=0x7F */
#define H10_RX_CEN_LATCHIB_D1f                  0x0000ff00 /* field,bit[15:8],RWW,default=0x7F */
#define H10_RX_CEN_LATCHI_D1f                   0x000000ff /* field,bit[7:0],RWW,default=0x7F */
#define H10_RX_CSR67_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RX_SOFT_INTf                        0x00000001 /* field,bit[0:0],RW,default=0x0 */
#define H10_RX_CSR68_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RX_LATCH_COMON_MODE_OFFSETf         0x007f0000 /* field,bit[22:16],RW,default=0x00 */
#define H10_RX_DFE_TAP1_D1f                     0x0000ff00 /* field,bit[15:8],RW,default=0x00 */
#define H10_RX_DFE_TAP1_D0f                     0x000000ff /* field,bit[7:0],RW,default=0x00 */
#define H10_RX_CSR69_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RX_DIG_SPARE0f                      0xffffffff /* field,bit[31:0],RW,default=0x00000000 */
#define H10_RX_CSR70_ALLf                       0xffffffff /* reg,default=0x00000000 */
#define H10_RX_DIG_SPARE1f                      0xffffffff /* field,bit[31:0],RW,default=0x00000000 */

/* API */
#define H10_DSAPI_CSR0_ALLf                                         0xffffffff /* DSAPICSR0 */
#define H10_DS_CSR0_SPARE31TO27_APIf                                0xf8000000 /* [31:27],RW,default=(0.0) */
#define H10_DS_INIT_ADAPT_EN_APIf                                   0x04000000 /* [26],RW,default=(0.0) */
#define H10_DS_CONT_ADAPT_EN_APIf                                   0x02000000 /* [25],RW,default=(0.0) */
#define H10_DS_ADAPT_LFLOS_PROT_EN_APIf                             0x01000000 /* [24],RW,default=(0.0) */
#define H10_DS_CSR0_SPARE23TO0_APIf                                 0x00ffffff /* [23:0],RW,default=(0.0) */
#define H10_DSAPI_CSR1_ALLf                                         0xffffffff /* DSAPICSR1 */
#define H10_DS_ADAPT_CTLE_SAVE_10G_APIf                             0xf0000000 /* [31:28],RW,default=(0.0) */
#define H10_DS_ADAPT_CTLE_SAVE_5G_APIf                              0x0f000000 /* [27:24],RW,default=(0.0) */
#define H10_DS_ADAPT_CTLE_SAVE_8G_APIf                              0x00f00000 /* [23:20],RW,default=(0.0) */
#define H10_DS_CSR1_SPARE31TO13_APIf                                0x000fff00 /* [19:8],RW,default=(0.0) */
#define H10_DS_ADAPT_CM_SKEW_APIf                                   0x000000f0 /* [7:4],RW,default=(0.0) */
#define H10_DS_ADAPT_CEPHS_ADJ_NUM_APIf                             0x0000000f /* [3:0],RW,default=(0.0) */
#define H10_DSAPI_CSR2_ALLf                                         0xffffffff /* DSAPICSR2 */
#define H10_DS_CTLE_INDEX_MAX_APIf                                  0xf0000000 /* [31:28],RO,default=(0.0) */
#define H10_DS_CTLE_INDEX_MIN_APIf                                  0x0f000000 /* [27:24],RW,default=(0.0) */
#define H10_DS_RX_DFE_TAP1_D0_SAVE_10G_APIf                         0x00ff0000 /* [23:16],RO,default=(0.0) */
#define H10_DS_RX_DFE_TAP1_D0_SAVE_5G_APIf                          0x0000ff00 /* [15:8],RO,default=(0.0) */
#define H10_DS_RX_DFE_TAP1_D0_SAVE_8G_APIf                          0x000000ff /* [7:0],RO,default=(0.0) */
#define H10_DSAPI_CSR3_ALLf                                         0xffffffff /* DSAPICSR3 */
#define H10_DS_CSR3_SPARE31TO18f                                    0xfffc0000 /* [31:18],RW,default=(0.0) */
#define H10_DS_INIT_CTLEVCM_BYPASS_APIf                             0x00020000 /* [17],RW,default=(0.0) */
#define H10_DS_INIT_SQUELCH_BYPASS_APIf                             0x00010000 /* [16],RW,default=(0.0) */
#define H10_DS_CSR3_SPARE15TO2f                                     0x0000fffc /* [15:2],RW,default=(0.0) */
#define H10_DS_INIT_CENTERING_FINETUNE_BYPASS_APIf                  0x00000002 /* [1],RW,default=(0.0) */
#define H10_DS_CSR3_SPARE0TO0f                                      0x00000001 /* [0],RW,default=(0.0) */
#define H10_DSAPI_CSR4_ALLf                                         0xffffffff /* DSAPICSR4 */
#define H10_DS_TOP_FSM_APIf                                         0xf0000000 /* [31:28],RO,default=(0.0) */
#define H10_DS_SUB0_FSM_APIf                                        0x0ff00000 /* [27:20],RO,default=(0.0) */
#define H10_DS_SUB1_FSM_APIf                                        0x000f0000 /* [19:16],RO,default=(0.0) */
#define H10_DS_SUB2_FSM_APIf                                        0x0000f000 /* [15:12],RO,default=(0.0) */
#define H10_DS_SUB3_FSM_APIf                                        0x00000f00 /* [11:8],RO,default=(0.0) */
#define H10_DS_CSR4_SPARE7TO0f                                      0x000000ff /* [7:0],RO,default=(0.0) */
#define H10_DSAPI_CSR5_ALLf                                         0xffffffff /* DSAPICSR5 */
#define H10_DS_DONE_STATUS_APIf                                     0x80000000 /* [31],RO,default=(0.0) */
#define H10_DS_CSR11_SPARE30TO30f                                   0x40000000 /* [30],RW,default=(0.0) */
#define H10_DS_INIT_ADAPT_SUCCESS_STATUS_APIf                       0x20000000 /* [29],RO,default=(0.0) */
#define H10_DS_CSR11_SPARE28TO26f                                   0x1c000000 /* [28:26],RW,default=(0.0) */
#define H10_DS_LOS_DET_STATUS_APIf                                  0x02000000 /* [25],RO,default=(0.0) */
#define H10_DS_LFLOS_STATUS_APIf                                    0x01000000 /* [24],RO,default=(0.0) */
#define H10_DS_CSR5_SPARE23TO18f                                    0x00fc0000 /* [23:18],RW,default=(0.0) */
#define H10_DS_CEPHS_OFFSET_10G_SAVE_APIf                           0x0003f000 /* [17:12],RO,default=(0.0) */
#define H10_DS_CEPHS_OFFSET_5G_SAVE_APIf                            0x00000fc0 /* [11:6],RO,default=(0.0) */
#define H10_DS_CEPHS_OFFSET_8G_SAVE_APIf                            0x0000003f /* [5:0],RO,default=(0.0) */
#define H10_DSAPI_CSR6_ALLf                                         0xffffffff /* DSAPICSR6 */
#define H10_DS_ERR_MSG_APIf                                         0xff000000 /* [31:24],RO,default=(0.0) */
#define H10_DS_WARNING_MSG_APIf                                     0x00ff0000 /* [23:16],RO,default=(0.0) */
#define H10_DS_WARNING_MSG_TOP_FSM_APIf                             0x0000f800 /* [15:11],RO,default=(0.0) */
#define H10_DS_CSR6_SPARE10TO0f                                     0x000007ff /* [10:0],RO,default=(0.0) */
#define H10_DSAPI_CSR7_ALLf                                         0xffffffff /* DSAPICSR7 */
#define H10_DS_CSR7_SPARE31TO0f                                     0xff000000 /* [31:24],RW,default=(0.0) */
#define H10_DS_RX_DFE_TAP1_D1_SAVE_10G_APIf                         0x00ff0000 /* [23:16],RO,default=(0.0) */
#define H10_DS_RX_DFE_TAP1_D1_SAVE_5G_APIf                          0x0000ff00 /* [15:8],RO,default=(0.0) */
#define H10_DS_RX_DFE_TAP1_D1_SAVE_8G_APIf                          0x000000ff /* [7:0],RO,default=(0.0) */
#define H10_TOPAPI_CSR0_ALLf                                        0xffffffff /* TOPAPICSR0(TOP */
#define H10_TOP_HALTSINGLESTEP_APIf                                 0x80000000 /* [31],RW,default=(0.0) */
#define H10_TOP_HALTSTATECHANGE_APIf                                0x40000000 /* [30],RW,default=(0.0) */
#define H10_TOP_HALTIMMEDIATELY_APIf                                0x20000000 /* [29],RW,default=(0.0) */
#define H10_TOP_HALT_ID_APIf                                        0x1fe00000 /* [28:21],RW,default=(0.0) */
#define H10_TOP_CSR1_SPARE20TO1f                                    0x001ffffe /* [20:1],RW,default=(0.0) */
#define H10_CODE_CRC_EN_APIf                                        0x00000001 /* [0],RW,default=(0.0) */
#define H10_TOPAPI_CSR1_ALLf                                        0xffffffff /* TOPAPICSR1 */
#define H10_TOP_CSR0_SPARE31TO14f                                   0xffffc000 /* [31:14],RO,default=(0.0) */
#define H10_TOP_ERR_MSG_APIf                                        0x00003c00 /* [13:10],RO,default=(0.0) */
#define H10_TOP_WARNING_MSG_APIf                                    0x000003c0 /* [9:6],RO,default=(0.0) */
#define H10_CODE_CRC_STATUS_APIf                                    0x00000020 /* [5],RO,default=(0.0) */
#define H10_TOP_FSM_DONE_APIf                                       0x00000010 /* [4],RO,default=(0.0) */
#define H10_DS_SLICE_COUNT_APIf                                     0x0000000f /* [3:0],RO,default=(0.0) */
#define H10_CSAPI_CSR0_ALLf                                         0xffffffff /* CSAPICSR0 */
#define H10_DS_CSR0_SPARE31TO0f                                     0xffffffff /* [31:0],RW,default=(0.0) */
#define H10_CSAPI_CSR1_ALLf                                         0xffffffff /* CSAPICSR1 */
#define H10_CS_CSR1_SPARE31TO0f                                     0xffffffff /* [31:0],RW,default=(0.0) */
#define H10_CSAPI_CSR2_ALLf                                         0xffffffff /* CSAPICSR2 */
#define H10_CS_CSR6_SPARE31TO24f                                    0xff000000 /* [31:24],RW,default=(0.0) */
#define H10_CS_WARNING_MSG_APIf                                     0x00ff0000 /* [23:16],RO,default=(0.0) */
#define H10_CS_ERR_MSG_APIf                                         0x0000ff00 /* [15:8],RO,default=(0.0) */
#define H10_CS_DEAD_LOOP_COUNTER_APIf                               0x000000ff /* [7:0],RO,default=(0.0) */
#define H10_ABISTAPI_CSR0_ALLf                                      0xffffffff /* ABISTAPICSR0 */
#define H10_EN_TESTITEM_ABIST_APIf                                  0xffff0000 /* [31:16],RW,default=(0.0) */
#define H10_ABIST_MAX_DATARATE_APIf                                 0x0000f000 /* [15:12],RW,default=(0.0) */
#define H10_ABIST_DATARATE_BYPASS_APIf                              0x0000ffff /* [15:0],RW,default=(0.0) */
#define H10_ABISTAPI_CSR1_ALLf                                      0xffffffff /* ABISTAPICSR1 */
#define H10_IS_TESTCHIP_ABIST_APIf                                  0x80000000 /* [31],RW,default=(0.0) */
#define H10_ABIST_LPBK_MODE_APIf                                    0x70000000 /* [30:28],RW,default=(0.0) */
#define H10_ABIST_TEST_MODE_APIf                                    0x08000000 /* [27],RW,default=(0.0) */
#define H10_ABIST_HVCC_MODE_APIf                                    0x07ff0000 /* [26:16],RW,default=(0.0) */
#define H10_DSTX_BYPASS_ABIST_APIf                                  0x0000ff00 /* [15:8],RW,default=(0.0) */
#define H10_DSRX_BYPASS_ABIST_APIf                                  0x000000ff /* [7:0],RW,default=(0.0) */
#define H10_ABISTAPI_CSR2_ALLf                                      0xffffffff /* ABISTAPICSR2 */
#define H10_ABIST_CSR2_SPARE31TO24f                                 0xff000000 /* [31:24],RO,default=(0.0) */
#define H10_ABIST_CS_TEST_RESULT_APIf                               0x00ff0000 /* [23:16],RO,default=(0.0) */
#define H10_ABIST_RESULT_LEN_APIf                                   0x0000ffff /* [15:0],RO,default=(0.0) */
#define H10_ABISTAPI_CSR3_ALLf                                      0xffffffff /* ABISTAPICSR3 */
#define H10_SS_IS_EXIST_ABIST_APIf                                  0x80000000 /* [31],RO,default=(0.0) */
#define H10_ABIST_SUM_TEST_RESULT_APIf                              0x60000000 /* [30:29],RO,default=(0.0) */
#define H10_ABIST_CSR3_SPARE28TO24f                                 0x1f000000 /* [28:24],RO,default=(0.0) */
#define H10_ABIST_DS_TEST_RESULT_APIf                               0x00ff0000 /* [23:16],RO,default=(0.0) */
#define H10_ABIST_HVCC_VOLT_STAT_APIf                               0x0000ffff /* [15:0],RO,default=(0.0) */
#define H10_ABISTAPI_CSR4_ALLf                                      0xffffffff /* ABISTAPICSR4 */
#define H10_ABIST_DS_LANE_MAP_APIf                                  0xffffffff /* [31:0],RW,default=(0.0) */
#define H10_ABISTAPI_CSR5_ALLf                                      0xffffffff /* ABISTAPICSR5 */
#define H10_ABIST_CSR5_SPARE31TO0f                                  0xffffffff /* [31:0],RO,default=(0.0) */
#define H10_ABIST_CMSKEW_APIf                                       0xffffffff /* [31:0],RO,default=(0.0) */
#define H10_ABIST_HTOL_DONE_STATUS_APIf                             0xffff0000 /* [31:16],RW,default=(0.0) */
#define H10_ABIST_HTOL_TEST_INDEX_APIf                              0x00000ff0 /* [11:4],RW,default=(0.0) */
#define H10_ABIST_HTOL_STATUS_APIf                                  0x0000000f /* [3:0],RO,default=(0.0) */
#define H10_ABISTAPI_CSR6_ALLf                                      0xffffffff /* ABISTAPICSR6 */
#define H10_ABIST_CSR6_SPARE31TO0f                                  0xffffffff /* [31:0],RO,default=(0.0) */
#define H10_MACROAPI_CSR0_ALLf                                      0xffffffff /* MACROAPICSR0 */
#define H10_API_SUPPLY_MODEf                                        0x80000000 /* [31:31],RW,default=(0.0) */
#define H10_SPARE30TO27f                                            0x78000000 /* [30:27],RW,default=(0.0) */
#define H10_API_ABISTf                                              0x04000000 /* [26:26],RW,default=(0.0) */
#define H10_API_CAL_PLLA_CFG2_BYPASSf                               0x02000000 /* [25:25],RW,default=(0.0) */
#define H10_API_CAL_PLLA_CFG1_BYPASSf                               0x01000000 /* [24:24],RW,default=(0.0) */
#define H10_API_CAL_LOSDET_VTH_MODEf                                0x00800000 /* [23:23],RW,default=(0.0) */
#define H10_API_CAL_PLLB_DTC_MODEf                                  0x00400000 /* [22:22],RW,default=(0.0) */
#define H10_API_CAL_PLLA_DTC_MODEf                                  0x00200000 /* [21:21],RW,default=(0.0) */
#define H10_API_CAL_PLLB_LDO_MODEf                                  0x00180000 /* [20:19],RW,default=(0.0) */
#define H10_API_CAL_PLLA_LDO_MODEf                                  0x00060000 /* [18:17],RW,default=(0.0) */
#define H10_API_CAL_RX_CML_OFFSET_BYPASSf                           0x00010000 /* [16:16],RW,default=(0.0) */
#define H10_API_CAL_PLLB_DTC_BYPASSf                                0x00008000 /* [15:15],RW,default=(0.0) */
#define H10_API_CAL_PLLA_DTC_BYPASSf                                0x00004000 /* [14:14],RW,default=(0.0) */
#define H10_API_CAL_LOSDET_OFFSET_BYPASSf                           0x00002000 /* [13:13],RW,default=(0.0) */
#define H10_API_CAL_LOSDET_VTH_BYPASSf                              0x00001000 /* [12:12],RW,default=(0.0) */
#define H10_API_CAL_LATCH_OFFSET_BYPASSf                            0x00000800 /* [11:11],RW,default=(0.0) */
#define H10_API_CAL_TXTERM_BYPASSf                                  0x00000400 /* [10:10],RW,default=(0.0) */
#define H10_API_CAL_TXCLK_LDO_BYPASSf                               0x00000200 /* [9:9],RW,default=(0.0) */
#define H10_API_CAL_TXDRV_LDO_BYPASSf                               0x00000100 /* [8:8],RW,default=(0.0) */
#define H10_API_CAL_PLLB_CFG1_BYPASSf                               0x00000080 /* [7:7],RW,default=(0.0) */
#define H10_API_CAL_RXCLK_LDO_BYPASSf                               0x00000040 /* [6:6],RW,default=(0.0) */
#define H10_API_CAL_PLLB_CFG2_BYPASSf                               0x00000020 /* [5:5],RW,default=(0.0) */
#define H10_API_CAL_TSENSOR_BYPASSf                                 0x00000010 /* [4:4],RW,default=(0.0) */
#define H10_API_CAL_PLLB_LDO_BYPASSf                                0x00000008 /* [3:3],RW,default=(0.0) */
#define H10_API_CAL_PLLA_LDO_BYPASSf                                0x00000004 /* [2:2],RW,default=(0.0) */
#define H10_API_CAL_RXTERM_BYPASSf                                  0x00000002 /* [1:1],RW,default=(0.0) */
#define H10_API_CAL_BANDGAP_BUFFER_BYPASSf                          0x00000001 /* [0:0],RW,default=(0.0) */
#define H10_MACROAPI_CSR1_ALLf                                      0xffffffff /* MACROAPI */
#define H10_SPARE31TO27f                                            0xf8000000 /* [31:27],RW,default=(0.0) */
#define H10_API_DS_NUMf                                             0x07000000 /* [26:24],RW,default=(0.0) */
#define H10_API_LINK_MODEf                                          0x00800000 /* [23:23],RW,default=(0.0) */
#define H10_API_XGE_LANE0_WIDTHQf                                   0x00700000 /* [22:20],RW,default=(0.0) */
#define H10_API_REFCLK_FREQf                                        0x000e0000 /* [19:17],RW,default=(0.0) */
#define H10_API_PA_MODEf                                            0x00010000 /* [16],RW,default=(0.0) */
#define H10_API_LANE_NUMf                                           0x0000f000 /* [15:12],RW,default=(0.0) */
#define H10_API_CAL_SLICE_BYPASSf                                   0x00000ff8 /* [11:3],RW,default=(0.0) */
#define H10_API_PLLB_SSC_ENf                                        0x00000004 /* [2:2],RW,default=(0.0) */
#define H10_API_PLLA_SSC_ENf                                        0x00000002 /* [1:1],RW,default=(0.0) */
#define H10_API_PIN_EN_BYPASSf                                      0x00000001 /* [0:0],RW,default=(0.0) */
#define H10_MACROAPI_CSR2_ALLf                                      0xffffffff /* MACROAPI */
#define H10_SPARE31TO4f                                             0xfffffff0 /* [31:4],RW,default=(0.0) */
#define H10_API_INI_STf                                             0x0000000f /* [3:0],RO,default=(0.0) */
#define H10_MACROAPI_CSR3_ALLf                                      0xffffffff /* MACROAPI */
#define H10_SPARE31TO2f                                             0xfffffffc /* [31:2],RW,default=(0.0) */
#define H10_API_PLLA_STf                                            0x00000003 /* [1:0],RW,default=(0.0) */
#define H10_MACROAPI_CSR4_ALLf                                      0xffffffff /* MACROAPI */
#define H10_SPARE31TO2f                                             0xfffffffc /* [31:2],RW,default=(0.0) */
#define H10_API_PLLB_STf                                            0x00000003 /* [1:0],RO,default=(0.0) */
#define H10_MACROAPI_CSR5_ALLf                                      0xffffffff /* MACROAPI */
#define H10_SPARE31TO1f                                             0xfffffffe /* [31:1],RW,default=(0.0) */
#define H10_API_TXRX_STf                                            0x00000001 /* [0:0],RO,default=(0.0) */
#define H10_MACROAPI_CSR6_ALLf                                      0xffffffff /* MACROAPI */
#define H10_SPARE31TO5f                                             0xffffffe0 /* [31:5],RW,default=(0.0) */
#define H10_API_CAL_STf                                             0x0000001f /* [4:0],RO,default=(0.0) */
#define H10_MACROAPI_CSR7_ALLf                                      0xffffffff /* MACROAPI */
#define H10_API_SPARE0_IB_D1f                                       0xff000000 /* [31:24],RO,default=(0.0) */
#define H10_API_SPARE0_I_D1f                                        0x00ff0000 /* [23:16],RO,default=(0.0) */
#define H10_API_SPARE0_IB_D0f                                       0x0000ff00 /* [15:8],RO,default=(0.0) */
#define H10_API_SPARE0_I_D0f                                        0x000000ff /* [7:0],RO,default=(0.0) */
#define H10_MACROAPI_CSR8_ALLf                                      0xffffffff /* MACROAPI */
#define H10_SPARE31TO1f                                             0xfffffffe /* [31:1],RW,default=(0.0) */
#define H10_API_SPARE1f                                             0x00000001 /* [0:0],RO,default=(0.0) */
#define H10_MACROAPI_CSR9_ALLf                                      0xffffffff /* MACROAPI */
#define H10_SPARE31TO7f                                             0xffffff80 /* [31:7],RW,default=(0.0) */
#define H10_API_HTOLf                                               0x00000040 /* [6:6],RW,default=(0.0) */
#define H10_SPARE5TO0f                                              0x0000003f /* [5:0],RW,default=(0.0) */
#define H10_MACROAPI_CSR10_ALLf                                     0xffffffff /* MACROAPI */
#define H10_API_ETH_TX_CFGf                                         0xffffffff /* [31:0],RW,default=(0.0) */
#define H10_MACROAPI_CSR11_ALLf                                     0xffffffff /* MACROAPI */
#define H10_API_ETH_RX_CFG1f                                        0xffffffff /* [31:0],RW,default=(0.0) */
#define H10_MACROAPI_CSR12_ALLf                                     0xffffffff /* MACROAPI */
#define H10_API_ETH_RX_CFG2f                                        0xffffffff /* [31:0],RW,default=(0.0) */
#define H10_MACROAPI_CSR13_ALLf                                     0xffffffff /* MACROAPI */
#define H10_API_ETH_RX_CFG3f                                        0xffffffff /* [31:0],RW,default=(0.0) */
#define H10_MACROAPI_CSR14_ALLf                                     0xffffffff /* MACROAPI */
#define H10_API_ETH_PLL_CFG1f                                       0xffffffff /* [31:0],RW,default=(0.0) */
#define H10_MACROAPI_CSR15_ALLf                                     0xffffffff /* MACROAPI */
#define H10_API_ETH_PLL_CFG2f                                       0xffffffff /* [31:0],RW,default=(0.0) */
#define H10_MACROAPI_CSR16_ALLf                                     0xffffffff /* MACROAPI */
#define H10_API_ETH_PLL_CFG3f                                       0xffffffff /* [31:0],RW,default=(0.0) */
#define H10_MACROAPI_CSR17_ALLf                                     0xffffffff /* MACROAPI */
#define H10_API_ETH_PLL_CFG4f                                       0xffffffff /* [31:0],RW,default=(0.0) */
#define H10_MACROAPI_CSR18_ALLf                                     0xffffffff /* MACROAPI */
#define H10_API_ETH_PLL_CFG5f                                       0xffffffff /* [31:0],RW,default=(0.0) */
#define H10_MACROAPI_CSR19_ALLf                                     0xffffffff /* MACROAPI */
#define H10_API_ETH_PLL_CFG6f                                       0xffffffff /* [31:0],RW,default=(0.0) */
#define H10_MACROAPI_CSR20_ALLf                                     0xffffffff /* MACROAPI */
#define H10_API_PLL_RATE1_PLL_CFG1f                                 0xffffffff /* [31:0],RW,default=(0.0) */
#define H10_MACROAPI_CSR21_ALLf                                     0xffffffff /* MACROAPI */
#define H10_API_PLL_RATE1_PLL_CFG2f                                 0xffffffff /* [31:0],RW,default=(0.0) */
#define H10_MACROAPI_CSR22_ALLf                                     0xffffffff /* MACROAPI */
#define H10_API_PLL_RATE1_PLL_CFG3f                                 0xffffffff /* [31:0],RW,default=(0.0) */
#define H10_MACROAPI_CSR23_ALLf                                     0xffffffff /* MACROAPI */
#define H10_API_PLL_RATE1_PLL_CFG4f                                 0xffffffff /* [31:0],RW,default=(0.0) */
#define H10_MACROAPI_CSR24_ALLf                                     0xffffffff /* MACROAPI */
#define H10_API_PLL_RATE1_PLL_CFG5f                                 0xffffffff /* [31:0],RW,default=(0.0) */
#define H10_MACROAPI_CSR25_ALLf                                     0xffffffff /* MACROAPI */
#define H10_API_PLL_RATE1_PLL_CFG6f                                 0xffffffff /* [31:0],RW,default=(0.0) */
#define H10_MACROAPI_CSR26_ALLf                                     0xffffffff /* MACROAPI */
#define H10_API_PLL_RATE2_PLL_CFG1f                                 0xffffffff /* [31:0],RW,default=(0.0) */
#define H10_MACROAPI_CSR27_ALLf                                     0xffffffff /* MACROAPI */
#define H10_API_PLL_RATE2_PLL_CFG2f                                 0xffffffff /* [31:0],RW,default=(0.0) */
#define H10_MACROAPI_CSR28_ALLf                                     0xffffffff /* MACROAPI */
#define H10_API_PLL_RATE2_PLL_CFG3f                                 0xffffffff /* [31:0],RW,default=(0.0) */
#define H10_MACROAPI_CSR29_ALLf                                     0xffffffff /* MACROAPI */
#define H10_API_PLL_RATE2_PLL_CFG4f                                 0xffffffff /* [31:0],RW,default=(0.0) */
#define H10_MACROAPI_CSR30_ALLf                                     0xffffffff /* MACROAPI */
#define H10_API_PLL_RATE2_PLL_CFG5f                                 0xffffffff /* [31:0],RW,default=(0.0) */
#define H10_MACROAPI_CSR31_ALLf                                     0xffffffff /* MACROAPI */
#define H10_API_PLL_RATE2_PLL_CFG6f                                 0xffffffff /* [31:0],RW,default=(0.0) */

#endif
