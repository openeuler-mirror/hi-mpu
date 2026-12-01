// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is define the software init function of this SDK.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_error_code.h"
#include "chip.h"
#include "chip_data.h"
#include "serdesreg_handle.h"
#include "hilink_serdes.h"
#include "hilink_log.h"
#include "hilink_comm.h"
#include "serdes_ker.h"
#include "hilink_software_init.h"

void chip_serdes_software_init(u32 chip_num)
{
    osal_printf("serdessdk version: %s\n", GET_VERSION(FRAMEWORK_VERSION, CHIP_SUB_VERSION, SOFTWARE_VERSION));
    chip_set_chip_num(chip_num);
}
EXPORT_SYMBOL(chip_serdes_software_init);
