// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDRC EXMBIST common function file
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#include <common.h>
#include "ddr2_exmbist_comm.h"

#define EXECUTE_LAST_INSTRUCTION 22
void mbt_exec_normal_march(mbt_march_s *m)
{
    /* indicate the last instruction */
    SET_BIT(m->march_step[m->march_step_num - 1].val, EXECUTE_LAST_INSTRUCTION);
    for (u32 i = 0; i < m->march_step_num; i++) {
        dram2_exmbist_exec_cmd(CMD_SET_FORMAT1(MBT_CMD_LOAD_INST, m->march_step[i].val), NULL, 0);
    }
}

void mbt_exec_march(mbt_march_s *m)
{
    /* march direction select */
    if (m->march_dir == MBT_MARCH_DIR_DOWN) {
        dram2_exmbist_exec_cmd(CMD_SET_FORMAT1(MBT_CMD_LOAD_CNT, 0x0), NULL, 0);
    } else {
        /* 0x7 for cfg base row/col/bank direction to up */
        dram2_exmbist_exec_cmd(CMD_SET_FORMAT1(MBT_CMD_LOAD_CNT, 0x7), NULL, 0);
    }

    /* precfg exec before march */
    if (m->march_pre_cfg) {
        m->march_pre_cfg();
    }

    /* march main proc exec */
    if ((m->march_step_num == 0) && (m->march_special_algo != NULL)) {
        /* no step num means using special algorithm */
        m->march_special_algo();
    } else {
        /* normal march has common handler */
        mbt_exec_normal_march(m);
    }
}

s32 mbt_exec_marchs(mbt_marchs_s *marchs)
{
    s32 ret = 0;
    for (u32 m = 0; m < marchs->march_num; m++) {
        mbt_exec_march(&marchs->march[m]);
        ret = dram2_exmbist_check_result(m);
        if (ret) {
            return ret;
        }
    }

    return ret;
}