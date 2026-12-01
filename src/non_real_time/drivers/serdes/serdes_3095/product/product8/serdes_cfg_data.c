// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is the init data.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "serdes_cfg_data.h"

hilink_api_serdes_init_s g_hilink_serdes_eth_init_value = {
    3, 3, 0, 0x1, {1, 1}, 0x1, 0x1, 0, 0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0, 0, 0, {0, 0, 0, 0, 0, 0, 0, 0},
    {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, 0, 0}
};

hilink_api_serdes_init_s g_hilink_serdes_sata_init_value = {
    3, 2, 0, 0x1, {1, 6}, 0x1, 0x1, 0, 0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0, 0, 0, {0, 0, 0, 0, 0, 0, 0, 0},
    {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, 0, 0}
};

hilink_api_serdes_init_s g_hilink_serdes_usb_init_value = {
    3, 5, 0, 0x1, {5, 5}, 0x1, 0x1, 0, 0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0, 0, 0, {0, 0, 0, 0, 0, 0, 0, 0},
    {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, 0, 0}
};

hilink_api_serdes_init_s g_hilink_serdes_dp_init_value = {
    3, 4, 0, 0x3, {1, 2}, 0x3, 0x3, 0, 0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0, 0, 0, {0, 0, 0, 0, 0, 0, 0, 0},
    {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, 0, 0}
};

hilink_api_serdes_init_s g_hilink_serdes_pcie_init_value = {
    3, 1, 0, 0x3, {2, 16}, 0x0, 0x0, 0, 0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0, 0, 0, {0, 0, 0, 0, 0, 0, 0, 0},
    {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, 0, 0}
};
