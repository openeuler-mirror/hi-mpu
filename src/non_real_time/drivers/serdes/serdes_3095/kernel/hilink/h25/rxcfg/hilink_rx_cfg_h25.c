// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of h25 rx_cfg func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_serdes.h"
#include "serdesreg_handle.h"
#include "hilink_log.h"
#include "hilink_comm.h"
#include "reg_common_handle.h"
#include "hilink_reg_data_h25.h"
#include "hilink_com_cfg_h25.h"

u32 hisds_get_rx_ctle_api_h25(const chip_info_s *chip_info, hilink_rx_para_s *ctle_cfg)
{
    ctle_cfg->hilink_ip = HILINK_SERDES_MODEL_H25;
    return hisds_get_rx_ctle_h25(chip_info, (h25_serdes_ctle_s *)(ctle_cfg->data));
}

u32 hisds_set_rx_ctle_api_h25(const chip_info_s *chip_info, hilink_rx_para_s *ctle_cfg)
{
    return hisds_set_rx_ctle_h25(chip_info, (h25_serdes_ctle_s *)(ctle_cfg->data));
}

u32 hisds_get_rx_dfe_api_h25(const chip_info_s *chip_info, hilink_serdes_rx_tap_s *dfe_cfg)
{
    dfe_cfg->hilink_ip = HILINK_SERDES_MODEL_H25;
    return hisds_get_rx_dfe_h25(chip_info, dfe_cfg);
}

u32 hisds_set_rx_dfe_api_h25(const chip_info_s *chip_info, hilink_serdes_rx_tap_s *dfe_cfg)
{
    return hisds_set_rx_dfe_h25(chip_info, dfe_cfg);
}
