// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is for h10 serdes reg dump
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "serdesreg_handle.h"
#include "hilink_log.h"
#include "hilink_serdes.h"
#include "reg_common_handle.h"
#include "hilink_reg_data_h10.h"
#include "hilink_reg_data_comm_h10.h"

static u32 hisds_dump_ds_api_h10(const chip_info_s *chip_info, hilink_out_s *result)
{
    return hisds_dump_reg(chip_info, H10_DSAPI_REG_START, H10_DSAPI_REG_END, result);
}

static u32 hisds_dump_cs_api_h10(const chip_info_s *chip_info, hilink_out_s *result)
{
    u32 ret = 0;

    ret |= hisds_dump_reg(chip_info, H10_CSAPI_REG_START, H10_CSAPI_REG_END, result);
    ret |= hisds_dump_reg(chip_info, H10_MACROAPI_REG_START, H10_MACROAPI_REG_END, result);
    ret |= hisds_dump_reg(chip_info, H10_MACROAPI_REG_START2, H10_MACROAPI_REG_END2, result);

    HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);
    return ret;
}

static u32 hisds_dump_cs_reg_h10(const chip_info_s *chip_info, hilink_out_s *result)
{
    u32 ret = 0;

    ret |= hisds_dump_reg(chip_info, H10_CS_REG_START, H10_CS_REG_END, result);
    ret |= hisds_dump_reg(chip_info, H10_CP_REG_START, H10_CP_REG_END, result);
    ret |= hisds_dump_reg(chip_info, H10_TOPAPI_REG_START, H10_TOPAPI_REG_END, result);
    ret |= hisds_dump_cs_api_h10(chip_info, result);

    HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);
    return ret;
}

static u32 hisds_dump_ds_reg_h10(const chip_info_s *chip_info, hilink_out_s *result)
{
    u32 ret = 0;

    ret |= hisds_dump_reg(chip_info, H10_TX_REG_START, H10_TX_REG_END, result);
    ret |= hisds_dump_reg(chip_info, H10_RX_REG_START, H10_RX_REG_END, result);
    ret |= hisds_dump_ds_api_h10(chip_info, result);

    HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);
    return ret;
}

static u32 hisds_dump_csds_reg_h10(const chip_info_s *chip_info, hilink_out_s *result)
{
    u32 ret = 0;
    ret |= hisds_dump_cs_reg_h10(chip_info, result);
    ret |= hisds_dump_ds_reg_h10(chip_info, result);
    HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);
    return ret;
}

static u32 hisds_dump_ram_reg_h10(const chip_info_s *chip_info, hilink_out_s *result)
{
    u32 ret = 0;
    u32 reg_addr;
    u32 reg_value = 0;

    for (reg_addr = MCU_RAM_BASE_10BP; reg_addr < MCU_RAM_BASE_10BP + MCU_RAM_SIZE_10BP; reg_addr += 4) { /* offset 4 */
        if ((reg_addr - MCU_RAM_BASE_10BP) % 16 == 0) { /* 16 : ram reg len */
            HILINK_ERROR("\n0x%08x:", reg_addr);
        }
        ret |= hisds_read_reg_by_addr(chip_info, reg_addr, &reg_value);
        HILINK_ERROR("0x%08x ", reg_value);
        HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);
    }
    (void)log_append_str_to_out((hilink_out_s *)result, 0, "\n");

    return ret;
}

u32 hisds_dump_sds_reg_h10(const chip_info_s *chip_info, hilink_dump_type_e type, hilink_out_s *result)
{
    switch (type) {
        case HILINK_SERDES_REG_CS:
            return (hisds_dump_cs_reg_h10(chip_info, result));
        case HILINK_SERDES_REG_DS:
            return (hisds_dump_ds_reg_h10(chip_info, result));
        case HILINK_SERDES_REG_CSDS:
            return (hisds_dump_csds_reg_h10(chip_info, result));
        case HILINK_SERDES_REG_RAM:
            return (hisds_dump_ram_reg_h10(chip_info, result));
        default:
            return HILINK_ERR_CODE_01;
    }
}
