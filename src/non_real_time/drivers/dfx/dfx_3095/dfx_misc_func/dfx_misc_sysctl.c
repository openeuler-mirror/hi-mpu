// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * dfx misc sysctrl func code.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/cdev.h>
#include <linux/errno.h>
#include <linux/fs.h>
#include <linux/init.h>
#include <linux/ioctl.h>
#include <linux/jiffies.h>
#include <linux/slab.h>
#include <linux/types.h>
#include <linux/uaccess.h>
#include <linux/mm.h>
#include <linux/mm_types.h>
#include "comm_knl_api.h"
#include "sysctrl_csr_addr_define.h"
#include "sysctrl_csr_c_union_define.h"
#include "sysctrl.h"
#include "dfx_callback_framework.h"
#include "dfx_module_api.h"
#include "dfx_usr_api.h"
#include "dfx_misc.h"

static long dfx_get_die_id(u32 cmd, unsigned long arg)
{
    dfx_die_id_s die_id_info = {};
    u32 i;

    for (i = 0; i < DFX_DIEID_MAX_NUM; i++) {
        sysctrl_reg_read((SYSCTRL_CSR_EFUSE_DIEID0_REG + (i * OFFSET_BYTE_NUM)), &die_id_info.die_id[i]);
    }

    if (copy_to_user((void __user *)(uintptr_t)arg, &die_id_info, sizeof(dfx_die_id_s))) {
        LOG(LOG_ERROR, "dfx copy_to_user failed!");
        return -EFAULT;
    }

    return 0;
}

static long dfx_get_rst_info(u32 cmd, unsigned long arg)
{
    u_pcie_rst_record pcie0_rst_record = { 0 };
    u_pcie_rst_record pcie1_rst_record = { 0 };
    u_bmc_unse_rst_record unse_rst_record = { 0 };
    u_bmc_rst_record bmc_rst_record = { 0 };
    u_hs_rst_record hs0_rst_record, hs1_rst_record = { 0 };
    u_inner_chip_rst_record chip_rst_record = { 0 };
    u_sys_rst_st sys_rst_st = { 0 };
    dfx_rst_info_s rst_info = { 0 };

    sysctrl_reg_read(SYSCTRL_CSR_PCIE0_RST_RECORD_OFFSET_ADDR, &pcie0_rst_record.val);
    rst_info.pcie0_rst_cnt = pcie0_rst_record.bits.pcie_rst_cnt;

    sysctrl_reg_read(SYSCTRL_CSR_PCIE1_RST_RECORD_OFFSET_ADDR, &pcie1_rst_record.val);
    rst_info.pcie1_rst_cnt = pcie1_rst_record.bits.pcie_rst_cnt;

    sysctrl_reg_read(SYSCTRL_CSR_BMC_UNSE_RST_RECORD_OFFSET_ADDR, &unse_rst_record.val);
    rst_info.bmc_unsec_rst_cnt = unse_rst_record.bits.bmc_unse_rst_cnt;

    sysctrl_reg_read(SYSCTRL_CSR_BMC_RST_RECORD_OFFSET_ADDR, &bmc_rst_record.val);
    rst_info.bmc_rst_cnt = bmc_rst_record.bits.bmc_rst_cnt;

    sysctrl_reg_read(SYSCTRL_CSR_HS_RST_RECORD_OFFSET_ADDR, &hs0_rst_record.val);
    rst_info.host0_rst_cnt = hs0_rst_record.bits.hs_rst_cnt;

    sysctrl_reg_read(SYSCTRL_CSR_HS1_RST_RECORD_OFFSET_ADDR, &hs1_rst_record.val);
    rst_info.host1_rst_cnt = hs1_rst_record.bits.hs_rst_cnt;

    sysctrl_reg_read(SYSCTRL_CSR_INNER_CHIP_RST_RECORD_OFFSET_ADDR, &chip_rst_record.val);
    rst_info.chip_rst_cnt = chip_rst_record.bits.in_chip_rst_cnt;

    sysctrl_reg_read(SYSCTRL_CSR_SYS_RST_ST_OFFSET_ADDR, &sys_rst_st.val);
    rst_info.pcie0_rst_sts = sys_rst_st.bits.pcie0_rst_st;
    rst_info.pcie1_rst_sts = sys_rst_st.bits.pcie1_rst_st;
    rst_info.bmc_unsec_rst_sts = sys_rst_st.bits.bmc_unse_rst_st;
    rst_info.bmc_rst_sts = sys_rst_st.bits.bmc_rst_st;
    rst_info.host0_rst_sts = sys_rst_st.bits.hs0_rst_st;
    rst_info.host1_rst_sts = sys_rst_st.bits.hs1_rst_st;
    rst_info.chip_rst_sts = sys_rst_st.bits.chip_rst_st;

    if (copy_to_user((void __user *)(uintptr_t)arg, &rst_info, sizeof(dfx_rst_info_s))) {
        LOG(LOG_ERROR, "dfx copy_to_user failed!");
        return -EFAULT;
    }

    return 0;
}

static long dfx_get_pll_lock_sts(u32 cmd, unsigned long arg)
{
    dfx_pll_lock_sts_s pll_lock_sts = { 0 };

    sysctrl_reg_read(SYSCTRL_CSR_PLL_LOCK_STATUS_OFFSET_ADDR, &pll_lock_sts.val);

    if (copy_to_user((void __user *)(uintptr_t)arg, &pll_lock_sts, sizeof(dfx_pll_lock_sts_s))) {
        LOG(LOG_ERROR, "dfx copy_to_user failed!");
        return -EFAULT;
    }

    return 0;
}

dfx_user_func_s g_misc_func_table[] = {
    {DFX_CMD_GET_DIEID, dfx_get_die_id},
    {DFX_CMD_GET_RESET_INFO, dfx_get_rst_info},
    {DFX_CMD_GET_PLL_LOCK_STATUS, dfx_get_pll_lock_sts},
};

static void dfx_write_pll_lock_info(void)
{
    u_pll_lock_status pll_lock_status = { 0 };

    KBOX_MSG(KBOX_COUNTER, "\n%s\n", "/* pll lock info */");

    sysctrl_reg_read(SYSCTRL_CSR_PLL_LOCK_STATUS_OFFSET_ADDR, &pll_lock_status.val);

    KBOX_MSG(KBOX_COUNTER, "cpll lock sts:0x%x\n", pll_lock_status.bits.cpll_lock);
    KBOX_MSG(KBOX_COUNTER, "ppll0 lock sts:0x%x\n", pll_lock_status.bits.ppll0_lock);
    KBOX_MSG(KBOX_COUNTER, "ppll1 lock sts:0x%x\n", pll_lock_status.bits.ppll1_lock);
    KBOX_MSG(KBOX_COUNTER, "ppll2 lock sts:0x%x\n", pll_lock_status.bits.ppll2_lock);

    return;
}

static void dfx_write_die_id_info(void)
{
    u32 value;
    u32 i;
    u32 die_id_offset = SYSCTRL_CSR_EFUSE_DIEID0_REG;

    KBOX_MSG(KBOX_COUNTER, "\n%s\n", "/* die id info */");

    for (i = 0; i < DFX_DIEID_MAX_NUM; i++) {
        value = 0;
        sysctrl_reg_read(die_id_offset, &value);

        KBOX_MSG(KBOX_COUNTER, "0x%08x ", value);

        if (((i + 1) % MAX_NUMBER_CNT_PER_LINE) == 0) {
            KBOX_MSG(KBOX_COUNTER, "\n");
        }

        die_id_offset += OFFSET_BYTE_NUM;
    }

    if ((i % MAX_NUMBER_CNT_PER_LINE) != 0) {
        KBOX_MSG(KBOX_COUNTER, "\n");
    }

    return;
}

static void dfx_write_rst_info(void)
{
    u_pcie_rst_record pcie0_rst_record = { .val = 0 };
    u_pcie_rst_record pcie1_rst_record = { .val = 0 };
    u_bmc_unse_rst_record unse_rst_record = { .val = 0 };
    u_bmc_rst_record bmc_rst_record = { .val = 0 };
    u_hs_rst_record hs_rst_record = { .val = 0 };
    u_hs_rst_record hs1_rst_record = { .val = 0 };
    u_inner_chip_rst_record chip_rst_record = { .val = 0 };
    u_sys_rst_st sys_rst_st = { .val = 0 };

    KBOX_MSG(KBOX_COUNTER, "\n%s\n", "/* reset info */");

    sysctrl_reg_read(SYSCTRL_CSR_PCIE0_RST_RECORD_OFFSET_ADDR, &pcie0_rst_record.val);
    KBOX_MSG(KBOX_COUNTER, "pcie0_rst_record reg val:0x%08x, pcie0 reset count:%u\n",
             pcie0_rst_record.val, pcie0_rst_record.bits.pcie_rst_cnt);

    sysctrl_reg_read(SYSCTRL_CSR_PCIE1_RST_RECORD_OFFSET_ADDR, &pcie1_rst_record.val);
    KBOX_MSG(KBOX_COUNTER, "pcie1_rst_record reg val:0x%08x, pcie1 reset count:%u\n",
             pcie1_rst_record.val, pcie1_rst_record.bits.pcie_rst_cnt);

    sysctrl_reg_read(SYSCTRL_CSR_BMC_UNSE_RST_RECORD_OFFSET_ADDR, &unse_rst_record.val);
    KBOX_MSG(KBOX_COUNTER, "bmc_unse_rst_record reg val:0x%08x, bmc unse reset count:%u\n",
             unse_rst_record.val, unse_rst_record.bits.bmc_unse_rst_cnt);

    sysctrl_reg_read(SYSCTRL_CSR_BMC_RST_RECORD_OFFSET_ADDR, &bmc_rst_record.val);
    KBOX_MSG(KBOX_COUNTER, "bmc_rst_record reg val:0x%08x, bmc reset count:%u\n",
             bmc_rst_record.val, bmc_rst_record.bits.bmc_rst_cnt);

    sysctrl_reg_read(SYSCTRL_CSR_HS_RST_RECORD_OFFSET_ADDR, &hs_rst_record.val);
    KBOX_MSG(KBOX_COUNTER, "hs_rst_record reg val:0x%08x, host reset count:%u\n",
             hs_rst_record.val, hs_rst_record.bits.hs_rst_cnt);

    sysctrl_reg_read(SYSCTRL_CSR_HS1_RST_RECORD_OFFSET_ADDR, &hs1_rst_record.val);
    KBOX_MSG(KBOX_COUNTER, "hs1_rst_record reg val:0x%08x, host1 reset count:%u\n",
             hs1_rst_record.val, hs1_rst_record.bits.hs_rst_cnt);

    sysctrl_reg_read(SYSCTRL_CSR_INNER_CHIP_RST_RECORD_OFFSET_ADDR, &chip_rst_record.val);
    KBOX_MSG(KBOX_COUNTER, "chip_rst_record reg val:0x%08x, chip reset count:%u\n",
             chip_rst_record.val, chip_rst_record.bits.in_chip_rst_cnt);

    sysctrl_reg_read(SYSCTRL_CSR_SYS_RST_ST_OFFSET_ADDR, &sys_rst_st.val);
    KBOX_MSG(KBOX_COUNTER, "sys reset status reg val:0x%08x\n", sys_rst_st.val);
    KBOX_MSG(KBOX_COUNTER, "pcie0 rst status:%u, pcie1 rst status:%u\n",
             sys_rst_st.bits.pcie0_rst_st, sys_rst_st.bits.pcie1_rst_st);
    KBOX_MSG(KBOX_COUNTER, "bmc unse rst status:%u, bmc rst status:%u\n",
             sys_rst_st.bits.bmc_unse_rst_st, sys_rst_st.bits.bmc_rst_st);
    KBOX_MSG(KBOX_COUNTER, "host rst status:%u, host1 rst status:%u, chip rst status:%u\n",
             sys_rst_st.bits.hs0_rst_st, sys_rst_st.bits.hs1_rst_st, sys_rst_st.bits.chip_rst_st);

    return;
}

static void dfx_set_misc_sysctrl_lastword(void *arg)
{
    dfx_write_die_id_info();
    dfx_write_pll_lock_info();
    dfx_write_rst_info();
    (void)arg; /* for code check */

    return;
}

s32 dfx_misc_init(void)
{
    s32 ret;

    ret = dfx_lastword_register("misc_sysctrl", LASTWORD_MODULE_SYS, dfx_set_misc_sysctrl_lastword, NULL);
    if (ret) {
        LOG(LOG_ERROR, "dfx misc register misc_sysctrl lastwork failed.\n");
        return ret;
    }

    ret = dfx_core_register_user_func(g_misc_func_table, ARRAY_SIZE(g_misc_func_table));
    if (ret) {
        LOG(LOG_ERROR, "dfx misc register misc_sysctrl user func failed.\n");
        dfx_lastword_unregister(LASTWORD_MODULE_SYS);
    }

    return ret;
}

void dfx_misc_exit(void)
{
    dfx_lastword_unregister(LASTWORD_MODULE_SYS);
}