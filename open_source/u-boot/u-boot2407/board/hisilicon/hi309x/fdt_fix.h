// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: Hi309x uboot DTB cfg fixing interfaces and macros header file
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */
#ifndef __FDT_FIX_H__
#define __FDT_FIX_H__

#define FDT_L0FW_VER_NAME "l0fw_ver"
#define FDT_L1FW_VER_NAME "l1fw_ver"
#define FDT_HIBOOT_VER_NAME "hiboot_ver" /* 此定义是专门为了适配图灵的dfx和dboot，为了使其能同时适配hiboot和uboot，故不变更此设备树节点名称 */
#define FDT_HOST "host"
#define FDT_PCH_PROTO_DESC "pchproto_description"
#define FDT_PCH_PROTO_VAL "pchproto_value"
#define FDT_NVM_PART_NAME "nvm_part"
#define FDT_SECURE_ENABLE "secure_enable"

/* Secure firmware inter-core parameters for uboot */
#define DDR_A55_CONN_PARAM_ADDR (0x87020000) /* 0x87020000, 1KB, M3 boot parameters for A55 */
#define DDR_A55_CONN_PARAM_SIZE (0x400)

#define BOOT_CORE_SECURE 1
#define MAJOR_NUM 0
#define MINOR_NUM 1
#define REV_NUM   2
#define BUILD_NUM 3

#define SECFW_VER_LEN (32)
#define SECFW_BUILD_TIME_LEN (32)
#define FW_VER_LEN (4)        /* Version len(e.g: 5 0 1 1) */
#define FW_BUILD_TIME_LEN (6) /* Build time len(e.g: 19 08 12 16 30 02) */
#define FW_VER_BUILD_TIME_LEN (FW_VER_LEN + FW_BUILD_TIME_LEN)
#define FW_VER_PARAM_CNT (6) /* L0/L1/UBOOT active & gold version/build time info(6) */
#define FW_VER_PARAM_LEN (FW_VER_BUILD_TIME_LEN * FW_VER_PARAM_CNT)

#define FDT_SETPROP_STR(dtm, nodeoffset, name, str) fdt_setprop((dtm), (nodeoffset), (name), (str), strlen(str) + 1)
#define sec_cpu_to_be64(x) (x)
#define RSVMEM_RELEASE_FLAG_ADDR        0x8480400c
#define RSVMEM_RELEASE_FLAG_MAGIC       0x171A1314

struct fw_ver_build_info {
    unsigned char l0fw_ver_active[FW_VER_LEN];
    unsigned char l0fw_build_time_active[FW_BUILD_TIME_LEN];
    unsigned char l0fw_ver_gold[FW_VER_LEN];
    unsigned char l0fw_build_time_gold[FW_BUILD_TIME_LEN];
    unsigned char l1fw_ver_active[FW_VER_LEN];
    unsigned char l1fw_build_time_active[FW_BUILD_TIME_LEN];
    unsigned char l1fw_ver_gold[FW_VER_LEN];
    unsigned char l1fw_build_time_gold[FW_BUILD_TIME_LEN];
    unsigned char uboot_ver_active[FW_VER_LEN];
    unsigned char uboot_build_time_active[FW_BUILD_TIME_LEN];
    unsigned char uboot_ver_gold[FW_VER_LEN];
    unsigned char uboot_build_time_gold[FW_BUILD_TIME_LEN];
};

/* Parameters for inter-core processing(l1fw to uboot) */
typedef struct secfw_inter_core_param {
    /* Versions & build time */
    union {
        unsigned char raw_param[FW_VER_PARAM_LEN];
        struct fw_ver_build_info ver_param;
    };

    /* Add more param here */
} secfw_inter_core_param_s;

typedef union {
    /* Define the struct bits */
    struct {
        unsigned int gmac0_phy_addr : 8; /* [7..0]   RMII0 PHY Addr */
        unsigned int gmac1_phy_addr : 8; /* [15..8]  RMII1 PHY Addr */
        unsigned int gmac2_phy_addr : 8; /* [23..16] SGMII0 PHY Addr */
        unsigned int gmac3_phy_addr : 8; /* [31..24] SGMII1 PHY Addr */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} gmac_phy_addr_info_u;

/*
 * Read original version & build time and convert them to formatted string
 * example version string:    5.0.1.1
 * example build time string: 12:00:00 Jan 1 2019
 */
typedef struct version_info {
    char active_ver[SECFW_VER_LEN];
    char gold_ver[SECFW_VER_LEN];
    char active_build_time[SECFW_BUILD_TIME_LEN];
    char gold_build_time[SECFW_BUILD_TIME_LEN];
} version_info_s;

extern unsigned long get_ramdisk_size(void);
#endif /* __FDT_FIX_H__ */
