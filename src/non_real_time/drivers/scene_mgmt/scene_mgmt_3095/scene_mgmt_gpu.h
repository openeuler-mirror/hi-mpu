// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: host gpu interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef __HOST_GPU__
#define __HOST_GPU__

#define IOMG_073_OFFSET 0x124

#define DP_HOST_LANE0_CTRL_OFFSET 0x10018
#define DP_HOST_LANE1_CTRL_OFFSET 0x1001c
#define DP_HOST_LANE0_RATE_OFFSET 0x10004
#define DP_HOST_LANE1_RATE_OFFSET 0x1000c
#define DP_HOST_LANE_STATUS_OFFSET 0x10010

#define BIT_1 (1UL << (1))
#define BIT_24 (1UL << (24))
#define BIT_25 (1UL << (25))
#define BIT_30 (1UL << (30))
#define BIT_26_29 0x3C000000
#define BIT_0_23_25 0x2FFFFFF
#define BIT_0_31 0xFFFFFFFF
#define GPU0_PF_OFFSET 25
#define GPU1_PF_OFFSET 20
#define BIT_TEST(val, nr) (((val) >> (nr)) & (0x1))

typedef union {
    struct {
        u32 dac3gc : 6;
        u32 dac2gc : 6;
        u32 dac1gc : 6;
        u32 dac0gc : 6;
        u32 cablectr2 : 2;
        u32 cablectr1 : 2;
        u32 cablectr0 : 2;
        u32 reserved : 2;
    } bits;
    u32 val;
} disp_subsys_vdac_ctrl0;

typedef union {
    struct {
        u32 dac_reg_rev : 16;
        u32 dac_otp_reg : 16;
    } bits;
    u32 val;
} disp_subsys_vdac_ctrl1;

typedef union {
    struct {
        u32 cableout : 3;
        u32 pdchopper : 1;
        u32 enextref : 1;
        u32 envbg : 1;
        u32 ensc : 3;
        u32 endac : 3;
        u32 enctr : 4;
        u32 reserved : 16;
    } bits;
    u32 val;
} disp_subsys_vdac_ctrl2;

s32 host_gpu_init(struct scene_mgmt_priv *priv);
void host_gpu_exit(struct scene_mgmt_priv *priv);
s32 scene_mgmt_cmd_gpu(unsigned long arg, struct host_gpu_priv *scene_mgmt_priv);

#endif