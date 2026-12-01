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
#include "dfx_callback_framework.h"
#include "dfx_module_api.h"
#include "dfx_usr_api.h"
#include "dfx_ddr.h"

static dfx_ddr_ecc_err_count_s g_ddr_ecc_err_cnt = { 0 };

static long dfx_get_ddr_ecc_state(u32 cmd, unsigned long arg)
{
    void *map = NULL;
    dfx_ddr_ecc_enable_u iecc_mode;
    const unsigned int map_size = DFX_MAP_SIZE;
    const unsigned int map_base = DDR_ECC_ADDR;

    map = ioremap(map_base, map_size);
    if (!map) {
        LOG(LOG_ERROR, "dfx map error!");
        return -EFAULT;
    }

    iecc_mode.val = ioread32(map + IECC_CFG_MODE);

    iounmap(map);

    if (copy_to_user((void __user *)(uintptr_t)arg, &iecc_mode,
        sizeof(iecc_mode))) {
        LOG(LOG_ERROR, "dfx copy_to_user failed!");
        return -EFAULT;
    } else {
        return 0;
    }
}

static long dfx_get_ddr_ecc_error_count(u32 cmd, unsigned long arg)
{
    void *map = NULL;
    iecc_dfx_ha_err_cnt0_u iecc_errcnt;
    const unsigned int map_size = DFX_MAP_SIZE;
    const unsigned int map_base = DDR_ECC_ADDR;

    map = ioremap(map_base, map_size);
    if (!map) {
        LOG(LOG_ERROR, "dfx map error!");
        return -EFAULT;
    }

    iecc_errcnt.val = ioread32(map + IECC_DFX_HA_ERR_CNT0);
    g_ddr_ecc_err_cnt.single_ecc_count = iecc_errcnt.bits.ha_serr_cnt;
    g_ddr_ecc_err_cnt.multi_ecc_count = iecc_errcnt.bits.ha_derr_cnt;

    iounmap(map);

    if (copy_to_user((void __user *)(uintptr_t)arg, &g_ddr_ecc_err_cnt,
        sizeof(g_ddr_ecc_err_cnt))) {
        LOG(LOG_ERROR, "dfx copy_to_user failed!");
        return -EFAULT;
    } else {
        return 0;
    }
}

static long dfx_get_ddr_ecc_err_status(u32 cmd, unsigned long arg)
{
    unsigned int ecc_state = 0;

    /* 判断是否有单bit错误 */
    if (g_ddr_ecc_err_cnt.single_ecc_count) {
        ecc_state |= ECC_ERR_SINGLE_BIT_ERROR;
    }

    /* 判断是否有多bit错误 */
    if (g_ddr_ecc_err_cnt.multi_ecc_count) {
        ecc_state |= ECC_ERR_MULTI_BIT_ERROR;
    }

    if (copy_to_user((void __user *)(uintptr_t)arg, &ecc_state, sizeof(ecc_state))) {
        LOG(LOG_ERROR, "dfx copy_to_user failed!");
        return -EFAULT;
    } else {
        return 0;
    }
}

dfx_user_func_s g_ddr_func_table[] = {
    {DFX_CMD_GET_DDR_ECC_ENABLED_CHECK, dfx_get_ddr_ecc_state},
    {DFX_CMD_GET_DDR_ECC_ERR_COUNT, dfx_get_ddr_ecc_error_count},
    {DFX_CMD_GET_DDR_ECC_ERR_STATUS, dfx_get_ddr_ecc_err_status},
};

s32 dfx_ddr_init(void)
{
    return dfx_core_register_user_func(g_ddr_func_table, ARRAY_SIZE(g_ddr_func_table));
}