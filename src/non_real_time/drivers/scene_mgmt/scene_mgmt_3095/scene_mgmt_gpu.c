// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: host gpu
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include <linux/bitops.h>
#include "scene_mgmt_comm.h"
#include "disp_subsys_csr_addr_define.h"
#include "disp_subsys.h"
#include "scene_mgmt_usr_api.h"
#include "scene_mgmt_gpu.h"

#define DP_REG_ADDR 0x241e0000

static void scene_mgmt_dp_srst_process(struct host_gpu_priv *gpu_priv)
{
    disp_subsys_reg_write(DISP_SUBSYS_CSR_HDP_TRIG_POSITIVE, 0);
    mdelay(5); // delay 5ms
    writel(0, gpu_priv->dp_base + 0x700);
    disp_subsys_reg_set_bits(DISP_SUBSYS_CSR_SRST_REQ, 0x1818, 1);
}

static void scene_mgmt_dp_unsrst_process(struct host_gpu_priv *gpu_priv)
{
    disp_subsys_reg_set_bits(DISP_SUBSYS_CSR_SRST_DREQ, 0x1818, 1);
    writel(0x3bf, gpu_priv->dp_base + 0x700);
    writel(0x1, gpu_priv->dp_base + 0x94);
    writel(0x2, gpu_priv->dp_base + 0x600);
    writel(0x1c, gpu_priv->dp_base + 0x720);
    disp_subsys_reg_write(DISP_SUBSYS_CSR_HDP_TRIG_POSITIVE, 1);
}

static s32 scene_mgmt_gpu_soft_cfg(struct host_gpu_priv *gpu_priv, u32 *val, u32 *flag)
{
    u32 val1, val2;

    // 判断GPU是否正常
    disp_subsys_reg_read(DISP_SUBSYS_PLL2_SWITCH_ALLOW, &val1);

    udelay(100); // wait 100 us

    disp_subsys_reg_read(DISP_SUBSYS_PLL2_SWITCH_ALLOW, &val1);
    if (val1) {
        goto step;
    }

    /* gpu reset without init */
    sysctrl_reg_read(SYSCTRL_CSR_RESET_SOURCE_ST_OFFSET_ADDR, &val1);

    /* get gpu0 and gpu1 reset status with the val of 12 bit and 23 bit */
    if (BIT_TEST(val1, 12) && BIT_TEST(val1, 23)) {
        sysctrl_reg_read(SYSCTRL_CSR_HS_RST_RECORD_OFFSET_ADDR, &val1);
        sysctrl_reg_read(SYSCTRL_CSR_WARM_RET_LOCK2_OFFSET_ADDR, &val2);
        if (val1 && val2) {
            LOG(LOG_ERROR, "soft switch failed!"); // very rare
            return -EFAULT;
        }
    }

    *flag = 1;

step:
    if (gpu_priv->gpu_num) {
        scene_mgmt_dp_srst_process(gpu_priv);
    }

    // 开始切换
    disp_subsys_reg_write(DISP_SUBSYS_CSR_PLL2_SWITCH_BEGIN, 1);

    // 显示黑屏
    disp_subsys_reg_read_write(DISP_SUBSYS_CSR_GPU_SEL, BIT_1, 0);

    disp_subsys_reg_read(DISP_SUBSYS_CSR_GPU_SWITCH_DIRECTION, &val1);
    if (val1 == gpu_priv->gpu_num) {
        LOG(LOG_ERROR, "soft switch failed!");
        return 0;
    }

    // 切换方向
    disp_subsys_reg_write(DISP_SUBSYS_CSR_GPU_SWITCH_DIRECTION, gpu_priv->gpu_num ? 1 : 0);

    // bmc pll cfg
    disp_subsys_reg_set_bits(DISP_SUBSYS_CSR_BMC_PLL_CFG_0, BIT_30, 0);

    disp_subsys_reg_set_bits(DISP_SUBSYS_CSR_BMC_PLL_CFG_0, BIT_26_29, 1);
    disp_subsys_reg_set_bits(DISP_SUBSYS_CSR_BMC_PLL_CFG_0, BIT_24, 1);

    disp_subsys_reg_read(DISP_SUBSYS_CSR_GPU1_PLL_INFO_0, &val1);
    disp_subsys_reg_read(DISP_SUBSYS_CSR_BMC_PLL_CFG_0, &val2);
    disp_subsys_reg_write(DISP_SUBSYS_CSR_BMC_PLL_CFG_0, (val1 & BIT_0_23_25) | val2);

    disp_subsys_reg_read(DISP_SUBSYS_CSR_GPU1_PLL_INFO_1, &val1);
    disp_subsys_reg_write(DISP_SUBSYS_CSR_BMC_PLL_CFG_1, val1);

    udelay(5); // wait 5 us

    disp_subsys_reg_set_bits(DISP_SUBSYS_CSR_BMC_PLL_CFG_0, BIT_24, 0);

    udelay(100); // wait 100 us

    disp_subsys_reg_set_bits(DISP_SUBSYS_CSR_BMC_PLL_CFG_0, BIT_26_29, 0);
    disp_subsys_reg_set_bits(DISP_SUBSYS_CSR_BMC_PLL_CFG_0, BIT_30, 1);

    disp_subsys_reg_write(DISP_SUBSYS_CSR_PLL2_SWITCH_END, 1);

    disp_subsys_reg_read(DISP_SUBSYS_CSR_PLL2_SWITCH_STATUS, val);

    return 0;
}

static void host_gpu_soft_switch(struct host_gpu_priv *gpu_priv)
{
    unsigned long irqflags = 0;
    u32 flag = 0;
    u32 count;
    u32 val;

    spin_lock_irqsave(&gpu_priv->gpu_lock, irqflags);

    // 硬件状态机去使能
    disp_subsys_reg_write(DISP_SUBSYS_CSR_PLL2_CFG_FMS_EN, 0);

    for (count = 0; count < 0x3; count++) {
        if (scene_mgmt_gpu_soft_cfg(gpu_priv, &val, &flag)) {
            goto exit;
        }
        if (val || flag) {
            break;
        }
    }

    if (count >= 0x3) {
        LOG(LOG_ERROR, "gpu soft transfer failed!");
    }

    val = gpu_priv->gpu_num ?  0x3 : 0x2;

    disp_subsys_reg_write(DISP_SUBSYS_CSR_GPU_SEL, val);

    if (!gpu_priv->gpu_num) {
        scene_mgmt_dp_unsrst_process(gpu_priv);
    }

exit:
    spin_unlock_irqrestore(&gpu_priv->gpu_lock, irqflags);
}

static void host_gpu_hard_switch(struct host_gpu_priv *gpu_priv)
{
    unsigned long irqflags = 0;
    u32 val;

    spin_lock_irqsave(&gpu_priv->gpu_lock, irqflags);

    disp_subsys_reg_write(DISP_SUBSYS_CSR_GPU_SEL, 0);

    disp_subsys_reg_write(DISP_SUBSYS_CSR_PLL2_CFG_FMS_EN, 1);

    disp_subsys_reg_read(DISP_SUBSYS_CSR_GPU_SWITCH_DIRECTION, &val);
    if (val == gpu_priv->gpu_num) {
        return;
    }

    disp_subsys_reg_write(DISP_SUBSYS_CSR_GPU_SWITCH_DIRECTION, gpu_priv->gpu_num ? 1 : 0);

    if (gpu_priv->gpu_num) {
        scene_mgmt_dp_srst_process(gpu_priv);
    }

    disp_subsys_reg_write(DISP_SUBSYS_CSR_PLL2_SWITCH_BEGIN, 1);

    if (!gpu_priv->gpu_num) {
        scene_mgmt_dp_unsrst_process(gpu_priv);
    }

    spin_unlock_irqrestore(&gpu_priv->gpu_lock, irqflags);
}

s32 scene_mgmt_cmd_gpu(unsigned long arg, struct host_gpu_priv *gpu_priv)
{
    scene_mgmt_cmd_gpu_s  scene_mgmt_cmd_gpu = {0};

    if (copy_from_user(&scene_mgmt_cmd_gpu, (void __user *)(uintptr_t)arg, sizeof(scene_mgmt_cmd_gpu_s))) {
        LOG(LOG_ERROR, "copy from user failed!");
        return -EFAULT;
    }

    gpu_priv->gpu_num = scene_mgmt_cmd_gpu.gpu_num;

    scene_mgmt_cmd_gpu.mode ? host_gpu_soft_switch(gpu_priv) : host_gpu_hard_switch(gpu_priv);

    return 0;
}

static void vdac_init(void)
{
    disp_subsys_vdac_ctrl0 ctrl0 = {0};
    disp_subsys_vdac_ctrl1 ctrl1 = {0};
    disp_subsys_vdac_ctrl2 ctrl2 = {0};

    disp_subsys_reg_read(DISP_SUBSYS_CSR_VDAC_CTRL0, &ctrl0.val);
    disp_subsys_reg_read(DISP_SUBSYS_CSR_VDAC_CTRL1, &ctrl1.val);
    disp_subsys_reg_read(DISP_SUBSYS_CSR_VDAC_CTRL2, &ctrl2.val);

    ctrl2.bits.endac = 0;
    ctrl2.bits.ensc = 0;
    ctrl2.bits.enextref = 0;
    ctrl2.bits.envbg = 1;
    ctrl2.bits.pdchopper = 0;
    disp_subsys_reg_write(DISP_SUBSYS_CSR_VDAC_CTRL2, ctrl2.val);

    ctrl0.bits.dac0gc = 0xB;
    ctrl0.bits.dac1gc = 0xB;
    ctrl0.bits.dac2gc = 0xB;
    ctrl0.bits.dac3gc = 0x0;
    ctrl0.bits.cablectr0 = 0x0;
    ctrl0.bits.cablectr1 = 0x0;
    ctrl0.bits.cablectr2 = 0x0;

    disp_subsys_reg_write(DISP_SUBSYS_CSR_VDAC_CTRL0, ctrl0.val);

    ctrl1.bits.dac_reg_rev = 0x70;
    ctrl1.bits.dac_otp_reg = 0x5000;
    disp_subsys_reg_write(DISP_SUBSYS_CSR_VDAC_CTRL1, ctrl1.val);

    udelay(1000); // delay 1000us

    ctrl2.bits.endac = 0x7;
    ctrl2.bits.enctr = 0x7;
    disp_subsys_reg_write(DISP_SUBSYS_CSR_VDAC_CTRL2, ctrl2.val);
}

static void dp_init(struct host_gpu_priv *gpu_priv)
{
    writel(0x180C00, gpu_priv->dp_base + DP_HOST_LANE0_CTRL_OFFSET);
    writel(0x180C00, gpu_priv->dp_base + DP_HOST_LANE1_CTRL_OFFSET);
    writel(0x3, gpu_priv->dp_base + DP_HOST_LANE0_RATE_OFFSET);
    writel(0x3, gpu_priv->dp_base + DP_HOST_LANE1_RATE_OFFSET);

    udelay(300); // delay 300us

    if (readl(gpu_priv->dp_base + DP_HOST_LANE_STATUS_OFFSET) != 0x3) {
        LOG(LOG_ERROR, "dp host init failed!");
    }
}

s32 host_gpu_init(struct scene_mgmt_priv *priv)
{
    priv->gpu_priv.dp_base = ioremap(DP_REG_ADDR, 0x200000);
    disp_subsys_reg_write(DISP_SUBSYS_CSR_SRST_DREQ, 0xffff);
    vdac_init();
    dp_init(&priv->gpu_priv);

    if (scene_mgmt_is_single_host()) {
        return 0;
    }

    spin_lock_init(&priv->gpu_priv.gpu_lock);

    // cfg gpu 1 framebuffer addr
    disp_subsys_reg_write(DISP_SUBSYS_CSR_GPU1_CFG, 0x2201);

    return 0;
}

void host_gpu_exit(struct scene_mgmt_priv *priv)
{
    iounmap(priv->gpu_priv.dp_base);
}
