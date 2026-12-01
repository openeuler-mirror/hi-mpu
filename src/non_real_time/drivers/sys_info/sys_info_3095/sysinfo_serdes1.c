// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * external system interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include "sysctrl_csr_addr_define.h"
#include "sysctrl_csr_c_union_define.h"
#include "sys_info_usr_api.h"
#include "comm_knl_api.h"
#include "host_subsys.h"
#include "hp_subsys.h"
#include "sysctrl.h"
#include "sysinfo_ker.h"
#include "sysinfo_serdes1.h"

static void sys_info_set_pcie_misc_pf(u32 flag)
{
    unsigned long flags;
    u32 tem_reg = 0;

    /* Can't be interrupted! */
    local_irq_save(flags);
    sysctrl_reg_read(SYSCTRL_CSR_A55_ASSERT_INFO0_OFFSET_ADDR, &tem_reg);
    if (flag == PCIE_MISC_PF_OFF) {
        tem_reg = tem_reg | PCIE_MISC_PF_OFF_MASK;
    } else {
        tem_reg = tem_reg & (~PCIE_MISC_PF_OFF_MASK);
    }
    sysctrl_reg_write(SYSCTRL_CSR_A55_ASSERT_INFO0_OFFSET_ADDR, tem_reg);
    local_irq_restore(flags);

    return;
}

s32 sys_info_cmd_set_misc_pf_off(u32 cmd, unsigned long arg)
{
    pcie_misc_pf_s pcie_set_info;

    if (copy_from_user(&pcie_set_info, (void __user *)(uintptr_t)arg, sizeof(pcie_set_info))) {
        LOG(LOG_ERROR, "sysinfo set misc pcie pf disable copy from user failed!");
        return -EFAULT;
    }

    if ((pcie_set_info.flag != PCIE_MISC_PF_OFF) && (pcie_set_info.flag != PCIE_MISC_PF_ON)) {
        LOG(LOG_ERROR, "sysinfo set misc pcie pf disable invalid param, peci_set_info.flag:0x%x", pcie_set_info.flag);
        return -EINVAL;
    }

    sys_info_set_pcie_misc_pf(pcie_set_info.flag);

    return 0;
}
