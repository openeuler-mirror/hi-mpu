// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * cpld linux kernel interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <asm/io.h>
#include <linux/mm.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/types.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/semaphore.h>
#include <linux/slab.h>
#include <linux/vmalloc.h>
#include <linux/interrupt.h>
#include <linux/of_irq.h>
#include <linux/of_address.h>
#include <linux/wait.h>
#include <linux/uaccess.h>
#include "comm_knl_api.h"
#include "hispi_usr_api.h"
#include "../../spi/spi_3095/spi_ubmc/spi_api.h"
#include "../../timer/timer.h"
#include "../../jlc/jlc_3095/jlc.h"
#include "../../local_bus/local_bus_ker.h"
#include "cpld_usr_api.h"
#include "cpld_ker.h"

static cdev_st *g_cpld_dev = NULL;
static void __iomem *g_cpld_ioaddr = NULL;

static struct CPLD_CORE_CALLBACK *g_cpld_core_callback = NULL;

/* cpld的文件信息 */
static struct load_file_t g_user_file_start;

/* 高精度定时 */
static u8 g_timer_timeout = 0;
static wait_queue_head_t g_timer_wait_queue;
static struct hisi_timer *g_timer;

/* 记录文件已经加载的长度 */
static unsigned long g_load_length = 0;

/* cpld升级互斥 */
DECLARE_MUTEX(write_cpld_sem);

/* 记录CPLD当前是否在进行写操作 */
static u8 g_write_cpld_flag = 0;

/* 升级配置参数标志 */
static u8 g_simulate_jtag_supported = 0;
static u8 g_cpld_hdd_update_support = 0;

static u8 g_hdd_tck_bit = 0;
static u8 g_hdd_tms_bit = 0;
static u8 g_hdd_tdi_bit = 0;
static u8 g_hdd_tdo_bit = 0;
static u16 g_hdd_update_reg_addr = 0;

static u32 g_spi_ctrl = 0;
static u32 g_spi_cs = 0;

static volatile u16 g_tms_last = 0;
static volatile u16 g_tdi_last = 0;

/*****************************************************************************
 函 数 名  : register_cpld_core_callback
 功能描述  : cpld框架层所需的功能函数，置接口于此，由功能模块注册上来
 修改历史      :
  1.日    期   : 2023年8月7日
*****************************************************************************/
void register_cpld_core_callback(struct CPLD_CORE_CALLBACK *cpld_core_functions)
{
    g_cpld_core_callback = cpld_core_functions;

    return;
}
EXPORT_SYMBOL_GPL(register_cpld_core_callback);

void cpld_write_reg(u8 reg, u8 val)
{
    iowrite8(val, g_cpld_ioaddr + reg);

    return;
}
EXPORT_SYMBOL_GPL(cpld_write_reg);

u8 cpld_read_reg(u8 reg)
{
    return (u8)ioread8(g_cpld_ioaddr + reg);
}
EXPORT_SYMBOL_GPL(cpld_read_reg);

/* 释放用于保存升级vme文件的空间 */
static void cpld_release_sw_res(void)
{
    g_load_length = 0;

    if (g_user_file_start.data != NULL) {
        vfree(g_user_file_start.data);
        g_user_file_start.data = NULL;
    }

    return;
}

/* 升级过程互斥 */
static s8 cpld_start_write(void)
{
    s8 ret;

    down(&write_cpld_sem);
    ret = (s8)g_write_cpld_flag;
    g_write_cpld_flag = 1;
    up(&write_cpld_sem);

    return ret;
}

static void cpld_end_write(void)
{
    down(&write_cpld_sem);
    g_write_cpld_flag = 0;
    up(&write_cpld_sem);

    return;
}

/*****************************************************************************
 函 数 名  : cpld_sleep_hitimer
 功能描述  : 利用Hi1711芯片的timer5来实现高精度的延迟
 修改历史      :
  1.日    期   : 2018年5月17日
    修改内容   : 新生成函数
*****************************************************************************/
static s32 cpld_sleep_hitimer(u32 us)
{
    /* udelay(us);原来使用udelay 报softup22s */
    hisi_timer_prediv prediv = TIMER_NO_PREDIV;
    hisi_timer_cnt_sz cnt_sz = TIMER_CNT_64BIT;
    hisi_timer_mode mode = TIMER_ONESHOT;
    u64 regval = us;
    u32 val_l;
    u32 val_h;

    /* asic 100Mtimer5的精度(1000转换计算)为10ns，注意这里不要用uint64_t来做除法，否则编译出来的驱动加载不了 */
    regval = regval * (1000 / TIMER_ACCURACY);
    /* 取低32位 */
    val_h = (u32)(regval >> 32);
    val_l = (u32)regval;
    (void)g_timer->ops->set_load_value(g_timer, val_l, val_h);
    (void)g_timer->ops->set_timer_ctrl(g_timer, mode, prediv, cnt_sz);
    (void)g_timer->ops->enable_irq(g_timer);

    (void)g_timer->ops->start(g_timer);
    wait_event(g_timer_wait_queue, g_timer_timeout);
    g_timer_timeout = 0;

    return 0;
}

static void cpld_timer_irq_handler(struct hisi_timer *hitimer)
{
    g_timer_timeout = 1;
    wake_up(&g_timer_wait_queue);

    return;
}

/*****************************************************************************
 isp functions for cpld upgrade
 功能描述  : cpld框架层将选择好的升级方式所用升级函数包装传递给功能模块
 修改历史      :
  1.日    期   : 2023年8月7日
*****************************************************************************/
struct ISP_FUNCTION g_isp_functions = {
    .cpld_port_init = 0,
    .cpld_port_release = 0,
    .set_tms = 0,
    .set_tck = 0,
    .set_tdi = 0,
    .set_trst = 0,
    .get_tdo = 0,
    .sclock = 0,
    .cpld_sleep = cpld_sleep_hitimer
};

static u32 get_current_bus_id(void)
{
    u32 c_bus_id = 0;
    u32 t_com_id;

    /* 不使用新结构的busid参数,使用组件id转换 */
    t_com_id = (u32)g_user_file_start.component_id;
    if (t_com_id == UPGRADE_JLC1_CPLD) {
        c_bus_id = 1;
    }

    return c_bus_id;
}

/* 包装四种升级方式对应的模拟JTAG函数 */
/* 背板LocalBus接口函数 */
static u8 cpld_hdd_write_jtag_signal(u8 value, u8 signal)
{
    u8 ret_val;

    ret_val = readb(g_cpld_ioaddr + g_hdd_update_reg_addr);
    ret_val = value ? (ret_val | (1 << signal)) : (ret_val & (~(1 << signal)));
    writeb(ret_val, g_cpld_ioaddr + g_hdd_update_reg_addr);

    return ret_val;
}

static void set_tms_hdd_backplane(u8 value)
{
    (void)cpld_hdd_write_jtag_signal(value, g_hdd_tms_bit);
}

static void set_tck_hdd_backplane(u8 value)
{
    (void)cpld_hdd_write_jtag_signal(value, g_hdd_tck_bit);
}

static void set_tdi_hdd_backplane(u8 value)
{
    (void)cpld_hdd_write_jtag_signal(value, g_hdd_tdi_bit);
}

static u8 get_tdo_hdd_backplane(void)
{
    u8 ret_val;
    ret_val = readb(g_cpld_ioaddr + g_hdd_update_reg_addr) & (1 << g_hdd_tdo_bit) ? 0x01 : 0x00;
    return ret_val;
}

/* 背板spi接口函数 */
static s32 cpld_spi_write_jtag_signal(u8 value, u8 signal)
{
    u8 wr_cmd[SPI_UPGRADE_WR_CMD_LEN] = { 0x2, 0, g_hdd_update_reg_addr, 0 };
    u8 rd_cmd[SPI_UPGRADE_RD_CMD_LEN] = { 0x3, 0, g_hdd_update_reg_addr };
    dev_spi_id spi_info;
    u8 ret_val;
    s32 ret;

    /* 先读后写,避免修改cpld寄存器原有的值 */
    spi_info.cs_id = g_spi_cs;
    spi_info.ctrl_id = g_spi_ctrl;
    ret = kernspi_read_data(&spi_info, rd_cmd, SPI_UPGRADE_RD_CMD_LEN, &ret_val, 1);
    if (ret) {
        LOG(LOG_ERROR, "spi read fail");
        return ret;
    }

    /* 填充需要写入的值,后发起写命令 */
    ret_val = value ? (ret_val | (1 << signal)) : (ret_val & (~(1 << signal)));
    wr_cmd[SPI_UPGRADE_WR_CMD_LEN - 1] = ret_val;
    ret = kernspi_write_data(&spi_info, wr_cmd, SPI_UPGRADE_WR_CMD_LEN);
    if (ret) {
        LOG(LOG_ERROR, "spi write fail");
    }

    return ret;
}

static void set_tms_spi_backplane(u8 value)
{
    (void)cpld_spi_write_jtag_signal(value, g_hdd_tms_bit);
}

static void set_tck_spi_backplane(u8 value)
{
    (void)cpld_spi_write_jtag_signal(value, g_hdd_tck_bit);
}

static void set_tdi_spi_backplane(u8 value)
{
    (void)cpld_spi_write_jtag_signal(value, g_hdd_tdi_bit);
}

static u8 get_tdo_spi_backplane(void)
{
    u8 rd_cmd[SPI_UPGRADE_RD_CMD_LEN] = { 0x3, 0, g_hdd_update_reg_addr };
    dev_spi_id spi_info;
    u8 ret_val;
    s32 ret;

    spi_info.cs_id = g_spi_cs;
    spi_info.ctrl_id = g_spi_ctrl;
    ret = kernspi_read_data(&spi_info, rd_cmd, SPI_UPGRADE_RD_CMD_LEN, &ret_val, 1);
    if (ret) {
        LOG(LOG_ERROR, "get tdo read fail");
        return 0;
    }

    return ret_val & (1 << g_hdd_tdo_bit) ? 1 : 0;
}

static void set_trst_simulate(u8 value)
{
    return;
}

/* JLC接口函数 */
static void set_tms_jtag_fpga_mode1(u8 value)
{
    g_tms_last = value;

    return;
}

static void set_tdi_jtag_fpga_mode1(u8 value)
{
    g_tdi_last = value;

    return;
}

static void set_trst_jtag_fpga(u8 value)
{
    return;
}

static void set_tck_jtag_fpga(u8 value)
{
    return;
}

static u8 get_tdo_jtag_fpga(void)
{
    u32 tdo_val = 0;
    u8 ret_val;
    
    (void)jlc_std_get_tdo(get_current_bus_id(), &tdo_val);
    ret_val = (tdo_val == 0) ? 0x00 : 0x01;
    return ret_val;
}

static s32 cpld_port_init_jtag_fpga(void)
{
    return jlc_std_init_mode1_manual(get_current_bus_id());
}

static s32 cpld_port_exit_jtag_fpga(void)
{
    return jlc_std_exit(get_current_bus_id());
}

/*********************************************************************************
* sclock
*
* Apply a pulse to TCK.
*
* This function is located here so that users can modify to slow down TCK if
* it is too fast (> 25MHZ). Users can change the IdleTime assignment from 0 to
* 1, 2... to effectively slowing down TCK by half, quarter...
*
*********************************************************************************/
static void sclock_jtag_fpga_mode1(void)
{
    jlc_clear_tdo_before_send(get_current_bus_id());
    jlc_std_set_tms(g_tms_last, get_current_bus_id());
    jlc_std_set_tdi(g_tdi_last, get_current_bus_id());
    jlc_wait_send_finish(get_current_bus_id());

    return;
}

static void sclock_normal(void)
{
    u16 idle_time = SCLOCK_NORMAL_IDLE_TIME;
    u16 idle_index;

    for (idle_index = 0; idle_index < idle_time; idle_index++) {
        g_isp_functions.set_tck(1);
    }

    for (idle_index = 0; idle_index < idle_time; idle_index++) {
        g_isp_functions.set_tck(0);
    }

    return;
}

/*****************************************************************************
 函 数 名  : isp_function_select
 功能描述  : 根据select选择CPLD升级函数
 输入参数  : char select
 输出参数  : 无
 返 回 值  : 0成功，-1表示不支持select对应的固件升级

 修改历史      :
  1.日    期   : 2011年3月21日
    修改内容   : 新生成函数
*****************************************************************************/
static void mainboard_upgrade_select(void)
{
    g_isp_functions.cpld_port_init = cpld_port_init_mainboard;
    g_isp_functions.cpld_port_release = cpld_port_exit_mainboard;
    g_isp_functions.get_tdo = get_tdo_mainboard;
    g_isp_functions.set_tck = set_tck_mainboard;
    g_isp_functions.set_tdi = set_tdi_mainboard;
    g_isp_functions.set_tms = set_tms_mainboard;
    g_isp_functions.set_trst = set_trst_simulate;
    g_isp_functions.sclock = sclock_normal;

    return;
}

static void hdd_backplane_upgrade_select(void)
{
    g_isp_functions.cpld_port_init = NULL;
    g_isp_functions.cpld_port_release = NULL;
    g_isp_functions.get_tdo = get_tdo_hdd_backplane;
    g_isp_functions.set_tck = set_tck_hdd_backplane;
    g_isp_functions.set_tdi = set_tdi_hdd_backplane;
    g_isp_functions.set_tms = set_tms_hdd_backplane;
    g_isp_functions.set_trst = set_trst_simulate;
    g_isp_functions.sclock = sclock_normal;

    return;
}

static void jtag_fpga_upgrade_select(void)
{
    g_simulate_jtag_supported = 1;
    g_isp_functions.cpld_port_init = cpld_port_init_jtag_fpga;
    g_isp_functions.cpld_port_release = cpld_port_exit_jtag_fpga;
    g_isp_functions.get_tdo = get_tdo_jtag_fpga;
    g_isp_functions.set_tck = set_tck_jtag_fpga;
    g_isp_functions.set_tdi = set_tdi_jtag_fpga_mode1;
    g_isp_functions.set_tms = set_tms_jtag_fpga_mode1;
    g_isp_functions.set_trst = set_trst_jtag_fpga;
    g_isp_functions.sclock = sclock_jtag_fpga_mode1;

    return;
}

static void spi_backplane_upgrade_select(void)
{
    g_isp_functions.cpld_port_init = NULL;
    g_isp_functions.cpld_port_release = NULL;
    g_isp_functions.get_tdo = get_tdo_spi_backplane;
    g_isp_functions.set_tck = set_tck_spi_backplane;
    g_isp_functions.set_tdi = set_tdi_spi_backplane;
    g_isp_functions.set_tms = set_tms_spi_backplane;
    g_isp_functions.set_trst = set_trst_simulate;
    g_isp_functions.sclock = sclock_normal;

    return;
}

static s32 isp_function_select(u8 select)
{
    s32 ret = 0;

    if (!g_cpld_core_callback || !g_cpld_core_callback->isp_function_init) {
        LOG(LOG_ERROR, "cpld core callback function pointer isp_function_init is NULL!");
        return -EFAULT;
    }

    switch (select) {
        case UPGRADE_MAINBOARD_CPLD:
            if (!cpld_mainboard_support_get()) {
                LOG(LOG_ERROR, "This component does not support online upgrade\n");
                return -EINVAL;
            }

            mainboard_upgrade_select();
            break;

        case UPGRADE_HDD_BACKPLANE_CPLD:
            if (!g_cpld_hdd_update_support) {
                LOG(LOG_ERROR, "This component does not support online upgrade\n");
                return -EINVAL;
            }

            hdd_backplane_upgrade_select();
            break;

        /* 对应cpmpentid */
        case UPGRADE_JLC0_CPLD:
        case UPGRADE_JLC1_CPLD:
            jtag_fpga_upgrade_select();
            break;

        case UPGRADE_SPI_CPLD:
            spi_backplane_upgrade_select();
            break;

        default:
            LOG(LOG_ERROR, "unknown component(0x%x)!", select);
            ret = -EINVAL;
            break;
    }

    g_cpld_core_callback->isp_function_init(&g_isp_functions, g_simulate_jtag_supported);

    return ret;
}

/*****************************************************************************
 函 数 名  : cpld_lattice_update_process
 功能描述  : cpld尾片数据的真实升级处理
*****************************************************************************/
static s32 cpld_lattice_update_process(u32 data_slice_flag)
{
    s32 ret = 0;

    /* 尾片数据 */
    if (data_slice_flag & CPLD_FILE_END_LOAD_FLAG) {
        /* 校验文件的长度和开始加载时传输的文件长度是否一致 */
        if (g_load_length != g_user_file_start.file_length) {
            cpld_release_sw_res();
            LOG(LOG_ERROR, "cpld load_len(0x%x) file_len(0x%x) isn't right!",
                g_load_length, g_user_file_start.file_length);
            return -EINVAL;
        }

        /* 初始化cpld厂家的回调函数 */
        if (isp_function_select((u8)g_user_file_start.component_id)) {
            LOG(LOG_ERROR, "cpld init function failed!");
            cpld_release_sw_res();
            return -EINVAL;
        }

        /* 硬件资源初始化 */
        if (g_isp_functions.cpld_port_init && g_isp_functions.cpld_port_init()) {
            LOG(LOG_ERROR, "cpld init resource failed!");
            cpld_release_sw_res();
            return -EFAULT;
        }

        /* 实现VME文件的加载 */
        ret = (s32)g_cpld_core_callback->isp_vm(g_user_file_start.data, g_user_file_start.file_length);
        /* 硬件资源释放 */
        if (g_isp_functions.cpld_port_release && g_isp_functions.cpld_port_release()) {
            LOG(LOG_ERROR, "cpld release resource failed!");
            ret = -EFAULT;
        }

        /* 释放软件资源 */
        cpld_release_sw_res();
    }

    return ret;
}

/*****************************************************************************
 函 数 名  : cpld_std_load_lattice
 功能描述  :
 输入参数  : struct load_file_t *user_file
 输出参数  : 无
 返 回 值  : int
 调用函数  :
 被调函数  :
 说    明  : 命令下发不断拷贝数据，所有数据拷贝完成后，开始升级

 修改历史      :
  1.日    期   : 2018年5月30日
    修改内容   : 新生成函数

*****************************************************************************/
static s32 cpld_std_load_lattice(const void __user *arg, u32 cmd)
{
    struct load_file_t user_file = { 0 };
    s32 ret;

    if (copy_from_user((u8 *)&user_file, (u8 __user *)arg, sizeof(struct load_file_t))) {
        LOG(LOG_ERROR, "load lattice copy_from_user failed!");
        return -EFAULT;
    }

    /* flag标识位: 低三位有效, 且bit位1时生效.
       bit0:开始标识; bit1:继续记载标识; bit2:结束加载标识. */
    if ((((user_file.flag & CPLD_FILE_START_LOAD_FLAG) != 0) && ((user_file.flag & CPLD_FILE_IN_LOAD_FLAG) != 0)) ||
        (((user_file.flag & CPLD_FILE_IN_LOAD_FLAG) != 0) && ((user_file.flag & CPLD_FILE_END_LOAD_FLAG) != 0)) ||
        ((user_file.flag & CPLD_FILE_LOAD_FLAG) == 0)) {
        LOG(LOG_ERROR, "load flag(0x%x) is inval!", user_file.flag);
        return -EINVAL;
    }

    /* 首片数据 */
    if (user_file.flag & CPLD_FILE_START_LOAD_FLAG) {
        if (CPLD_FILE_LEN < user_file.file_length) {
            LOG(LOG_ERROR, "file length(0x%x) is inval!", user_file.file_length);
            return -EINVAL;
        }

        /* 初始化数据 */
        cpld_release_sw_res();
        /* 拷贝数据 */
        (void)memcpy_s(&g_user_file_start, sizeof(struct load_file_t), &user_file, sizeof(struct load_file_t));

        /* 分配数据空间 */
        g_user_file_start.data = (u8 *)vmalloc(g_user_file_start.file_length);
        if (g_user_file_start.data == NULL) {
            LOG(LOG_ERROR, "cpld vmalloc mem failed!");
            return -ENOMEM;
        }

        if (memset_s(g_user_file_start.data, g_user_file_start.file_length, 0, g_user_file_start.file_length)) {
            return -ENOMEM;
        }
    }

    /* 判断数据buff是否已分配 */
    if (g_user_file_start.data == NULL) {
        cpld_release_sw_res();
        LOG(LOG_ERROR, "cpld data buff is NULL.");
        return -EINVAL;
    }

    /* 判断数据长度是否正确 */
    if (g_load_length + user_file.block_length > g_user_file_start.file_length) {
        cpld_release_sw_res();
        LOG(LOG_ERROR, "cpld block_length(0x%x) is inval: load_length(0x%x) file_length(0x%x)!",
            user_file.block_length, g_load_length, g_user_file_start.file_length);
        return -EINVAL;
    }

    /* 拷贝文件数据到数据buffer中 */
    if (copy_from_user(g_user_file_start.data + g_load_length, user_file.data, user_file.block_length)) {
        cpld_release_sw_res();
        LOG(LOG_ERROR, "cpld copy file_data from user failed!");
        return -EINVAL;
    }

    /* 记录已经加载的文件长度 */
    g_load_length += user_file.block_length;
    ret = cpld_lattice_update_process(user_file.flag);

    return ret;
}

/*****************************************************************************
 函 数 名  : cpld_std_load
 功能描述  : 支持通道选择
 输入参数  : void __user * arg
 输出参数  : 无
 返 回 值  : int
 调用函数  :
 被调函数  :

 修改历史      :
  1.日    期   : 2018年5月30日
    修改内容   : 新生成函数

*****************************************************************************/
static s32 cpld_std_load(const void __user *arg, u32 cmd)
{
    struct load_file_t user_file = { 0 };
    s32 ret;

    if (!g_cpld_core_callback || !g_cpld_core_callback->isp_vm) {
        LOG(LOG_ERROR, "cpld core callback function pointer isp_vm is NULL!");
        return -EFAULT;
    }

    if (arg == NULL) {
        LOG(LOG_ERROR, "cpld_load arg is NULL!");
        return -EINVAL;
    }

    if (copy_from_user((u8 *)&user_file, (u8 __user *)arg, sizeof(struct load_file_t))) {
        LOG(LOG_ERROR, "cpld_load copy_from_user failed!");
        return -EFAULT;
    }

    switch (user_file.product_id) {
        case LATTICE_PRODUCT_ID:
            ret = cpld_std_load_lattice(arg, cmd);
            break;
        default:
            LOG(LOG_ERROR, "product_id(0x%x) isn't support!", user_file.product_id);
            ret = -EINVAL;
            break;
    }

    return ret;
}

/*****************************************************************************
 函 数 名  : cpld_set_update_reg
 功能描述  :
 输入参数  : void __user * arg
 输出参数  : 无
 返 回 值  : int
 调用函数  :
 被调函数  :

 修改历史      :
  1.日    期   : 2018年5月30日
    修改内容   : 新生成函数

*****************************************************************************/
static s32 cpld_set_update_reg(const void __user *arg)
{
    struct cpld_update_reg_cfg_t reg_cfg;

    if (copy_from_user(&reg_cfg, (void __user *)arg, sizeof(reg_cfg))) {
        LOG(LOG_ERROR, "copy_from_user fail!");
        return -EFAULT;
    }

    g_hdd_update_reg_addr = reg_cfg.reg_offset;
    g_hdd_tck_bit = reg_cfg.tck_bit;
    g_hdd_tms_bit = reg_cfg.tms_bit;
    g_hdd_tdi_bit = reg_cfg.tdi_bit;
    g_hdd_tdo_bit = reg_cfg.tdo_bit;
    g_cpld_hdd_update_support = 1;

    return 0;
}

/*****************************************************************************
 函 数 名  : cpld_set_jlc_mode
 功能描述  : cpld 设置jlc模式
 输入参数  : void __user * arg
 输出参数  : 无
 返 回 值  : int
 调用函数  :
 被调函数  :

 修改历史      : 原有代码没有该命令，与接口文档对齐增加
  1.日    期   : 2019年3月5日
    修改内容   : 新生成函数

*****************************************************************************/
static s32 cpld_jlc_set_mode(const void __user *arg, u32 cmd)
{
    jlc_mode_info_s jlc_mode;

    if (copy_from_user(&jlc_mode, (void __user *)arg, sizeof(jlc_mode))) {
        LOG(LOG_ERROR, "copy_from_user fail!");
        return -EFAULT;
    }

    return jlc_set_mode(jlc_mode);
}

/*****************************************************************************
 函 数 名  : jlc_cmd_set_reset_mode
 功能描述  : cpld 设置jlc复位解复位
 输入参数  : void __user * arg
 输出参数  : 无
 返 回 值  : int
 调用函数  :
 被调函数  :

 修改历史      : 原有代码没有该命令，与接口文档对齐增加

*****************************************************************************/
static s32 jlc_cmd_set_reset_mode(const void __user *arg, u32 cmd)
{
    u32 mode;

    if (copy_from_user(&mode, (void __user *)arg, sizeof(mode))) {
        LOG(LOG_ERROR, "copy_from_user fail!");
        return -EFAULT;
    }

    return jlc_set_reset_mode(mode);
}

/*****************************************************************************
 函 数 名  : jlc_cmd_set_clockgate_mode
 功能描述  : cpld 设置jlc时钟门控开关
 输入参数  : void __user * arg
 输出参数  : 无
 返 回 值  : int
 调用函数  :
 被调函数  :

 修改历史      : 原有代码没有该命令，与接口文档对齐增加

*****************************************************************************/

static s32 jlc_cmd_set_clockgate_mode(const void __user *arg, u32 cmd)
{
    u32 mode;

    if (copy_from_user(&mode, (void __user *)arg, sizeof(mode))) {
        LOG(LOG_ERROR, "copy_from_user fail!");
        return -EFAULT;
    }

    return jlc_set_clockgate_mode(mode);
}

/*****************************************************************************
 函 数 名  : jlc_cmd_set_tck_freq
 功能描述  : cpld 设置jlc TCK频率配置
 输入参数  : void __user * arg
 输出参数  : 无
 返 回 值  : int
 调用函数  :
 被调函数  :

 修改历史      : 原有代码没有该命令，与接口文档对齐增加

*****************************************************************************/

static s32 jlc_cmd_set_tck_freq(const void __user *arg, u32 cmd)
{
    u32 tck_freq_div;

    if (copy_from_user(&tck_freq_div, (void __user *)arg, sizeof(tck_freq_div))) {
        LOG(LOG_ERROR, "copy_from_user fail!");
        return -EFAULT;
    }

    return jlc_set_tck_freq(tck_freq_div, get_current_bus_id());
}

/*****************************************************************************
 函 数 名  : jlc_cmd_set_tdo_delay
 功能描述  : cpld 设置jlc支持对输入tdo进行延迟采样
 输入参数  : void __user * arg
 输出参数  : 无
 返 回 值  : int
 调用函数  :
 被调函数  :

 修改历史      : 原有代码没有该命令，与接口文档对齐增加

*****************************************************************************/

static s32 jlc_cmd_set_tdo_delay(const void __user *arg, u32 cmd)
{
    u32 tdo_delay;

    if (copy_from_user(&tdo_delay, (void __user *)arg, sizeof(tdo_delay))) {
        LOG(LOG_ERROR, "copy_from_user fail!");
        return -EFAULT;
    }

    return jlc_set_tdo_dly(tdo_delay, get_current_bus_id());
}

/*****************************************************************************
 函 数 名  : jlc_cmd_set_use_mode
 功能描述  : cpld 设置jlc支持选择工作模式
 输入参数  : void __user * arg
 输出参数  : 无
 返 回 值  : int
 调用函数  :
 被调函数  :

 修改历史      : 原有代码没有该命令，与接口文档对齐增加

*****************************************************************************/

static s32 jlc_cmd_set_use_mode(const void __user *arg, u32 cmd)
{
    u32 use_mode;

    if (copy_from_user(&use_mode, (void __user *)arg, sizeof(use_mode))) {
        LOG(LOG_ERROR, "copy_from_user fail!");
        return -EFAULT;
    }

    return jlc_set_use_mode(use_mode, get_current_bus_id());
}

/*****************************************************************************
 函 数 名  : jlc_cmd_set_tms_auto
 功能描述  : cpld 设置jlc支持自动、手动TMS模式
 输入参数  : void __user * arg
 输出参数  : 无
 返 回 值  : int
 调用函数  :
 被调函数  :

 修改历史      : 原有代码没有该命令，与接口文档对齐增加

*****************************************************************************/

static s32 jlc_cmd_set_tms_auto(const void __user *arg, u32 cmd)
{
    jlc_tms_auto_info_s tms_auto_info;

    if (copy_from_user(&tms_auto_info, (void __user *)arg, sizeof(tms_auto_info))) {
        LOG(LOG_ERROR, "copy_from_user fail!");
        return -EFAULT;
    }

    return jlc_set_tms_auto(tms_auto_info, get_current_bus_id());
}


/*****************************************************************************
 函 数 名  : cpld_update_io_simulate_cfg
 功能描述  : cpld io 模拟升级配置
 修改历史      :
  1.日    期   : 2019年10月30日
    修改内容   : 新生成函数
*****************************************************************************/
static s32 cpld_update_io_simulate_cfg(const void __user *arg, u32 cmd)
{
    s32 ret;

    switch (cmd) {
        case CPLD_CMD_UPDATE_GPIO_CFG:
            ret = cpld_set_update_gpio((const void __user *)arg);
            if (ret) {
                LOG(LOG_ERROR, "cpld cmd(0x%x) cfg update gpio failed(0x%x)!", cmd, ret);
            }
            break;
        case CPLD_CMD_RESET_GPIO_CFG:
            ret = cpld_set_reset_gpio((const void __user *)arg);
            if (ret) {
                LOG(LOG_ERROR, "cpld cmd(0x%x) cfg reset gpio failed(0x%x)!", cmd, ret);
            }
            break;
        case CPLD_CMD_UPDATE_REG_CFG:
            ret = cpld_set_update_reg((const void __user *)arg);
            if (ret) {
                LOG(LOG_ERROR, "cpld cmd(0x%x) cfg update reg failed(0x%x)!", cmd, ret);
            }
            break;
        default:
            LOG(LOG_ERROR, "cpld cmd(0x%x) isn't support!", cmd);
            ret = -ENOTTY;
            break;
    }

    return ret;
}

/*****************************************************************************
 函 数 名  : cpld_device_init
 功能描述  : 设备信息初始化，即用所选组件访问方式扫链，并置所要升级的器件号
*****************************************************************************/
static int cpld_device_init(u8 upgrade_mode, u8 cpld_id)
{
    if (!g_cpld_core_callback || !g_cpld_core_callback->jtag_dev_info_init) {
        LOG(LOG_ERROR, "cpld core callback function pointer jtag_dev_info_init is NULL!");
        return -EFAULT;
    }

    if (cpld_id >= MAX_CPLD_CHAIN_NUM) {
        LOG(LOG_ERROR, "cpld chain num(%u) out of range(0~%d)", cpld_id, MAX_CPLD_CHAIN_NUM - 1);
        return -EINVAL;
    }

    /* 初始化cpld厂家的回调函数 */
    if (isp_function_select((u8)upgrade_mode)) {
        LOG(LOG_ERROR, "cpld init function failed!");
        cpld_release_sw_res();
        return -EINVAL;
    }

    /* 硬件资源初始化 */
    if (g_isp_functions.cpld_port_init && g_isp_functions.cpld_port_init()) {
        LOG(LOG_ERROR, "cpld init resource failed!");
        return -EFAULT;
    }

    g_cpld_core_callback->jtag_dev_info_init(cpld_id);

    return 0;
}

/*****************************************************************************
 函 数 名  : cpld_jlc_get_device_id
 功能描述  : 扫链获取链上器件信息给user
*****************************************************************************/
static int cpld_jlc_get_device_id(const void __user *arg, u32 cmd)
{
    struct JTAGDevice jtag_dev_copy;
    struct cpld_device dev_info;
    s32 ret;
    u32 i;

    if (!g_cpld_core_callback || !g_cpld_core_callback->get_jtag_dev_info) {
        LOG(LOG_ERROR, "cpld core callback function pointer get_jtag_dev_info is NULL!");
        return -EFAULT;
    }

    if (copy_from_user(&dev_info, (void __user *)arg, sizeof(struct cpld_device))) {
        LOG(LOG_ERROR, "copy_from_user fail!");
        return -EFAULT;
    }

    g_user_file_start.component_id = (u32)dev_info.upgrade_mode;

    ret = cpld_device_init(dev_info.upgrade_mode, dev_info.cpld_id);
    if (ret) {
        LOG(LOG_ERROR, "cpld_device_init fail, ret = %d", ret);
        return ret;
    }

    /* 硬件资源释放 */
    if (g_isp_functions.cpld_port_release && g_isp_functions.cpld_port_release()) {
        LOG(LOG_ERROR, "cpld release resource failed!");
    }

    jtag_dev_copy = g_cpld_core_callback->get_jtag_dev_info();
    dev_info.device_count = jtag_dev_copy._chain_device_count;
    LOG(LOG_PRINT, "cpld device cnt(%u)!", dev_info.device_count);
    for (i = 0; i < dev_info.device_count; i++) {
        LOG(LOG_PRINT, "cpld device(%u) id is(%u)!", i, jtag_dev_copy._link_info[i].device_id);
        dev_info.device_id[i] = jtag_dev_copy._link_info[i].device_id;
    }

    ret = copy_to_user((void __user *)arg, &dev_info, sizeof(struct cpld_device));
    if (ret) {
        LOG(LOG_ERROR, "copy_to_user fail, ret = %d", ret);
        ret = -EFAULT;
    }

    return ret;
}

/*****************************************************************************
 函 数 名  : cpld_jlc_set_device_id
 功能描述  : 设置用户选择的所需升级CPLD序号
*****************************************************************************/
static int cpld_jlc_set_device_id(const void __user *arg, u32 cmd)
{
    u32 num;

    if (!g_cpld_core_callback || !g_cpld_core_callback->set_dev_to_upgrade) {
        LOG(LOG_ERROR, "cpld core callback function pointer set_dev_to_upgrade is NULL!");
        return -EFAULT;
    }

    if (copy_from_user(&num, (void __user *)arg, sizeof(u32))) {
        LOG(LOG_ERROR, "copy_from_user fail!");
        return -EFAULT;
    }

    if (num >= MAX_CPLD_CHAIN_NUM) {
        LOG(LOG_ERROR, "cpld chain num(%u) out of range(0~%d)", num, MAX_CPLD_CHAIN_NUM - 1);
        return -EINVAL;
    }

    g_cpld_core_callback->set_dev_to_upgrade(num);

    return 0;
}

/*****************************************************************************
 函 数 名  : cpld_set_spi_cfg
 功能描述  : spi升级片选
*****************************************************************************/
static int cpld_set_spi_cfg(const void __user *arg, u32 cmd)
{
    dev_spi_id spi_info;

    if (copy_from_user(&spi_info, (void __user *)arg, sizeof(dev_spi_id))) {
        LOG(LOG_ERROR, "copy_from_user fail!");
        return -EFAULT;
    }

    g_spi_ctrl = spi_info.ctrl_id;
    g_spi_cs = spi_info.cs_id;

    return 0;
}

/* bypass test functions group */
/* 格式检查 */
static int bypass_data_check(struct bypass_data_info *bypass_data)
{
    if ((bypass_data->buf_len > MAX_BYPASS_DATA_SIZE) || (!bypass_data->buf_len)) {
        LOG(LOG_ERROR, "buf_len(%u) is invalid", bypass_data->buf_len);
        return -EINVAL;
    }

    if ((bypass_data->wr_buf == NULL) || (bypass_data->rd_buf == NULL)) {
        LOG(LOG_ERROR, "wr_buf or rd_buf is NULL");
        return -EINVAL;
    }

    LOG(LOG_PRINT, "current upgrade_mode: %u", bypass_data->upgrade_mode);
    if ((bypass_data->upgrade_mode != UPGRADE_JLC0_CPLD) && (bypass_data->upgrade_mode != UPGRADE_JLC1_CPLD)) {
        LOG(LOG_ERROR, "upgrade_mode is invalid");
        return -EINVAL;
    }

    return 0;
}

/* 不同厂家CPLD指令长度有差异 */
static void cpld_bypass_irbits_get(u32 *ir_bits)
{
    struct JTAGDevice jtag_dev_copy;
    u32 index;

    if (!g_cpld_core_callback || !g_cpld_core_callback->get_jtag_dev_info) {
        LOG(LOG_ERROR, "cpld core callback function pointer get_jtag_dev_info is NULL!");
        return;
    }

    jtag_dev_copy = g_cpld_core_callback->get_jtag_dev_info();

    for (index = 0; index < jtag_dev_copy._chain_device_count; index++) {
        if ((jtag_dev_copy._link_info[index].device_id & UNISCOM_DEVICE_ID) == UNISCOM_DEVICE_ID) {
            *ir_bits += PANGO_JTAG_CMD_LEN;
        } else {
            *ir_bits += OTHER_JTAG_CMD_LEN;
        }
    }
}

/* bypass core function */
static void cpld_bypass_test(struct bypass_data_info *bypass_data, u8 *wr_buf, u8 *rd_buf)
{
    struct JTAGDevice jtag_dev_copy;
    u32 drop_bits_num, tdo_bit, i;
    u8 current_bit, current_index;
    u32 j = 0;

    if (!g_cpld_core_callback || !g_cpld_core_callback->get_jtag_dev_info) {
        LOG(LOG_ERROR, "cpld core callback function pointer get_jtag_dev_info is NULL!");
        return;
    }

    jtag_dev_copy = g_cpld_core_callback->get_jtag_dev_info();
    if (bypass_data->upgrade_mode == UPGRADE_JLC0_CPLD || bypass_data->upgrade_mode == UPGRADE_JLC1_CPLD) {
        drop_bits_num = jtag_dev_copy._chain_device_count;
    } else {
        drop_bits_num = jtag_dev_copy._chain_device_count - 1; /* GPIO模拟jtag场景 */
        g_isp_functions.set_tck(0);
    }

    /* bypass场景TDI输入，TDO最先读到的drop_bits_num个bit需要丢弃掉 */
    for (i = 0; i < (bypass_data->buf_len * BYTE_LEN + drop_bits_num); i++) {
        if (i < bypass_data->buf_len * BYTE_LEN) {
            current_bit = i % BYTE_LEN;
            current_index = (u8)(i / BYTE_LEN);
            g_isp_functions.set_tdi((BIT(current_bit) & wr_buf[current_index]) ? 1 : 0);
        } else {
            g_isp_functions.set_tdi(0);
        }

        g_isp_functions.set_tck(1);
        g_isp_functions.set_tck(0);
        tdo_bit = g_isp_functions.get_tdo();
        if (1 == g_simulate_jtag_supported) {
            g_isp_functions.sclock();
        }

        if (i >= drop_bits_num) {
            current_bit = j % BYTE_LEN;
            current_index = (u8)(j / BYTE_LEN);
            rd_buf[current_index] |= (u8)(tdo_bit << current_bit);
            j++;
        }
    }
}

/* bypass test entry function */
static int jlc_cmd_bypass(const void __user *arg, u32 cmd)
{
    struct bypass_data_info bypass_data;
    u8 wr_buf[MAX_BYPASS_DATA_SIZE] = {0};
    u8 rd_buf[MAX_BYPASS_DATA_SIZE] = {0};
    u32 ir_bits = 0;
    u32 index;
    s32 ret;

    if (!g_cpld_core_callback || !g_cpld_core_callback->goto_state_jtag_dev) {
        LOG(LOG_ERROR, "cpld core callback function pointer goto_state_jtag_dev is NULL!");
        return -EFAULT;
    }

    if (copy_from_user(&bypass_data, (void __user *)arg, sizeof(struct bypass_data_info))) {
        LOG(LOG_ERROR, "copy_from_user failed!");
        return -EFAULT;
    }

    if (bypass_data_check(&bypass_data)) {
        return -EFAULT;
    }

    if (copy_from_user(wr_buf, bypass_data.wr_buf, bypass_data.buf_len)) {
        LOG(LOG_ERROR, "copy_from_user failed");
        return -EFAULT;
    }

    g_user_file_start.component_id = bypass_data.upgrade_mode;
    ret = cpld_device_init(bypass_data.upgrade_mode, bypass_data.cpld_id);
    if (ret) {
        LOG(LOG_ERROR, "cpld_device_init failed, ret = %d", ret);
        return -EFAULT;
    }

    cpld_bypass_irbits_get(&ir_bits);
    g_cpld_core_callback->goto_state_jtag_dev(JTAG_TLR);
    g_cpld_core_callback->goto_state_jtag_dev(JTAG_SIR);
    for (index = 0; index < ir_bits; index++) {
        g_isp_functions.set_tdi(1);
        g_isp_functions.sclock();
    }
    g_cpld_core_callback->goto_state_jtag_dev(JTAG_SDR);
    cpld_bypass_test(&bypass_data, wr_buf, rd_buf);
    g_cpld_core_callback->goto_state_jtag_dev(JTAG_TLR);

    if (g_isp_functions.cpld_port_release && g_isp_functions.cpld_port_release()) { /* 硬件资源释放 */
        LOG(LOG_ERROR, "cpld release resource failed!");
    }

    ret = copy_to_user(bypass_data.rd_buf, (void *)rd_buf, bypass_data.buf_len);
    if (ret) {
        LOG(LOG_ERROR, "copy_to_user failed, ret = %d", ret);
        ret = -EFAULT;
    }

    return ret;
}

/* 用户指定是否开启指令替换 */
static int jlc_cmd_set_bypass_replace(const void __user *arg, u32 cmd)
{
    u8 jtag_bypass_replace_flag;

    if (!g_cpld_core_callback || !g_cpld_core_callback->set_bypass_replace) {
        LOG(LOG_ERROR, "cpld core callback function pointer set_bypass_replace is NULL!");
        return -EFAULT;
    }

    if (copy_from_user(&jtag_bypass_replace_flag, (void __user *)arg, sizeof(u8))) {
        LOG(LOG_ERROR, "copy_from_user fail!");
        return -EFAULT;
    }

    if ((jtag_bypass_replace_flag & 0x01) != jtag_bypass_replace_flag) {
        LOG(LOG_ERROR, "flag(%u) out of range(0~1)", jtag_bypass_replace_flag);
        return -EINVAL;
    }

    g_cpld_core_callback->set_bypass_replace(jtag_bypass_replace_flag);

    return 0;
}

const cpld_cmd_s g_cpld_process[] = {
    {CPLD_CMD_LOAD_CPLD,                       cpld_std_load },
    {CPLD_CMD_RESET,                              cpld_reset },
    {CPLD_CMD_UPDATE_GPIO_CFG,   cpld_update_io_simulate_cfg },
    {CPLD_CMD_RESET_GPIO_CFG,    cpld_update_io_simulate_cfg },
    {CPLD_CMD_UPDATE_REG_CFG,    cpld_update_io_simulate_cfg },
    {JLC_CMD_GET_ID,                  cpld_jlc_get_device_id },
    {JLC_CMD_SET_NUM,                 cpld_jlc_set_device_id },
    {JLC_CMD_SPI_UPDATE_CFG,                cpld_set_spi_cfg },
    {JLC_CMD_SET_MODE,                     cpld_jlc_set_mode },
    {JLC_CMD_BYPASS,                          jlc_cmd_bypass },
    {JLC_CMD_SET_BYPASS_REPLACE,  jlc_cmd_set_bypass_replace },
    {JLC_CMD_SET_RESET_MODE,          jlc_cmd_set_reset_mode },
    {JLC_CMD_SET_CLOCKGATE_MODE,  jlc_cmd_set_clockgate_mode },
    {JLC_CMD_SET_TCK_FREQ,              jlc_cmd_set_tck_freq },
    {JLC_CMD_SET_TDO_DLY,              jlc_cmd_set_tdo_delay },
    {JLC_CMD_SET_USE_MODE,              jlc_cmd_set_use_mode },
    {JLC_CMD_SET_TMS_AUTO,              jlc_cmd_set_tms_auto },
};

/* 由用户cmd 转发处理 */
static int cpld_process(u32 cmd, unsigned long arg)
{
    s32 ret;
    s32 i;

    for (i = 0; i < ARRAY_SIZE(g_cpld_process); i++) {
        if (cmd == g_cpld_process[i].cpld_cmd) {
            ret = g_cpld_process[i].cpld_process_cmd((const void __user *)arg, cmd);
            if (ret) {
                LOG(LOG_ERROR, "set cpld cmd failed(%d)!", ret);
            }
            break;
        }
    }

    if (i == ARRAY_SIZE(g_cpld_process)) {
        LOG(LOG_ERROR, "cpld cmd(0x%x) isn't support!", _IOC_NR(cmd));
        ret = -ENOTTY;
    }

    return ret;
}

/*****************************************************************************
 函 数 名  : cpld_ioctl
 功能描述  : 实现字符设备的ioctl函数
*****************************************************************************/
static long cpld_ioctl(struct file *filp, u32 cmd, unsigned long arg)
{
    long ret;

    /* 检查指令合法性 */
    ret = comm_ioc_parm_check(cmd, (u8 __user *)arg, CPLD_IOC_MAGIC, CPLD_CMD_MAX_NR);
    if (ret) {
        LOG(LOG_ERROR, "cpld cmd(0x%x) ioc parm check failed(%ld)!", _IOC_NR(cmd), ret);
        return ret;
    }

    if (cpld_start_write()) {
        LOG(LOG_ERROR, "cpld cmd(0x%x) is busy!", _IOC_NR(cmd));
        return -EBUSY;
    }

    ret = cpld_process(cmd, arg);

    cpld_end_write();

    return ret;
}

static s32 cpld_mmap(struct file *filp, struct vm_area_struct *vma)
{
    unsigned long phys_addr;
    unsigned long phys_size;
    unsigned long offset;
    unsigned long vm_size;
    s32 ret;

    offset = (vma->vm_pgoff) << PAGE_SHIFT;
    phys_addr = CPLD_REG_BASE_ADDR + offset;

    vm_size = vma->vm_end - vma->vm_start;
    phys_size = CPLD_REG_SIZE - offset;

    /* compare addr */
    if (vm_size > phys_size) {
        LOG(LOG_ERROR, "cpld map_addr error");
        return -EINVAL;
    }

    vm_flags_set(vma, VM_IO);
    vma->vm_page_prot = pgprot_noncached(vma->vm_page_prot);

    /* remap page range */
    ret = remap_pfn_range(vma, vma->vm_start, phys_addr >> PAGE_SHIFT, vm_size, vma->vm_page_prot);
    if (ret) {
        LOG(LOG_ERROR, "cpld remap_page_range error");
    }

    return ret;
}

static const struct file_operations g_cpld_fops = {
    .owner = THIS_MODULE,
    .mmap = cpld_mmap,
    .unlocked_ioctl = cpld_ioctl,
};

static void cpld_release(void)
{
    if (g_cpld_dev) {
        comm_cleanup_dev(g_cpld_dev);
        kfree(g_cpld_dev);
        g_cpld_dev = NULL;
    }

    if (g_timer) {
        hitimer_release(HISITIMER_NO_CPLD, "cpld_timer");
        g_timer = NULL;
    }

    if (g_cpld_ioaddr) {
        iounmap(g_cpld_ioaddr);
        g_cpld_ioaddr = NULL;
    }

    return;
}

static s32 cpld_probe(struct platform_device *pdev)
{
    struct device_node *node = pdev->dev.of_node;
    struct hisi_timer *timer = NULL;
    s32 ret;

    g_cpld_dev = (cdev_st *)kzalloc(sizeof(cdev_st), GFP_KERNEL);
    if (g_cpld_dev == NULL) {
        LOG(LOG_ERROR, "alloc cpld_dev failed!");
        return -ENOMEM;
    }

    ret = comm_init_dev(g_cpld_dev, &g_cpld_fops, DEV_CPLD_KER_NAME);
    if (ret) {
        LOG(LOG_ERROR, "cpld comm_init_dev err(%d)!", ret);
        kfree(g_cpld_dev);
        g_cpld_dev = NULL;
        return ret;
    }

    timer = hitimer_request(HISITIMER_NO_CPLD, "cpld_timer");
    if (timer == NULL) {
        LOG(LOG_ERROR, "Failed to request hitimer");
        ret = -ENODEV;
        goto err_exit;
    }

    (void)timer->ops->register_irq_handler(timer, cpld_timer_irq_handler, NULL);
    (void)timer->ops->debug_on(timer, 0);
    g_timer = timer;

    init_waitqueue_head(&g_timer_wait_queue);

    /* 配置local_bus为8bit位宽 */
    localbus_set_cs_width_offset(LB_CS1, 0, 0);
    /* 通过local_bus连接的主板cpld升级背板的cpld dts节点2 -> 0 */
    g_cpld_ioaddr = of_iomap(node, 0);
    if (g_cpld_ioaddr == NULL) {
        LOG(LOG_ERROR, "cpld_ioaddr iomap error!");
        ret = -EFAULT;
        goto err_exit;
    }

    return 0;

err_exit:
    cpld_release();

    return ret;
}

static s32 cpld_remove(struct platform_device *pdev)
{
    cpld_release();

    return 0;
}

static const struct of_device_id g_cpld_match[] = {
    { .compatible = "hisilicon, hisi-cpld" }, {}
};

static struct platform_driver g_cpld_driver = {
    .driver = {
        .name = DEV_CPLD_NAME,
        .of_match_table = g_cpld_match,
    },

    .probe = cpld_probe,
    .remove = cpld_remove,
};
module_platform_driver(g_cpld_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("ipmc cpld driver");
