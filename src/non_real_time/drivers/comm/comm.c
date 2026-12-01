// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * public module comm external interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#include <linux/of_irq.h>
#include "sysctrl_csr_addr_define.h"
#include "sysctrl_csr_c_union_define.h"
#include "lp_subsys_csr_addr_define.h"
#include "lp_subsys_c_union_define.h"
#include "comm_knl_api.h"
#include "m_reset.h"
#include "lp_subsys.h"
#include "io_config.h"
#include "hp_subsys.h"
#include "sysctrl.h"
#include "disp_subsys.h"
#include "host_subsys.h"
#include "a5x_subsys.h"
#include "bdinfo.h"
#include "usr_data.h"
#include "hwlock_com_api.h"
#include "comm.h"

#define COMM_BYTES_OF_DWORD 0x4
#define HWLOCK_STATUS_MASK          0x3
#define HWLOCK_STS_BIT_NUM          2

static cdev_st *g_comm_dev = NULL;
static const s8 *g_comm_dev_name = DEV_COMM_NAME;

static comm_private_info_s g_comm_private_info = { 0 };

static const struct module_init_map_tag {
    s32 (*module_init_fun)(void);
    s32 (*module_exit_fun)(void);
    char *error_info;
} g_module_init_map[] = {
    { lp_subsys_init,   lp_subsys_exit,     "lp_subsys_init failed!"   },
    { hp_subsys_init,   hp_subsys_exit,     "hp_subsys_init failed!"   },
    { sysctrl_init,     sysctrl_exit,       "sysctrl_init failed!"     },
    { host_subsys_init, host_subsys_exit,   "host_subsys_init failed!" },
    { disp_subsys_init, disp_subsys_exit,   "disp_subsys_init failed!" },
    { a5x_init,         a5x_exit,           "a5x_init failed!"         },
    { io_config_init,   io_config_exit,     "io_config_init failed!"   },
    { bdinfo_cfg_init,  bdinfo_cfg_exit,    "bdinfo_cfg_init failed!"  },
    { m_reset_init,     m_reset_exit,       "m_reset_init failed!"     },
    { usr_data_init,    usr_data_exit,      "usr_data_init failed!"    },
};

// 为了便于在 fpga环境上调试，保持接口名字与1712 chip soluiton一致，后续3095单板回板再修改
static hibmc_chip_version g_comm_hibmc_chip_version = CHIP_HI1711;

static int comm_hi309x_plat_init(void)
{
    void *boot_core_node = NULL;
    u32 np_val = 0;
    int ret;

    /* Get uboot version device node */
    boot_core_node = of_find_node_by_name(NULL, "chip_platform");
    if (boot_core_node == NULL) {
        LOG(LOG_INFO, "No chip_platform node, default: Hi3095.\n");
        g_comm_hibmc_chip_version = CHIP_HI1712;
        return 0;
    }

    ret = of_property_read_u32(boot_core_node, "chip_platform", &np_val);
    if (ret) {
        LOG(LOG_ERROR, "Read chip_platform node failed.\n");
        return -EFAULT;
    }

    if (np_val != CHIP_HI1711 && np_val != CHIP_HI1712) {
        LOG(LOG_ERROR, "dtb's chip_platform(%d) invalid.\n", np_val);
        return -EINVAL;
    }

    g_comm_hibmc_chip_version = np_val;

    return 0;
}

hibmc_chip_version comm_hibmc_get_chip_version(void)
{
    return g_comm_hibmc_chip_version;
}
EXPORT_SYMBOL(comm_hibmc_get_chip_version);

/**
 * @brief: input parameter verification for char dev ioctl.
 * @param: cmd: ioctl command;
 *         arg: ioctl command parameters;
 *         ioc_magic: magic word after ioctl macro conversion;
 *         ioc_max_nr: Maximum value of ioctl number.
 * @retval：0 is success, other is failure.
 */
s32 comm_ioc_parm_check(u32 cmd, void __user *arg, u32 ioc_magic, u32 ioc_max_nr)
{
    if (_IOC_TYPE(cmd) != ioc_magic) {
        LOG(LOG_ERROR, "cmd(0x%x)'s magic isn't magic(0x%x).", cmd, ioc_magic);
        return -ENOTTY;
    }

    if (_IOC_NR(cmd) > ioc_max_nr) {
        LOG(LOG_ERROR, "cmd(0x%x)'s nr is larger than(0x%x).", cmd, ioc_max_nr);
        return -ENOTTY;
    }

    return 0;
}
EXPORT_SYMBOL(comm_ioc_parm_check);

/**
 * @brief: char dev rmmod function
 * @param: p_dev: pointer to the char dev structure.
 * @retval: void
 */
void comm_cleanup_dev(cdev_st *p_dev)
{
    dev_t devno = MKDEV(p_dev->dev_major, p_dev->dev_minor);

    device_destroy(p_dev->dev_class, devno);
    class_destroy(p_dev->dev_class);
    cdev_del(&p_dev->cdev);
    unregister_chrdev_region(devno, 1);
}
EXPORT_SYMBOL(comm_cleanup_dev);

/**
 * @brief: char dev init function
 * @param: pDev: pointer to the comm char dev structure.
 *         pfoprs: comm character device file operation structure pointer.
 *         pdevname: comm character device name.
 * @retval: void
 */
s32 comm_init_dev(cdev_st *p_dev, const struct file_operations *pfoprs, const s8 *pdevname)
{
    s32 ret;
    dev_t dev_num = 0;
    struct device *pdev_tmp = NULL;

    if (!p_dev || !pfoprs || !pdevname) {
        LOG(LOG_ERROR, "comm init invalid param, !!pdev:%d !!pfoprs:%d !!pdevname:%d", !!p_dev, !!pfoprs, !!pdevname);
        return -EINVAL;
    }

    /*  register or dynamically allocate an unused device number. */
    if (p_dev->dev_major) {
        dev_num = MKDEV(p_dev->dev_major, p_dev->dev_minor);
        ret = register_chrdev_region(dev_num, 1, pdevname);
    } else {
        ret = alloc_chrdev_region(&dev_num, p_dev->dev_minor, 1, pdevname);
        p_dev->dev_major = MAJOR(dev_num);
    }

    if (ret < 0) {
        LOG(LOG_ERROR, "dev(%s) can't get major(0x%x)!", pdevname, p_dev->dev_major);
        return ret;
    }

    /* initialize device structure. */
    cdev_init(&p_dev->cdev, pfoprs);
    p_dev->cdev.owner = THIS_MODULE;

    /* add character device. */
    ret = cdev_add(&p_dev->cdev, dev_num, 1);
    if (ret) {
        LOG(LOG_ERROR, "dev(%s) cdev_add failed(0x%x)", pdevname, ret);
        goto cdev_add_fail;
    }

    /* create device class. */
    p_dev->dev_class = class_create(THIS_MODULE, pdevname);
    if (IS_ERR(p_dev->dev_class)) {
        ret = PTR_ERR(p_dev->dev_class);

        LOG(LOG_ERROR, "dev(%s) class_create failed(0x%x)", pdevname, ret);
        goto class_create_fail;
    }

    /* create device node. */
    pdev_tmp = device_create(p_dev->dev_class, NULL, MKDEV(p_dev->dev_major, p_dev->dev_minor), NULL, "%s", \
                             pdevname);
    if (IS_ERR(pdev_tmp)) {
        ret = PTR_ERR(pdev_tmp);

        LOG(LOG_ERROR, "dev(%s) device_create failed(0x%x)", pdevname, ret);
        goto device_create_fail;
    }

    return 0;

device_create_fail:
    class_destroy(p_dev->dev_class);

class_create_fail:
    cdev_del(&p_dev->cdev);

cdev_add_fail:
    unregister_chrdev_region(MKDEV(p_dev->dev_major, p_dev->dev_minor), 1);

    return ret;
}
EXPORT_SYMBOL(comm_init_dev);

/**
 * @brief: registering a host reset handling function.
 */
s32 subsys_rst_callback_register(u32 subsys, u32 module_id, subsys_rst_callbacks_s *handle, u64 arg)
{
    unsigned long flags = 0;

    if ((subsys >= SUBSYS_RST_MAX_COUNT) || (module_id >= SUBSYS_RST_MAX_CB_MODULES) || !handle) {
        LOG(LOG_ERROR, "subsys(0x%x) module_id(0x%x) is inval!", subsys, module_id);
        return -EINVAL;
    }

    spin_lock_irqsave(&g_comm_private_info.rst_module_ops[subsys].rst_lock, flags);

    g_comm_private_info.rst_module_ops[subsys].rst_module_callback[module_id].pfn_raise = handle->raise_handle;
    g_comm_private_info.rst_module_ops[subsys].rst_module_callback[module_id].pfn_fall = handle->fall_handle;
    g_comm_private_info.rst_module_ops[subsys].rst_module_callback[module_id].pfn_delay = handle->delay_handle;
    g_comm_private_info.rst_module_ops[subsys].rst_module_callback[module_id].arg = arg;

    spin_unlock_irqrestore(&g_comm_private_info.rst_module_ops[subsys].rst_lock, flags);

    return 0;
}
EXPORT_SYMBOL(subsys_rst_callback_register);

/**
 * @brief: callback function.
 * @param: works: used for adapting the kernel framework only.
 * @retval: void
 */
static void host_rst_delay_func(struct work_struct *works)
{
    s32 id;
    unsigned long arg = 0;
    unsigned long flags;
    subsys_rst_callback pfn_delay = NULL;

    spin_lock_irqsave(&g_comm_private_info.rst_module_ops[SUBSYS_RST_HOST].rst_lock, flags);

    for (id = 0; id < SUBSYS_RST_MAX_CB_MODULES; id++) {
        arg = g_comm_private_info.rst_module_ops[SUBSYS_RST_HOST].rst_module_callback[id].arg;
        pfn_delay = g_comm_private_info.rst_module_ops[SUBSYS_RST_HOST].rst_module_callback[id].pfn_delay;

        if (pfn_delay) {
            pfn_delay(arg);
        }
    }

    spin_unlock_irqrestore(&g_comm_private_info.rst_module_ops[SUBSYS_RST_HOST].rst_lock, flags);

    return;
}

/*****************************************************************************
 函 数 名  : subsys_rst_delay_func
 功能描述  : subsys RST delay函数回调函数调用WORK
 输入参数  : struct work_struct *works：未使用，适配内核框架
 输出参数  : 无
 返 回 值  : void

 修改历史      :
  1.日    期   : 2018年4月20日
    修改内容   : 新生成函数

*****************************************************************************/
static void subsys_rst_delay_func(struct work_struct *works)
{
    subsys_rst_module_ops_s *module_ops = NULL;
    struct delayed_work *dworks = NULL;
    unsigned long flags = 0;
    u32 id;

    dworks = container_of(works, struct delayed_work, work);
    module_ops = container_of(dworks, subsys_rst_module_ops_s, rst_delayed_work);

    spin_lock_irqsave(&module_ops->rst_lock, flags);
    for (id = 0; id < SUBSYS_RST_MAX_CB_MODULES; id++) {
        if (module_ops->rst_module_callback[id].pfn_delay) {
            (void)module_ops->rst_module_callback[id].pfn_delay(module_ops->rst_module_callback[id].arg);
        }
    }
    spin_unlock_irqrestore(&module_ops->rst_lock, flags);

    return;
}

/**
 * @brief: clear reset interrupt status for subsystem.
 * @param: rst_subsys:  reset subsystem.
 *         int_type: interrupt type is rising edge or falling edge.
 * @retval: 0 is success, other if failure.
 */
static void sysctrl_rst_int_clear(u32 rst_subsys, u32 int_type)
{
    s32 ret;
    u_sys_int_stauts sys_int_stauts;

    sys_int_stauts.val = 0;

    if (rst_subsys == SUBSYS_RST_HOST) {
        if (int_type == SUBSYS_RST_INT_TYPE_RAISE) {
            sys_int_stauts.bits.hs_rst_pos_st = 0x1;
        } else {
            sys_int_stauts.bits.hs_rst_int_st = 0x1;
        }
    }

    if (rst_subsys == SUBSYS_RST_PCIE0) {
        if (int_type == SUBSYS_RST_INT_TYPE_RAISE) {
            sys_int_stauts.bits.pcie0_rst_pos_st = 0x1;
        } else {
            sys_int_stauts.bits.pcie0_rst_int_st = 0x1;
        }
    }

    if (rst_subsys == SUBSYS_RST_PCIE1) {
        if (int_type == SUBSYS_RST_INT_TYPE_RAISE) {
            sys_int_stauts.bits.pcie1_rst_pos_st = 0x1;
        } else {
            sys_int_stauts.bits.pcie1_rst_int_st = 0x1;
        }
    }

    if (rst_subsys == SUBSYS_RST_HOST1) {
        if (int_type == SUBSYS_RST_INT_TYPE_RAISE) {
            sys_int_stauts.bits.hs1_rst_pos_st = 0x1;
        } else {
            sys_int_stauts.bits.hs1_rst_int_st = 0x1;
        }
    }

    ret = sysctrl_reg_write(SYSCTRL_CSR_SYS_INT_STAUTS_OFFSET_ADDR, sys_int_stauts.val);
    if (ret) {
        LOG(LOG_ERROR, "write sysctrl reg to clear int fail. subsys(%u) int_type(%u)", rst_subsys, int_type);
    }

    return;
}

static void sysctrl_rst_raise_irq_handle(u32 rst_subsys)
{
    u32 rst_module;
    unsigned long flags;
    unsigned long arg;

    spin_lock_irqsave(&g_comm_private_info.rst_module_ops[rst_subsys].rst_lock, flags);

    sysctrl_rst_int_clear(rst_subsys, SUBSYS_RST_INT_TYPE_RAISE);

    for (rst_module = 0; rst_module < SUBSYS_RST_MAX_CB_MODULES; rst_module++) {
        arg = g_comm_private_info.rst_module_ops[rst_subsys].rst_module_callback[rst_module].arg;
        if (g_comm_private_info.rst_module_ops[rst_subsys].rst_module_callback[rst_module].pfn_raise) {
            g_comm_private_info.rst_module_ops[rst_subsys].rst_module_callback[rst_module].pfn_raise(arg);
        }
    }

    (void)schedule_delayed_work(&g_comm_private_info.rst_module_ops[rst_subsys].rst_delayed_work, LPC_DELAY_TIME);

    spin_unlock_irqrestore(&g_comm_private_info.rst_module_ops[rst_subsys].rst_lock, flags);

    return;
}

static void sysctrl_rst_fall_irq_handle(u32 rst_subsys)
{
    u32 rst_module;
    unsigned long flags;
    unsigned long arg;

    spin_lock_irqsave(&g_comm_private_info.rst_module_ops[rst_subsys].rst_lock, flags);

    sysctrl_rst_int_clear(rst_subsys, SUBSYS_RST_INT_TYPE_FALL);

    for (rst_module = 0; rst_module < SUBSYS_RST_MAX_CB_MODULES; rst_module++) {
        arg = g_comm_private_info.rst_module_ops[rst_subsys].rst_module_callback[rst_module].arg;
        if (g_comm_private_info.rst_module_ops[rst_subsys].rst_module_callback[rst_module].pfn_fall) {
            g_comm_private_info.rst_module_ops[rst_subsys].rst_module_callback[rst_module].pfn_fall(arg);
        }
    }

    spin_unlock_irqrestore(&g_comm_private_info.rst_module_ops[rst_subsys].rst_lock, flags);

    return;
}

/**
 * @brief: reset interrupt handling function.
 * @param: irq: reset interrupt number.
 *         dev_id: parameters given during interrupt registration, not used.
 * @retval: IRQ_HANDLED
 */
static irqreturn_t sysctrl_rst_int_handle(s32 irq, void *dev_id)
{
    u32 rst_subsys;
    u_sys_int_stauts sys_int_stauts;

    if (irq < 0) {
        LOG(LOG_ERROR, "invalid irq number: %d", irq);
        return IRQ_NONE;
    }

    (void)sysctrl_reg_read(SYSCTRL_CSR_SYS_INT_STAUTS_OFFSET_ADDR, &sys_int_stauts.val);
    LOG(LOG_WARN, "Receive subsys_rst_irq(%d), int_reg(0x%x) int_sts(0x%x)!",
        irq, SYSCTRL_CSR_SYS_INT_STAUTS_OFFSET_ADDR, sys_int_stauts.val);

    for (rst_subsys = 0; rst_subsys < SUBSYS_RST_MAX_COUNT; rst_subsys++) {
        if (g_comm_private_info.rst_module_ops[rst_subsys].rst_raise_virq == (u32)irq) {
            sysctrl_rst_raise_irq_handle(rst_subsys);
            break;
        } else if (g_comm_private_info.rst_module_ops[rst_subsys].rst_fall_virq == (u32)irq) {
            sysctrl_rst_fall_irq_handle(rst_subsys);
            break;
        }
    }

    if (rst_subsys >= SUBSYS_RST_MAX_COUNT) {
        LOG(LOG_ERROR, "comm rcv error int(%d)!", irq);
    }

    return IRQ_HANDLED;
}

/**
 * @brief: disable reset interrupt.
 * @param: void
 * @retval: 0 is success, other is failure
 */
static void sysctrl_rst_int_uinit(void)
{
    u32 i;
    u_sys_int_mask sys_int_mask;

    /* disable interrupt */
    sys_int_mask.val = 0;
    sys_int_mask.bits.hs_rst_int_mask = 0x1;
    sys_int_mask.bits.hs_rst_pos_mask = 0x1;
    sys_int_mask.bits.a55_lock_int_mask = 0x1;
    sys_int_mask.bits.hs1_rst_int_mask = 0x1;
    sys_int_mask.bits.hs1_rst_pos_mask = 0x1;

    (void)sysctrl_reg_set_bits(SYSCTRL_CSR_SYS_INT_MASK_OFFSET_ADDR, sys_int_mask.val, 0x1);

    /* remove interrupt handling function. */
    for (i = 0; i < SUBSYS_RST_MAX_COUNT; i++) {
        if (g_comm_private_info.rst_module_ops[i].rst_raise_virq) {
            free_irq(g_comm_private_info.rst_module_ops[i].rst_raise_virq, NULL);
            g_comm_private_info.rst_module_ops[i].rst_raise_virq = 0;
        }

        if (g_comm_private_info.rst_module_ops[i].rst_fall_virq) {
            free_irq(g_comm_private_info.rst_module_ops[i].rst_fall_virq, NULL);
            g_comm_private_info.rst_module_ops[i].rst_fall_virq = 0;
        }
    }

    if (g_comm_private_info.a55_lock_virq) {
        free_irq(g_comm_private_info.a55_lock_virq, NULL);
        g_comm_private_info.a55_lock_virq = 0;
    }

    return;
}

static s32 sysctrl_rst_subsys_int_init(u32 rst_subsys, struct device_node *node)
{
    s32 ret;
    u32 rst_type;
    u32 dts_int_index;
    u32 virq;
    s8 *int_name = NULL;

    spin_lock_init(&g_comm_private_info.rst_module_ops[rst_subsys].rst_lock);

    for (rst_type = 0; rst_type < SUBSYS_RST_INT_MAX_TYPE_COUNT; rst_type++) {
        /* get virq */
        dts_int_index = SUBSYS_RST_INT_IDX +
            SUBSYS_RST_INT_MAX_TYPE_COUNT * rst_subsys + rst_type; /* base index offset is 5 */
        virq = irq_of_parse_and_map(node, dts_int_index);
        if (!virq) {
            LOG(LOG_ERROR, "irq_of_parse_and_map failed, dtb_index(0x%x)!", dts_int_index);
            return -EFAULT;
        }

        /* register interrupt handling function. */
        int_name = g_comm_private_info.rst_module_ops[rst_subsys].int_name[rst_type];
        (void)snprintf_s(int_name, IRQ_NAME_STRING_MAX_LEN, IRQ_NAME_STRING_MAX_LEN - 1,
                         "subsys_rst_int%u", dts_int_index);

        ret = request_irq(virq, sysctrl_rst_int_handle, 0, int_name, NULL);
        if (ret) {
            LOG(LOG_ERROR, "failed to request-irq rst, dtb_index(0x%x)!", dts_int_index);
            return -EFAULT;
        }

        /* configure interrupt number. */
        if (rst_type == SUBSYS_RST_INT_TYPE_RAISE) {
            g_comm_private_info.rst_module_ops[rst_subsys].rst_raise_virq = virq;
        } else {
            g_comm_private_info.rst_module_ops[rst_subsys].rst_fall_virq = virq;
        }
    }

    return 0;
}

static irqreturn_t sysctrl_rst_a55_lock_int_handle(s32 irq, void *dev_id)
{
    u32 rst_lock_bit = BIT(SYS_RST_LOCK_ID);
    subsys_rst_lock_info_s lock_info = {};
    u_sys_int_stauts sys_int_stauts;
    u32 rst_lock_locked = 0;
    u32 lock_sts = 0;

    sysctrl_reg_read(SYSCTRL_CSR_A55_ASSERT_INFO1_OFFSET_ADDR, (u32 *)(uintptr_t)&lock_info);
    sysctrl_reg_read(SYSCTRL_CSR_LOCK_CORE_ST_OFFSET_ADDR, &lock_sts);

    /* 清中断 */
    sys_int_stauts.val = 0;
    sys_int_stauts.bits.a55_lock_int_st = 1;
    sysctrl_reg_write(SYSCTRL_CSR_SYS_INT_STAUTS_OFFSET_ADDR, sys_int_stauts.val);

    if (((lock_sts >> HWLOCK_STS_BIT_NUM * SYS_RST_LOCK_ID) & HWLOCK_STATUS_MASK) != A55_LOCKED) {
        goto leave;
    }
    rst_lock_locked = 1;

    if (lock_info.subsys >= SUBSYS_RST_MAX_COUNT) {
        LOG(LOG_ERROR, "unknown subsys: %u", lock_info.subsys);
        goto leave;
    }

    if (lock_info.int_type == SUBSYS_RST_INT_TYPE_RAISE) {
        sysctrl_rst_raise_irq_handle(lock_info.subsys);
    } else {
        sysctrl_rst_fall_irq_handle(lock_info.subsys);
    }

    LOG(LOG_PRINT, "handled a55 rst lock, subsys: %u, type: %u", lock_info.subsys, lock_info.int_type);

leave:
    /* 释放复位硬件锁 */
    if (rst_lock_locked) {
        sysctrl_reg_read_write(SYSCTRL_CSR_A55_LOC_DREQ_OFFSET_ADDR, rst_lock_bit, rst_lock_bit);
    }

    return IRQ_HANDLED;
}

static s32 sysctrl_rst_a55_lock_int_init(struct device_node *node)
{
    u32 virq;
    s32 ret;

    virq = irq_of_parse_and_map(node, SUBSYS_RST_INT_A55_LOCK_IDX);
    if (!virq) {
        LOG(LOG_ERROR, "reset lock int parse irq failed, dtb_index(0x%x)!", SUBSYS_RST_INT_A55_LOCK_IDX);
        return -EFAULT;
    }

    ret = request_irq(virq, sysctrl_rst_a55_lock_int_handle, 0, "subsys_a55_lock_int", NULL);
    if (ret) {
        LOG(LOG_ERROR, "reset lock int request irq failed, dtb_index(0x%x)!", SUBSYS_RST_INT_A55_LOCK_IDX);
        return ret;
    }

    g_comm_private_info.a55_lock_virq = virq;

    return 0;
}

/**
 * @brief: initialize reset interrupt.
 * @param: pdev: pointer to platform device structure.
 * @retval: 0 is succes, other is failure
 */
static s32 sysctrl_rst_int_init(struct platform_device *pdev)
{
    s32 ret;
    u32 rst_subsys;
    u_sys_int_mask sys_int_mask;
    u_sys_int_stauts sys_int_stauts;
    struct device_node *node = pdev->dev.of_node;

    /* disable interrupt */
    sys_int_mask.val = 0;
    sys_int_mask.bits.hs_rst_int_mask = 0x1;
    sys_int_mask.bits.hs_rst_pos_mask = 0x1;

    /* Use SYS_RST_LOCK_ID hardware lock interrupt for inter-core interrupt notification */
    sys_int_mask.bits.a55_lock_int_mask = 0x1;
    sys_int_mask.bits.hs1_rst_int_mask = 0x1;
    sys_int_mask.bits.hs1_rst_pos_mask = 0x1;

    (void)sysctrl_reg_set_bits(SYSCTRL_CSR_SYS_INT_MASK_OFFSET_ADDR, sys_int_mask.val, 0x1);

    (void)memset_s((void *)&g_comm_private_info.rst_module_ops[0],
                   SUBSYS_RST_MAX_COUNT * sizeof(subsys_rst_module_ops_s), 0,
                   SUBSYS_RST_MAX_COUNT * sizeof(subsys_rst_module_ops_s));

    for (rst_subsys = 0; rst_subsys < SUBSYS_RST_MAX_COUNT; rst_subsys++) {
        INIT_DELAYED_WORK(&g_comm_private_info.rst_module_ops[rst_subsys].rst_delayed_work, subsys_rst_delay_func);
        spin_lock_init(&g_comm_private_info.rst_module_ops[rst_subsys].rst_lock);
        /* currently only enable interrupt handling for host domain, pcie domain is handled by secure M3. */
        if ((rst_subsys != SUBSYS_RST_HOST) && (rst_subsys != SUBSYS_RST_HOST1)) {
            continue;
        }

        ret = sysctrl_rst_subsys_int_init(rst_subsys, node);
        if (ret) {
            return ret;
        }
    }

    INIT_DELAYED_WORK(&g_comm_private_info.rst_module_ops[SUBSYS_RST_HOST].rst_delayed_work, host_rst_delay_func);

    ret = sysctrl_rst_a55_lock_int_init(node);
    if (ret) {
        return ret;
    }

    /* clear interrupt. */
    sys_int_stauts.val = 0;
    sys_int_stauts.bits.hs_rst_int_st = 0x1;
    sys_int_stauts.bits.hs_rst_pos_st = 0x1;
    sys_int_stauts.bits.a55_lock_int_st = 0x1;
    sys_int_stauts.bits.hs1_rst_int_st = 0x1;
    sys_int_stauts.bits.hs1_rst_pos_st = 0x1;
    (void)sysctrl_reg_write(SYSCTRL_CSR_SYS_INT_STAUTS_OFFSET_ADDR, sys_int_stauts.val);

    /* enable interrupt */
    sys_int_mask.val = 0;
    sys_int_mask.bits.hs_rst_int_mask = 0x1;
    sys_int_mask.bits.hs_rst_pos_mask = 0x1;
    sys_int_mask.bits.a55_lock_int_mask = 0x1;
    (void)sysctrl_reg_set_bits(SYSCTRL_CSR_SYS_INT_MASK_OFFSET_ADDR, sys_int_mask.val, 0x0);

    return 0;
}

/**
 * @brief: sysctrl interrupt handle function.
 * @param: irq: interrupt number.
 *         dev_id: parameters given during interrupt registration, not used
 * @retval: irqreturn_t
 */
static irqreturn_t sysctrl_int_handle(s32 irq, void *dev_id)
{
    u_sys_int_stauts sys_int_stauts = { 0 };

    /* 获取中断状态 */
    sysctrl_reg_read(SYSCTRL_CSR_SYS_INT_STAUTS_OFFSET_ADDR, &sys_int_stauts.val);
    LOG(LOG_ERROR, "Receive pll dlock int, int_sts(0x%x)!", sys_int_stauts.val);

    /* 清中断 */
    sys_int_stauts.val &= 0xb800;
    sysctrl_reg_write(SYSCTRL_CSR_SYS_INT_STAUTS_OFFSET_ADDR, sys_int_stauts.val);

    return IRQ_HANDLED;
}

/**
 * @brief: sysctl interrupt clear function.
 * @param: pdev: pointer to platform device structure.
 * @retval: 0 is success, other is failure
 */
void sysctrl_int_uinit(void)
{
    u_sys_int_mask sys_int_mask;

    /* 去使能硬件中断 */
    sys_int_mask.val = 0;
    sys_int_mask.bits.cpll_dlock_mask = 0x1;
    sys_int_mask.bits.ppll0_dlock_mask = 0x1;
    sys_int_mask.bits.ppll1_dlock_mask = 0x1;
    sys_int_mask.bits.ppll2_dlock_mask = 0x1;
    sysctrl_reg_set_bits(SYSCTRL_CSR_SYS_INT_MASK_OFFSET_ADDR, sys_int_mask.val, 0x1);

    /* 删除中断处理函数 */
    if (g_comm_private_info.fnpll_dlock_virq) {
        free_irq(g_comm_private_info.fnpll_dlock_virq, NULL);
        g_comm_private_info.fnpll_dlock_virq = 0;
    }

    return;
}

/**
 * @brief: sysctrl init
 * @param: pdev: pointer to platform device structure.
 * @retval: 0 is success, other is failure.
 */
static s32 sysctrl_int_init(struct platform_device *pdev)
{
    struct virq_map_tag {
        u32 *virq;
        const char *name;
    } virq_map = { &g_comm_private_info.fnpll_dlock_virq, "fnpll dlock interrupt" };
    struct device_node *node = pdev->dev.of_node;
    u_sys_int_stauts sys_int_stauts;
    u_sys_int_mask sys_int_mask;
    s32 ret;

    /* 去使能中断 */
    sys_int_mask.val = 0;
    sys_int_mask.bits.cpll_dlock_mask = 0x1;
    sys_int_mask.bits.ppll0_dlock_mask = 0x1;
    sys_int_mask.bits.ppll1_dlock_mask = 0x1;
    sys_int_mask.bits.ppll2_dlock_mask = 0x1;
    sysctrl_reg_set_bits(SYSCTRL_CSR_SYS_INT_MASK_OFFSET_ADDR, sys_int_mask.val, 0x1);

    /* 注册中断处理函数 */
    *(virq_map.virq) = irq_of_parse_and_map(node, 0);
    if (!*(virq_map.virq)) {
        LOG(LOG_ERROR, "irq_of_parse_and_map subsys int failed!");
        return -EFAULT;
    }

    ret = request_irq(*(virq_map.virq), sysctrl_int_handle, 0, virq_map.name, NULL);
    if (ret) {
        LOG(LOG_ERROR, "request irq dlock irq failed(%d)", ret);
        return -EFAULT;
    }

    /* 清中断 */
    sys_int_stauts.val = 0;
    sys_int_stauts.bits.cpll_dlock_st = 0x1;
    sys_int_stauts.bits.ppll0_dlock_st = 0x1;
    sys_int_stauts.bits.ppll1_dlock_st = 0x1;
    sysctrl_reg_write(SYSCTRL_CSR_SYS_INT_STAUTS_OFFSET_ADDR, sys_int_stauts.val);

    /* 使能中断 */
    sys_int_mask.val = 0;
    sys_int_mask.bits.cpll_dlock_mask = 0x1;
    sys_int_mask.bits.ppll0_dlock_mask = 0x1;
    sys_int_mask.bits.ppll1_dlock_mask = 0x1;
    sysctrl_reg_set_bits(SYSCTRL_CSR_SYS_INT_MASK_OFFSET_ADDR, sys_int_mask.val, 0x0);

    return 0;
}

/* unschedule workqueue. */
void cancel_rearming_delayed_workqueue(const struct workqueue_struct *wq, struct delayed_work *work)
{
    if (wq != NULL && work != NULL) {
        cancel_delayed_work_sync(work);
    }
}
EXPORT_SYMBOL(cancel_rearming_delayed_workqueue);

/**
 * @brief: device open function.
 * @param: inode: pointer to COMM device file INODE structure.
 *         file: pointer to COMM device file structure.
 * @retval: 0 is success, other is failure.
 */
static s32 comm_open(struct inode *inode, struct file *file)
{
    return 0;
}

/**
 * @brief: device release function.
 * @param: inode: pointer to COMM device file INODE structure.
 *         file: pointer to COMM device file structure.
 * @retval: 0 is success, other is failure.
 */
static s32 comm_release(struct inode *inode, struct file *file)
{
    return 0;
}

/**
 * @brief: device control function.
 * @param: file: pointer to COMM device file structure.
 *         cmd: ioctl command number.
 *         buf: ioctl command parameters.
 * @retval: 0 is success, other is failure.
 */
static long comm_ioctl(struct file *file, u32 cmd, unsigned long buf)
{
    s32 ret = 0;
    m_reset_s m_reset;
    u16 module_id = 0;

    switch (cmd) {
        /* chip module reset command. */
        case COMM_CMD_MOD_RESET:
            if (copy_from_user(&m_reset, (void *)(uintptr_t)buf, sizeof(m_reset_s))) {
                LOG(LOG_ERROR, "comm cmd(0x%x) copy_from_user fail!", cmd);
                return -EFAULT;
            }

            ret = m_reset_handle(m_reset.reg_offset, m_reset.mask);
            if (ret != 0) {
                LOG(LOG_ERROR, "comm cmd(0x%x) m_reset_handle fail!", cmd);
                return ret;
            }
            break;

        case COMM_CMD_IOCFG_CHECK:
            if (copy_from_user(&module_id, (void *)(uintptr_t)buf, sizeof(u16))) {
                LOG(LOG_ERROR, "comm iocfg_check copy fail");
                return -EFAULT;
            }

            /* If pins are configured to the write function, return 1, otherwise return 0 */
            if (!bdinfo_iocfg_check(module_id)) {
                LOG(LOG_ERROR, "comm iocfg_check fail");
                return -EINVAL;
            }
            break;

        case COMM_CMD_IOCFG_CONFIG:
            if (copy_from_user(&module_id, (void *)(uintptr_t)buf, sizeof(u16))) {
                LOG(LOG_ERROR, "comm iocfg_config copy fail");
                return -EFAULT;
            }

            ret = bdinfo_set_module_iocfg(module_id);
            break;

        default:
            LOG(LOG_ERROR, "comm cmd(0x%x) isn't support!", cmd);
            return -EINVAL;
    }

    return ret;
}

const struct file_operations g_comm_fops = {
    .owner = THIS_MODULE,
    .open = comm_open,
    .release = comm_release,
    .unlocked_ioctl = comm_ioctl,
};

/**
 * @brief: lp_subsys_ecc interrupt handler
 * @param: irq: interrupt number
 * @param: dev_id: pointer to device-specific data
 * @retval: irqreturn_t: IRQ_HANDLED if the interrupt was handled, IRQ_NONE otherwise
 */
static irqreturn_t lp_subsys_ecc_int_handle(s32 irq, void *dev_id)
{
    u_lpsc_ecc_int_raw lpsc_ecc_int_raw = {};

    lp_subsys_reg_read(LP_SUBSYS_CSR_LPSC_ECC_INT_RAW_OFFSET_ADDR, &lpsc_ecc_int_raw.val);

    if (lpsc_ecc_int_raw.val) {
        LOG(LOG_ERROR, "lp subsys has ecc err(0x%x)!", lpsc_ecc_int_raw.val);
    }

    lp_subsys_reg_write(LP_SUBSYS_CSR_LPSC_ECC_INT_RAW_OFFSET_ADDR, lpsc_ecc_int_raw.val);

    return IRQ_HANDLED;
}

/**
 * @brief: Unregister ECC error interrupt handler
 * @param: void
 * @retval: void
 */
static void subsys_ecc_int_uninit(void)
{
    /* 去使能硬件中断 */
    lp_subsys_reg_write(LP_SUBSYS_CSR_LPSC_ECC_INT_MASK_OFFSET_ADDR, 0x0);

    /* 删除中断处理函数 */
    if (g_comm_private_info.lp_ecc_virq) {
        free_irq(g_comm_private_info.lp_ecc_virq, NULL);
        g_comm_private_info.lp_ecc_virq = 0;
    }

    return;
}

/**
 * @brief: Register lp ecc interrupt
 * @param: pdev: pointer to platform device structure
 * @retval: s32: 0 if successful, non-zero on failure
 */
static s32 subsys_ecc_int_init(struct platform_device *pdev)
{
    struct device_node *node = pdev->dev.of_node;
    u32 virq = 0;
    s32 ret = 0;

    /* 去使能硬件中断 */
    lp_subsys_reg_write(LP_SUBSYS_CSR_LPSC_ECC_INT_MASK_OFFSET_ADDR, 0x0);

    /* 注册中断处理函数 */
    virq = irq_of_parse_and_map(node, SUBSYS_ECC_INT_IDX);
    if (!virq) {
        LOG(LOG_ERROR, "lp subsys ecc interrupt parse irq failed, index(0x%x)!", SUBSYS_ECC_INT_IDX);
        return -EFAULT;
    }

    ret = request_irq(virq, (irq_handler_t)lp_subsys_ecc_int_handle, 0, "lp ecc interrupt", NULL);
    if (ret) {
        LOG(LOG_ERROR, "lp subsys ecc interrupt request irq failed(%d)", ret);
        return -EFAULT;
    }
    g_comm_private_info.lp_ecc_virq = virq;

    /* 清除所有lp ecc中断状态 */
    lp_subsys_reg_write(LP_SUBSYS_CSR_LPSC_ECC_INT_RAW_OFFSET_ADDR, 0x3fffff);

    /* 使能所有lp ecc中断 */
    lp_subsys_reg_write(LP_SUBSYS_CSR_LPSC_ECC_INT_MASK_OFFSET_ADDR, 0x3fffff);

    return 0;
}

static s32 comm_int_init(struct platform_device *pdev)
{
    s32 ret;

    ret = sysctrl_rst_int_init(pdev);
    if (ret) {
        LOG(LOG_ERROR, "sysctrl_rst_int_init failed!");
        goto sysctrl_rst_init_err;
    }

    ret = sysctrl_int_init(pdev);
    if (ret) {
        LOG(LOG_ERROR, "sysctrl_int_init failed!");
        goto sysctrl_int_init_err;
    }

    ret = subsys_ecc_int_init(pdev);
    if (ret) {
        LOG(LOG_ERROR, "subsys_ecc_int_init failed!\n");
        goto subsys_ecc_init_err;
    }

    return 0;
subsys_ecc_init_err:
    subsys_ecc_int_uninit();
sysctrl_int_init_err:
    sysctrl_int_uinit();
sysctrl_rst_init_err:
    sysctrl_rst_int_uinit();

    return ret;
}

/**
 * @brief: comm device driver、function entry.
 * @param: pdev: pointer to platform device structure.
 * @retval: 0 is success, other is failure.
 */
static int comm_probe(struct platform_device *pdev)
{
    int ret;
    u32 i;

    g_comm_dev = (cdev_st *)kzalloc(sizeof(cdev_st), GFP_KERNEL);
    if (!g_comm_dev) {
        LOG(LOG_ERROR, "comm_dev kzalloc err!");
        return -ENOMEM;
    }

    ret = comm_init_dev(g_comm_dev, &g_comm_fops, g_comm_dev_name);
    if (ret) {
        LOG(LOG_ERROR, "comm_init failed(0x%x)!", ret);
        goto dev_init_err;
    }

    ret = comm_hi309x_plat_init();
    if (ret) {
        LOG(LOG_ERROR, "hi309x plat init failed(0x%x)!", ret);
        goto comm_init_err;
    }

    for (i = 0; i < sizeof(g_module_init_map) / sizeof(g_module_init_map[0]); i++) {
        ret = g_module_init_map[i].module_init_fun();
        if (ret < 0) {
            LOG(LOG_ERROR, g_module_init_map[i].error_info);
            goto module_init_err;
        }
    }

    ret = comm_int_init(pdev);
    if (ret) {
        LOG(LOG_ERROR, "comm interrupt init failed(%d)!", ret);
        goto err_exit;
    }

    LOG(LOG_ERROR, "comm_probe success!");

    return 0;
err_exit:
    for (; i > 0; i--) {
        (void)g_module_init_map[i - 1].module_exit_fun(); /* if i defined as int type, pclint error */
    }
module_init_err:
    for (i = (sizeof(g_module_init_map) / sizeof(g_module_init_map[0])); i > 0; i--) {
        (void)g_module_init_map[i - 1].module_exit_fun(); /* if i defined as int type, pclint error */
    }

comm_init_err:
    comm_cleanup_dev(g_comm_dev);

dev_init_err:
    kfree(g_comm_dev);
    g_comm_dev = NULL;

    return ret;
}

/**
 * @brief: comm device driver, common function unload function.
 * @param: pdev: pointer to platform device structure.
 * @retval: 0
 */
static int comm_remove(struct platform_device *pdev)
{
    u32 i;

    subsys_ecc_int_uninit();
    sysctrl_int_uinit();
    sysctrl_rst_int_uinit();

    for (i = (sizeof(g_module_init_map) / sizeof(g_module_init_map[0])); i > 0; i--) {
        (void)g_module_init_map[i - 1].module_exit_fun(); /* if i defined as int type, pclint error */
    }

    if (g_comm_dev) {
        comm_cleanup_dev(g_comm_dev);

        kfree(g_comm_dev);
        g_comm_dev = NULL;
    }

    return 0;
}

static const struct of_device_id g_comm_match[] = {
    { .compatible = "hisilicon, hisi-comm" }, {}
};

static struct platform_driver g_comm_driver = {
    .driver = {
        .name = DEV_COMM_NAME,
        .of_match_table = g_comm_match,
    },

    .probe = comm_probe,
    .remove = comm_remove,
};
module_platform_driver(g_comm_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("comm driver");
