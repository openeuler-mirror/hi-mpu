// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * dfx callback framework code.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */
#include <linux/errno.h>
#include <linux/fs.h>
#include <linux/init.h>
#include <linux/slab.h>
#include <linux/types.h>
#include <linux/uaccess.h>
#include "comm_knl_api.h"
#include "dfx_callback_framework.h"

static dfx_callback_mgn_s g_callback_mgn[DFX_TYPE_SIZE] = { 0 };

static inline dfx_callback_info_s *get_callback_info(u32 dfx_type, u32 module_idx)
{
    return &g_callback_mgn[dfx_type].callback_info[module_idx];
}

void dfx_callback_process(u32 dfx_type, u32 module_idx)
{
    dfx_callback_info_s *info = NULL;

    if (dfx_type >= DFX_TYPE_SIZE || module_idx >= DFX_MODULE_SIZE) {
        return;
    }

    info = get_callback_info(dfx_type, module_idx);
    if (!info->registered || !info->callback) {
        return;
    }

    KBOX_MSG(KBOX_DUMP, "*********** [%u] %s dfx dump start ***********\n", module_idx, info->module_name);
    info->callback(info->arg);
    KBOX_MSG(KBOX_DUMP, "*********** [%u] %s dfx dump end ***********\n", module_idx, info->module_name);
}

s32 dfx_callback_register(u32 dfx_type, const char *module_name, u32 module_idx, void (*dfx_func)(void *), void *arg)
{
    dfx_callback_info_s *info = NULL;
    s32 ret = 0;

    if (dfx_type >= DFX_TYPE_SIZE) {
        LOG(LOG_ERROR, "dfx_type %u is invalid", dfx_type);
        return -EINVAL;
    }

    if (!module_name || (strlen(module_name) >= DFX_MODULE_NAME_SIZE - 1) ||
        (module_idx >= DFX_MODULE_SIZE) || !dfx_func) {
        LOG(LOG_ERROR, "dfx dump register failed, module_idx:%u\n", module_idx);
        return -EINVAL;
    }

    info = get_callback_info(dfx_type, module_idx);
    if (info->registered) {
        LOG(LOG_ERROR, "dfx register failed, type:%u module:%u has been registered", dfx_type, module_idx);
        ret = -ENOMEM;
        goto exit;
    } else {
        if (strncpy_s(info->module_name, DFX_MODULE_NAME_SIZE, module_name, strlen(module_name))) {
            LOG(LOG_ERROR, "dfx register strncpy_s failed, name len:%u", strlen(module_name));
            ret = -EFAULT;
            goto exit;
        }
        info->callback = dfx_func;
        info->arg = arg;
        info->registered = 1;
    }

exit:
    return ret;
}

void dfx_callback_unregister(u32 dfx_type, u32 module_idx)
{
    dfx_callback_info_s *info = NULL;

    if (dfx_type >= DFX_TYPE_SIZE || module_idx >= DFX_MODULE_SIZE) {
        LOG(LOG_ERROR, "dfx_type %u or module_idx %u is invalid", dfx_type, module_idx);
        return;
    }

    info = get_callback_info(dfx_type, module_idx);

    info->registered = 0;
    memset_s(info->module_name, DFX_MODULE_NAME_SIZE, 0, DFX_MODULE_NAME_SIZE);
    info->callback = NULL;
}