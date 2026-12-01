// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * dfx dump code.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/errno.h>
#include <linux/init.h>
#include <linux/types.h>
#include <linux/uaccess.h>
#include "comm_knl_api.h"
#include "dfx_callback_framework.h"
#include "dfx_module_api.h"
#include "dfx_usr_api.h"
#include "dfx_dump_pcie.h"
#include "dfx_dump_axi.h"
#include "dfx_dump_ddr.h"
#include "dfx_dump_disp.h"
#include "dfx_dump_env.h"
#include "dfx_dump_adapter.h"

static dump_mgn_s g_dump_mgn = { 0 };
/* 使用该注册接口的回调函数需要支持并发场景,并且在模块生命周期结束时调用dfx_dump_unregister */
s32 dfx_dump_register(const char *module_name, u32 idx, void (*module_dump)(void *), void *arg)
{
    s32 ret;

    if (!g_dump_mgn.init_flag) {
        LOG(LOG_ERROR, "dfx dump register failed, init status err");
        return -ENODEV;
    }

    down(&g_dump_mgn.dump_sem);
    ret = dfx_callback_register(DFX_INFODUMP_TYPE, module_name, idx, module_dump, arg);
    up(&g_dump_mgn.dump_sem);

    if (ret) {
        LOG(LOG_ERROR, "[%u]dfx dump register failed, callback register ret:%d", idx, ret);
    }

    return ret;
}
EXPORT_SYMBOL(dfx_dump_register);

void dfx_dump_unregister(u32 idx)
{
    if (!g_dump_mgn.init_flag) {
        LOG(LOG_ERROR, "dfx dump unregister failed, init status err");
        return;
    }

    down(&g_dump_mgn.dump_sem);
    dfx_callback_unregister(DFX_INFODUMP_TYPE, idx);
    up(&g_dump_mgn.dump_sem);
}
EXPORT_SYMBOL(dfx_dump_unregister);

static long dfx_dump_func(u32 cmd, unsigned long arg)
{
    u32 i;

    KBOX_LOG(KBOX_DUMP, "*********** DFX DUMP START ***********");
    down(&g_dump_mgn.dump_sem);
    for (i = 0; i < MAX_DUMP_MODULE; i++) {
        dfx_callback_process(DFX_INFODUMP_TYPE, i);
    }
    up(&g_dump_mgn.dump_sem);
    KBOX_LOG(KBOX_DUMP, "*********** DFX DUMP END ***********");

    return 0; /* 接口框架要求返回类型为long */
}

s32 dfx_dump_init(void)
{
    dfx_user_func_s dump_func = { 0 };
    s32 ret;

    init_mutex(&g_dump_mgn.dump_sem);
    g_dump_mgn.init_flag = 1;

    dump_func.command = DFX_CMD_DUMP;
    dump_func.routine = dfx_dump_func;

    ret = dfx_core_register_user_func(&dump_func, 1);
    if (ret) {
        LOG(LOG_ERROR, "dfx dump register user func failed, ret:%d", ret);
        return ret;
    }

    ret = dfx_pcie_dump_init();
    if (ret) {
        LOG(LOG_ERROR, "dfx dump pcie init failed.");
        return ret;
    }

    ret = dfx_ddr_dump_init();
    if (ret) {
        LOG(LOG_ERROR, "dfx dump ddr init failed.");
        return ret;
    }

    ret = dfx_disp_dump_init();
    if (ret) {
        LOG(LOG_ERROR, "dfx dump disp init failed.");
        return ret;
    }

    ret = dfx_dump_env_init();
    if (ret) {
        LOG(LOG_ERROR, "dfx dump env init failed.");
        return ret;
    }

    return dfx_dump_axi_init();
}

void dfx_dump_exit(void)
{
    dfx_pcie_dump_exit();
    dfx_ddr_dump_exit();
    dfx_disp_dump_exit();
    dfx_dump_env_exit();
    dfx_dump_axi_exit();
}
