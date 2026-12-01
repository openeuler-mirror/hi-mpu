// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: trng driver interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#include <asm/memory.h>
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/io.h>   /* ioremap */
#include <linux/slab.h> /* kmalloc */
#include <linux/fs.h>   /* struct file_operations */
#include <linux/delay.h>
#include <linux/of_irq.h>
#include <linux/of_address.h>
#include <linux/interrupt.h>

#include "lp_subsys.h"
#include "lp_subsys_csr_addr_define.h"
#include "trng_api.h"
#include "trng_ker.h"

static void __iomem *g_lp_trng_addr = NULL;

u32 trng_readl(u32 offset)
{
    if (g_lp_trng_addr == NULL) {
        LOG(LOG_ERROR, "trng not inited");
        return 0;
    }

    return readl(g_lp_trng_addr + offset);
}

static void trng_int_init(void)
{
    u32 value;

    /* enable int mask */
    value = readl(g_lp_trng_addr + LP_TRNG_CONTROL_REG);
    /* enable all error int mask */
    value |= TRNG_ERROR_INT;
    /* disable ready mask */
    value &= ~TRNG_INT_READY;
    writel(value, g_lp_trng_addr + LP_TRNG_CONTROL_REG);

    return;
}

/* 硬件私有接口的软件初始化 */
static void trng_sw_init_with_hw_interface(void)
{
    u32 value;

    /* 复位后USER会自动对TRNG_CONTROL进行配置，软件不需执行1、2配置，否则会出错 */
    /* 1.配置寄存器TRNG_CONTROL，写全0，确保TRNG处在一个确定状态. */
    /* 2.配置TRNG_INTACK为0xff，清除起始的无效中断. */
    /* 3. 0x10008 表示快速的但是低品质的熵产生速度, deault:0x00 */
    writel(0x10008, g_lp_trng_addr + LP_TRNG_CONFIG_REG);

    /* 4.配置寄存器TRNG_ALARMCNT寄存器 */
    /* shutdown_fatal: 建议不要为1，为1表示shut_sown_count大于shut_down_threshold时，trng会主动关闭对应的fro。
                       建议操作是，收到shutdown_oflo中断后，通过翻转TRNG_FRODETUNE对应的bit来调整对应fro在100%到95%的频率之间切换。
                       可以通过TRNG_ALARMMASK & TRNG_ALARMSTOP来确定对应的哪个fro出了问题 */
    /* shutdown_threshold: 建议值为2，IP厂商建议值应该为fro数量的1/4 */
    writel(0x200ff, g_lp_trng_addr + LP_TRNG_ALARMCNT_REG);

    /* 5.配置寄存器TRNG_FROENABLE寄存器,使能FRO, 0xff 打开所有8个fro */
    writel(0xff, g_lp_trng_addr + LP_TRNG_FROENABLE_REG);

    /* 6.配置寄存器TRNG_CONTROL寄存器,配置*_mask来控制这些事件是否产生中断irq */
    trng_int_init();

    /* 7.配置TRNG_CONTROL.drbg_en和TRNG.CONTROL.enable_trng来使能AES-256和TRNG */
    value = readl(g_lp_trng_addr + LP_TRNG_CONTROL_REG);
    value |= (TRNG_DRBG_ENABLE | TRNG_TRNG_ENABLE);
    writel(value, g_lp_trng_addr + LP_TRNG_CONTROL_REG);

    /* 8.配置TRNG_CONTROL.data_blocks为全1，TRNG_CONTROL. request_data为1，使能data_blocks */
    value = readl(g_lp_trng_addr + LP_TRNG_CONTROL_REG);
    value |= (TRNG_DATA_BLOCKS | TRNG_REQUEST_DATA);
    writel(value, g_lp_trng_addr + LP_TRNG_CONTROL_REG);

    /* 9.硬件通道接口打开的，TRNG_CTRL.user_interface_disable=0，TRNG_CTRL.sec_interface_disable=0 */
    value = readl(g_lp_trng_addr + LP_TRNG_CTRL0_REG);
    value &= ~(TRNG_USR_INTFS_DISABLE | TRNG_SEC_INTFS_DISABLE);
    writel(value, g_lp_trng_addr + LP_TRNG_CTRL0_REG);

    return;
}

static s32 trng_rst_req(void)
{
    u32 time_out = TRNG_COM_ST_TMOUT;
    u32 reg_val = 0;
    s32 ret = 0;

    /* 复位TRNG */
    ret = lp_subsys_reg_write(LP_SUBSYS_CSR_LPSC_SRST_REQ2_OFFSET_ADDR, LPSC_TRNG_BIT);
    if (ret != 0) {
        LOG(LOG_ERROR, "write lp subsys reg failed");
        return -EFAULT;
    }

    /* 查询TRNG复位状态 */
    ret = lp_subsys_reg_read(LP_SUBSYS_CSR_LPSC_RESET_ST2_OFFSET_ADDR, &reg_val);
    while ((reg_val & LPSC_TRNG_BIT) != LPSC_TRNG_BIT) {
        if (ret != 0) {
            LOG(LOG_ERROR, "read lp subsys reg failed");
            return -EFAULT;
        }

        if (time_out-- == 0) {
            LOG(LOG_ERROR, "[T] wait trng reset time_out. st:0x%08x", reg_val);
            return -EAGAIN;
        }
        udelay(1);
        ret = lp_subsys_reg_read(LP_SUBSYS_CSR_LPSC_RESET_ST2_OFFSET_ADDR, &reg_val);
    }

    return 0;
}

static s32 trng_rst_dreq(void)
{
    u32 time_out = TRNG_COM_ST_TMOUT;
    u32 reg_val = 0;
    s32 ret = 0;

    /* 解复位TRNG */
    ret = lp_subsys_reg_write(LP_SUBSYS_CSR_LPSC_RESET_DREQ2_OFFSET_ADDR, LPSC_TRNG_BIT);
    if (ret != 0) {
        LOG(LOG_ERROR, "write lp subsys reg failed");
        return -EFAULT;
    }

    /* 查询TRNG复位状态 */
    ret = lp_subsys_reg_read(LP_SUBSYS_CSR_LPSC_RESET_ST2_OFFSET_ADDR, &reg_val);
    while ((reg_val & LPSC_TRNG_BIT) != 0) {
        if (ret != 0) {
            LOG(LOG_ERROR, "read lp subsys reg failed");
            return -EFAULT;
        }
        if (time_out-- == 0) {
            LOG(LOG_ERROR, "[T]  wait trng dreset time_out. st:0x%08x", reg_val);
            return -EAGAIN;
        }
        udelay(1);
        ret = lp_subsys_reg_read(LP_SUBSYS_CSR_LPSC_RESET_ST2_OFFSET_ADDR, &reg_val);
    }

    return 0;
}

static s32 trng_init(void)
{
    s32 ret;

    ret = trng_rst_req();
    if (ret != 0) {
        LOG(LOG_ERROR, "[T] trng reset error!");
        return ret;
    }

    ret = trng_rst_dreq();
    if (ret != 0) {
        LOG(LOG_ERROR, "[T] trng dreset error!");
        return ret;
    }

    /* trng有硬件私有接口的软件初始化 */
    trng_sw_init_with_hw_interface();
    LOG(LOG_INFO, "[T] sw init hw intf success.");

    return 0;
}

static s32 trng_reset(void)
{
    return trng_init();
}

static void trng_dfx_reg_dump(void)
{
    LOG(LOG_ERROR, "TRNG_CONTROL:      0x%08x", readl(g_lp_trng_addr + LP_TRNG_CONTROL_REG));
    LOG(LOG_ERROR, "TRNG_CONFIG:       0x%08x", readl(g_lp_trng_addr + LP_TRNG_CONFIG_REG));
    LOG(LOG_ERROR, "TRNG_ALARMMASK:    0x%08x", readl(g_lp_trng_addr + LP_TRNG_ALARMMASK_REG));
    LOG(LOG_ERROR, "TRNG_ALARMSTOP:    0x%08x", readl(g_lp_trng_addr + LP_TRNG_ALARMSTOP_REG));
    LOG(LOG_ERROR, "TRNG_COUNT:        0x%08x", readl(g_lp_trng_addr + LP_TRNG_COUNT_REG));
    LOG(LOG_ERROR, "TRNG_RUN_CNT:      0x%08x", readl(g_lp_trng_addr + LP_TRNG_RUN_CNT_REG));
    LOG(LOG_ERROR, "TRNG_RUN_1:        0x%08x", readl(g_lp_trng_addr + LP_TRNG_RUN_1_REG));
    LOG(LOG_ERROR, "TRNG_RUN_2:        0x%08x", readl(g_lp_trng_addr + LP_TRNG_RUN_2_REG));
    LOG(LOG_ERROR, "TRNG_RUN_3:        0x%08x", readl(g_lp_trng_addr + LP_TRNG_RUN_3_REG));
    LOG(LOG_ERROR, "TRNG_RUN_4:        0x%08x", readl(g_lp_trng_addr + LP_TRNG_RUN_4_REG));
    LOG(LOG_ERROR, "TRNG_RUN_5:        0x%08x", readl(g_lp_trng_addr + LP_TRNG_RUN_5_REG));
    LOG(LOG_ERROR, "TRNG_RUN_6_UP:     0x%08x", readl(g_lp_trng_addr + LP_TRNG_RUN_6_UP_REG));
    LOG(LOG_ERROR, "TRNG_MONOBITCNT:   0x%08x", readl(g_lp_trng_addr + LP_TRNG_MONOBITCNT_REG));
    LOG(LOG_ERROR, "TRNG_POKER_3_0:    0x%08x", readl(g_lp_trng_addr + LP_TRNG_POKER_3_0_REG));
    LOG(LOG_ERROR, "TRNG_POKER_7_4:    0x%08x", readl(g_lp_trng_addr + LP_TRNG_POKER_7_4_REG));
    LOG(LOG_ERROR, "TRNG_POKER_B_8:    0x%08x", readl(g_lp_trng_addr + LP_TRNG_POKER_B_8_REG));
    LOG(LOG_ERROR, "TRNG_POKER_F_C:    0x%08x", readl(g_lp_trng_addr + LP_TRNG_POKER_F_C_REG));
    LOG(LOG_ERROR, "TRNG_BLOCKCNT:     0x%08x", readl(g_lp_trng_addr + LP_TRNG_BLOCKCNT_REG));
    LOG(LOG_ERROR, "TRNG_CTRL0:        0x%08x", readl(g_lp_trng_addr + LP_TRNG_CTRL0_REG));
    LOG(LOG_ERROR, "TRNG_CTRL1:        0x%08x", readl(g_lp_trng_addr + LP_TRNG_CTRL1_REG));
    LOG(LOG_ERROR, "TRNG_FSM_ST:       0x%08x", readl(g_lp_trng_addr + LP_TRNG_FSM_ST_REG));
    LOG(LOG_ERROR, "RNG_PHY_SEED:      0x%08x", readl(g_lp_trng_addr + LP_RNG_PHY_SEED_REG));
    LOG(LOG_ERROR, "RNG_ERR:           0x%08x", readl(g_lp_trng_addr + LP_RNG_ERR_REG));

    return;
}

static bool trng_check_trng_need_reset(u32 int_st)
{
    static unsigned long trng_rst_err_time_start[TRNG_ERROR_INT_NUM] = { 0 };
    static u32 trng_rst_err_cnt[TRNG_ERROR_INT_NUM] = { 0 };
    bool trng_rst_flag = false;
    unsigned long cur_time = jiffies;
    unsigned long obj_time;
    u32 i;

    u32 err_int_mask_list[TRNG_ERROR_INT_NUM] = {
        TRNG_INT_RUN_FAIL,
        TRNG_INT_LRUN_FAIL,
        TRNG_INT_POKER_FAIL,
        TRNG_INT_MONOBIT_FAIL,
        TRNG_INT_STUCK_NRBG,
        TRNG_INT_REPCNT_FAIL,
        TRNG_INT_APROP_FAIL,
    };

    for (i = 0; i < sizeof(err_int_mask_list) / sizeof(err_int_mask_list[0]); i++) {
        if (int_st & err_int_mask_list[i]) {
            trng_rst_err_cnt[i]++;
            trng_rst_err_time_start[i] = (trng_rst_err_time_start[i] == 0) ? cur_time : trng_rst_err_time_start[i];
            LOG(LOG_ERROR, "[T] normal error int occur. int mask list:0x%x int occur:0x%x cnt:%u", err_int_mask_list[0],
                int_st & err_int_mask_list[i], trng_rst_err_cnt[i]);
        }

        if (trng_rst_err_cnt[i] < TRNG_RST_ERR_CNT) {
            continue;
        }

        /* if some error occure over 100-times in 5 minutes, reset trng */
        obj_time = trng_rst_err_time_start[i] + msecs_to_jiffies(TRNG_RST_ERR_CHK_PERIOD);
        if (time_before(cur_time, obj_time)) {
            LOG(LOG_EMERG, "[T] normal error int cnt come up to threshold(100 times). idx:%u cnt: %u",
                i, trng_rst_err_cnt[i]);
            trng_rst_flag = true;
        }

        /* if coount is over 100-times, re-start record time & count */
        trng_rst_err_cnt[i] = 0;
        trng_rst_err_time_start[i] = cur_time;
    }

    return trng_rst_flag;
}

static void trng_int_shutdown_oflo_handle(void)
{
    u32 fro_err_bit_map = 0;
    u32 fro_detune_cfg;
    u32 fro_detune;
    u32 alarm_stop;
    u32 alarm_mask;

    alarm_mask = readl(g_lp_trng_addr + LP_TRNG_ALARMMASK_REG);
    alarm_stop = readl(g_lp_trng_addr + LP_TRNG_ALARMSTOP_REG);
    writel(0, g_lp_trng_addr + LP_TRNG_ALARMMASK_REG);
    writel(0, g_lp_trng_addr + LP_TRNG_ALARMSTOP_REG);
    fro_err_bit_map = alarm_mask & alarm_stop; /* keep alarm event fro bitmap */
    LOG(LOG_ERROR, "[T] shutdown oflo error. alarm_mask:0x%x alarm_stop:0x%x", alarm_mask, alarm_stop);

    if (fro_err_bit_map) {
        fro_detune = readl(g_lp_trng_addr + LP_TRNG_FRODETUNE_REG);
        fro_detune_cfg = ~fro_detune;                      /* 翻转detune所有bit，为1表示以100%频率运行，为1表示以95%频率运行 */
        fro_detune_cfg &= fro_err_bit_map;                 /* 只保留出错的fro对应的bit */
        fro_detune_cfg |= (fro_detune & ~fro_err_bit_map); /* 保持出错fro对应bit外的原始值 */

        /* FRO的振荡频率100 -> 95 或者 95 -> 100，来回对出错的fro进行调整 */
        LOG(LOG_ERROR, "[T] modulation fro. error occur, fro_detune_old:0x%x fre_detune_cfg:0x%x", fro_detune,
            fro_detune_cfg);
        writel(fro_detune_cfg, g_lp_trng_addr + LP_TRNG_FRODETUNE_REG);

        /* 调整fro后需要再次手动打开fro，8个bit对应8个fro */
        writel(0xff, g_lp_trng_addr + LP_TRNG_FROENABLE_REG);
    }
}

static irqreturn_t trng_error_interrupt_handle(s32 irq, void *arg)
{
    bool trng_rst_flag = false;
    u32 int_st;
    s32 ret;

    /* just clear error source int */
    int_st = readl(g_lp_trng_addr + LP_TRNG_STATUS_REG);
    writel((int_st & TRNG_ERROR_INT), g_lp_trng_addr + LP_TRNG_INTACK_REG);

    if (int_st & TRNG_ERROR_INT) {
        LOG(LOG_ERROR, "[T] error int occur. int_val:0x%x", int_st);
        trng_dfx_reg_dump();
    }

    /* shutdown oflo no need to reset trng, just modulation fro frequency */
    if (int_st & TRNG_INT_SHUTDOWN_OFLO) {
        trng_int_shutdown_oflo_handle();
    }

    /* noise_fail 和 stuck_out发生后应该马上重启trng，因为，使能了这两个的mask，
     * 除了上报中断，trng也会认为致命错误关闭trng */
    trng_rst_flag = (int_st & (TRNG_INT_STUCK_OUT | TRNG_INT_NOISE_FAIL)) ? true : false;
    trng_rst_flag = trng_check_trng_need_reset(int_st) || trng_rst_flag;
    /* if record 2bit ecc 5-times, reset trng */
    if (trng_rst_flag) {
        LOG(LOG_ERROR, "[T] reset trng. error occur, int_val: 0x%x", int_st);
        ret = trng_init();
        if (ret) {
            LOG(LOG_EMERG, "[T] trng re-init fail after 2bit ecc error. ret:%d", ret);
        }
    }

    return IRQ_HANDLED;
}

static s32 trng_get_random_to_user(char __user *buf, size_t cnt)
{
    u32 cnt_align = trng_align4(cnt);
    u32 *tmp_buf = NULL;
    s32 ret;
    u32 tmp;

    if (cnt > RANDOM_MAX_CNT * sizeof(u32)) {
        LOG(LOG_ERROR, "trng size(%u) out range [0, %u].", cnt, RANDOM_MAX_CNT * sizeof(u32));
        return -EINVAL;
    }

    if (cnt == 0) {
        /* 申请数量为0，返回成功，但是不提供随机数 */
        LOG(LOG_WARN, "trng get random cnt is zero!");
        return 0;
    }

    tmp_buf = (u32 *)kzalloc(cnt_align, GFP_KERNEL);
    if (!tmp_buf) {
        LOG(LOG_ERROR, "trng tmp_buf kzalloc err: %u!", cnt_align);
        return -ENOMEM;
    }

    ret = trng_get_random_user(tmp_buf, cnt_align / sizeof(u32));
    if (ret != 0) {
        goto leave;
    }

    tmp = copy_to_user(buf, tmp_buf, cnt);
    if (tmp != 0) {
        LOG(LOG_ERROR, "copy random data to user failed.");
        ret = -EFAULT;
        goto leave;
    }

    if (cnt > (size_t)INT_MAX) {
        LOG(LOG_EMERG, "cnt too large: %zu", cnt);
        return -EINVAL;
    } else {
        ret = (s32)cnt;
    }

leave:
    kfree(tmp_buf);

    return ret;
}

s32 trng_get_random(u32 cmd, unsigned long arg)
{
    trng_rand_s info = {NULL};
    s32 ret = 0;
    u32 tmp;

    tmp = copy_from_user(&info, (void __user *)(uintptr_t)arg, sizeof(trng_rand_s));
    if (tmp) {
        LOG(LOG_ERROR, "[T] copy random info from user fail!");
        return -EFAULT;
    }

    if (info.rand_data == NULL) {
        LOG(LOG_ERROR, "[T] random info rand_data is NULL");
        return -EINVAL;
    }

    if (info.cnt > RANDOM_MAX_CNT) {
        LOG(LOG_ERROR, "[T] cnt(%u) out range 0~%u", info.cnt, RANDOM_MAX_CNT);
        return -EINVAL;
    }

    ret = trng_get_random_to_user((char __user *)info.rand_data, info.cnt * sizeof(u32));

    return (ret < 0) ? ret : 0;
}

static long trng_ioctl(struct file *pfile, u32 cmd, unsigned long arg)
{
    s32 ret;

    switch (cmd) {
        case LP_TRNG_RANDOM:
            ret = trng_get_random(cmd, arg);
            break;
        case LP_TRNG_RESET:
            ret = trng_reset();
            break;
        default:
            ret = -EINVAL;
            LOG(LOG_ERROR, "trng cmd(0x%x) isn't support!", _IOC_NR(cmd));
    }

    return ret;
}

static ssize_t trng_read(struct file *filp, char __user *buf, size_t cnt, loff_t *offt)
{
    return trng_get_random_to_user(buf, cnt);
}

/* 文件操作结构体 */
const struct file_operations g_trng_fops = {
    .owner = THIS_MODULE,
    .unlocked_ioctl = trng_ioctl,
    .read = trng_read,
};

static s32 trng_probe_int_init(trng_dev_s *trng_dev, struct device_node *trng_node)
{
    u32 irq_num;
    s32 ret;

    /* 获取中断号 */
    irq_num = irq_of_parse_and_map(trng_node, 0);
    if (irq_num == 0) {
        LOG(LOG_ERROR, "[T] IRQ parse and map fail.");
        return -EPERM;
    }

    /* 申请中断 */
    ret = request_irq(irq_num, trng_error_interrupt_handle, 0, "trng", NULL);
    if (ret != 0) { /* 中断号被占用 */
        LOG(LOG_ERROR, "[T] IRQ already in use. irq:%u", irq_num);
        return -EPERM;
    }

    trng_dev->irq_num = irq_num;

    return 0;
}

static s32 trng_probe(struct platform_device *pdev)
{
    struct device_node *trng_node = pdev->dev.of_node;
    trng_dev_s *trng_dev = NULL;
    s32 ret;

    trng_dev = (trng_dev_s *)kzalloc(sizeof(trng_dev_s), GFP_KERNEL);
    if (trng_dev == NULL) {
        LOG(LOG_ERROR, "[T] trng dev devm_kzalloc error!");
        return -ENOMEM;
    }

    dev_set_drvdata(&pdev->dev, trng_dev);

    g_lp_trng_addr = of_iomap(trng_node, 0);
    if (g_lp_trng_addr == NULL) {
        LOG(LOG_ERROR, "[T] iocfg register ioremap error.");
        ret = -ENOMEM;
        goto err_iomap;
    }

    ret = comm_init_dev(&trng_dev->trng_cdev, &g_trng_fops, DEV_TRNG_NAME);
    if (ret) {
        LOG(LOG_ERROR, "[T] comm_init_dev error!");
        goto err_init_dev;
    }

    ret = trng_init();
    if (ret) {
        LOG(LOG_ERROR, "[T] trng init fail. ret:%d", ret);
        goto err_trng_init;
    }

    ret = trng_probe_int_init(trng_dev, trng_node);
    if (ret) {
        goto err_int_init;
    }

    LOG(LOG_INFO, "[T] trng drv insmod.");

    return 0;

err_int_init:
err_trng_init:
    comm_cleanup_dev(&trng_dev->trng_cdev);

err_init_dev:
    iounmap(g_lp_trng_addr);
    g_lp_trng_addr = NULL;

err_iomap:
    dev_set_drvdata(&pdev->dev, NULL);
    kfree(trng_dev);

    return ret;
}

static s32 trng_remove(struct platform_device *pdev)
{
    trng_dev_s *trng_dev = dev_get_drvdata(&pdev->dev);

    if (trng_dev == NULL) {
        return 0;
    }

    free_irq(trng_dev->irq_num, NULL);

    comm_cleanup_dev(&trng_dev->trng_cdev);

    iounmap((void __iomem *)g_lp_trng_addr);
    g_lp_trng_addr = NULL;

    dev_set_drvdata(&pdev->dev, NULL);
    kfree(trng_dev);

    LOG(LOG_INFO, "[T] trng drv removed.");

    return 0;
}

static const struct of_device_id g_trng_of_match[] = {
    {
        .compatible = "hisilicon, hisi-trng",
    },
    {},
};

static struct platform_driver g_trng_driver = {
    .probe = trng_probe,
    .remove = trng_remove,
    .driver = {
        .name = "hisi-trng",
        .of_match_table = g_trng_of_match,
    },
};

module_platform_driver(g_trng_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("trng driver");