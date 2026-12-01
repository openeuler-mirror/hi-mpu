// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDRC EXMBIST header file
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __DDR_1712_MBT_COMM_H__
#define __DDR_1712_MBT_COMM_H__

#include "ddr2.h"
#include "ddr2_exmbist.h"
/******************************************************************/
/*
    |MBT_MARCHS_S
    |    |march_init_cfg --> mbt算法初始化函数
    |    |march_num      --> mbt包含的march数量
    |    |march          --> mbt每个march的内容
    |    |    |march_pre_cfg      --> march预处理函数
    |    |    |march_dir          --> march执行方向
    |    |    |march_special_algo --> 特殊march使用，算法
    |    |    |march_step_num     --> 普通march使用，指令数量
    |    |    |march_step         --> 普通march使用，每个指令的内容
    |    |    |    |write_op        --> 写操作
    |    |    |    |    |rw_type      --> 读写类型
    |    |    |    |    |is_alt       --> alt地址
    |    |    |    |    |data_pattern --> 数据码型
    |    |    |    |    |addr_inv     --> 地址翻转
    |    |    |    |    |data_inv     --> 数据翻转
    |    |    |    |read_op         --> 读操作
    |    |    |    |    |rw_type      --> 读写类型
    |    |    |    |    |is_alt       --> alt地址
    |    |    |    |    |data_pattern --> 数据码型
    |    |    |    |    |addr_inv     --> 地址翻转
    |    |    |    |    |data_inv     --> 数据翻转
    |    |    |    |exec_ctrl       --> 流程控制操作
    |    |    |    |    |j_en         --> 跳转使能
    |    |    |    |    |j_jp         --> 跳转目标控制
    |    |    |    |    |rep_en       --> 重复使能
    |    |    |    |    |rsvd0        --> 保留字段
    |    |    |    |    |last         --> 最后一条指令标记
    |    |    |    |    |rsvd1        --> 保留字段
*/
typedef union {
    struct {
        /* write_op */
        u8 w_type         : 1;
        u8 w_is_alt       : 1;
        u8 w_data_pattern : 4;
        u8 w_addr_inv     : 1;
        u8 w_data_inv     : 1;
        /* read_op */
        u8 r_type         : 1;
        u8 r_is_alt       : 1;
        u8 r_data_pattern : 4;
        u8 r_addr_inv     : 1;
        u8 r_data_inv     : 1;
        /* exec_ctrl */
        u8 j_en           : 1;
        u8 j_jp           : 3;
        u8 rep_en         : 1;
        u8 rsvd0          : 1;
        u8 last           : 1;
        u8 rsv0           : 1;
        u8 rsv1;
    } bits;
    struct {
        u8 write_op;
        u8 read_op;
        u8 exec_ctrl;
        u8 rsv;
    } fields;
    unsigned int val;
} march_step_u;

#define MAX_MARCH_NUM 12
#define MAX_MARCH_STEP_NUM 8
typedef void (*p_dram_mbt_func)(void);
typedef struct {
    u32 march_dir;
    u32 march_step_num;
    march_step_u march_step[MAX_MARCH_STEP_NUM];
    p_dram_mbt_func march_pre_cfg;
    p_dram_mbt_func march_special_algo;
} mbt_march_s;

typedef struct {
    u32 march_num;
    mbt_march_s march[MAX_MARCH_NUM];
} mbt_marchs_s;
#define MBT_MARCH_DIR_DOWN         0x0
#define MBT_MARCH_DIR_UP           0x1

#define MBT_MARCH_STEPS(...) {__VA_ARGS__;}

#define NORMAL_MARCH(MARCH_PRE_CFG_FUNC, MARCH_DIR, MARCH_STEP_NUM, MARCH_STEPS) \
    ((mbt_march_s){.march_pre_cfg = (MARCH_PRE_CFG_FUNC), .march_dir = (MARCH_DIR), \
                   .march_step_num = (MARCH_STEP_NUM), .march_step = (MARCH_STEPS), .march_special_algo = (NULL)})
#define SPECIAL_MARCH(MARCH_PRE_CFG_FUNC, MARCH_DIR, SPECIAL_MARCH_FUNC) \
    ((mbt_march_s){.march_pre_cfg = (MARCH_PRE_CFG_FUNC), .march_dir = (MARCH_DIR), \
                   .march_step_num = 0, .march_special_algo = (SPECIAL_MARCH_FUNC)})

#define MBT_READ_WRITE_DISABLE     0x0   /* other bits are useless, when bit0 is 0 as disable */
#define MBT_READ_WRITE_ENABLE      0x1
#define MBT_ADDR_ALT               0x2
#define MBT_PRBS_PAT               (5U << 2)  /* bit[5:2] = 5 for prbs pattern */
#define MBT_ADDR_INV               0x40
#define MBT_DATA_INV               0x80
#define MBT_DFT_CTRL               0x0   /* not jump, not repeat, not last */
#define MBT_REP_EN                 0x10
#define MBT_JMP_EN                 0x1
#define MBT_LAST_INST              0x40
#define MBT_JMP_TO(STEP)           ((STEP) << 0x1) /* bit[3:1] 0 ~ 7 steps */

#define WA  (march_step_u){ \
    .fields = {.write_op = (MBT_READ_WRITE_ENABLE), .read_op = (MBT_READ_WRITE_DISABLE), .exec_ctrl = (MBT_DFT_CTRL)}}
#define RA  (march_step_u){ \
    .fields = {.write_op = (MBT_READ_WRITE_DISABLE), .read_op = (MBT_READ_WRITE_ENABLE), .exec_ctrl = (MBT_DFT_CTRL)}}
#define WAr (march_step_u){.fields = {.write_op = (MBT_READ_WRITE_ENABLE | MBT_DATA_INV), \
    .read_op = (MBT_READ_WRITE_DISABLE), .exec_ctrl = (MBT_DFT_CTRL)}}
#define RAr (march_step_u){.fields = {.read_op = (MBT_READ_WRITE_ENABLE | MBT_DATA_INV),  \
    .write_op = (MBT_READ_WRITE_DISABLE), .exec_ctrl = (MBT_DFT_CTRL)}}

#define RAAlt (march_step_u){.fields = {.read_op = (MBT_READ_WRITE_ENABLE | MBT_ADDR_ALT),  \
    .write_op = (MBT_READ_WRITE_DISABLE), .exec_ctrl = (MBT_DFT_CTRL)}}

#define RArAlt (march_step_u){.fields = {.read_op = (MBT_READ_WRITE_ENABLE | MBT_DATA_INV | MBT_ADDR_ALT),  \
    .write_op = (MBT_READ_WRITE_DISABLE), .exec_ctrl = (MBT_DFT_CTRL)}}

#define JMP_TO(STEP) (march_step_u){.fields = {.exec_ctrl = (MBT_JMP_EN | MBT_JMP_TO(STEP))}}

#define PrbsRd (march_step_u){.fields = {.read_op = (MBT_PRBS_PAT)}}

#define PrbsWr (march_step_u){.fields = {.write_op = (MBT_PRBS_PAT)}}

#define RepEn  (march_step_u){.fields = {.exec_ctrl = (MBT_REP_EN)}}

void mbt_exec_normal_march(mbt_march_s *m);
void mbt_exec_march(mbt_march_s *m);
s32 mbt_exec_marchs(mbt_marchs_s *marchs);

#endif