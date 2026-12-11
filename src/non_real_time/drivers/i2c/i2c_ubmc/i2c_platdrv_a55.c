// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Platform driver based on Linux.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <asm/memory.h>
#include <linux/module.h>
#include <linux/io.h>
#include <linux/slab.h>
#include <linux/fs.h>
#include <linux/semaphore.h>
#include <linux/delay.h>
#include <linux/of_irq.h>
#include <linux/of_address.h>
#include <linux/jiffies.h>
#include <linux/random.h>
#include "comm_knl_api.h"
#include "lp_subsys_csr_addr_define.h"
#include "lp_subsys_c_union_define.h"
#include "lp_subsys.h"
#include "i2c.h"
#include "i2c_api.h"

struct i2c_platdrv_platform {
    struct i2c_devinfo di;
    struct platform_device *pdev;
    irqreturn_t (*irq_routine)(int, void *);
};

static DEFINE_SEMAPHORE(i2c_platdrv_sem, 1);

unsigned int i2c_platdrv_random(void)
{
    unsigned int val;

    get_random_bytes(&val, sizeof(val));
    return val;
}

void *i2c_platdrv_mem_calloc(unsigned int mtype, int len)
{
    void *ptr = NULL;

    if (len <= 0) {
        return NULL;
    }

    ptr = kzalloc(len, GFP_KERNEL);
    return ptr;
}

void i2c_platdrv_mem_free(unsigned int mtype, const void *ptr)
{
    if (ptr) {
        kfree(ptr);
    }
}

unsigned long i2c_platdrv_clk_hz(void)
{
    return SYS_APB_CLOCK_FREQ;
}

void i2c_platdrv_udelay(unsigned int delay)
{
    unsigned long msecs;
    long timeout;

    if (delay < 1000) { /* 1000us */
        udelay(delay);
        return;
    }

    msecs = (unsigned long)(delay / 1000); /* us转换为ms, 转换单位1000 */
    timeout = (long)msecs_to_jiffies(msecs);
    timeout = timeout ? : 1;

    while (timeout > 0) {
        timeout = schedule_timeout(timeout);
    }
}

static void i2c_platdrv_hangup_handle(struct i2c_adapter *adap, u32 count)
{
    u_lpsc_i2c_ctrl0 lpsc_ctrl0;
    u32 oe_mask, drv_id, i, reg_sel_num, mask_offset;

    drv_id = adap->drv_id;
    oe_mask = 0x12;

    /* 不同通道对应的寄存器序列号, 每个寄存器有2个i2c通道, 寄存器之间的偏移为0x4 */
    reg_sel_num = LP_SUBSYS_CSR_LPSC_I2C_CTRL0_OFFSET_ADDR + 0x4 * (drv_id / 2);
    /* 奇数通道与偶数通道mask左移的偏移为6和0. %2标识是奇数通道还是偶数通道 */
    mask_offset = ((drv_id % 2) * 6);

    lpsc_ctrl0.val = 0;
    lpsc_ctrl0.bits.i2c0_clk_mux_sel = 1;
    lpsc_ctrl0.bits.i2c0_dat_mux_sel = 1;
    lpsc_ctrl0.val = (lpsc_ctrl0.val << mask_offset);

    /* 挂死时，选择系统控制器信号来驱动SCL，高有效 */
    lp_subsys_reg_read_write(reg_sel_num, lpsc_ctrl0.val, lpsc_ctrl0.val);

    lpsc_ctrl0.val = 0;
    lpsc_ctrl0.bits.i2c0_clk_oe_cfg = 1;
    lpsc_ctrl0.bits.i2c0_dat_oe_cfg = 0;
    oe_mask = (oe_mask << mask_offset);
    lpsc_ctrl0.val = (lpsc_ctrl0.val << mask_offset);

    lp_subsys_reg_read_write(reg_sel_num, oe_mask, lpsc_ctrl0.val);

    lpsc_ctrl0.val = 0;
    lpsc_ctrl0.bits.i2c0_scl_cfg = 1;
    lpsc_ctrl0.val = (lpsc_ctrl0.val << mask_offset);

    /* 输出count个的scl时序 */
    /* count个高电平加count个低电平,总共2倍count个电平;加1用于控制最终为高电平 */
    for (i = 0; i < (count * 2 + 1); i++) {
        lp_subsys_reg_set_bits(reg_sel_num, lpsc_ctrl0.val, (i + 1) % 2); /* %2表示输出高电平或低电平, 1高,0低 */
        udelay(5);                                                        /* 延时5us */
    }

    /* 驱动时钟线和数据线模拟一个stop信号 */
    udelay(500); /* 延时500us */
    /* scl 0 */
    lp_subsys_reg_set_bits(reg_sel_num, lpsc_ctrl0.val, 0);
    /* sda 1 , 左移5位配置sda_cfg */
    lp_subsys_reg_set_bits(reg_sel_num, (1ul << (5 + mask_offset)), 1);
    /* 驱动数据线输出低电平, 左移5位配置sda_cfg */
    lp_subsys_reg_set_bits(reg_sel_num, (1ul << (5 + mask_offset)), 0);
    udelay(500); /* 延时500us */
    /* 驱动时钟线输出高电平 */
    lp_subsys_reg_set_bits(reg_sel_num, lpsc_ctrl0.val, 1);
    udelay(500); /* 延时500us */
    /* 驱动数据线输出高电平, 左移5位配置sda_cfg */
    lp_subsys_reg_set_bits(reg_sel_num, (1ul << (5 + mask_offset)), 1);

    /* 置系统控制器来输出scl使能为0 */
    /* 置系统控制器来输出sda使能为0 */
    lpsc_ctrl0.val = 0;
    lpsc_ctrl0.bits.i2c0_clk_mux_sel = 1;
    lpsc_ctrl0.bits.i2c0_dat_mux_sel = 1;
    lpsc_ctrl0.val = (lpsc_ctrl0.val << mask_offset);
    lp_subsys_reg_read_write(reg_sel_num, lpsc_ctrl0.val, 0);
}

static int i2c_platdrv_clk_enable(struct i2c_adapter *adap)
{
    u32 clk_mask = (0x1UL << (adap->drv_id + 10)); /* bit10~bit25表示i2c0~15的工作时钟使能位 */
    u32 cnt = 0;
    u32 max_cnt = 100;
    u32 status = 0;

    while (cnt++ < max_cnt) {
        lp_subsys_reg_read(LP_SUBSYS_CSR_LPSC_CLKSTA_CTRL0_OFFSET_ADDR, &status);
        if (status & clk_mask) {
            break;
        }
        lp_subsys_reg_write(LP_SUBSYS_CSR_LPSC_CLKEN_CTRL0_OFFSET_ADDR, clk_mask);
        udelay(100); /* 100us */
    }

    return (cnt >= max_cnt) ? -ETIME : 0;
}

static int i2c_platdrv_clk_disable(struct i2c_adapter *adap)
{
    u32 clk_mask = (0x1UL << (adap->drv_id + 10)); /* bit10~bit25表示i2c0~15的工作时钟关断位 */
    u32 cnt = 0;
    u32 max_cnt = 100;
    u32 status = 0;

    if (adap->algo && adap->algo->idle) {
        if (!adap->algo->idle(adap)) {
            return -EBUSY;
        }
    }

    while (cnt++ < max_cnt) {
        lp_subsys_reg_read(LP_SUBSYS_CSR_LPSC_CLKSTA_CTRL0_OFFSET_ADDR, &status);
        if (!(status & clk_mask)) {
            break;
        }
        lp_subsys_reg_write(LP_SUBSYS_CSR_LPSC_CLKDIS_CTRL0_OFFSET_ADDR, clk_mask);
        udelay(100); /* 100us */
    }

    return (cnt >= max_cnt) ? -ETIME : 0;
}

static int i2c_platdrv_isr_register(struct i2c_adapter *adap, irqreturn_t (*irq_routine)(int, void *))
{
    struct i2c_platdrv_platform *plat = NULL;
    int ret;

    plat = (struct i2c_platdrv_platform *)adap->platform_private;

    if (!plat || plat->irq_routine) {
        return -I2C_EIRQ;
    }

    if (adap->di.irqn <= 0 || !irq_routine) {
        return -I2C_EIRQ;
    }

    ret = request_irq(adap->di.irqn, irq_routine, 0, adap->name, adap);
    if (ret) {
        return ret;
    }

    plat->irq_routine = irq_routine;

    return 0;
}

static void i2c_platdrv_isr_unregister(struct i2c_adapter *adap)
{
    struct i2c_platdrv_platform *plat;

    plat = (struct i2c_platdrv_platform *)adap->platform_private;

    if (!plat || !plat->irq_routine || adap->di.irqn <= 0) {
        return;
    }

    plat->irq_routine = NULL;
    free_irq(adap->di.irqn, adap);
}

static int i2c_platdrv_acquire_devinfo(struct i2c_adapter *adap, struct i2c_devinfo *di)
{
    struct i2c_platdrv_platform *platform = NULL;
    const struct i2c_devinfo *devinfo = NULL;

    platform = adap->platform_private;
    if (!platform) {
        return -I2C_EDEFAULT;
    }

    devinfo = &platform->di;

    if (devinfo->irqn <= 0 || !devinfo->regbase) {
        return -I2C_EDIINVAL;
    }

    *di = *devinfo;

    return 0;
}

static int i2c_platdrv_adapter_init(struct i2c_adapter *adap)
{
    u_lpsc_smbus_i2c_mux lpsc_mux;
    u32 mux_reg_offset;

    if (!(adap->deploy_flags & I2C_KDEPLOY_SMBUS)) {
        lpsc_mux.val = (0x0U << adap->drv_id);
    } else {
        lpsc_mux.val = (0x1U << adap->drv_id);
    }

    mux_reg_offset = LP_SUBSYS_CSR_LPSC_SMBUS_I2C_MUX_OFFSET_ADDR;

    lp_subsys_reg_read_write(mux_reg_offset, 0x1U << adap->drv_id, lpsc_mux.val);

    return 0;
}

static int i2c_platdrv_adapter_destroy(struct i2c_adapter *adap)
{
    u_lpsc_smbus_i2c_mux lpsc_mux;
    u32 mux_reg_offset;

    mux_reg_offset = LP_SUBSYS_CSR_LPSC_SMBUS_I2C_MUX_OFFSET_ADDR;
    lpsc_mux.val = (0x0U << adap->drv_id);

    lp_subsys_reg_read_write(mux_reg_offset, 0x1U << adap->drv_id, lpsc_mux.val);

    return 0;
}

static int i2c_platdrv_adapter_recovery(struct i2c_adapter *adap)
{
    down(&i2c_platdrv_sem);
    i2c_platdrv_hangup_handle(adap, 9); /* 9个时钟解挂总线 */
    up(&i2c_platdrv_sem);

    return 0;
}

static int i2c_platdrv_adapter_reset(struct i2c_adapter *adap)
{
    u32 mask;

    mask = 0x1U << (adap->drv_id + 9); /* bit9~bit24分别表示i2c0~15的软复位请求位 */

    return m_reset_handle(LP_SUBSYS_CSR_LPSC_SRST_REQ0_OFFSET_ADDR, mask);
}

static int i2c_platdrv_adapter_clk_operate(struct i2c_adapter *adap, unsigned int code)
{
    if (code == 0) {
        return i2c_platdrv_clk_disable(adap);
    } else if (code == 1) {
        return i2c_platdrv_clk_enable(adap);
    } else {
        return -EINVAL;
    }
}

static dma_addr_t i2c_platdrv_adapter_dma_map(struct i2c_adapter *adap, void *addr, size_t size,
                                              enum i2c_dma_type type)
{
    struct i2c_platdrv_platform *platform = adap->platform_private;
    struct device *dev = NULL;
    dma_addr_t phy_addr;
    int dma_type;

    if (!platform->pdev) {
        return 0;
    }

    dev = &platform->pdev->dev;
    dma_type = (type == I2C_DMA_TO_DEVICE) ? DMA_TO_DEVICE : DMA_FROM_DEVICE;
    phy_addr = dma_map_single(dev, addr, size, dma_type);

    return dma_mapping_error(dev, phy_addr) ? 0 : phy_addr;
}

static void i2c_platdrv_adapter_dma_unmap(struct i2c_adapter *adap, dma_addr_t addr, size_t size,
                                          enum i2c_dma_type type)
{
    struct i2c_platdrv_platform *platform = adap->platform_private;
    struct device *dev = NULL;
    int dma_type;

    if (!platform->pdev) {
        return;
    }

    dev = &platform->pdev->dev;
    dma_type = (type == I2C_DMA_TO_DEVICE) ? DMA_TO_DEVICE : DMA_FROM_DEVICE;

    if (addr && !dma_mapping_error(dev, addr)) {
        dma_unmap_single(dev, addr, size, dma_type);
    }
}

static int i2c_platdrv_adapter_dma_config(struct i2c_adapter *adap, dma_addr_t addr, size_t size,
                                          enum i2c_dma_type type)
{
    return -I2C_EDMACONFIG;
}

static int i2c_platdrv_adapter_dma_wait_complete(struct i2c_adapter *adap, int channel)
{
    return -I2C_EDMAWAIT;
}

static int i2c_platdrv_irq_count(struct device_node *dev)
{
    struct of_phandle_args irq;
    int nr = 0;

    while (!of_irq_parse_one(dev, nr, &irq)) {
        nr++;
    }

    return nr;
}

static int i2c_platdrv_get_irqn(struct device_node *node, int id, int *irqn)
{
    int cnt = i2c_platdrv_irq_count(node);
    if (id >= cnt) {
        return -I2C_EDEFAULT;
    }

    *irqn = irq_of_parse_and_map(node, id);

    return (*irqn) ? 0 : -ENODEV;
}

static int i2c_platdrv_generate_devinfo(struct platform_device *pdev, struct i2c_devinfo *devinfo, int id)
{
    void __iomem *map = NULL;
    unsigned char *log_level = NULL;
    int irqn;
    int ret;

    map = of_iomap(pdev->dev.of_node, id);
    if (!map) {
        goto failed;
    }

    log_level = kzalloc(I2C_MAX_DEV_COUNT, GFP_KERNEL);
    if (!log_level) {
        goto failed;
    }

    ret = i2c_platdrv_get_irqn(pdev->dev.of_node, id, &irqn);
    if (ret) {
        goto failed;
    }

    devinfo->irqn = irqn;
    devinfo->regbase = map;
    devinfo->log_level = log_level;
    devinfo->log_level_size = I2C_MAX_DEV_COUNT;
    return 0;

failed:
    if (map) {
        iounmap((void __iomem *)map);
    }

    if (log_level) {
        kfree(log_level);
        log_level = NULL;
    }

    return -I2C_EDEFAULT;
}

static void i2c_platdrv_destroy_devinfo(struct platform_device *pdev, struct i2c_devinfo *devinfo)
{
    if (devinfo->regbase) {
        iounmap(devinfo->regbase);
    }

    if (devinfo->log_level) {
        kfree(devinfo->log_level);
    }

    devinfo->irqn = 0;
    devinfo->log_level = NULL;
    devinfo->regbase = NULL;
    devinfo->log_level_size = 0;
}

static struct i2c_platdrv_platform g_i2c_platdrv_plat[] = {
    {   .di = {
        .phy_base = 0x18400000,
        }
    },
    {   .di = {
        .phy_base = 0x18410000,
        }
    },
    {   .di = {
        .phy_base = 0x18420000,
        }
    },
    {   .di = {
        .phy_base = 0x18430000,
        }
    },
    {   .di = {
        .phy_base = 0x18440000,
        }
    },
    {   .di = {
        .phy_base = 0x18450000,
        }
    },
    {   .di = {
        .phy_base = 0x18460000,
        }
    },
    {   .di = {
        .phy_base = 0x18470000,
        }
    },
    {   .di = {
        .phy_base = 0x18480000,
        }
    },
    {   .di = {
        .phy_base = 0x18490000,
        }
    },
    {   .di = {
        .phy_base = 0x184A0000,
        }
    },
    {   .di = {
        .phy_base = 0x184B0000,
        }
    },
    {   .di = {
        .phy_base = 0x184C0000,
        }
    },
    {   .di = {
        .phy_base = 0x184D0000,
        }
    },
    {   .di = {
        .phy_base = 0x184E0000,
        }
    },
    {   .di = {
        .phy_base = 0x184F0000,
        }
    },
};

static const struct i2c_adapter_quirks g_i2c_platdrv_quirks = {
    .max_write_len = 2048, /* max write lenth 2048 */
    .max_read_len = 2048,  /* max read lenth 2048 */
};

static const struct i2c_adapter_platform_operations g_i2c_platdrv_ops = {
    .platform_isr_register = i2c_platdrv_isr_register,
    .platform_isr_unregister = i2c_platdrv_isr_unregister,
    .platform_acquire_devinfo = i2c_platdrv_acquire_devinfo,
    .platform_init = i2c_platdrv_adapter_init,
    .platform_destroy = i2c_platdrv_adapter_destroy,
    .platform_recovery = i2c_platdrv_adapter_recovery,
    .platform_reset = i2c_platdrv_adapter_reset,
    .platform_clk_operate = i2c_platdrv_adapter_clk_operate,
    .platform_dma_map = i2c_platdrv_adapter_dma_map,
    .platform_dma_unmap = i2c_platdrv_adapter_dma_unmap,
    .platform_dma_config = i2c_platdrv_adapter_dma_config,
    .platform_dma_wait_complete = i2c_platdrv_adapter_dma_wait_complete,
};

struct i2c_adapter g_i2c_platdrv_adap[] = {
    I2C_ADAPTER_INITIALIZER(i2c_platdrv, "i2c0", 0),
    I2C_ADAPTER_INITIALIZER(i2c_platdrv, "i2c1", 1),
    I2C_ADAPTER_INITIALIZER(i2c_platdrv, "i2c2", 2),
    I2C_ADAPTER_INITIALIZER(i2c_platdrv, "i2c3", 3),
    I2C_ADAPTER_INITIALIZER(i2c_platdrv, "i2c4", 4),
    I2C_ADAPTER_INITIALIZER(i2c_platdrv, "i2c5", 5),
    I2C_ADAPTER_INITIALIZER(i2c_platdrv, "i2c6", 6),
    I2C_ADAPTER_INITIALIZER(i2c_platdrv, "i2c7", 7),
    I2C_ADAPTER_INITIALIZER(i2c_platdrv, "i2c8", 8),
    I2C_ADAPTER_INITIALIZER(i2c_platdrv, "i2c9", 9),
    I2C_ADAPTER_INITIALIZER(i2c_platdrv, "i2c10", 10),
    I2C_ADAPTER_INITIALIZER(i2c_platdrv, "i2c11", 11),
    I2C_ADAPTER_INITIALIZER(i2c_platdrv, "i2c12", 12),
    I2C_ADAPTER_INITIALIZER(i2c_platdrv, "i2c13", 13),
    I2C_ADAPTER_INITIALIZER(i2c_platdrv, "i2c14", 14),
    I2C_ADAPTER_INITIALIZER(i2c_platdrv, "i2c15", 15),
};

struct i2c_adapter *g_i2c_platdrv_adap_list[] = {
    &g_i2c_platdrv_adap[0],  /* 通道0 */
    &g_i2c_platdrv_adap[1],  /* 通道1 */
    &g_i2c_platdrv_adap[2],  /* 通道2 */
    &g_i2c_platdrv_adap[3],  /* 通道3 */
    &g_i2c_platdrv_adap[4],  /* 通道4 */
    &g_i2c_platdrv_adap[5],  /* 通道5 */
    &g_i2c_platdrv_adap[6],  /* 通道6 */
    &g_i2c_platdrv_adap[7],  /* 通道7 */
    &g_i2c_platdrv_adap[8],  /* 通道8 */
    &g_i2c_platdrv_adap[9],  /* 通道9 */
    &g_i2c_platdrv_adap[10], /* 通道10 */
    &g_i2c_platdrv_adap[11], /* 通道11 */
    &g_i2c_platdrv_adap[12], /* 通道12 */
    &g_i2c_platdrv_adap[13], /* 通道13 */
    &g_i2c_platdrv_adap[14], /* 通道14 */
    &g_i2c_platdrv_adap[15], /* 通道15 */
    NULL,
};

int i2c_platdrv_init(void *arg, unsigned int *i2c_index)
{
    struct i2c_platdrv_platform *plat = g_i2c_platdrv_plat;
    unsigned int plat_cnt = ARRAY_SIZE(g_i2c_platdrv_plat);
    struct platform_device *pdev = arg;
    unsigned int i;
    int ret;

    for (i = 0; i < plat_cnt; i++) {
        plat[i].pdev = pdev;
        ret = i2c_platdrv_generate_devinfo(pdev, &plat[i].di, i);
        if (ret) {
            LOG(LOG_ERROR, "i2c%u generate devinfo failed", i);
            *i2c_index = i;
            return ret;
        }
    }

    return 0;
}

void i2c_platdrv_part_destroy(struct platform_device *pdev, unsigned int i2c_index)
{
    struct i2c_platdrv_platform *plat = g_i2c_platdrv_plat;
    unsigned int j;

    for (j = 0; j < i2c_index; j++) {
        i2c_platdrv_destroy_devinfo(pdev, &plat[j].di);
    }
}

void i2c_platdrv_destroy(void *arg)
{
    struct platform_device *pdev = arg;
    struct i2c_platdrv_platform *plat = g_i2c_platdrv_plat;
    unsigned int plat_cnt = ARRAY_SIZE(g_i2c_platdrv_plat);
    unsigned int i;

    for (i = 0; i < plat_cnt; i++) {
        i2c_platdrv_destroy_devinfo(pdev, &plat[i].di);
    }
}
