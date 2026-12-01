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
#define SCENE_MGMT_CMD_GPU                  _IOW(SCENE_MGMT_CMD_MAGIC, 0, u32)
#define SCENE_MGMT_CMD_GMAC_ADDRESS         _IOW(SCENE_MGMT_CMD_MAGIC, 1, u32)
#define SCENE_MGMT_CMD_GPU_DIRECTION        _IOR(SCENE_MGMT_CMD_MAGIC, 2, u32)
#define SCENE_MGMT_CMD_PHY_READ             _IOR(SCENE_MGMT_CMD_MAGIC, 3, u32)
#define SCENE_MGMT_CMD_PHY_WRITE            _IOW(SCENE_MGMT_CMD_MAGIC, 4, u32)
#define SCENE_MGMT_CMD_MDIO_SETTINGS        _IOW(SCENE_MGMT_CMD_MAGIC, 5, u32)
#define SCENE_MGMT_CMD_MDIO_GET_SETTINGS    _IOW(SCENE_MGMT_CMD_MAGIC, 6, u32)
#define SCENE_MGMT_CMD_MAX_NR               7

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
    u32 gpu_id;
    u32 mode;
} scene_mgmt_cmd_gpu_s;

typedef struct {
    u32 mac_id;
    u64 mac_addr;
} scene_mgmt_cmd_gmac_address_s;

typedef struct {
    u32 mdio_id;
    u32 phy_addr;
    u32 regnum;
    u16 value;
} scene_mgmt_cmd_phy_s;

#define SCENE_MGMT_MDIO_WRITE_DONE      0
#define SCENE_MGMT_MDIO_WRITE_REG       1
#define SCENE_MGMT_MDIO_WRITE_START     2

typedef struct {
    u16 ext1;   /* ext 地址寄存器 YT8521/12填0x1e，普通寄存器填0 */
    u16 ext2;   /* ext 值寄存器 YT8521/12填0x1f，普通寄存器填0 */
    u16 reg_addr;   /* 需要配置的phy寄存器地址 */
    u16 reg_value;  /* 需要配置的phy寄存器值 */
    u16 mask;       /* 配置值的掩码， */
} scene_mgmt_cmd_mdio_phy_reg;

typedef struct {
    u32 mdio_id; /* 1: host_mdio0, 2: host_mdio1, needs to be set for each command. */
    u32 phy_addr; /* needs to be set for each command. */
    u32 opcode; /* 0: write done, 1: write regs */
    u32 identifier; /* PHY ID, eg: YT8512: 0x00000128, YT8521: 0x0000011a */
    scene_mgmt_cmd_mdio_phy_reg reg;
} scene_mgmt_cmd_mdio_settings_s;

typedef struct {
    u32 mdio_id; /* 1: host_mdio0, 2: host_mdio1, needs to be set for each command. */
    u32 reg_num;
    scene_mgmt_cmd_mdio_phy_reg reg[100];
} scene_mgmt_cmd_mdio_get_settings_s;

static inline u32 scene_mgmt_get_host_type(void)
{
    u_boot_define_reg reg = {};

    sysctrl_reg_read(SYSCTRL_CSR_BOOT_DEFINE_REG_OFFSET_ADDR, &reg.val);
    return reg.bits.host_mode;
}

static inline u32 scene_mgmt_get_scene_mode(void)
{
    u_boot_define_reg reg = {};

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
    SC_H10_MACRO_TYPE_DP = 5,
    SC_H10_MACRO_TYPE_BMC_U3,
    SC_H10_MACRO_TYPE_P_U3,
    SC_H10_MACRO_TYPE_P_SATA0,
    SC_H10_MACRO_TYPE_P_SATA1,
    SC_H10_MACRO_TYPE_PCIE = 10,
    SC_H10_MACRO_TYPE_END,
};

s32 scene_mgmt_hilink_loopback_enable(enum scene_mgmt_h10_macro_type macro_type, bool enable);

#define HOST0_RESET_DONE_BIT        (1U << 21)
#define HOST1_RESET_DONE_BIT        (1U << 22)

/* 判断host是否解复位 */
static inline bool scene_mgmt_get_host_reset_done(u32 reset_done_bit)
{
    u32 val = 0;

    sysctrl_reg_read(SYSCTRL_CSR_A55_ASSERT_INFO0_OFFSET_ADDR, &val);

    return val & reset_done_bit;
}

static inline bool scene_mgmt_get_host0_reset_done(void)
{
    return scene_mgmt_get_host_reset_done(HOST0_RESET_DONE_BIT);
}

static inline bool scene_mgmt_get_host1_reset_done(void)
{
    return scene_mgmt_get_host_reset_done(HOST1_RESET_DONE_BIT);
}

/* 只会调用一次 */
#define SCENE_MGMT_HRST_CALLBACK_ONCE           BIT(0)
/* 每次收到解复位中断都会调用 */
#define SCENE_MGMT_HRST_CALLBACK_MULTIPLE       BIT(1)

#define SCENE_MGMT_HOST0                        HOST0_RESET_DONE_BIT
#define SCENE_MGMT_HOST1                        HOST1_RESET_DONE_BIT
#define SCENE_MGMT_HOST_ALL                     (SCENE_MGMT_HOST0 | SCENE_MGMT_HOST1)

int scene_mgmt_hrst_callback_register(int (*callback)(void *), void *param, u32 times, u32 host_type);

/*      callback不可为空
 *      param_check不可为空，回调checkout完成资源释放
 *      param可为空
 */
void scene_mgmt_hrst_callback_unregister(int (*callback)(void *),
                                         bool (*param_check)(void *, const void *), const void *param);

#endif
