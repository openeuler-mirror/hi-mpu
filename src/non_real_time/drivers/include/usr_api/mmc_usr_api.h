// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * mmc user api
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef _MMC_USR_API__H_
#define _MMC_USR_API__H_

#include "comm/mmc_usr_common_api.h"

#define MMC_CMD_MAGIC             'm'
#define MMC_CMD_GET_REG           _IOWR(MMC_CMD_MAGIC, 0, mmc_reg_info_s)
#define MMC_CMD_GET_WRITE_INFO    _IOWR(MMC_CMD_MAGIC, 2, mmc_write_allinfo_s)
#define MMC_CMD_ERASE_DATA        _IOWR(MMC_CMD_MAGIC, 3, mmc_do_erase_info_s)
#define MMC_CMD_FW_UPDATE         _IOWR(MMC_CMD_MAGIC, 4, mmc_ffu_info_s)
#define MMC_CMD_ERR_STATISTIC     _IOWR(MMC_CMD_MAGIC, 5, mmc_statistics_info_s)
#define MMC_GET_JBL_HEALTH_REPORT _IOWR(MMC_CMD_MAGIC, 6, mmc_health_info_s)
#define MMC_CMD_CONFIG_PROTECT    _IOWR(MMC_CMD_MAGIC, 10, mmc_area_protect_s)

typedef struct mmc_do_erase_info {
    u32 start_addr_arg;
    u32 blk_num;
    u32 erase_area;
    u32 erase_arg;
} mmc_do_erase_info_s;

typedef struct mmc_error_statistics {
    u64 data_busy;
    u64 cmd_timeout;
    u64 cmd_crc_err;
    u64 cmd_end_bit_err;
    u64 cmd_index_err;
    u64 auto_cmd_err;
    u64 data_timeout_err;
    u64 data_crc_err;
    u64 data_end_bit_err;
    u64 adma_err;
    u64 measure_done_err;
    u64 dma_map_sg_err;
    u64 tuning_err;
    u64 cmd_req_timeout;
    u64 dma_complete_timeout;
    u64 get_hardlock_fail;
    u64 cmd_resp_err;
    u64 intr_err;
} mmc_error_status_s;

typedef struct mmc_statistics_info {
    u32 clr_flag;
    mmc_error_status_s stat;
} mmc_statistics_info_s;

typedef struct mmc_health_info {
    u32 cmd;
    u32 arg;
    u32 user_buf_len;
    u8 *user_buf;
} mmc_health_info_s;

#endif
