// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * dual boot startup information interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include "dboot_ker.h"

#include "sysctrl_csr_addr_define.h"
#include "sysctrl_csr_c_union_define.h"
#include "sysctrl.h"
#include "dboot_usr_api.h"
#include "dfx_module_api.h"
#include "a5x_subsys.h"

#define A55_LP2A5X_1X2_CTRL_REG     0x012C
#define A55_ACE_1X2_CTRL_REG        0x0090
#define A55_EMPTIER_ERR_INT_REG     0x00E4

void a5x_subsys_ras_dump(void *arg)
{
    u_a55_ace_1x2_ctrl ace_1x2 = {};
    u_a55_emptier_err emptier = {};
    u_a55_lp_1x2_ctrl lp_1x2 = {};

    LOG(LOG_PRINT, "a5x subsys dump");
    a5x_reg_read(A55_ACE_1X2_CTRL_REG, &ace_1x2.val);
    KBOX_MSG(KBOX_DUMP, "a5x_subsys sc_ace_1x2_dlock_slave : %u\n", ace_1x2.bits.sc_ace_1x2_dlock_slave);
    KBOX_MSG(KBOX_DUMP, "a5x_subsys sc_ace_1x2_dlock_master : %u\n", ace_1x2.bits.sc_ace_1x2_dlock_master);

    a5x_reg_read(A55_LP2A5X_1X2_CTRL_REG, &lp_1x2.val);
    KBOX_MSG(KBOX_DUMP, "a5x_subsys sc_lp_1x2_dlock_slave : %u\n", lp_1x2.bits.sc_lp_1x2_dlock_slave);
    KBOX_MSG(KBOX_DUMP, "a5x_subsys sc_lp_1x2_dlock_master : %u\n", lp_1x2.bits.sc_lp_1x2_dlock_master);

    a5x_reg_read(A55_EMPTIER_ERR_INT_REG, &emptier.val);
    KBOX_MSG(KBOX_DUMP, "a5x_subsys emptier_bresp_err : %u\n", emptier.bits.emptier_bresp_err);
    KBOX_MSG(KBOX_DUMP, "a5x_subsys emptier_rresp_err : %u\n", emptier.bits.emptier_rresp_err);
    (void)arg; /* for code check */

    return;
}

static const char g_sys_rst_src_str[RST_SRC_TYPE_NUM][RST_SRC_CONT][RST_SRC_STR_MAX_LEN] = {
    [RST_4_SRC_TYPE] = { /* bmc unsec, host0 rst only have 4 type src */
        "None",
        "In-SOFT",
        "In-WDG",
        "Out-PRST",
        "None"
    },
    [RST_5_SRC_TYPE] = {
        "None",
        "In-SOFT",
        "In-WDG",
        "In-DTMO",
        "Out-PRST"
    }
};
static void dump_reset_record(const char *str, u32 rst_src_type, u32 rst_st, u32 reg_val)
{
    const char (*rst_src)[RST_SRC_STR_MAX_LEN] = g_sys_rst_src_str[rst_src_type];

    u32 rst_cnt, last_type, second_type, third_type, fourth_type;

    if (rst_src_type == RST_4_SRC_TYPE) {
        rst_cnt = (reg_val & RST_4_COUNT_MASK) >> RST_4_COUNT_SHIFT;
        last_type = (reg_val & RST_4_LAST_SRC_MASK) >> RST_4_LAST_SRC_SHIFT;
        second_type = (reg_val & RST_4_SECOND_SRC_MASK) >> RST_4_SECOND_SRC_SHIFT;
        third_type = (reg_val & RST_4_THIRD_SRC_MASK) >> RST_4_THIRD_SRC_SHIFT;
        fourth_type = (reg_val & RST_4_FOURTH_SRC_MASK) >> RST_4_FOURTH_SRC_SHIFT;
    } else {
        rst_cnt = (reg_val & RST_5_COUNT_MASK) >> RST_5_COUNT_SHIFT;
        last_type = (reg_val & RST_5_LAST_SRC_MASK) >> RST_5_LAST_SRC_SHIFT;
        second_type = (reg_val & RST_5_SECOND_SRC_MASK) >> RST_5_SECOND_SRC_SHIFT;
        third_type = (reg_val & RST_5_THIRD_SRC_MASK) >> RST_5_THIRD_SRC_SHIFT;
        fourth_type = (reg_val & RST_5_FOURTH_SRC_MASK) >> RST_5_FOURTH_SRC_SHIFT;
    }

    KBOX_MSG(KBOX_DUMP, "%s rst ST<%u> CNT<%u>|<-1>[%s]|<-2>[%s]|<-3>[%s]|<-4>[%s]\n", str, rst_st, rst_cnt,
             rst_src[last_type], rst_src[second_type], rst_src[third_type], rst_src[fourth_type]);
}

void dboot_boot_info_dump(void *arg)
{
    u_sys_rst_st sys_rst_st = { .val = 0 };
    u32 reg_val = 0;

    LOG(LOG_PRINT, "boot info dump");
    sysctrl_reg_read(SYSCTRL_CSR_SYS_RST_ST_OFFSET_ADDR, &sys_rst_st.val);
    /* chip is 5 src type */
    sysctrl_reg_read(SYSCTRL_CSR_INNER_CHIP_RST_RECORD_OFFSET_ADDR, &reg_val);
    dump_reset_record("CHIP", RST_5_SRC_TYPE, sys_rst_st.bits.chip_rst_st, reg_val);
    /* bmc_sec is 5 src type */
    sysctrl_reg_read(SYSCTRL_CSR_BMC_RST_RECORD_OFFSET_ADDR, &reg_val);
    dump_reset_record("BMC-SEC", RST_5_SRC_TYPE, sys_rst_st.bits.bmc_rst_st, reg_val);
    /* bmc_unsec is 4 src type */
    sysctrl_reg_read(SYSCTRL_CSR_BMC_UNSE_RST_RECORD_OFFSET_ADDR, &reg_val);
    dump_reset_record("BMC-UNSEC", RST_4_SRC_TYPE, sys_rst_st.bits.bmc_unse_rst_st, reg_val);
    /* host0 is 4 src type */
    sysctrl_reg_read(SYSCTRL_CSR_HS_RST_RECORD_OFFSET_ADDR, &reg_val);
    dump_reset_record("HOST0", RST_4_SRC_TYPE, sys_rst_st.bits.hs0_rst_st, reg_val);
    /* host1 is 4 src type */
    sysctrl_reg_read(SYSCTRL_CSR_HS1_RST_RECORD_OFFSET_ADDR, &reg_val);
    dump_reset_record("HOST1", RST_4_SRC_TYPE, sys_rst_st.bits.hs1_rst_st, reg_val);
    /* pcie0 is 5 src type */
    sysctrl_reg_read(SYSCTRL_CSR_PCIE0_RST_RECORD_OFFSET_ADDR, &reg_val);
    dump_reset_record("PCIE0", RST_5_SRC_TYPE, sys_rst_st.bits.pcie0_rst_st, reg_val);
    /* pcie1 is 5 src type */
    sysctrl_reg_read(SYSCTRL_CSR_PCIE1_RST_RECORD_OFFSET_ADDR, &reg_val);
    dump_reset_record("PCIE1", RST_5_SRC_TYPE, sys_rst_st.bits.pcie1_rst_st, reg_val);
    /* PLL LOCK ST */
    sysctrl_reg_read(SYSCTRL_CSR_PLL_LOCK_STATUS_OFFSET_ADDR, &reg_val);
    KBOX_MSG(KBOX_DUMP, "PLL_LOCK_ST: offset(0x0040) reg_val = 0x%08x\n", reg_val);
    (void)arg; /* for code check */

    return;
}

