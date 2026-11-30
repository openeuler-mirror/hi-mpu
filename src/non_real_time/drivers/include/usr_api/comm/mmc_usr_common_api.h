// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * mmc common user api
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef _MMC_USR_API_COMMON_H_
#define _MMC_USR_API_COMMON_H_

#include <linux/types.h>

/* 公共枚举类型 */
typedef enum MMC_REG_TYPE {
    MMC_EXT_CSD,    /* emmc ext_csd寄存器 */
    MMC_CID,        /* emmc cid寄存器 */
    MMC_CSD         /* emmc cid寄存器 */
} mmc_reg_type_e;

/* 公共结构体 */
typedef struct mmc_reg_info {
    mmc_reg_type_e reg_type;
    u32 reg_offset;
    u32 length;
    u8 *buf;
} mmc_reg_info_s;

typedef struct mmc_write_info {
    u32 clear_flag;
    ulong write_time;
    u64 write_bytes;
} mmc_write_allinfo_s;

typedef struct mmc_protect_info {
    u8 area_index;
    u8 type;
} mmc_area_protect_s;

typedef struct mmc_ffu_info {
    u32 wr_cmd_arg; /* 写命令(CMD25)对应的参数 */
    u32 blk_num;    /* 表示FW大小，以block(512Bytes)为单位 */
    u8 *fw_buf;     /* FW存放地址 */
    u32 reserved;
} mmc_ffu_info_s;

#endif /* _MMC_USR_API_COMMON_H_ */