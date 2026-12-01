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
#include "sysctrl.h"
#include "sysinfo_ker.h"
#include "sysinfo_tsensor.h"

static struct semaphore g_tsensor_sem;

void sys_info_tsensor_res_init(void)
{
    init_mutex(&g_tsensor_sem);
}

void sys_info_enable_tsensor(void)
{
    tsensor_ctrl0_u tsensor_ctrl = {};

    sysctrl_reg_read(SYSCTRL_CSR_TSENSOR_CTRL0_REG, &(tsensor_ctrl.val));

    tsensor_ctrl.bits.ts_temp_en = 0x1;

    sysctrl_reg_write(SYSCTRL_CSR_TSENSOR_CTRL0_REG, tsensor_ctrl.val);

    return;
}

static void sys_info_get_chip_temp_v2_original_temp(u32 index, u32 *temp)
{
    tsensor_ctrl0_u tsensor_ctrl = {};
    tsensor_data_u data = {};

    /* 依次选择local sensor, A5X_SUBSYS的remote sensor, DDR_SUBSYS的remote sensor */
    sysctrl_reg_read(SYSCTRL_CSR_TSENSOR_CTRL0_REG, &(tsensor_ctrl.val));
    tsensor_ctrl.bits.ts_temp_remote_sel = index;
    sysctrl_reg_write(SYSCTRL_CSR_TSENSOR_CTRL0_REG, tsensor_ctrl.val);

    mdelay(1);

    /* 读取寄存器TSENSOR_OUT的值 */
    sysctrl_reg_read(SYSCTRL_CSR_TSENSOR_DATA_REG, &data.val);

    *temp = data.bits.ts_temp_data;

    return;
}

static s32 sys_info_get_chip_temp(tsensor_info_s *info)
{
    u32 dieid46 = 0;
    u32 dieid47 = 0;
    u32 dieid48 = 0;
    u32 dieid49 = 0;

    if (info == NULL) {
        LOG(LOG_ERROR, "tsensor_info is invalid");
        return -EINVAL;
    }

    sysctrl_reg_read(SYSCTRL_CSR_EFUSE_DIEID46_REG, &dieid46);
    sysctrl_reg_read(SYSCTRL_CSR_EFUSE_DIEID47_REG, &dieid47);
    sysctrl_reg_read(SYSCTRL_CSR_EFUSE_DIEID48_REG, &dieid48);
    sysctrl_reg_read(SYSCTRL_CSR_EFUSE_DIEID49_REG, &dieid49);

    info->info2.t_ref1 = (dieid47 >> 7) & 0x7ff; /* DIEID47[17:7] */
    info->info2.t_ref2 = ((dieid47 & 0x7f) << 4) | dieid46 >> 28; /* {DIEID47[6:0],DIEID46[31:28]} */

    info->info2.local.t1 = (dieid48 >> 16) & 0x3ff; /* DIEID48[25:16] */
    info->info2.local.t2 = (dieid47 >> 18) & 0x3ff; /* DIEID47[27:18] */

    info->info2.remote0.t1 = ((dieid49 & 0xf) << 6) | ((dieid48 >> 26) & 0x3f); /* DIEID49[3:0],DIEID48[31:26] */
    info->info2.remote0.t2 = ((dieid48 & 0x3f) << 4) | ((dieid47 >> 28) & 0xf); /* DIEID48[5:0],DIEID47[31:28] */

    info->info2.remote1.t1 = (dieid49 >> 4) & 0x3ff; /* DIEID49[13:4] */
    info->info2.remote1.t2 = (dieid48 >> 6) & 0x3ff; /* DIEID48[15:6] */

    down(&g_tsensor_sem);
    sys_info_get_chip_temp_v2_original_temp(0, &info->info2.local.value); /* index 0: local */
    sys_info_get_chip_temp_v2_original_temp(1, &info->info2.remote0.value); /* index 1: remote0 */
    sys_info_get_chip_temp_v2_original_temp(2, &info->info2.remote1.value); /* index 2: remote1 */
    up(&g_tsensor_sem);

    return 0;
}

s32 sys_info_cmd_get_temp(u32 cmd, unsigned long arg)
{
    s32 ret;
    tsensor_info_s tsensor_info = {};

    ret = sys_info_get_chip_temp(&tsensor_info);
    if (ret) {
        LOG(LOG_ERROR, "sysinfo get chip tempeature failed!");
        return ret;
    }

    if (copy_to_user((void *)(uintptr_t)arg, &tsensor_info, sizeof(tsensor_info_s))) {
        LOG(LOG_ERROR, "sysinfo get chip tempeature copy to user failed!");
        return -EFAULT;
    }

    return 0;
}

