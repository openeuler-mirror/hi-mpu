// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * dual boot startup information interface header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#ifndef __DBOOT_USR_API_H__
#define __DBOOT_USR_API_H__

/* DBOOT command word */
#define DBOOT_CMD_MAGIC        'd'
#define DBOOT_CMD_GET_INFO     _IOR(DBOOT_CMD_MAGIC, 0, int)
#define DBOOT_CMD_VER_INFO     _IOR(DBOOT_CMD_MAGIC, 1, int)
#define DBOOT_GET_STRAP_STATUS _IOR(DBOOT_CMD_MAGIC, 3, int)
#define DBOOT_GET_SEC_FW_VER   _IOR(DBOOT_CMD_MAGIC, 4, int)
#define DBOOT_GET_BOOT_CFG_REG _IOR(DBOOT_CMD_MAGIC, 5, boot_cfg_regs_info_s)
#define DBOOT_CMD_MAX_NR       5

#define VER_DATA_LEN         32
#define SECFW_VER_LEN        32
#define SECFW_BUILD_TIME_LEN 32

typedef struct {
    unsigned int cur_no;     // 当前boot启动区域编号（取值范围为：0~1）
    unsigned int boot0_cnt;  // boot0区启动的次数
    unsigned int boot1_cnt;  // boot1区启动的次数
} dboot_info_s;

typedef struct {
    char uboot0_ver[VER_DATA_LEN];
    char uboot0_build_time[VER_DATA_LEN];
    char uboot1_ver[VER_DATA_LEN];
    char uboot1_build_time[VER_DATA_LEN];
} uboot_ver;

typedef struct {
    unsigned char jtag_mode;      /* 0: normal 1: JTAG mode */
    unsigned char lb_boot_width;  /* Localbus boot width, 0: 8bit 1:16bit */
    unsigned char lb_boot_offset; /* Localbus boot offset, 0:no offset 1: use offset */
    unsigned char sfc_addr_mode;  /* 0:3bytes 1:4bytes */
    unsigned char boot_size;      /* 0: 1MB 1: 2MB */
    unsigned char boot_dbios;     /* 0: diable dbios 1: enable dbios */
    unsigned char us_boot_core;   /* 0: CA55 non-secure, 1:M3 secure */
    unsigned char boot_mode;      /* 00: SPI FLASH, 01: local bus 10: ROM(eMMC) 11: reserved */
} dboot_strap_info;

typedef struct {
    unsigned char jtag_mode;      /* 0: master 1: JTAG mode */
    unsigned char emmc_boot_mode;  /* 0:disable, 1: enable double emmc */
    unsigned char boot_flash_freq_sel; /* 0:12.5MHZ, 1:Default 25MHZ */
    unsigned char sfc_addr_mode;  /* 0:3bytes 1:4bytes */
    unsigned char boot_size;      /* 0: 1MB 1: 2MB */
    unsigned char boot_dbios;     /* 0: diable dbios 1: enable dbios */
    unsigned char us_boot_core;   /* 0: CA55 non-secure, 1:Hiss secure */
    unsigned char boot_mode;      /* 00: SFC, 01: ROM(SFC) 10: ROM(eMMC) 11: reserved */
} dboot_strap_info_s;

typedef struct tag_sec_fw_ver_s {
    /* L0FW 主区和备区版本信息 */
    char l0fw_active_ver[SECFW_VER_LEN];               /* 版本号: 以0结尾的字符串 */
    char l0fw_active_build_time[SECFW_BUILD_TIME_LEN]; /* 编译时间: 以0结尾的字符串 */
    char l0fw_gold_ver[SECFW_VER_LEN];
    char l0fw_gold_build_time[SECFW_BUILD_TIME_LEN];
    /* L1FW 主区和备区版本信息 */
    char l1fw_active_ver[SECFW_VER_LEN];
    char l1fw_active_build_time[SECFW_BUILD_TIME_LEN];
    char l1fw_gold_ver[SECFW_VER_LEN];
    char l1fw_gold_build_time[SECFW_BUILD_TIME_LEN];
} sec_fw_ver_s;

typedef struct tag_boot_cfg_regs_info_s {
    unsigned int initial_inf;
    unsigned int initial_inf2;
    unsigned int initial_inf3;
    unsigned int strap_status;
    unsigned int reserved;
} boot_cfg_regs_info_s;

#endif

