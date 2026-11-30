// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * i2s user api
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef _I2S_USR_API_H_
#define _I2S_USR_API_H_

#define I2S_CMD_MAGIC 'i'
#define I2S_CMD_ENABLE      _IOW(I2S_CMD_MAGIC, 0, bool)
#define I2S_CMD_WRITE       _IOW(I2S_CMD_MAGIC, 2, mmz_s)
#define I2S_CMD_SIZE        _IOW(I2S_CMD_MAGIC, 3, u32)
#define I2S_CMD_CFG         _IOW(I2S_CMD_MAGIC, 4, i2s_cfg_s)
#define I2S_CMD_MUTE        _IOW(I2S_CMD_MAGIC, 5, bool)
#define I2S_CMD_GET_VOLUME  _IOW(I2S_CMD_MAGIC, 6, u32)
#define I2S_CMD_SET_VOLUME  _IOW(I2S_CMD_MAGIC, 7, u32)

#define I2S_FILE_SIZE_MIN_UNIT     128
/* Minimum size of the free space required for data writing. The value is configurable. */
#define I2S_WRITE_MIN_SIZE         0x10000
#define I2S_CMD_MAX_NR 7

typedef struct {
    u8 *buff;
    u32 size;
} mmz_s;

typedef struct {
    u8 channel;
    u32 precision;
    u32 fs;
} i2s_cfg_s;

#endif