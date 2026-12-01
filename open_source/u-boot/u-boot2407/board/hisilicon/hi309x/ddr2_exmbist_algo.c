// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDRC EXMBIST algorithm implementation file
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#include <common.h>
#include "ddr2_exmbist_algo.h"
#include "ddr2_exmbist_comm.h"

static void dram2_1us_delay(void)
{
    udelay(1);
}

s32 dram2_mbt_algo_rw(void)
{
    mbt_marchs_s marchs = {
        .march_num = 2,
        .march = {
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP, 1, MBT_MARCH_STEPS(WA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP, 1, MBT_MARCH_STEPS(RA)),
        }
    };
    return mbt_exec_marchs(&marchs);
}

s32 dram2_mbt_algo_march_ic(void)
{
    mbt_marchs_s marchs = {
        .march_num = 6,
        .march = {
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP,   1, MBT_MARCH_STEPS(WA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP,   2, MBT_MARCH_STEPS(RA, WAr)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP,   2, MBT_MARCH_STEPS(RAr, WA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_DOWN, 2, MBT_MARCH_STEPS(RA, WAr)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP,   2, MBT_MARCH_STEPS(RAr, WA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP,   1, MBT_MARCH_STEPS(RA)),
        }
    };
    return mbt_exec_marchs(&marchs);
}

s32 dram2_mbt_algo_mscan(void)
{
    mbt_marchs_s marchs = {
        .march_num = 4,
        .march = {
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP, 1, MBT_MARCH_STEPS(WA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP, 1, MBT_MARCH_STEPS(RA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP, 1, MBT_MARCH_STEPS(WAr)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP, 1, MBT_MARCH_STEPS(RAr)),
        }
    };
    return mbt_exec_marchs(&marchs);
}

s32 dram2_mbt_algo_march_c(void)
{
    mbt_marchs_s marchs = {
        .march_num = 6,
        .march = {
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP,   1, MBT_MARCH_STEPS(WA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP,   2, MBT_MARCH_STEPS(RA, WAr)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP,   2, MBT_MARCH_STEPS(RAr, WA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_DOWN, 2, MBT_MARCH_STEPS(RA, WAr)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_DOWN, 2, MBT_MARCH_STEPS(RAr, WA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_DOWN, 1, MBT_MARCH_STEPS(RA)),
        }
    };
    return mbt_exec_marchs(&marchs);
}

s32 dram2_mbt_algo_march_g(void)
{
    mbt_marchs_s marchs = {
        .march_num = 7,
        .march = {
            NORMAL_MARCH(NULL,          MBT_MARCH_DIR_UP,   1, MBT_MARCH_STEPS(WA)),
            NORMAL_MARCH(NULL,          MBT_MARCH_DIR_UP,   6, MBT_MARCH_STEPS(RA, WAr, RAr, WA, RA, WAr)),
            NORMAL_MARCH(NULL,          MBT_MARCH_DIR_UP,   3, MBT_MARCH_STEPS(RAr, WA, WAr)),
            NORMAL_MARCH(NULL,          MBT_MARCH_DIR_DOWN, 4, MBT_MARCH_STEPS(RAr, WA, WAr, WA)),
            NORMAL_MARCH(NULL,          MBT_MARCH_DIR_DOWN, 3, MBT_MARCH_STEPS(RA, WAr, WA)),
            NORMAL_MARCH(dram2_1us_delay, MBT_MARCH_DIR_DOWN, 3, MBT_MARCH_STEPS(RA, WAr, RAr)),
            NORMAL_MARCH(dram2_1us_delay, MBT_MARCH_DIR_DOWN, 3, MBT_MARCH_STEPS(RAr, WA, RA)),
        }
    };
    return mbt_exec_marchs(&marchs);
}

#define CFG_ALT_MODE_START 8
#define CFG_ALT_MODE_END   13
static void dram2_butterfly_cfg(void)
{
    /* read cmd value in ordet to keep the same configure */
    u32 cmd_out = 0x0;

    /* set LOAD_CNT Bits[13:11] and cfg_alt_addr_mode[10:8] as 0 */
    cmd_out &= ~BIT_RANGE(CFG_ALT_MODE_START, CFG_ALT_MODE_END);
    cmd_out |= 0x0;

    /* launch cmd */
    dram2_exmbist_exec_cmd(CMD_SET_FORMAT1(MBT_CMD_LOAD_CNT, cmd_out), NULL, 0);
}

s32 dram2_mbt_algo_butterfly(void)
{
    mbt_marchs_s marchs = {
        .march_num = 4,
        .march = {
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP, 1, MBT_MARCH_STEPS(WAr)),
            NORMAL_MARCH(dram2_butterfly_cfg, MBT_MARCH_DIR_UP, 4, MBT_MARCH_STEPS(WA, RArAlt,
                (march_step_u)(RA.val | JMP_TO(1).val), WAr)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP, 1, MBT_MARCH_STEPS(WA)),
            NORMAL_MARCH(dram2_butterfly_cfg, MBT_MARCH_DIR_UP, 4, MBT_MARCH_STEPS(WAr, RAAlt,
                (march_step_u)(RAr.val | JMP_TO(1).val), WA)),
        }
    };
    return mbt_exec_marchs(&marchs);
}

static void dram2_surround_cfg(void)
{
    u32 cmd_out = 0x0;

    /* set LOAD_CNT Bits[13:11] as 0 and set cfg_alt_addr_mode[10:8] as 1 for switching surround mode */
    cmd_out &= ~BIT_RANGE(CFG_ALT_MODE_START, CFG_ALT_MODE_END);
    cmd_out |= 0x1;

    /* launch cmd */
    dram2_exmbist_exec_cmd(CMD_SET_FORMAT1(MBT_CMD_LOAD_CNT, cmd_out), NULL, 0);
}

s32 dram2_mbt_algo_surround(void)
{
    mbt_marchs_s marchs = {
        .march_num = 4,
        .march = {
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP, 1, MBT_MARCH_STEPS(WAr)),
            NORMAL_MARCH(dram2_surround_cfg, MBT_MARCH_DIR_UP, 4, MBT_MARCH_STEPS(WA, RArAlt,
                (march_step_u)(RA.val | JMP_TO(1).val), WAr)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP, 1, MBT_MARCH_STEPS(WA)),
            NORMAL_MARCH(dram2_surround_cfg, MBT_MARCH_DIR_UP, 4, MBT_MARCH_STEPS(WAr, RAAlt,
                (march_step_u)(RAr.val | JMP_TO(1).val), WA)),
        }
    };
    return mbt_exec_marchs(&marchs);
}

s32 dram2_mbt_algo_march_raw(void)
{
    mbt_marchs_s marchs = {
        .march_num = 6,
        .march = {
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP,   1, MBT_MARCH_STEPS(WA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP,   6, MBT_MARCH_STEPS(RA, WA, RA, RA, WAr, RAr)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP,   6, MBT_MARCH_STEPS(RAr, WAr, RAr, RAr, WA, RA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_DOWN, 6, MBT_MARCH_STEPS(RA, WA, RA, RA, WAr, RAr)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_DOWN, 6, MBT_MARCH_STEPS(RAr, WAr, RAr, RAr, WA, RA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_DOWN, 1, MBT_MARCH_STEPS(RA)),
        }
    };
    return mbt_exec_marchs(&marchs);
}

s32 dram2_mbt_algo_march_sl(void)
{
    mbt_marchs_s marchs = {
        .march_num = 6,
        .march = {
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP, 1, MBT_MARCH_STEPS(WA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP, 6, MBT_MARCH_STEPS((march_step_u)(RA.val | RepEn.val),
                (march_step_u)(WAr.val | RepEn.val), (march_step_u)(RAr.val | RepEn.val),
                (march_step_u)(WA.val | RepEn.val), RA, WAr)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP, 6, MBT_MARCH_STEPS((march_step_u)(RAr.val | RepEn.val),
                (march_step_u)(WA.val | RepEn.val), (march_step_u)(RA.val | RepEn.val),
                (march_step_u)(WAr.val | RepEn.val), RAr, WA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_DOWN, 6, MBT_MARCH_STEPS((march_step_u)(RA.val | RepEn.val),
                (march_step_u)(WAr.val | RepEn.val), (march_step_u)(RAr.val | RepEn.val),
                (march_step_u)(WA.val | RepEn.val), RA, WAr)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_DOWN, 6, MBT_MARCH_STEPS((march_step_u)(RAr.val | RepEn.val),
                (march_step_u)(WA.val | RepEn.val), (march_step_u)(RA.val | RepEn.val),
                (march_step_u)(WAr.val | RepEn.val), RAr, WA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_DOWN, 1, MBT_MARCH_STEPS(RA)),
        }
    };

    /* repeat_cnt = 1, mean repeat twice for those instructions who enable the repeat_en */
    return mbt_exec_marchs(&marchs);
}

s32 dram2_mbt_algo_march_ss(void)
{
    mbt_marchs_s marchs = {
        .march_num = 6,
        .march = {
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP,   1, MBT_MARCH_STEPS(WA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP,   5, MBT_MARCH_STEPS(RA, RA, WA, RA, WAr)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP,   5, MBT_MARCH_STEPS(RAr, RAr, WAr, RAr, WA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_DOWN, 5, MBT_MARCH_STEPS(RA, RA, WA, RA, WAr)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_DOWN, 5, MBT_MARCH_STEPS(RAr, RAr, WAr, RAr, WA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_DOWN, 1, MBT_MARCH_STEPS(RA)),
        }
    };
    return mbt_exec_marchs(&marchs);
}

s32 dram2_mbt_algo_march_la(void)
{
    mbt_marchs_s marchs = {
        .march_num = 6,
        .march = {
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP,   1, MBT_MARCH_STEPS(WA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP,   5, MBT_MARCH_STEPS(RA, WAr, WA, WAr, RAr)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP,   5, MBT_MARCH_STEPS(RAr, WA, WAr, WA, RA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_DOWN, 5, MBT_MARCH_STEPS(RA, WAr, WA, WAr, RAr)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_DOWN, 5, MBT_MARCH_STEPS(RAr, WA, WAr, WA, RA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_DOWN, 1, MBT_MARCH_STEPS(RA)),
        }
    };
    return mbt_exec_marchs(&marchs);
}

s32 dram2_mbt_algo_march_u(void)
{
    mbt_marchs_s marchs = {
        .march_num = 6,
        .march = {
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP,   1, MBT_MARCH_STEPS(WA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP,   4, MBT_MARCH_STEPS(RA, WAr, RAr, WA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP,   2, MBT_MARCH_STEPS(RA, WAr)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_DOWN, 4, MBT_MARCH_STEPS(RAr, WA, RA, WAr)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_DOWN, 2, MBT_MARCH_STEPS(RAr, WA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_DOWN, 1, MBT_MARCH_STEPS(RA)),
        }
    };
    return mbt_exec_marchs(&marchs);
}

s32 dram2_mbt_algo_march_lr(void)
{
    mbt_marchs_s marchs = {
        .march_num = 6,
        .march = {
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_DOWN,   1, MBT_MARCH_STEPS(WA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_DOWN,   2, MBT_MARCH_STEPS(RA, WAr)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP,     4, MBT_MARCH_STEPS(RAr, WA, RA, WAr)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP,     2, MBT_MARCH_STEPS(RAr, WA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP,     4, MBT_MARCH_STEPS(RA, WAr, RAr, WA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_DOWN,   1, MBT_MARCH_STEPS(RA)),
        }
    };
    return mbt_exec_marchs(&marchs);
}

s32 dram2_mbt_algo_march_sr(void)
{
    mbt_marchs_s marchs = {
        .march_num = 6,
        .march = {
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_DOWN, 1, MBT_MARCH_STEPS(WA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP,   4, MBT_MARCH_STEPS(RA, WAr, RAr, WA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP,   2, MBT_MARCH_STEPS(RA, RA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP,   1, MBT_MARCH_STEPS(WAr)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_DOWN, 4, MBT_MARCH_STEPS(RAr, WA, RA, WAr)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_DOWN, 2, MBT_MARCH_STEPS(RAr, RAr)),
        }
    };
    return mbt_exec_marchs(&marchs);
}

s32 dram2_mbt_algo_checkboard(void)
{
    mbt_marchs_s marchs = {
        .march_num = 4,
        .march = {
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP, 1, MBT_MARCH_STEPS(WA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP, 1, MBT_MARCH_STEPS(RA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_DOWN, 1, MBT_MARCH_STEPS(WAr)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_DOWN, 1, MBT_MARCH_STEPS(RAr)),
        }
    };
    return mbt_exec_marchs(&marchs);
}

static void mbt_addr_prbs_m0(void)
{
    march_step_u step0 = {.fields = {.write_op = (MBT_READ_WRITE_ENABLE | MBT_ADDR_ALT),
        .exec_ctrl = (MBT_DFT_CTRL)}};
    march_step_u step1 = {.fields = {.read_op = (MBT_READ_WRITE_ENABLE | MBT_ADDR_ALT),
        .exec_ctrl = (MBT_DFT_CTRL | MBT_LAST_INST | MBT_JMP_EN)}};
    dram2_exmbist_exec_cmd(CMD_SET_FORMAT1(MBT_CMD_LOAD_INST, step0.val), NULL, 0);
    dram2_exmbist_exec_cmd(CMD_SET_FORMAT1(MBT_CMD_LOAD_INST, step1.val), NULL, 0);
}

static void mbt_addr_prbs_m1(void)
{
    march_step_u step0 = {.fields = {.write_op = (MBT_READ_WRITE_ENABLE | MBT_ADDR_ALT | MBT_DATA_INV),
        .exec_ctrl = (MBT_DFT_CTRL)}};
    march_step_u step1 = {.fields = {.read_op = (MBT_READ_WRITE_ENABLE | MBT_ADDR_ALT | MBT_DATA_INV),
        .exec_ctrl = (MBT_DFT_CTRL | MBT_LAST_INST | MBT_JMP_EN)}};
    dram2_exmbist_exec_cmd(CMD_SET_FORMAT1(MBT_CMD_LOAD_INST, step0.val), NULL, 0);
    dram2_exmbist_exec_cmd(CMD_SET_FORMAT1(MBT_CMD_LOAD_INST, step1.val), NULL, 0);
}

static void mbt_addr_prbs_m2(void)
{
    march_step_u step0 = {.fields = {.write_op = (MBT_READ_WRITE_ENABLE | MBT_ADDR_ALT),
        .exec_ctrl = (MBT_DFT_CTRL | MBT_LAST_INST | MBT_JMP_EN)}};
    dram2_exmbist_exec_cmd(CMD_SET_FORMAT1(MBT_CMD_LOAD_INST, step0.val), NULL, 0);
}

static void mbt_addr_prbs_m3(void)
{
    march_step_u step0 = {.fields = {.read_op = (MBT_READ_WRITE_ENABLE | MBT_ADDR_ALT),
        .exec_ctrl = (MBT_DFT_CTRL | MBT_LAST_INST | MBT_JMP_EN)}};
    dram2_exmbist_exec_cmd(CMD_SET_FORMAT1(MBT_CMD_LOAD_INST, step0.val), NULL, 0);
}

static void mbt_addr_prbs_m4(void)
{
    march_step_u step0 = {.fields = {.write_op = (MBT_READ_WRITE_ENABLE | MBT_ADDR_ALT | MBT_DATA_INV),
        .exec_ctrl = (MBT_DFT_CTRL | MBT_LAST_INST | MBT_JMP_EN)}};
    dram2_exmbist_exec_cmd(CMD_SET_FORMAT1(MBT_CMD_LOAD_INST, step0.val), NULL, 0);
}

static void mbt_addr_prbs_m5(void)
{
    march_step_u step0 = {.fields = {.read_op = (MBT_READ_WRITE_ENABLE | MBT_ADDR_ALT | MBT_DATA_INV),
        .exec_ctrl = (MBT_DFT_CTRL | MBT_LAST_INST | MBT_JMP_EN)}};
    dram2_exmbist_exec_cmd(CMD_SET_FORMAT1(MBT_CMD_LOAD_INST, step0.val), NULL, 0);
}

#define CFG_ADDR_PRBS_SEL                   BIT_(0x1) /* 0x2 means prbs15 */
#define CFG_ADDR_PRBS_SKEW                  BIT_(0x4)
static void ddr_mbt_addr_prbs_cfg0(void)
{
    dram2_exmbist_exec_cmd(CMD_SET_FORMAT1(MBT_CMD_SEL_PRBS, CFG_ADDR_PRBS_SEL), NULL, 0);
}

static void ddr_mbt_addr_prbs_cfg1(void)
{
    dram2_exmbist_exec_cmd(CMD_SET_FORMAT1(MBT_CMD_SEL_PRBS, CFG_ADDR_PRBS_SEL | CFG_ADDR_PRBS_SKEW), NULL, 0);
}

s32 dram2_mbt_algo_addr_prbs(void)
{
    mbt_marchs_s marchs = {
        .march_num = 12,
        .march = {
            SPECIAL_MARCH(ddr_mbt_addr_prbs_cfg0, MBT_MARCH_DIR_UP, mbt_addr_prbs_m0),
            SPECIAL_MARCH(NULL, MBT_MARCH_DIR_UP, mbt_addr_prbs_m1),
            SPECIAL_MARCH(NULL, MBT_MARCH_DIR_UP, mbt_addr_prbs_m2),
            SPECIAL_MARCH(NULL, MBT_MARCH_DIR_UP, mbt_addr_prbs_m3),
            SPECIAL_MARCH(NULL, MBT_MARCH_DIR_UP, mbt_addr_prbs_m4),
            SPECIAL_MARCH(NULL, MBT_MARCH_DIR_UP, mbt_addr_prbs_m5),
            SPECIAL_MARCH(ddr_mbt_addr_prbs_cfg1, MBT_MARCH_DIR_UP, mbt_addr_prbs_m0),
            SPECIAL_MARCH(NULL, MBT_MARCH_DIR_UP, mbt_addr_prbs_m1),
            SPECIAL_MARCH(NULL, MBT_MARCH_DIR_UP, mbt_addr_prbs_m2),
            SPECIAL_MARCH(NULL, MBT_MARCH_DIR_UP, mbt_addr_prbs_m3),
            SPECIAL_MARCH(NULL, MBT_MARCH_DIR_UP, mbt_addr_prbs_m4),
            SPECIAL_MARCH(NULL, MBT_MARCH_DIR_UP, mbt_addr_prbs_m5),
        }
    };
    return mbt_exec_marchs(&marchs);
}

static void dram2_mbt_data_prbs_cfg(void)
{
    u32 cmd_data = 0x0;
    /* set cfg_data_prbs_sel as PRBS 15(bit 2~bit 3) */
    /* data prbs only runs in align mode, set cfg_addr_prbs_skew(bit 4) as 0 */
    cmd_data &= ~BIT_RANGE(2, 4); /* clear bit 2~4 */
    dram2_exmbist_exec_cmd(CMD_SET_FORMAT1(MBT_CMD_SEL_PRBS, cmd_data), NULL, 0);
}

s32 dram2_mbt_algo_data_prbs(void)
{
    mbt_marchs_s marchs = {
        .march_num = 2,
        .march = {
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP, 2, MBT_MARCH_STEPS(WA, RA)),
            NORMAL_MARCH(dram2_mbt_data_prbs_cfg, MBT_MARCH_DIR_UP, 4, MBT_MARCH_STEPS(
                (march_step_u)(WA.val  | PrbsWr.val), (march_step_u)(RA.val  | PrbsRd.val),
                (march_step_u)(WAr.val | PrbsWr.val), (march_step_u)(RAr.val | PrbsRd.val))),
        }
    };
    return mbt_exec_marchs(&marchs);
}

/* rsvd interface, cannot delete! */
s32 dram2_mbt_algo_3step(void)
{
    return 0;
}

/* rsvd interface, cannot delete! */
s32 dram2_mbt_algo_prbs(void)
{
    return 0;
}

s32 dram2_mbt_self_chk(void)
{
    mbt_marchs_s marchs = {
        .march_num = 2,
        .march = {
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP, 1, MBT_MARCH_STEPS(WA)),
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP, 2, MBT_MARCH_STEPS(RA, RAr)),
        }
    };
    return mbt_exec_marchs(&marchs);
}

s32 dram2_mbist_memclr(void)
{
    mbt_marchs_s marchs = {
        .march_num = 1,
        .march = {
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP, 1, MBT_MARCH_STEPS(WA)),
        }
    };
    return mbt_exec_marchs(&marchs);
}

s32 dram2_mbist_rd(void)
{
    mbt_marchs_s marchs = {
        .march_num = 1,
        .march = {
            NORMAL_MARCH(NULL, MBT_MARCH_DIR_UP, 1, MBT_MARCH_STEPS(RA)),
        }
    };
    return mbt_exec_marchs(&marchs);
}
