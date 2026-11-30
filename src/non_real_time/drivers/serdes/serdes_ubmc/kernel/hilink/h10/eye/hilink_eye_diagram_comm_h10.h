// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is declare of h10 eye diagram common func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#ifndef HILINK_EYE_DIAGRAM_COM_H10_H
#define HILINK_EYE_DIAGRAM_COM_H10_H

#include "hilink_log.h"
#include "hilink_ubmc_api.h"
#include "hilink_common_type.h"

typedef struct {
    s32 btm_left;
    s32 top_right;
} hilink_eye_scan_s;

u32 hisds_set_latch_wait_eyestart_done_h10(const chip_info_s *chip_info, s32 mon_latch_ib, s32 mon_latch_i);
u32 hisds_get_tap_eye_height_h10(const chip_info_s *chip_info, hilink_eye_scan_cfg_s *eye_scan_cfg,
    hilink_eye_scan_s *eye_scan_res);

#endif