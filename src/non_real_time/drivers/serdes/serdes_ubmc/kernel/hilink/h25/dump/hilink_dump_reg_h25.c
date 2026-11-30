// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is for h25 serdes reg dump
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "serdesreg_handle.h"
#include "hilink_log.h"
#include "hilink_serdes.h"
#include "reg_common_handle.h"
#include "hilink_reg_data_h25.h"

static u32 hisds_dump_ds_api_h25(const chip_info_s *chip_info, hilink_out_s *result)
{
    return hisds_dump_reg(chip_info, DSAPI_REG_START, DSAPI_REG_END, result);
}

static u32 hisds_dump_cs_api_h25(const chip_info_s *chip_info, hilink_out_s *result)
{
    u32 ret = 0;

    ret |= hisds_dump_reg(chip_info, CSAPI_REG_START, CSAPI_REG_END, result);
    ret |= hisds_dump_reg(chip_info, MACROAPI_REG_START, MACROAPI_REG_END, result);

    HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);
    return ret;
}

static u32 hisds_dump_cs_reg_h25(const chip_info_s *chip_info, hilink_out_s *result)
{
    u32 ret = 0;

    ret |= hisds_dump_reg(chip_info, CS_REG_START, CS_REG_END, result);
    ret |= hisds_dump_reg(chip_info, CP_REG_START, CP_REG_END, result);
    ret |= hisds_dump_reg(chip_info, TOPAPI_REG_START, TOPAPI_REG_END, result);
    ret |= hisds_dump_cs_api_h25(chip_info, result);

    HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);
    return ret;
}

static u32 hisds_dump_ds_reg_h25(const chip_info_s *chip_info, hilink_out_s *result)
{
    u32 ret = 0;

    ret |= hisds_dump_reg(chip_info, TX_REG_START, TX_REG_END, result);
    ret |= hisds_dump_reg(chip_info, RX_REG_START, RX_REG_END, result);
    ret |= hisds_dump_reg(chip_info, ADAP_REG_START, ADAP_REG_END, result);
    ret |= hisds_dump_ds_api_h25(chip_info, result);

    HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);
    return ret;
}

static u32 hisds_dump_csds_reg_h25(const chip_info_s *chip_info, hilink_out_s *result)
{
    u32 ret = 0;
    ret |= hisds_dump_cs_reg_h25(chip_info, result);
    ret |= hisds_dump_ds_reg_h25(chip_info, result);
    HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);
    return ret;
}

static u32 hisds_dump_ram_reg_h25(const chip_info_s *chip_info, hilink_out_s *result)
{
    u32 ret = 0;
    u32 reg_addr;
    u32 reg_value = 0;

    for (reg_addr = MCU_RAM_BASE_25BP; reg_addr < MCU_RAM_BASE_25BP + MCU_RAM_SIZE_25BP; reg_addr += 4) { /* offset 4 */
        if ((reg_addr - MCU_RAM_BASE_25BP) % 16 == 0) { /* 16 : ram reg len */
            HILINK_ERROR("\n0x%08x:", reg_addr);
        }
        ret |= hisds_read_reg_by_addr(chip_info, reg_addr, &reg_value);
        HILINK_ERROR("0x%08x ", reg_value);
        HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);
    }
    (void)log_append_str_to_out((hilink_out_s *)result, 0, "\n");

    return ret;
}

u32 hisds_dump_sds_reg_h25(const chip_info_s *chip_info, hilink_dump_type_e type, hilink_out_s *result)
{
    switch (type) {
        case HILINK_SERDES_REG_CS:
            return (hisds_dump_cs_reg_h25(chip_info, result));
        case HILINK_SERDES_REG_DS:
            return (hisds_dump_ds_reg_h25(chip_info, result));
        case HILINK_SERDES_REG_CSDS:
            return (hisds_dump_csds_reg_h25(chip_info, result));
        case HILINK_SERDES_REG_RAM:
            return (hisds_dump_ram_reg_h25(chip_info, result));
        default:
            return HILINK_ERR_CODE_01;
    }
}
