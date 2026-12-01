// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Public module crc16 header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef _CRC16_H_
#define _CRC16_H_

#define CRC_DATA_LEN sizeof(u16)

void dal_cal_crc16(u8 *data, u16 length, u16 *crc);
s32 dal_check_crc16(u8 *data, u16 data_len);

#endif /* _CRC16_H_ */