// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * i2s interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef __I2S_HW_H__
#define __I2S_HW_H__
#include "i2s_usr_api.h"
#include "i2s.h"

void i2s_soft_reset(void);
s32 aiao_init(i2s_dev_s *i2s_dev);
u32 i2s_query_buf_info(i2s_dev_s *i2s_dev, bool mode);
u32 i2s_write_data(i2s_dev_s *i2s_dev, const u8 *from, u32 len);
s32 i2s_mute(bool enable, i2s_dev_s *i2s_dev);
s32 i2s_tx_enable(bool enable, i2s_dev_s *i2s_dev);
s32 i2s_cfg(i2s_cfg_s *cfg, i2s_dev_s *i2s_dev);
s32 i2s_info_parse(i2s_dev_s *i2s_dev);

#endif