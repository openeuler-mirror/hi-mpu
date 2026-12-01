// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * uart connect driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#include <linux/module.h>
#include <linux/ioport.h>
#include <linux/init.h>
#include <linux/console.h>
#include <linux/device.h>
#include <linux/slab.h>
#include <linux/version.h>
#include <linux/interrupt.h>
#include <linux/clkdev.h>

#include "comm_knl_api.h"
#include "lp_subsys.h"
#include "lp_subsys_csr_addr_define.h"
#include "bdinfo.h"
#include "uart_connect.h"

typedef struct {
    cdev_st cdev;                             /* uart_connect控制器字符设备属性指针 */
    enum host_baud_status host_status;         /* 默认用户获取波特率时，host已经正常工作，可以获取到波特率 */
    void __iomem *huart_baud_reg;
    void __iomem *huart_espi1_baud_reg;
    spinlock_t lock;
} hisi_uart_connect_t;

hisi_uart_connect_t g_uart_connector;

static s32 host_uart_max_baud_check(u32 *baud_tbl, u32 tbl_len)
{
    u32 i;

    for (i = 0; i < tbl_len; i++) {
        if (baud_tbl[i] > HOST_UART_MAX_BAUD) {
            LOG(LOG_ERROR, "host_uart_max_baud_check: baudrate(%u) exceeds max baudrate %u",
                baud_tbl[i], HOST_UART_MAX_BAUD);
            return -EINVAL;
        }
    }

    return 0;
}

static s32 host_uart_find_match_baud(u32 hw_baud_rate, u32 *baud_tbl, s32 tbl_len, u32 *sw_baud_rate)
{
    u32 baud_match_flag = 0;
    s32 i;

    for (i = 0; i < tbl_len; i++) {
        if ((baud_tbl[i]) == 0) {
            LOG(LOG_ERROR, "target baudrate is 0");
            return -EINVAL;
        }
        /* 波特率与host uart波特率的范围值不要求严格相等 */
        if ((hw_baud_rate / baud_tbl[i]) == 1) {
            *sw_baud_rate = baud_tbl[i];
            baud_match_flag = 1;
            break;
        }
    }

    if (baud_match_flag == 0) {
        LOG(LOG_ERROR, "baudrate not found in user's list");
        return -EINVAL;
    }

    return 0;
}

static u32 host_uart_get_baud_rate(u32 uart_chan)
{
    void __iomem *huart_baud_reg = NULL;
    u32 uart_off = uart_chan;
    u32 baud_reg_val;

    if (uart_chan >= HOST_UART_ESPI1_UART_BEGIN) {
        uart_off = uart_chan - HOST_UART_ESPI1_UART_BEGIN;
        huart_baud_reg = g_uart_connector.huart_espi1_baud_reg;
    } else {
        huart_baud_reg = g_uart_connector.huart_baud_reg;
    }

    baud_reg_val = readl(huart_baud_reg + uart_off * 4); /* 4: 寄存器偏移 */
    if (baud_reg_val == 0) {
        /* 若第一次发现获取不到host波特率，再次调用时不再log报错 */
        if (g_uart_connector.host_status == HOST_UART_WORKING) {
            LOG(LOG_ERROR, "host_uart_get_info: uart %u not work", uart_chan);
            g_uart_connector.host_status = HOST_UART_IDLE;
        }
        return 0;
    }

    if (baud_reg_val < HOST_UART_CLK_RATIO) {
        LOG(LOG_ERROR, "baud_reg_val(%u) is invalid", baud_reg_val);
        return 0;
    }

    g_uart_connector.host_status = HOST_UART_WORKING;

    /* 波特率计算公式：baud_rate=1846100 / (16 * (波特率寄存器配置值 / 54)) */
    return HOST_UART_CLK_RATE / (16 * (baud_reg_val / HOST_UART_CLK_RATIO));
}

static s32 host_uart_get_info(unsigned long arg)
{
    u32 baud_tmp[HOST_UART_BAUD_LIST_LEN] = { 0 };
    struct host_uart_baud_info baud_info = { 0 };
    u32 hw_baud_rate;
    s32 ret;

    /* 用户态传入可能使用的比特率表 */
    if (copy_from_user((void *)&baud_info, (void *)(uintptr_t)arg, sizeof(baud_info))) {
        LOG(LOG_ERROR, "copy_from_user err");
        return -EFAULT;
    }

    if (baud_info.baud_constant_list == NULL) {
        LOG(LOG_ERROR, "baud_constant_list is null");
        return -EFAULT;
    }

    if (baud_info.host_uart_chan > HOST_UART_MAX_CHAN) {
        LOG(LOG_ERROR, "host uart channel[%u] > %u", baud_info.host_uart_chan, HOST_UART_MAX_CHAN);
        return -EINVAL;
    }

    if (copy_from_user((u32 *)baud_tmp, (u32 * __user) baud_info.baud_constant_list, sizeof(baud_tmp))) {
        LOG(LOG_ERROR, "copy_from_user err");
        return -EFAULT;
    }

    /* 确认送入表中不存在波特率大于115200的项 */
    ret = host_uart_max_baud_check(baud_tmp, HOST_UART_BAUD_LIST_LEN);
    if (ret) {
        return ret;
    }

    hw_baud_rate = host_uart_get_baud_rate(baud_info.host_uart_chan);
    if (hw_baud_rate == 0) {
        LOG(LOG_ERROR, "get host uart baudrate failed");
        return -EFAULT;
    }
    ret = host_uart_find_match_baud(hw_baud_rate, baud_tmp,
                                    HOST_UART_BAUD_LIST_LEN, &baud_info.uart_baud);
    if (ret) {
        return ret;
    }

    if (copy_to_user((void *)(uintptr_t)arg, &baud_info, sizeof(baud_info))) {
        LOG(LOG_ERROR, "host_uart_get_info: copy_to_user err");
        return -EFAULT;
    }

    return 0;
}

static void get_uart_sel(u32 uart_no, u32 *val)
{
    u32 reg_shift = (uart_no % UART_PORT_CONFIG_MAX_NUMS) * UART_PORT_WIDTH_BITS;
    u32 offset = (uart_no / UART_PORT_MAX_GROUP) * WORD_TO_BYTES_CNT;
    u32 reg_mask = (UART_PORT_WIDTH_MASK << reg_shift);
    u32 reg_val = 0;

    lp_subsys_reg_read(UART_SEL_REG_OFFSET_BASE + offset, &reg_val);

    *val = (reg_val & reg_mask) >> reg_shift;
}

static void get_port_sel(u32 port_no, u32 *val)
{
    u32 reg_shift = (port_no % UART_PORT_CONFIG_MAX_NUMS) * UART_PORT_WIDTH_BITS;
    u32 offset = (port_no / UART_PORT_MAX_GROUP) * WORD_TO_BYTES_CNT;
    u32 reg_mask = (UART_PORT_WIDTH_MASK << reg_shift);
    u32 reg_val = 0;

    lp_subsys_reg_read(PORT_SEL_REG_OFFSET_BASE + offset, &reg_val);

    *val = (reg_val & reg_mask) >> reg_shift;
}

static void set_uart_sel(u32 uart_no, u32 val)
{
    u32 reg_shift = (uart_no % UART_PORT_CONFIG_MAX_NUMS) * UART_PORT_WIDTH_BITS;
    u32 offset = (uart_no / UART_PORT_MAX_GROUP) * WORD_TO_BYTES_CNT;
    u32 reg_mask = (UART_PORT_WIDTH_MASK << reg_shift);
    u32 reg_val = 0;

    reg_val = val << reg_shift;
    lp_subsys_reg_read_write(UART_SEL_REG_OFFSET_BASE + offset, reg_mask, reg_val);
}

static void set_port_sel(u32 port_no, u32 val)
{
    u32 reg_shift = (port_no % UART_PORT_CONFIG_MAX_NUMS) * UART_PORT_WIDTH_BITS;
    u32 offset = (port_no / UART_PORT_MAX_GROUP) * WORD_TO_BYTES_CNT;
    u32 reg_mask = (UART_PORT_WIDTH_MASK << reg_shift);
    u32 reg_val = 0;

    reg_val = val << reg_shift;
    lp_subsys_reg_read_write(PORT_SEL_REG_OFFSET_BASE + offset, reg_mask, reg_val);
}

static s32 port_get_status(u32 port_no)
{
    u32 reg_val = 0;

    lp_subsys_reg_read(UART_PORT_ENABLE_REG_OFFSET, &reg_val);

    if ((1U << (port_no + UART_PORT_ID_OFF)) & reg_val) {
        return STATUS_ENABLE;
    }

    return STATUS_DISABLE;
}

static s32 uart_get_status(u32 uart_no)
{
    u32 reg_val = 0;

    lp_subsys_reg_read(UART_PORT_ENABLE_REG_OFFSET, &reg_val);

    if ((1U << uart_no) & reg_val) {
        return STATUS_ENABLE;
    }

    return STATUS_DISABLE;
}

static s32 port_set_enable(u32 port_no, u32 enable)
{
    u32 reg_mask;

    if (port_no >= UART_CONNECT_MAX_PORT_NUM) {
        LOG(LOG_ERROR, "port_no(%u) out of range", port_no);
        return -EINVAL;
    }

    reg_mask = (1UL << (port_no + UART_PORT_ID_OFF));
    lp_subsys_reg_set_bits(UART_PORT_ENABLE_REG_OFFSET, reg_mask, (enable ? 1 : 0));

    return 0;
}

static s32 uart_set_enable(u32 uart_no, u32 enable)
{
    u32 reg_mask;

    if (uart_no >= UART_CONNECT_MAX_UART_NUM) {
        LOG(LOG_ERROR, "uart_no(%u) out of range", uart_no);
        return -EINVAL;
    }

    reg_mask = (1U << uart_no);

    lp_subsys_reg_set_bits(UART_PORT_ENABLE_REG_OFFSET, reg_mask, (enable ? 1 : 0));

    return 0;
}

/* Unlink old connected uart or port of the uart specified by uart_no */
static void uart_unlink(u32 uart_no)
{
    u32 old_uart_sel;

    get_uart_sel(uart_no, &old_uart_sel);

    /*
     * If old_uart_sel < 8, uart is connected to port
     * If old_uart_sel >= 8, uart is connected to uart
     */
    if (old_uart_sel < UART_PORT_ID_OFF) {
        /* unlink old connected port, disable port */
        (void)port_set_enable(old_uart_sel, 0);
    } else {
        /* unlink old connected uart, disable uart */
        (void)uart_set_enable(old_uart_sel - UART_PORT_ID_OFF, 0);
    }
}

static void port_unlink(u32 port_no)
{
    u32 old_port_sel;

    get_port_sel(port_no, &old_port_sel);

    /*
    * If old_uart_sel < 8, port is connected to uart
    * If old_uart_sel >= 8, port is connected to port
    */
    if (old_port_sel < UART_PORT_ID_OFF) {
        /* unlink old connected uart, disable uart */
        (void)uart_set_enable(old_port_sel, 0);
    } else {
        /* unlink old connected port, disable port */
        (void)port_set_enable(old_port_sel - UART_PORT_ID_OFF, 0);
    }
}

static s32 uart_check_and_disable(u32 uart_no)
{
    if (uart_no >= UART_CONNECT_MAX_UART_NUM) {
        LOG(LOG_ERROR, "uart_no(%u) out of range", uart_no);
        return -EINVAL;
    }

    if (uart_get_status(uart_no)) {
        (void)uart_set_enable(uart_no, 0);
        uart_unlink(uart_no);
    }

    return 0;
}

static s32 port_check_and_disable(u32 port_no)
{
    if (port_no >= UART_CONNECT_MAX_PORT_NUM) {
        LOG(LOG_ERROR, "port_no(%u) out of range", port_no);
        return -EINVAL;
    }

    if (port_get_status(port_no)) {
        (void)port_set_enable(port_no, 0);
        port_unlink(port_no);
    }

    return 0;
}

static s32 uart2uart_connect(u32 src, u32 dst)
{
    s32 ret;

    /* 1.First check uart status both src and dst uart
       2.Find and unlink the original connected uart of uart src and dst
     */
    ret = uart_check_and_disable(src);
    if (ret) {
        LOG(LOG_ERROR, "uart2uart connect, uart_src out of range");
        return ret;
    }

    ret = uart_check_and_disable(dst);
    if (ret) {
        LOG(LOG_ERROR, "uart2uart connect, uart_dst out of range");
        return ret;
    }

    set_uart_sel(src, dst + UART_PORT_ID_OFF);
    set_uart_sel(dst, src + UART_PORT_ID_OFF);

    /* Connect uart pins */
    (void)uart_set_enable(src, 1);
    (void)uart_set_enable(dst, 1);

    return 0;
}

static s32 uart2port_connect(u32 src, u32 dst)
{
    s32 ret;

    /* 1.First check uart/port status both src and dst uart
       2.Find and unlink the original connected port/uart of uart src and dst
     */
    ret = uart_check_and_disable(src);
    if (ret) {
        LOG(LOG_ERROR, "uart2port connect, uart_src out of range");
        return ret;
    }

    ret = port_check_and_disable(dst);
    if (ret) {
        LOG(LOG_ERROR, "uart2port connect, port_dst out of range");
        return ret;
    }

    /* src_sel set to dst(port) */
    /* dst_sel set to src(uart) */
    set_uart_sel(src, dst);
    set_port_sel(dst, src);

    /* connect both src and dst pins */
    (void)uart_set_enable(src, 1);
    (void)port_set_enable(dst, 1);

    return 0;
}

static s32 port2port_connect(u32 src, u32 dst)
{
    s32 ret;

    /* 1.First check port status, both src and dst
       2.Find and unlink the original connected port of port src and dst
     */
    ret = port_check_and_disable(src);
    if (ret) {
        LOG(LOG_ERROR, "port2port connect, port_src out of range");
        return ret;
    }

    ret = port_check_and_disable(dst);
    if (ret) {
        LOG(LOG_ERROR, "port2port connect, port_dst out of range");
        return ret;
    }

    set_port_sel(src, dst + UART_PORT_ID_OFF);  /* src_sel set to dst(port) + 8 */
    set_port_sel(dst, src + UART_PORT_ID_OFF); /* dst_sel set to src(port) + 8 */

    /* connect both src and dst pins */
    (void)port_set_enable(src, 1);
    (void)port_set_enable(dst, 1);

    return 0;
}

static s32 uart_from_uart_raw(u32 src, u32 dst)
{
    if (src >= UART_CONNECT_MAX_UART_NUM || dst >= UART_CONNECT_MAX_UART_NUM) {
        LOG(LOG_ERROR, "uart_src(%u) or uart_dst(%u) out of range", src, dst);
        return -EINVAL;
    }

    set_uart_sel(src, dst + UART_PORT_ID_OFF);
    (void)uart_set_enable(src, 1);
    (void)uart_set_enable(dst, 1);

    return 0;
}

static s32 uart_from_port_raw(u32 src, u32 dst)
{
    if (src >= UART_CONNECT_MAX_UART_NUM || dst >= UART_CONNECT_MAX_PORT_NUM) {
        LOG(LOG_ERROR, "uart_src(%u) or port_dst(%u) out of range", src, dst);
        return -EINVAL;
    }

    set_uart_sel(src, dst);
    (void)uart_set_enable(src, 1);
    (void)port_set_enable(dst, 1);

    return 0;
}

static s32 port_from_uart_raw(u32 src, u32 dst)
{
    if (src >= UART_CONNECT_MAX_PORT_NUM || dst >= UART_CONNECT_MAX_UART_NUM) {
        LOG(LOG_ERROR, "port_src(%u) or uart_dst(%u) out of range", src, dst);
        return -EINVAL;
    }

    set_port_sel(src, dst);
    (void)port_set_enable(src, 1);
    (void)uart_set_enable(dst, 1);

    return 0;
}

static s32 port_from_port_raw(u32 src, u32 dst)
{
    if (src >= UART_CONNECT_MAX_PORT_NUM || dst >= UART_CONNECT_MAX_PORT_NUM) {
        LOG(LOG_ERROR, "port_src(%u) or port_dst(%u) out of range", src, dst);
        return -EINVAL;
    }

    set_port_sel(src, dst + UART_PORT_ID_OFF);
    (void)port_set_enable(src, 1);
    (void)port_set_enable(dst, 1);

    return 0;
}

static void dump_uart_connect_info(const char *str)
{
    u32 port_ctrl[UART_CTRL_CNT];
    u32 uart_ctrl[UART_CTRL_CNT];
    u32 status = 0;
    u32 i;

    for (i = 0; i < UART_CTRL_CNT; i++) {
        lp_subsys_reg_read(PORT_SEL_REG_OFFSET_BASE + i * WORD_TO_BYTES_CNT, &port_ctrl[i]);
        lp_subsys_reg_read(UART_SEL_REG_OFFSET_BASE + i * WORD_TO_BYTES_CNT, &uart_ctrl[i]);
    }

    lp_subsys_reg_read(UART_PORT_ENABLE_REG_OFFSET, &status);
    LOG(LOG_PRINT, "%s: uart ctrl[3]: 0x%x, 0x%x, 0x%x, port crtl[3]: 0x%x, 0x%x, 0x%x, uart_port_en: 0x%x ", str,
        uart_ctrl[CTRL_REG_INDEX_2], uart_ctrl[CTRL_REG_INDEX_1], uart_ctrl[CTRL_REG_INDEX_0],
        port_ctrl[CTRL_REG_INDEX_2], port_ctrl[CTRL_REG_INDEX_1], port_ctrl[CTRL_REG_INDEX_0], status);
}

static s32 set_uart_connect_mode(struct uart_connect_cfg cfg)
{
    s32 ret = 0;

    switch (cfg.mode) {
        case UART_2_UART:
            LOG(LOG_PRINT, "uart2uart connect, uart%u <-> uart%u", cfg.src, cfg.dst);
            ret = uart2uart_connect(cfg.src, cfg.dst);
            break;
        case UART_2_PORT:
            LOG(LOG_PRINT, "uart2port connect, uart%u <-> port%u", cfg.src, cfg.dst);
            ret = uart2port_connect(cfg.src, cfg.dst);
            break;
        case PORT_2_PORT:
            LOG(LOG_PRINT, "port2port connect, port%u <-> port%u", cfg.src, cfg.dst);
            ret = port2port_connect(cfg.src, cfg.dst);
            break;
        case UART_DISCONNECT:
            LOG(LOG_PRINT, "uart%u disconnect", cfg.src);
            ret = uart_set_enable(cfg.src, 0);
            break;
        case PORT_DISCONNECT:
            LOG(LOG_PRINT, "port%u disconnect", cfg.src);
            ret = port_set_enable(cfg.src, 0);
            break;
        case UART_FROM_UART_RAW:
            LOG(LOG_PRINT, "uart from uart raw connect, uart%u <- uart%u", cfg.src, cfg.dst);
            ret = uart_from_uart_raw(cfg.src, cfg.dst);
            break;
        case UART_FROM_PORT_RAW:
            LOG(LOG_PRINT, "uart from port raw connect, uart%u <- port%u", cfg.src, cfg.dst);
            ret = uart_from_port_raw(cfg.src, cfg.dst);
            break;
        case PORT_FROM_UART_RAW:
            LOG(LOG_PRINT, "port from uart raw connect, port%u <- uart%u", cfg.src, cfg.dst);
            ret = port_from_uart_raw(cfg.src, cfg.dst);
            break;
        case PORT_FROM_PORT_RAW:
            LOG(LOG_PRINT, "port from port raw connect, port%u <- port%u", cfg.src, cfg.dst);
            ret = port_from_port_raw(cfg.src, cfg.dst);
            break;
        default:
            ret = -EINVAL;
            LOG(LOG_ERROR, UART_CONNECTOR_MODULE_NAME "set_uart_connect: mode(%u) invalid", cfg.mode);
            break;
    }

    return ret;
}

static s32 set_uart_connect_cfg(unsigned long arg)
{
    struct uart_connect_cfg cfg = { 0 };
    unsigned long irqflags = 0;
    s32 ret = 0;

    dump_uart_connect_info("before config");

    if (copy_from_user(&cfg, (void *)(uintptr_t)arg, sizeof(struct uart_connect_cfg))) {
        LOG(LOG_ERROR, UART_CONNECTOR_MODULE_NAME "set_uart_connect copy_from_user err");
        return -EFAULT;
    }

    spin_lock_irqsave(&g_uart_connector.lock, irqflags);
    ret = set_uart_connect_mode(cfg);
    spin_unlock_irqrestore(&g_uart_connector.lock, irqflags);

    dump_uart_connect_info("after config");

    return ret;
}

/* 恢复默认连接状态 */
static s32 uart_connect_reset(void)
{
    unsigned long irqflags = 0;

    spin_lock_irqsave(&g_uart_connector.lock, irqflags);
    lp_subsys_reg_write(UART_SEL_REG_OFFSET_BASE, UART_CONNECT_UART_SEL0_REG_RST_VAL);
    lp_subsys_reg_write(UART_SEL_REG_OFFSET_BASE + WORD_TO_BYTES_CNT, UART_CONNECT_UART_SEL1_REG_RST_VAL);
    lp_subsys_reg_write(UART_SEL_REG_OFFSET_BASE + WORD_TO_BYTES_CNT * 0x2, UART_CONNECT_UART_SEL2_REG_RST_VAL);
    lp_subsys_reg_write(PORT_SEL_REG_OFFSET_BASE, UART_CONNECT_PORT_SEL0_REG_RST_VAL);
    lp_subsys_reg_write(PORT_SEL_REG_OFFSET_BASE + WORD_TO_BYTES_CNT, UART_CONNECT_PORT_SEL1_REG_RST_VAL);
    lp_subsys_reg_write(PORT_SEL_REG_OFFSET_BASE + WORD_TO_BYTES_CNT * 0x2, UART_CONNECT_PORT_SEL2_REG_RST_VAL);

    /* Enable all port & uart */
    lp_subsys_reg_write(UART_PORT_ENABLE_REG_OFFSET, UART_CONNECT_ENABLE_REG_RST_VAL);
    spin_unlock_irqrestore(&g_uart_connector.lock, irqflags);

    return 0;
}

static s32 uart_get_connect_info(unsigned long arg)
{
    u32 reg_val[UART_CTRL_CNT] = { 0 };
    unsigned long irqflags = 0;
    s32 i;

    spin_lock_irqsave(&g_uart_connector.lock, irqflags);
    for (i = 0; i < UART_CTRL_CNT; i++) {
        lp_subsys_reg_read(UART_SEL_REG_OFFSET_BASE + i * WORD_TO_BYTES_CNT, &reg_val[i]);
    }
    spin_unlock_irqrestore(&g_uart_connector.lock, irqflags);
    return copy_to_user((void *)(uintptr_t)arg, reg_val, sizeof(reg_val));
}

static s32 port_get_connect_info(unsigned long arg)
{
    u32 reg_val[UART_CTRL_CNT] = { 0 };
    unsigned long irqflags = 0;
    s32 i;

    spin_lock_irqsave(&g_uart_connector.lock, irqflags);
    for (i = 0; i < UART_CTRL_CNT; i++) {
        lp_subsys_reg_read(PORT_SEL_REG_OFFSET_BASE + i * WORD_TO_BYTES_CNT, &reg_val[i]);
    }
    spin_unlock_irqrestore(&g_uart_connector.lock, irqflags);
    return copy_to_user((void *)(uintptr_t)arg, reg_val, sizeof(reg_val));
}

/*****************************************************************************
 函 数 名  : uart_connect_ioctl
 功能描述  : 设备操作接口函数
 输入参数  : struct file *pfile：UART互联设备文件file结构体指针
            u32 cmd：ioctl命令号
            unsigned long arg：ioctl命令参数
 输出参数  : 无
 返 回 值  : s32
*****************************************************************************/
static long uart_connect_ioctl(struct file *pfile, u32 cmd, unsigned long arg)
{
    s32 ret;

    switch (cmd) {
        case SET_UART_CONNECT: /* 控制器和控制器相连 */
            ret = set_uart_connect_cfg(arg);
            break;
        case GET_UART_CONNECT_INFO: /* 获取寄存器的信息 */
            ret = uart_get_connect_info(arg);
            break;
        case GET_PORT_CONNECT_INFO:
            ret = port_get_connect_info(arg);
            break;
        case GET_HOST_BAUDRATE_INFO:
            ret = host_uart_get_info(arg);
            break;
        case RESET_UART_CONNECT:
            ret = uart_connect_reset();
            break;
        default:
            LOG(LOG_ERROR, UART_CONNECTOR_MODULE_NAME "ioctl: param cmd(0x%x) invalid", cmd);
            return -EINVAL;
    }

    /*
     * Since GET_HOST_BAUDRATE_INFO may be called repeatedly
     * before host initializes host uart
     * We don't print the error when cmd is GET_HOST_BAUDRATE_INFO
     */
    if (ret && (cmd != GET_HOST_BAUDRATE_INFO)) {
        LOG(LOG_ERROR, UART_CONNECTOR_MODULE_NAME "ioctl cmd(0x%x) error %d", cmd, ret);
    }

    return ret;
}

/* 文件操作结构体 */
const struct file_operations g_uart_connect_fops = {
    .owner = THIS_MODULE,
    .unlocked_ioctl = uart_connect_ioctl
};

static s32 uart_espi_inused(void)
{
    s32 pch_proto = bdinfo_get_host_pchproto();

    return (pch_proto == BDINFO_HOST_PCHPROTO_ESPI) ? 1 : 0;
}

static s32 host_uart_reg_remap(void)
{
    resource_size_t reg_off;

    LOG(LOG_INFO, "Host_uart use %s!", uart_espi_inused() ? "eSPI" : "LPC");

    reg_off = (uart_espi_inused() ? HOST_UART_ESPI_BAUD_REG : HOST_UART_LPC_BAUD_REG);
    g_uart_connector.huart_baud_reg = ioremap(reg_off, HOST_UART_REG_SIZE);
    if (g_uart_connector.huart_baud_reg == NULL) {
        LOG(LOG_ERROR, UART_CONNECTOR_MODULE_NAME "Failed to init c80 baud reg access");
        return -ENOMEM;
    }

    g_uart_connector.huart_espi1_baud_reg = ioremap(HOST_UART_ESPI1_BAUD_REG, HOST_UART_REG_SIZE);
    if (g_uart_connector.huart_espi1_baud_reg == NULL) {
        LOG(LOG_ERROR, UART_CONNECTOR_MODULE_NAME "Failed to init c80 espi1 baud reg access");
        goto err_leave;
    }

    return 0;

err_leave:
    if (g_uart_connector.huart_baud_reg) {
        iounmap((void __iomem *)(g_uart_connector.huart_baud_reg));
        g_uart_connector.huart_baud_reg = NULL;
    }

    return -ENOMEM;
}

static void host_uart_reg_unmap(void)
{
    if (g_uart_connector.huart_baud_reg) {
        iounmap((void __iomem *)(g_uart_connector.huart_baud_reg));
        g_uart_connector.huart_baud_reg = NULL;
    }

    if (g_uart_connector.huart_espi1_baud_reg) {
        iounmap((void __iomem *)(g_uart_connector.huart_espi1_baud_reg));
        g_uart_connector.huart_espi1_baud_reg = NULL;
    }
}

/*****************************************************************************
 函 数 名  : uart_connect_init
 功能描述  : 串口互连模块初始化函数
 输入参数  : void
 输出参数  : 无
 返 回 值  : 成功返回0，否则返回错误码
*****************************************************************************/
static s32 __init uart_connect_init(void)
{
    s32 ret;

    ret = host_uart_reg_remap();
    if (ret) {
        return ret;
    }

    spin_lock_init(&g_uart_connector.lock);

    /* 创建设备 */
    ret = comm_init_dev(&g_uart_connector.cdev, &g_uart_connect_fops, "uart_connect");
    if (ret) {
        LOG(LOG_ERROR, UART_CONNECTOR_MODULE_NAME "Failed to init dev %d", ret);
        goto err_leave;
    }

    LOG(LOG_INFO, UART_CONNECTOR_MODULE_NAME "uart_connect_init success");

    return 0;
err_leave:
    host_uart_reg_unmap();

    return ret;
}

/*****************************************************************************
 函 数 名  : uart_connect_exit
 功能描述  : 驱动卸载函数
 输入参数  : void
 输出参数  : 无
 返 回 值  : void __exit
*****************************************************************************/
static void __exit uart_connect_exit(void)
{
    comm_cleanup_dev(&g_uart_connector.cdev);
    host_uart_reg_unmap();
    LOG(LOG_INFO, UART_CONNECTOR_MODULE_NAME "uart_connect_exit success!");
}

module_init(uart_connect_init);
module_exit(uart_connect_exit);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("uart connect driver");