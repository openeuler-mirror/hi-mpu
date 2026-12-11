// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * cpld linux kernel interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#include <asm/uaccess.h>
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
#include "comm_knl_api.h"
#include "hispi_usr_api.h"
#include "sysctrl_csr_addr_define.h"
#include "lp_subsys_csr_addr_define.h"
#include "../lattice/ispvm_ui.h"
#include "../lattice/hardware.h"
#include "cpld_usr_api.h"
#include "sysctrl.h"
#include "../../timer/timer.h"
#include "../../local_bus/local_bus_ker.h"
#include "lp_subsys_csr_addr_define.h"
#include "lp_subsys.h"
#include "../tsinghua/jtag_chain.h"
#include "cpld_ker.h"

cdev_st *g_cpld_dev = NULL;
void __iomem *g_jlc_base_addr[JLC_MAX_CNT] = { NULL, NULL };
void __iomem *g_cpld_ioaddr = NULL;

/* CPLD file information */
struct load_file_t g_user_file_start;

u8 g_timer_timeout = 0;
wait_queue_head_t g_timer_wait_queue;
struct hisi_timer *g_timer;

/* record the length of the loaded file. */
unsigned long g_load_length = 0;

/* CPLD upgrade is mutually exclusive. */
DECLARE_MUTEX(write_cpld_sem);

/* records whether the CPLD is performing write operations. */
static u8 g_write_cpld_flag = 0;

/* upgrade configuration parameter flag. */
u8 g_simulate_jtag_supported = 0;
u8 g_cpld_mainboard_update_support = 0;
u8 g_cpld_hdd_update_support = 0;
u8 g_cpld_reset_support = 0;

u8 g_tck_gpio = INVALID_GPIO;
u8 g_tms_gpio = INVALID_GPIO;
u8 g_tdi_gpio = INVALID_GPIO;
u8 g_tdo_gpio = INVALID_GPIO;
u8 g_reset_gpio = INVALID_GPIO;

u8 g_hdd_tck_bit = 0;
u8 g_hdd_tms_bit = 0;
u8 g_hdd_tdi_bit = 0;
u8 g_hdd_tdo_bit = 0;
u16 g_hdd_update_reg_addr = 0;

u32 g_spi_ctrl = 0;
u32 g_spi_cs = 0;

s32 g_hw_delay = 1;
module_param(g_hw_delay, int, 0444);
MODULE_PARM_DESC(g_hw_delay, "Loop counts for hw_delay!");

s32 g_cnt_for_hw_delay = 100;
module_param(g_cnt_for_hw_delay, int, 0444);
MODULE_PARM_DESC(g_cnt_for_hw_delay, "Altera CPLD us count for hw delay!");

s32 g_jbi_delay = 4;
module_param(g_jbi_delay, int, 0444);
MODULE_PARM_DESC(g_jbi_delay, "Loop counts for jbi_delay!");

s32 g_cnt_for_jbi_delay = 100;
module_param(g_cnt_for_jbi_delay, int, 0444);
MODULE_PARM_DESC(g_cnt_for_jbi_delay, "Altera CPLD us count for sleep!");

s32 g_jbi_debug = 0;
module_param(g_jbi_debug, int, 0444);
MODULE_PARM_DESC(g_jbi_debug, "Altera CPLD debug!");

s32 cpld_write_reg(u8 reg, u8 val)
{
    iowrite8(val, g_cpld_ioaddr + reg);

    return 0;
}
EXPORT_SYMBOL_GPL(cpld_write_reg);

u8 cpld_read_reg(u8 reg)
{
    return (u8)ioread8(g_cpld_ioaddr + reg);
}
EXPORT_SYMBOL_GPL(cpld_read_reg);

void cpld_release_sw_res(void)
{
    g_load_length = 0;

    if (g_user_file_start.data != NULL) {
        vfree(g_user_file_start.data);
        g_user_file_start.data = NULL;
    }

    return;
}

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

/* The timer5 of the Hi1711 chip is used to implement high-precision delay. */
s32 cpld_sleep(u32 us)
{
    /* Udelay(us); In the source version, softup 22s is reported when the udelay is used. */
    hisi_timer_mode mode = TIMER_ONESHOT;
    hisi_timer_prediv prediv = TIMER_NO_PREDIV;
    hisi_timer_cnt_sz cnt_sz = TIMER_CNT_64BIT;
    u32 val_l;
    u32 val_h;
    u64 regval = us;

    /* The precision of ASIC 100Mtimer5 (calculated by 1000M conversion) is 10 ns. Do not use uint64_t for division. */
    regval = regval * (1000 / TIMER_ACCURACY);
    /* Lower 32 bits */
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

static s32 cpld_load_vme_file(u8 *filebuf, unsigned long length)
{
    return ispVM(filebuf, length);
}

long cpld_lattice_update_process(u32 data_slice_flag)
{
    long ret = 0;
    u32 selector;

    /* Tail chip data */
    if (data_slice_flag & CPLD_FILE_END_LOAD_FLAG) {
        /* Check whether the file length is the same as the length of the file transferred when the loading starts. */
        if (g_load_length != g_user_file_start.file_length) {
            cpld_release_sw_res();
            LOG(LOG_ERROR, "cpld load_len(0x%x) file_len(0x%x) isn't right!",
                g_load_length, g_user_file_start.file_length);
            return -EINVAL;
        }

        selector = (u32)g_user_file_start.component_id;

        /* Initializes the callback function of the CPLD vendor. */
        if (isp_function_init((char)selector)) {
            LOG(LOG_ERROR, "cpld init function failed!");
            cpld_release_sw_res();
            return -EINVAL;
        }

        /* Initialize hardware resources. */
        if (g_isp_functions.cpld_port_init && g_isp_functions.cpld_port_init()) {
            LOG(LOG_ERROR, "cpld init resource failed!");
            cpld_release_sw_res();
            return -EFAULT;
        }

        /* Loads VME files. */
        ret = (long)cpld_load_vme_file(g_user_file_start.data, g_user_file_start.file_length);
        /* Hardware resource release */
        if (g_isp_functions.cpld_port_release && g_isp_functions.cpld_port_release()) {
            LOG(LOG_ERROR, "cpld release resource failed!");
            ret = -EFAULT;
        }

        /* Release software resources. */
        cpld_release_sw_res();
    }

    return ret;
}

static long cpld_std_load_lattice(const void __user *arg, u32 cmd)
{
    long ret;
    struct load_file_t user_file = { 0 };

    if (copy_from_user((u8 *)&user_file, (u8 __user *)arg, sizeof(struct load_file_t))) {
        LOG(LOG_ERROR, "load lattice copy_from_user failed!");
        return -EFAULT;
    }

    /* Flag flag bit: The lower three bits are valid and take effect when bit 1 is set.
       Bit0: start flag; bit1: continues to record the flag. Bit2: indicates that the loading ends. */
    if ((((user_file.flag & CPLD_FILE_START_LOAD_FLAG) != 0) && ((user_file.flag & CPLD_FILE_IN_LOAD_FLAG) != 0)) ||
        (((user_file.flag & CPLD_FILE_IN_LOAD_FLAG) != 0) && ((user_file.flag & CPLD_FILE_END_LOAD_FLAG) != 0)) ||
        ((user_file.flag & CPLD_FILE_LOAD_FLAG) == 0)) {
        LOG(LOG_ERROR, "load flag(0x%x) is inval!", user_file.flag);
        return -EINVAL;
    }

    /* First slice data */
    if (user_file.flag & CPLD_FILE_START_LOAD_FLAG) {
        if (CPLD_FILE_LEN < user_file.file_length) {
            LOG(LOG_ERROR, "file length(0x%x) is inval!", user_file.file_length);
            return -EINVAL;
        }

        /* Initialize data. */
        cpld_release_sw_res();
        /* Copying Data */
        (void)memcpy_s(&g_user_file_start, sizeof(struct load_file_t), &user_file, sizeof(struct load_file_t));

        /* Allocate data space */
        g_user_file_start.data = (u8 *)vmalloc(g_user_file_start.file_length);
        if (g_user_file_start.data == NULL) {
            LOG(LOG_ERROR, "cpld vmalloc mem failed!");
            return -ENOMEM;
        }

        if (memset_s(g_user_file_start.data, g_user_file_start.file_length, 0, g_user_file_start.file_length)) {
            return -ENOMEM;
        }
    }

    /* Check whether the data buff has been allocated. */
    if (g_user_file_start.data == NULL) {
        cpld_release_sw_res();
        LOG(LOG_ERROR, "cpld data buff is NULL.");
        return -EINVAL;
    }

    /* Check whether the data length is correct. */
    if (g_load_length + user_file.block_length > g_user_file_start.file_length) {
        cpld_release_sw_res();
        LOG(LOG_ERROR, "cpld block_length(0x%x) is inval: load_length(0x%x) file_length(0x%x)!",
            user_file.block_length, g_load_length, g_user_file_start.file_length);
        return -EINVAL;
    }

    /* Copy the file data to the data buffer. */
    if (copy_from_user(g_user_file_start.data + g_load_length, user_file.data, user_file.block_length)) {
        cpld_release_sw_res();
        LOG(LOG_ERROR, "cpld copy file_data from user failed!");
        return -EINVAL;
    }

    /* Record the length of the loaded file. */
    g_load_length += user_file.block_length;
    ret = cpld_lattice_update_process(user_file.flag);

    return ret;
}

long cpld_std_load(const void __user *arg, u32 cmd)
{
    s32 ret;
    struct load_file_t user_file = { 0 };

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

long cpld_reset(const void __user *arg)
{
    long ret;
    u8 val;

    if (!g_cpld_reset_support) {
        LOG(LOG_ERROR, "do not support reset operation!");
        return -EINVAL;
    }

    /* Write 0 to reset the CPLD. Wait for more than 20 ms. Write 1 to reset the CPLD. */
    val = 0;
    ret = gpio_write(g_reset_gpio, val);
    if (!ret) {
        msleep(20);
        val = 1;
        ret = gpio_write(g_reset_gpio, val);
        if (ret) {
            LOG(LOG_ERROR, "gpio_write(index %u,val %u) fail!!!", g_reset_gpio, val);
        }
    } else {
        LOG(LOG_ERROR, "gpio_write(index %u,val %u) fail!!!", g_reset_gpio, val);
    }

    return ret;
}

long cpld_set_update_reg(const void __user *arg)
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

/* Set the jlc mode for the CPLD. */
long cpld_jlc_set_mode(const void __user *arg)
{
    jlc_mode_info jlc_mode;
    s32 ret;

    if (copy_from_user(&jlc_mode, (void __user *)arg, sizeof(jlc_mode))) {
        LOG(LOG_ERROR, "copy_from_user fail!");
        return -EFAULT;
    }
    /* only jlc0 support slave */
    if ((jlc_mode.channel_id > 0) || (jlc_mode.mode > 1)) {
        LOG(LOG_ERROR, "mode para err id 0x%x, mode 0x%x!", jlc_mode.channel_id, jlc_mode.mode);
        return -EFAULT;
    }

    ret = sysctrl_reg_read_write(SYSCTRL_CSR_JTAG0_MODE_SEL_OFFSET_ADDR, 0x1, jlc_mode.mode);
    if (ret) {
        LOG(LOG_ERROR, "sysctrl write err id 0x%x, mode 0x%x!", jlc_mode.channel_id, jlc_mode.mode);
        return -EFAULT;
    }

    return (long)ret;
}

long cpld_set_update_gpio(const void __user *arg)
{
    u8 val = 0;
    long ret;
    struct cpld_update_gpio_cfg_t gpio_cfg;

    if (copy_from_user(&gpio_cfg, (u8 __user *)arg, sizeof(gpio_cfg))) {
        LOG(LOG_ERROR, "copy_from_user fail!");
        return -EFAULT;
    }

    /* Configured as GPIO */
    ret = gpio_config(gpio_cfg.tck);
    if (ret) {
        LOG(LOG_ERROR, "tck(%hhu) is invalid!", gpio_cfg.tck);
        return ret;
    }

    ret = gpio_config(gpio_cfg.tms);
    if (ret) {
        LOG(LOG_ERROR, "tms(%hhu) is invalid!", gpio_cfg.tms);
        return ret;
    }

    ret = gpio_config(gpio_cfg.tdo);
    if (ret) {
        LOG(LOG_ERROR, "tdo(%hhu) is invalid!", gpio_cfg.tdo);
        return ret;
    }

    ret = gpio_config(gpio_cfg.tdi);
    if (ret) {
        LOG(LOG_ERROR, "tdi(%hhu) is invalid!", gpio_cfg.tdi);
        return ret;
    }

    /* Call gpio_read to configure these pins as inputs. */
    (void)gpio_read(gpio_cfg.tck, &val);
    (void)gpio_read(gpio_cfg.tms, &val);
    (void)gpio_read(gpio_cfg.tdo, &val);
    (void)gpio_read(gpio_cfg.tdi, &val);

    g_tck_gpio = gpio_cfg.tck;
    g_tms_gpio = gpio_cfg.tms;
    g_tdo_gpio = gpio_cfg.tdo;
    g_tdi_gpio = gpio_cfg.tdi;
    g_cpld_mainboard_update_support = 1;

    return 0;
}

long cpld_set_reset_gpio(const void __user *arg)
{
    long ret;
    u32 rst_gpio = 0;

    if (copy_from_user(&rst_gpio, (void __user *)arg, sizeof(rst_gpio))) {
        LOG(LOG_ERROR, "copy_from_user fail!");
        return -EFAULT;
    }

    /* Configured as GPIO */
    ret = gpio_config(rst_gpio);
    if (ret) {
        LOG(LOG_ERROR, "gpio(0x%x) is invalid!", rst_gpio);
        return ret;
    }

    /* Write high to the GPIO register to avoid transition. This function does not configure the GPIO as the output. */
    (void)gpio_write_regs(rst_gpio, 1);

    /* Call gpio_write to configure GPIO as output and write high. */
    (void)gpio_write(rst_gpio, 1);

    g_reset_gpio = (u8)rst_gpio;
    g_cpld_reset_support = 1;

    return 0;
}

u32 get_current_bus_id(void)
{
    u32 t_com_id;
    u32 c_bus_id = 0;

    /* The busid parameter of the new structure is not used. The component ID is used for conversion. */
    t_com_id = (u32)g_user_file_start.component_id;
    if (t_com_id == UPGRADE_JLC1_CPLD) {
        c_bus_id = 1;
    }

    return c_bus_id;
}

u32 cpld_is_jlc_load(void)
{
    u32 t_com_id;

    t_com_id = (u32)g_user_file_start.component_id;
    if ((t_com_id == UPGRADE_JLC0_CPLD) || (t_com_id == UPGRADE_JLC1_CPLD)) {
        return 1;
    }

    return 0;
}

/* Configure the CPLD I/O simulation upgrade. */
static long cpld_update_io_simulate_cfg(u32 cmd, unsigned long arg)
{
    long ret;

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

static int cpld_jlc_get_device_id(const void __user *arg)
{
    s32 ret;
    u32 i;
    struct cpld_device dev_info;

    if (copy_from_user(&dev_info, (void __user *)arg, sizeof(struct cpld_device))) {
        LOG(LOG_ERROR, "copy_from_user fail!");
        return -EFAULT;
    }

    g_user_file_start.component_id = (u32)dev_info.upgrade_mode;

    /* Initializes the callback function of the CPLD vendor. */
    if (isp_function_init((char)dev_info.upgrade_mode)) {
        LOG(LOG_ERROR, "cpld init function failed!");
        cpld_release_sw_res();
        return -EINVAL;
    }

    /* Initialize hardware resources. */
    if (g_isp_functions.cpld_port_init && g_isp_functions.cpld_port_init()) {
        LOG(LOG_ERROR, "cpld init resource failed!");
        return -EFAULT;
    }

    if (dev_info.cpld_id >= MAX_CPLD_CHAIN_NUM) {
        LOG(LOG_ERROR, "cpld chain num(%u) out of range(0~%d)", dev_info.cpld_id, MAX_CPLD_CHAIN_NUM - 1);
        return -EINVAL;
    }

    GlobalStructInit(dev_info.cpld_id);

    /* Hardware resource release */
    if (g_isp_functions.cpld_port_release && g_isp_functions.cpld_port_release()) {
        LOG(LOG_ERROR, "cpld release resource failed!");
    }

    dev_info.device_count = jtag_dev._chain_device_count;
    LOG(LOG_PRINT, "cpld device cnt(%u)!", dev_info.device_count);
    for (i = 0; i < dev_info.device_count; i++) {
        LOG(LOG_PRINT, "cpld device(%u) id is(%u)!", i, jtag_dev._link_info[i].device_id);
        dev_info.device_id[i] = jtag_dev._link_info[i].device_id;
    }

    ret = copy_to_user((void __user *)arg, &dev_info, sizeof(struct cpld_device));
    if (ret) {
        LOG(LOG_ERROR, "copy_to_user fail, ret = %d", ret);
        ret = -EFAULT;
    }

    return ret;
}

static int cpld_jlc_set_device_id(const void __user *arg)
{
    u32 num;

    if (copy_from_user(&num, (void __user *)arg, sizeof(u32))) {
        LOG(LOG_ERROR, "copy_from_user fail!");
        return -EFAULT;
    }

    if (num >= MAX_CPLD_CHAIN_NUM) {
        LOG(LOG_ERROR, "cpld chain num(%u) out of range(0~%d)", num, MAX_CPLD_CHAIN_NUM - 1);
        return -EINVAL;
    }

    jtag_dev._current_device_num = num;
    CurrentDeviceID = jtag_dev._link_info[num].device_id;

    return 0;
}

static int cpld_set_spi_cfg(const void __user *arg)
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
    if (bypass_data->upgrade_mode > MAX_UPGRADE_MODE_NUM) {
        LOG(LOG_ERROR, "upgrade_mode is invalid");
        return -EINVAL;
    }

    return 0;
}

static void cpld_bypass_irbits_get(u32 *ir_bits)
{
    u32 index;

    for (index = 0; index < jtag_dev._chain_device_count; index++) {
        if ((jtag_dev._link_info[index].device_id & UNISCOM_DEVICE_ID) == UNISCOM_DEVICE_ID) {
            *ir_bits += PANGO_JTAG_CMD_LEN;
        } else {
            *ir_bits += OTHER_JTAG_CMD_LEN;
        }
    }
}

static void cpld_bypass_test(struct bypass_data_info *bypass_data, u8 *wr_buf, u8 *rd_buf)
{
    u32 drop_bits_num, tdo_bit, i;
    u32 j = 0;
    u8 current_bit, current_index;

    if (bypass_data->upgrade_mode == UPGRADE_JLC0_CPLD || bypass_data->upgrade_mode == UPGRADE_JLC1_CPLD) {
        drop_bits_num = jtag_dev._chain_device_count;
    } else {
        drop_bits_num = jtag_dev._chain_device_count - 1; /* GPIO Simulates JTAG Scenarios */
        set_tck_by_callback(0);
    }

    /* In the bypass TDI input scenario, the drop_bits_num bits first read by the TDO need to be discarded. */
    for (i = 0; i < (bypass_data->buf_len * BYTE_LEN + drop_bits_num); i++) {
        if (i < bypass_data->buf_len * BYTE_LEN) {
            current_bit = i % BYTE_LEN;
            current_index = (u8)(i / BYTE_LEN);
            set_tdi((BIT(current_bit) & wr_buf[current_index]) ? 1 : 0);
        } else {
            set_tdi(0);
        }

        set_tck_by_callback(1);
        set_tck_by_callback(0);
        tdo_bit = readPort();
        if (!g_simulate_jtag_supported) {
            sclock();
        }

        if (i >= drop_bits_num) {
            current_bit = j % BYTE_LEN;
            current_index = (u8)(j / BYTE_LEN);
            rd_buf[current_index] |= (u8)(tdo_bit << current_bit);
            j++;
        }
    }
}

static int cpld_device_init(u8 upgrade_mode, u8 cpld_id)
{
    if (cpld_id >= MAX_CPLD_CHAIN_NUM) {
        LOG(LOG_ERROR, "cpld chain num(%u) out of range(0~%d)", cpld_id, MAX_CPLD_CHAIN_NUM - 1);
        return -EINVAL;
    }

    /* Initializes the callback function of the CPLD vendor. */
    if (isp_function_init((char)upgrade_mode)) {
        LOG(LOG_ERROR, "cpld init function failed!");
        return -EINVAL;
    }

    /* Initialize hardware resources. */
    if (g_isp_functions.cpld_port_init && g_isp_functions.cpld_port_init()) {
        LOG(LOG_ERROR, "cpld init resource failed!");
        return -EFAULT;
    }

    GlobalStructInit(cpld_id);

    return 0;
}

static int jlc_cmd_bypass(const void __user *arg)
{
    struct bypass_data_info bypass_data;
    u8 wr_buf[MAX_BYPASS_DATA_SIZE] = {0};
    u8 rd_buf[MAX_BYPASS_DATA_SIZE] = {0};
    u32 ir_bits = 0;
    u32 index;
    s32 ret;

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

    GotoState(jtag_dev._inf, JTAG_TLR);
    GotoState(jtag_dev._inf, JTAG_SIR);
    for (index = 0; index < ir_bits; index++) {
        set_tdi(1);
        sclock();
    }
    GotoState(jtag_dev._inf, JTAG_SDR);
    cpld_bypass_test(&bypass_data, wr_buf, rd_buf);
    GotoState(jtag_dev._inf, JTAG_TLR);

    if (g_isp_functions.cpld_port_release && g_isp_functions.cpld_port_release()) { /* Hardware resource release */
        LOG(LOG_ERROR, "cpld release resource failed!");
    }

    ret = copy_to_user(bypass_data.rd_buf, (void *)rd_buf, bypass_data.buf_len);
    if (ret) {
        LOG(LOG_ERROR, "copy_to_user failed, ret = %d", ret);
        ret = -EFAULT;
    }

    return ret;
}

static int jlc_cmd_set_bypass_replace(const void __user *arg)
{
    u8 jtag_bypass_replace_flag;

    if (copy_from_user(&jtag_bypass_replace_flag, (void __user *)arg, sizeof(u8))) {
        LOG(LOG_ERROR, "copy_from_user fail!");
        return -EFAULT;
    }

    if (jtag_bypass_replace_flag != 0 && jtag_bypass_replace_flag != 1) {
        LOG(LOG_ERROR, "flag(%u) out of range(0~1)", jtag_bypass_replace_flag);
        return -EINVAL;
    }

    jtag_dev._jtag_bypass_replace_flag = jtag_bypass_replace_flag;

    return 0;
}

static int cpld_process(u32 cmd, unsigned long arg)
{
    s32 ret;

    switch (cmd) {
        case CPLD_CMD_LOAD_CPLD:
            ret = cpld_std_load((const void __user *)arg, cmd);
            if (ret) {
                LOG(LOG_ERROR, "cpld std load failed(%ld)!", ret);
            }
            break;
        case CPLD_CMD_RESET:
            ret = cpld_reset((const void __user *)arg);
            if (ret) {
                LOG(LOG_ERROR, "cpld reset failed(%ld)!", ret);
            }
            break;
        case CPLD_CMD_UPDATE_GPIO_CFG:
        case CPLD_CMD_RESET_GPIO_CFG:
        case CPLD_CMD_UPDATE_REG_CFG:
            ret = cpld_update_io_simulate_cfg(cmd, arg);
            break;
        case JLC_CMD_GET_ID:
            ret = cpld_jlc_get_device_id((const void __user *)arg);
            break;
        case JLC_CMD_SET_NUM:
            ret = cpld_jlc_set_device_id((const void __user *)arg);
            break;
        case JLC_CMD_SPI_UPDATE_CFG:
            ret = cpld_set_spi_cfg((const void __user *)arg);
            break;
        case JLC_CMD_SET_MODE:
            ret = cpld_jlc_set_mode((const void __user *)arg);
            break;
        case JLC_CMD_BYPASS:
            ret = jlc_cmd_bypass((const void __user *)arg);
            break;
        case JLC_CMD_SET_BYPASS_REPLACE:
            ret = jlc_cmd_set_bypass_replace((const void __user *)arg);
            break;
        default:
            LOG(LOG_ERROR, "cpld cmd(0x%x) isn't support!", _IOC_NR(cmd));
            ret = -ENOTTY;
            break;
    }

    return ret;
}

/* Implement the ioctl function of the character device. */
static long cpld_ioctl(struct file *filp, u32 cmd, unsigned long arg)
{
    long ret;

    /* Check the validity of the command. */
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
    unsigned long offset;
    unsigned long phys_addr;
    unsigned long vm_size;
    unsigned long phys_size;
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

static void jlc_unmap(void)
{
    u32 i;
    for (i = 0; i < JLC_MAX_CNT; i++) {
        if (g_jlc_base_addr[i] != NULL) {
            iounmap(g_jlc_base_addr[i]);
            g_jlc_base_addr[i] = NULL;
        }
    }

    return;
}

/* Modes 0 and 1 work properly after initialization */
static s32 jlc_ram_init(u32 bus)
{
    s32 ret;
    u32 times_i = 0;
    u32 ram_ini_sta = 0;
    u32 init_mask = (0x3u << (bus * 2));
    u32 sta_mask = (0x3u << (bus * 2 + 4));

    ret = lp_subsys_reg_set_bits(LP_SUBSYS_CSR_LPSC_JLC_RAM_INI_OFFSET_ADDR, init_mask, 1);
    if (ret) {
        LOG(LOG_ERROR, "jlc 0x%x ram start err!", bus);
        return ret;
    }

    do {
        ret = lp_subsys_reg_read(LP_SUBSYS_CSR_LPSC_JLC_RAM_INI_OFFSET_ADDR, &ram_ini_sta);
        if (ret) {
            LOG(LOG_ERROR, "jlc 0x%x read ram sta err!", bus);
            return ret;
        }

        if (++times_i > 0x1000) {
            LOG(LOG_ERROR, "jlc 0x%x ram init timeout!", bus);
            return -ETIME;
        }
    } while ((ram_ini_sta & sta_mask) != sta_mask);

    return 0;
}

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

    jlc_unmap();

    if (g_cpld_ioaddr) {
        iounmap(g_cpld_ioaddr);
        g_cpld_ioaddr = NULL;
    }

    return;
}

static s32 cpld_probe(struct platform_device *pdev)
{
    s32 ret;
    struct hisi_timer *timer = NULL;
    u32 i;
    struct device_node *node = pdev->dev.of_node;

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

    timer = hitimer_request(HISITIMER_NO_CPLD, "cpld_timer", NULL);
    if (timer == NULL) {
        LOG(LOG_ERROR, "Failed to request hitimer");
        ret = -ENODEV;
        goto ERR_EXIT;
    }

    (void)timer->ops->register_irq_handler(timer, cpld_timer_irq_handler);
    (void)timer->ops->debug_on(timer, 0);
    g_timer = timer;

    init_waitqueue_head(&g_timer_wait_queue);

    /* Upgrading the CPLD Using JTAG */
    for (i = 0; i < JLC_MAX_CNT; i++) {
        ret = jlc_ram_init(i);
        g_jlc_base_addr[i] = of_iomap(node, i);
        if (ret || (!g_jlc_base_addr[i])) {
            LOG(LOG_ERROR, "jlc[0x%x]_map_addr iomap error!", i);
            ret = -EFAULT;
            goto ERR_EXIT;
        }
    }

    /* Set local_bus to 8 bits. */
    localbus_set_cs_width_offset(LB_CS1, 0, 0);
    g_cpld_ioaddr = of_iomap(node, 2); // node 2
    if (g_cpld_ioaddr == NULL) {
        LOG(LOG_ERROR, "cpld_ioaddr iomap error!");
        ret = -EFAULT;
        goto ERR_EXIT;
    }

    return 0;

ERR_EXIT:
    cpld_release();

    return ret;
}

static s32 cpld_remove(struct platform_device *pdev)
{
    cpld_release();

    return 0;
}

static const struct of_device_id g_cpld_match[] = {
    { .compatible = "hisilicon, hi1711-cpld" }, {}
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