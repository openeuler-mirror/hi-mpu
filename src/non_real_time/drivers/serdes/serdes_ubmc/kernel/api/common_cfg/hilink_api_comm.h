// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of some common funcs used buy api funcs.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef HILINK_API_COMMOM_H
#define HILINK_API_COMMOM_H

#include "osal.h"
#include "hilink_ubmc_api.h"
#include "hilink_common_type.h"

u32 hilink_eye_scan_check_para(const hilink_eye_scan_cfg_s *eye_scan_cfg);
u32 hilink_api_check_para(chip_info_s *chip_info);
void *hilink_api_get_function(const chip_info_s *chip_info, u32 func_id);
void assemble_macro_init_data(const hilink_api_serdes_init_s *init_info, u32 ds_num,
    hilink_macro_init_s *macro_init_info);

#endif /* HILINK_API_COMMOM_H */
