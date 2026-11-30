// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * dfx core Driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include "comm_knl_api.h"
#include "dfx_module_api.h"
#include "dfx_usr_api.h"
#include "dfx_misc_vce.h"

static long dfx_get_vce_envc_frm_err_type(u32 cmd, unsigned long arg)
{
    DFX_VCE_ENVC_FRM_ERR_TYPE vce_envc_frm_err_type_s = {0};
    void __iomem *map = NULL;

    map = ioremap(VCE_REG_BASE, VCE_REG_SIZE);
    if (!map) {
        LOG(LOG_ERROR, "vce map error!");
        return -EFAULT;
    }

    vce_envc_frm_err_type_s.value = readl(map + ENVC_FRM_ERR_TYPE_ADDR);
    iounmap(map);

    if (copy_to_user((void __user *)(uintptr_t)arg, &vce_envc_frm_err_type_s, sizeof(DFX_VCE_ENVC_FRM_ERR_TYPE))) {
        LOG(LOG_ERROR, "copy_to_user errs");
        return -EFAULT;
    }

    return 0;
}

static dfx_user_func_s g_vce_func_table[] = {
    {DFX_CMD_GET_VCE_ENVC_FRM_ERR_TYPE, dfx_get_vce_envc_frm_err_type},
};

s32 dfx_misc_vce_init(void)
{
    int ret;

    ret = dfx_core_register_user_func(g_vce_func_table, ARRAY_SIZE(g_vce_func_table));
    if (ret) {
        LOG(LOG_ERROR, "dfx misc register misc_sysctrl user func failed.\n");
    }

    return ret;
}
