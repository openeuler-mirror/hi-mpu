// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * scene_mgmt user api
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef __SCENE_MGMT_USR_API__
#define __SCENE_MGMT_USR_API__

#include "comm_knl_api.h"
#include "sysctrl_csr_c_union_define.h"
#include "sysctrl_csr_addr_define.h"
#include "sysctrl.h"

#define SCENE_MGMT_CMD_MAGIC 'h'
#define SCENE_MGMT_CMD_GPU   _IOW(SCENE_MGMT_CMD_MAGIC, 0, u32)
#define SCENE_MGMT_CMD_MAX_NR    1

#define SCENE_MGMT_SINGLE_HOST       0 /* 单主机 */
#define SCENE_MGMT_DUAL_HOST         1 /* 双主机 */

#define SCENE_MGMT_BMC_MODE     0 /* BMC */
#define SCENE_MGMT_IC_MODE      1 /* 工控 */

#define SCENE_MGMT_H25_USAGE_0      0 /* 1X2: pcie0 EP */
#define SCENE_MGMT_H25_USAGE_1      1 /* 2X1: pcie0 EP + pcie1 EP */
#define SCENE_MGMT_H25_USAGE_2      2 /* 2X1: pcie0 EP + pcie1 RC */
#define SCENE_MGMT_H25_USAGE_3      3 /* 1X2: pcie0 EP + pcie1 NONE */
#define SCENE_MGMT_H25_USAGE_4      4 /* 2X1: pcie0 NONE + pcie1 EP */
#define SCENE_MGMT_H25_USAGE_5      5 /* 2X1: pcie0 NONE + pcie1 RC */
#define SCENE_MGMT_H25_USAGE_6      6 /* 2X1: pcie0 NONE + pcie1 NONE */
#define SCENE_MGMT_H25_USAGE_MAX    SCENE_MGMT_H25_USAGE_6

typedef struct {
    u8 gpu_num;
    u8 mode;
} scene_mgmt_cmd_gpu_s;

typedef union {
    struct {
        u32 uhub1_pf : 5;  /* [4-0] */
        u32 uhub0_pf : 5;  /* [9-5] */
        u32 sgmii1_pf : 5;  /* [14-10] */
        u32 sgmii0_pf : 5;  /* [19-15] */
        u32 sata_pf : 5;   /* [24-20] */
        u32 reserved : 7;  /* [31-25] */
    } bits;
    /* Define an u32 member */
    u32 val;
} pcie_int_pf_num_cfg0_u;

typedef union {
    struct {
        u32 usb2_pf : 5;   /* [4-0] */
        u32 usb3_pf : 5;   /* [9-5] */
        u32 uhub3_pf : 5;  /* [14-10] */
        u32 uhub2_pf : 5;  /* [19-15] */
        u32 gpu1_pf : 5;   /* [24-20] */
        u32 gpu0_pf : 5;   /* [29-25] */
        u32 reserved : 2;  /* [31-30] */
    } bits;
    /* Define an u32 member */
    u32 val;
} pcie_int_pf_num_cfg1_u;

s32 host_pcie_int_pf_num_init(pcie_int_pf_num_cfg0_u cfg0, pcie_int_pf_num_cfg1_u cfg1);
u32 scene_mgmt_get_h25_usage(void);

static inline u32 scene_mgmt_get_host_type(void)
{
    u_boot_define_reg reg;

    sysctrl_reg_read(SYSCTRL_CSR_BOOT_DEFINE_REG_OFFSET_ADDR, &reg.val);
    return reg.bits.host_mode;
}

static inline u32 scene_mgmt_get_scene_mode(void)
{
    u_boot_define_reg reg;

    sysctrl_reg_read(SYSCTRL_CSR_BOOT_DEFINE_REG_OFFSET_ADDR, &reg.val);
    return reg.bits.scene_mode;
}

static inline bool scene_mgmt_is_single_host(void)
{
    return scene_mgmt_get_host_type() == SCENE_MGMT_SINGLE_HOST;
}

static inline bool scene_mgmt_is_dual_host(void)
{
    return scene_mgmt_get_host_type() == SCENE_MGMT_DUAL_HOST;
}

static inline bool scene_mgmt_is_ic_scenario(void)
{
    return scene_mgmt_get_scene_mode() == SCENE_MGMT_IC_MODE;
}

static inline bool scene_mgmt_is_bmc_scenario(void)
{
    return scene_mgmt_get_scene_mode() == SCENE_MGMT_BMC_MODE;
}

enum scene_mgmt_h10_macro_type {
    SC_H10_MACRO_TYPE_INVALID = 0,
    SC_H10_MACRO_TYPE_BMC_GE0,
    SC_H10_MACRO_TYPE_BMC_GE1,
    SC_H10_MACRO_TYPE_P_GE0,
    SC_H10_MACRO_TYPE_P_GE1,
    SC_H10_MACRO_TYPE_DP,
    SC_H10_MACRO_TYPE_BMC_U3,
    SC_H10_MACRO_TYPE_P_U3,
    SC_H10_MACRO_TYPE_P_SATA0,
    SC_H10_MACRO_TYPE_P_SATA1,
    SC_H10_MACRO_TYPE_PCIE,
    SC_H10_MACRO_TYPE_END,
};

s32 scene_mgmt_hilink_loopback_enable(enum scene_mgmt_h10_macro_type macro_type, bool enable);

#endif
