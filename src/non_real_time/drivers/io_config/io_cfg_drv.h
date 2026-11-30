// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Header file of the io_config driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#ifndef __IO_CFG_DRV_H__
#define __IO_CFG_DRV_H__
#include <linux/miscdevice.h>

#define MAX_NAME_LENGTH         20
#define IO_CONFIG_NAME          "io_config"
#define IO_CONFIG_WORD_NUM      6
#define WORD_BITS_NUM           32 /* 一个word有32个bits */
#define IO_CFG_STR_MAX_SIZE     11 /* 一个寄存器配置字符串最大长度 */
#define IO_CFG_BUF_SIZE         (MAX_IO_MULTI_REG_CNT * IO_CFG_STR_MAX_SIZE + 48) /* 配置字符串缓冲区大小,48为其他字符占用 */
#define IO_CFG_EOT_CHARACTER    2

/* 配置IO驱动力参数 */
#define IO_CFG_DRV_WORD_MAX_LEN 7
#define IO_CFG_DRV_MAX_ID      147  /* 可配置驱动力的最大管脚号(对应GPIO的最大管脚号) */
#define IO_CFG_DRV_PIN_COUNT   140  /* [0~131], [140~147]共计可配置驱动力管脚140个 */
#define IO_CFG_DRV_BUF_SIZE (IO_CFG_DRV_PIN_COUNT * IO_CFG_DRV_WORD_MAX_LEN + 15) /* 缓冲区大小,15为其他字符占用 */

/* IO复用配置寄存器的类型 */
#define IO_MULTI_CFG_REG_TYPE_IOCFG         0
#define IO_MULTI_CFG_REG_TYPE_LP            1
#define IO_MULTI_CFG_REG_TYPE_DISP_SUBSYS   2

/* 每个模块配置的复用最大寄存器数目 */
#define MAX_IO_MULTI_REG_CNT            20
#define MAX_MODULE_NAME_LEN             32

typedef struct {
    struct miscdevice miscdev;
    struct platform_device *pdev;
    void __iomem *regbase;
    u32 io_cfg_val[IO_CONFIG_WORD_NUM];
    struct kobject *kobj;
} io_cfg_priv_info;

typedef struct {
    u32 id;
    u32 cnt; /* 返回管脚配置个数 */
    u32 type[MAX_IO_MULTI_REG_CNT]; /* 返回错误配置寄存器的类型，0：IOCFG，1：LP */
    u32 offset[MAX_IO_MULTI_REG_CNT]; /* 返回错误配置寄存器的偏移 */
    u32 mask[MAX_IO_MULTI_REG_CNT]; /* 返回错误配置寄存器的掩码 */
    u32 exp_val[MAX_IO_MULTI_REG_CNT]; /* 返回错误配置寄存器预期值 */
    u32 real_val[MAX_IO_MULTI_REG_CNT]; /* 返回错误配置寄存器实际的值 */
} io_cfg_info_s;

io_cfg_priv_info *get_iocfg_priv(void);
#endif
