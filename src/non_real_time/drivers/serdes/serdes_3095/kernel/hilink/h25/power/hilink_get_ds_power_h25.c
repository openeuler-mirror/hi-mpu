// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is for h25 serdes get ds power state
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_error_code.h"
#include "serdesreg_handle.h"
#include "reg_common_handle.h"
#include "hilink_serdes.h"
#include "hilink_reg_data_h25.h"

u32 hisds_get_ds_power_h25(const chip_info_s *chip_info, serdes_module_e module,
    serdes_power_type_e *power_type)
{
    return SERDES_OK;
}

REGISTER_HILINK_FUNC(HILINK_SERDES_MODEL_H25, FUNC_ID_GET_DS_POWER, hisds_get_ds_power_h25);
