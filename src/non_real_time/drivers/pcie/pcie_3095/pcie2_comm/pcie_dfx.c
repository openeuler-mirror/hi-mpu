// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * hibmc pcie rc dfx source file
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#include <linux/module.h>
#include <linux/fs.h>
#include <linux/slab.h>
#include <linux/proc_fs.h>
#include <linux/sched.h>
#include <linux/cdev.h>
#include <linux/module.h>
#include <linux/delay.h>
#include <linux/types.h>
#include <linux/io.h>
#include <linux/proc_fs.h>
#include <linux/device.h>

#include "pcie_rc_reg.h"
#include "pcie_rc_drv.h"
#include "comm_knl_api.h"
#include "pcie_dfx.h"

#define TRACE_STR_NUM   (0x20)

#define TXDETRX_SHIFT 48 // txdetrx in MAC_REG_LTSSM_TRACER_OUTPUT_2
#define TXDETRX_MASK 0xffff
#define OUTPUT2_TRAIN_BIT_MAP_SHIFT 32 // train_bit_map in MAC_REG_LTSSM_TRACER_OUTPUT_2
#define OUTPUT2_TRAIN_BIT_MAP_MASK 0xffff
#define SUCC_SPEED_NEGO_SHIFT 31 // suceessful_speed_negotiation in MAC_REG_LTSSM_TRACER_OUTPUT_1
#define SUCC_SPEED_NEGO_MASK 0x1
#define CHANGE_SPEED_RECOVERY_SHIFT 30 // changed_speed_recovery in MAC_REG_LTSSM_TRACER_OUTPUT_1
#define CHANGE_SPEED_RECOVERY_MASK 0x1
#define ANY_LAN_RCV_SPEED_CHANGE_SHIFT 29 // any_lane_rcv_speed_change in MAC_REG_LTSSM_TRACER_OUTPUT_1
#define ANY_LAN_RCV_SPEED_CHANGE_MASK 0x1
#define RXL0S_TO_RECOVERY_SHIFT 28 // rxl0s_to_recovery in MAC_REG_LTSSM_TRACER_OUTPUT_1
#define RXL0S_TO_RECOVERY_MASK 0x1
#define ANY_DET_EIEOS_TS_SHIFT 27 // any_det_eieos_ts in MAC_REG_LTSSM_TRACER_OUTPUT_1
#define ANY_DET_EIEOS_TS_MASK 0x1
#define DIRECTED_SPEED_CHANGE_SHIFT 26 // directed_speed_change in MAC_REG_LTSSM_TRACER_OUTPUT_1
#define DIRECTED_SPEED_CHANGE_MASK 0x1
#define ALL_PHY_RXE_RX_SKIP_SHIFT 25 // all_phy_rxeleidle_or_rx_skp_interval_timeout in MAC_REG_LTSSM_TRACER_OUTPUT_1
#define ALL_PHY_RXE_RX_SKIP_MASK 0x1
#define DL_RETRAIN_SHIFT 24 // dl_retrain in MAC_REG_LTSSM_TRACER_OUTPUT_1
#define DL_RETRAIN_MASK 0x1
#define RCV_EIOS_SHIFT 23 // rcv_eios in MAC_REG_LTSSM_TRACER_OUTPUT_1
#define RCV_EIOS_MASK 0x1
#define ANY_CHANGE_PIPE_SHIFT 22 // any_change_pipe_req in MAC_REG_LTSSM_TRACER_OUTPUT_1
#define ANY_CHANGE_PIPE_MASK 0x1
#define RXL0S_ST_SHIFT 20 // rxl0s_st in MAC_REG_LTSSM_TRACER_OUTPUT_1
#define RXL0S_ST_MASK 0x3
#define OUTPUT1_TRAIN_BIT_MAP_SHIFT 12 // train_bit_map in MAC_REG_LTSSM_TRACER_OUTPUT_1
#define OUTPUT1_TRAIN_BIT_MAP_MASK 0x7f
#define MAC_RATE_SHIFT 10 // mac_rate in MAC_REG_LTSSM_TRACER_OUTPUT_1
#define MAC_RATE_MASK 0x3
#define DURATION_COUNTER_SHIFT 6 // duration_counter in MAC_REG_LTSSM_TRACER_OUTPUT_1
#define DURATION_COUNTER_MASK 0xf
#define LTSSM_ST_SHIFT 0 // ltssm_st in MAC_REG_LTSSM_TRACER_OUTPUT_1
#define LTSSM_ST_MASK 0x3f

#define GET_LTSSM_TRACER_RETRY_CNT 1250
#define GET_LTSSM_TRACER_RETRY_INTERVAL 20 // us

#define TRACER_MODE_BIT 7
#define LTSSM_TRACER_ADDR_ROLLBACK 1
#define TRACER_OUTPUT_2_SHIFT 32
#define MAX_TRACER_ADDR_INDEX 63

#define print_sys(buf, count, buff_size, fmt, ...) do { \
    if ((*count) < (buff_size)) { \
        (*count) += (u64)(u32)snprintf_s(buf + (*count), (size_t)(buff_size - (*count)), \
            (size_t)(buff_size - (*count)), fmt, ##__VA_ARGS__); \
    } \
    if ((*count) >= buff_size) { \
        (*count) = buff_size; \
    } \
} while (0)

struct pcie_ltssm_num_string {
    int ltssm;
    char ltssm_c[TRACE_STR_NUM];
};

struct pcie_ltssm_num_string g_ltssm_string_table[] = {
    {0x0,  "ltssm_init"},
    {0x1,  "ltssm_reset_pipe_afifo"},
    {0x2,  "ltssm_detect_quiet"},
    {0x3,  "ltssm_detect_active"},
    {0x4,  "ltssm_detect_wait"},
    {0x5,  "ltssm_detect_pwr_p0"},
    {0x6,  "ltssm_poll_active"},
    {0x7,  "ltssm_poll_config"},
    {0x8,  "ltssm_poll_comp"},
    {0x9,  "ltssm_config_lw_str"},
    {0xa,  "ltssm_config_lw_acc"},
    {0xb,  "ltssm_config_ln_wait"},
    {0xc,  "ltssm_config_ln_acc"},
    {0xd,  "ltssm_config_complete"},
    {0xe,  "ltssm_config_idle1"},
    {0xf,  "ltssm_config_idle2"},
    {0x10, "ltssm_l0"},
    {0x11, "ltssm_rx_l0s"},
    {0x14, "ltssm_rx_l0s_entry"},
    {0x15, "ltssm_rx_l0s_idle"},
    {0x16, "ltssm_rx_l0s_fts"},
    {0x17, "ltssm_rx_l1"},
    {0x18, "ltssm_rx_l2"},
    {0x19, "ltssm_tx_beacon_begin"},
    {0x1a, "ltssm_tx_beacon_end"},
    {0x30, "ltssm_tx_eios_st"},
    {0x31, "ltssm_chg_rate_gen1"},
    {0x32, "ltssm_change_power"},
    {0x33, "ltssm_hot_reset"},
    {0x34, "ltssm_disable_p1"},
    {0x35, "ltssm_disable_p2"},
    {0x38, "ltssm_loopback_entry"},
    {0x39, "ltssm_loopback_active"},
    {0x3a, "ltssm_loopback_exit"},
    {0x20, "ltssm_recovery_rcvlock"},
    {0x21, "ltssm_recovery_rcvcfg"},
    {0x22, "ltssm_recovery_speed"},
    {0x23, "ltssm_recovery_idle1"},
    {0x24, "ltssm_recovery_idle2"},
    {0x25, "ltssm_recovery_eq_p0"},
    {0x26, "ltssm_recovery_eq_p1"},
    {0x27, "ltssm_recovery_eq_p2"},
    {0x28, "ltssm_recovery_eq_p3"},
    {-1,   "unknown"}
};

static u32 pcie_core_port_reg_rd(void *base_addr, u32 offset, u32 reg)
{
    return readl(base_addr + offset + reg);
}

static void pcie_core_port_reg_wr(void *base_addr, u32 offset, u32 reg, u32 val)
{
    writel(val, base_addr + offset + reg);
}

static u32 pcie_cfg_read(void __iomem *base, u32 offset)
{
    return readl(base + PCIE_EPF_CFGSPACE_BASE + offset);
}

static int hisi_pcie_get_sel_trace_rx_data_mode(void *base_addr)
{
    U_MAC_LTSSM_TRACER_CFG0 reg_val;

    reg_val.u32 = pcie_core_port_reg_rd(base_addr, MAC_REG_OFFSET, PCIe_HIPCIEC_MAC_REG_MAC_LTSSM_TRACER_CFG0_REG);
    return reg_val.bits.sel_trace_rx_data_mode;
}

static int hisi_pcie_get_ltssm_tracer_last_waddr(void *base_addr, u32 *val)
{
    U_MAC_REG_LTSSM_TRACER_LAST_ADDR reg_val;

    reg_val.u32 = pcie_core_port_reg_rd(base_addr,
        MAC_REG_OFFSET, PCIe_HIPCIEC_MAC_REG_MAC_REG_LTSSM_TRACER_LAST_ADDR_REG);
    *val = reg_val.bits.ltssm_tracer_last_waddr;

    return 0;
}

static int hisi_pcie_get_ltssm_tracer_addr_rollback(void *base_addr, u32 *val)
{
    U_MAC_REG_LTSSM_TRACER_LAST_ADDR reg_val;

    reg_val.u32 = pcie_core_port_reg_rd(base_addr,
        MAC_REG_OFFSET, PCIe_HIPCIEC_MAC_REG_MAC_REG_LTSSM_TRACER_LAST_ADDR_REG);
    *val = reg_val.bits.ltssm_tracer_addr_rollback;

    return 0;
}

static int hisi_pcie_get_ltssm_tracer_data_ok(void *base_addr, u32 *val)
{
    U_MAC_REG_LTSSM_TRACER_OUTPUT_OK reg_val;

    reg_val.u32 = pcie_core_port_reg_rd(base_addr,
        MAC_REG_OFFSET, PCIe_HIPCIEC_MAC_REG_MAC_REG_LTSSM_TRACER_OUTPUT_OK_REG);
    *val = reg_val.bits.ltssm_tracer_data_ok;

    return 0;
}

static int hisi_pcie_set_reg_ltssm_tracer_raddr(void *base_addr, u32 val)
{
    U_MAC_REG_LTSSM_TRACERADDR reg_val;

    reg_val.u32 = pcie_core_port_reg_rd(base_addr,
        MAC_REG_OFFSET, PCIe_HIPCIEC_MAC_REG_MAC_REG_LTSSM_TRACERADDR_REG);
    reg_val.bits.reg_ltssm_tracer_raddr = val;
    pcie_core_port_reg_wr(base_addr,
        MAC_REG_OFFSET, PCIe_HIPCIEC_MAC_REG_MAC_REG_LTSSM_TRACERADDR_REG, reg_val.u32);

    return 0;
}

static int hisi_pcie_get_mac_reg_ltssm_tracer_output_1(void *base_addr, u32 *val)
{
    U_MAC_REG_LTSSM_TRACER_OUTPUT_1 reg_val;

    reg_val.u32 = pcie_core_port_reg_rd(base_addr,
        MAC_REG_OFFSET, PCIe_HIPCIEC_MAC_REG_MAC_REG_LTSSM_TRACER_OUTPUT_1_REG);
    *val = reg_val.u32;

    return 0;
}

static int hisi_pcie_get_mac_reg_ltssm_tracer_output_2(void *base_addr, u32 *val)
{
    U_MAC_REG_LTSSM_TRACER_OUTPUT_2 reg_val;

    reg_val.u32 = pcie_core_port_reg_rd(base_addr,
        MAC_REG_OFFSET, PCIe_HIPCIEC_MAC_REG_MAC_REG_LTSSM_TRACER_OUTPUT_2_REG);
    *val = reg_val.u32;

    return 0;
}

static int pcie_get_ltssm_trace_rollback(void *base_addr, u64 *ltssm_status, u32 *ltssm_num)
{
    u32 i = 0;
    u32 trace_addr;
    u32 addr_index;
    u32 value;
    unsigned long j;

    value = hisi_pcie_get_sel_trace_rx_data_mode(base_addr);
    *ltssm_status = GetBit(value, TRACER_MODE_BIT);
    i++;

    (void)hisi_pcie_get_ltssm_tracer_last_waddr(base_addr, &trace_addr);
    addr_index = trace_addr;

    do {
        (void)hisi_pcie_set_reg_ltssm_tracer_raddr(base_addr, addr_index);

        for (j = 0 ; j < GET_LTSSM_TRACER_RETRY_CNT; j++) {
            (void)hisi_pcie_get_ltssm_tracer_data_ok(base_addr, &value);
            if (value) {
                break;
            }
            udelay(GET_LTSSM_TRACER_RETRY_INTERVAL);
        }
        if (j >= GET_LTSSM_TRACER_RETRY_CNT) {
            printk("pcie_get_ltssm_tracer_data_ok failed!\n");
            return -EBUSY;
        }

        (void)hisi_pcie_get_mac_reg_ltssm_tracer_output_2(base_addr, &value);
        *(ltssm_status + i) = value;
        (void)hisi_pcie_get_mac_reg_ltssm_tracer_output_1(base_addr, &value);
        *(ltssm_status + i) = (*(ltssm_status + i) << TRACER_OUTPUT_2_SHIFT) | value;
        i++;

        if (addr_index == MAX_TRACER_ADDR_INDEX) {
            addr_index = 0;
        } else {
            addr_index++;
        }
    } while (addr_index != trace_addr);
    *ltssm_num = i;
    printk("PCIe ltssm trace lasttrace_addr:0x%x", trace_addr);

    return 0;
}

static int pcie_get_ltssm_trace(void *base_addr, u64 *ltssm_status, u32 *ltssm_num)
{
    u32 i = 0;
    u32 temp_val;
    u32 trace_addr = 0;
    u32 addr_index = 0;
    unsigned long j;

    (void)hisi_pcie_get_ltssm_tracer_addr_rollback(base_addr, &temp_val);
    if (temp_val == LTSSM_TRACER_ADDR_ROLLBACK) {
        return pcie_get_ltssm_trace_rollback(base_addr, ltssm_status, ltssm_num);
    }

    temp_val = hisi_pcie_get_sel_trace_rx_data_mode(base_addr);
    *ltssm_status = GetBit(temp_val, TRACER_MODE_BIT);
    i++;

    (void)hisi_pcie_get_ltssm_tracer_last_waddr(base_addr, &trace_addr);

    while (addr_index < trace_addr) {
        (void)hisi_pcie_set_reg_ltssm_tracer_raddr(base_addr, addr_index);

        for (j = 0 ; j < GET_LTSSM_TRACER_RETRY_CNT; j++) {
            (void)hisi_pcie_get_ltssm_tracer_data_ok(base_addr, &temp_val);
            if (temp_val) {
                break;
            }
            udelay(GET_LTSSM_TRACER_RETRY_INTERVAL);
        }
        if (j >= GET_LTSSM_TRACER_RETRY_CNT) {
            printk("pcie_get_ltssm_tracer_data_ok failed!\n");
            return -EBUSY;
        }

        (void)hisi_pcie_get_mac_reg_ltssm_tracer_output_2(base_addr, &temp_val);
        *(ltssm_status + i) = temp_val;
        (void)hisi_pcie_get_mac_reg_ltssm_tracer_output_1(base_addr, &temp_val);
        *(ltssm_status + i) = (*(ltssm_status + i) << TRACER_OUTPUT_2_SHIFT) | temp_val;

        i++;
        addr_index++;
    }

    *ltssm_num = i;
    printk("PCIe ltssm trace lasttrace_addr:0x%x", trace_addr);
    return 0;
}

static int hisi_pcie_ltssm_string_get(u32 ltssm, char **ltssm_s)
{
    u32 i = 0;

    while (g_ltssm_string_table[i].ltssm >= 0) {
        if ((u32)g_ltssm_string_table[i].ltssm != ltssm) {
            i++;
            continue;
        }
        break;
    }

    *ltssm_s = g_ltssm_string_table[i].ltssm_c;

    return 0;
}

static void pcie_print_ltssm_trace_to_log(void *base_addr, u64 *ltssm_info, u32 ltssm_num)
{
    u32 i;
    char *ltssm_c = NULL;

    printk("PCIe port0 link status: 0x%08x\n",
            pcie_core_port_reg_rd(base_addr, MAC_REG_OFFSET, PCIe_HIPCIEC_MAC_REG_MAC_REG_LINK_INFO_REG));
    printk("ltssm tracer: \n");
    printk("    trace mode: %llx\n", *ltssm_info);
    printk("    ltssm[ii]:  63:48 47:32 31 30 29 28 27 26 25 24 23 22 21:20 19:12 11:10 9:6 5:0  ltssm\n");
    for (i = 1; i < ltssm_num; i++) {
        (void)hisi_pcie_ltssm_string_get(((u32)*(ltssm_info + i)) & LTSSM_ST_MASK, &ltssm_c);
        printk("ltssm[%02u]: 0x%04x %04x %x %x %x %x %x %x %x %x %x %x %x  %02x  %x  %x  %02x  %s\n",
            i, (unsigned int)(*(ltssm_info + i) >> TXDETRX_SHIFT) & TXDETRX_MASK,
            (unsigned int)(*(ltssm_info + i) >> OUTPUT2_TRAIN_BIT_MAP_SHIFT) & OUTPUT2_TRAIN_BIT_MAP_MASK,
            (unsigned int)(*(ltssm_info + i) >> SUCC_SPEED_NEGO_SHIFT) & SUCC_SPEED_NEGO_MASK,
            (unsigned int)(*(ltssm_info + i) >> CHANGE_SPEED_RECOVERY_SHIFT) & CHANGE_SPEED_RECOVERY_MASK,
            (unsigned int)(*(ltssm_info + i) >> ANY_LAN_RCV_SPEED_CHANGE_SHIFT) & ANY_LAN_RCV_SPEED_CHANGE_MASK,
            (unsigned int)(*(ltssm_info + i) >> RXL0S_TO_RECOVERY_SHIFT) & RXL0S_TO_RECOVERY_MASK,
            (unsigned int)(*(ltssm_info + i) >> ANY_DET_EIEOS_TS_SHIFT) & ANY_DET_EIEOS_TS_MASK,
            (unsigned int)(*(ltssm_info + i) >> DIRECTED_SPEED_CHANGE_SHIFT) & DIRECTED_SPEED_CHANGE_MASK,
            (unsigned int)(*(ltssm_info + i) >> ALL_PHY_RXE_RX_SKIP_SHIFT) & ALL_PHY_RXE_RX_SKIP_MASK,
            (unsigned int)(*(ltssm_info + i) >> DL_RETRAIN_SHIFT) & DL_RETRAIN_MASK,
            (unsigned int)(*(ltssm_info + i) >> RCV_EIOS_SHIFT) & RCV_EIOS_MASK,
            (unsigned int)(*(ltssm_info + i) >> ANY_CHANGE_PIPE_SHIFT) & ANY_CHANGE_PIPE_MASK,
            (unsigned int)(*(ltssm_info + i) >> RXL0S_ST_SHIFT) & RXL0S_ST_MASK,
            (unsigned int)(*(ltssm_info + i) >> OUTPUT1_TRAIN_BIT_MAP_SHIFT) & OUTPUT1_TRAIN_BIT_MAP_MASK,
            (unsigned int)(*(ltssm_info + i) >> MAC_RATE_SHIFT) & MAC_RATE_MASK,
            (unsigned int)(*(ltssm_info + i) >> DURATION_COUNTER_SHIFT) & DURATION_COUNTER_MASK,
            (unsigned int)(*(ltssm_info + i)) & LTSSM_ST_MASK,
            ltssm_c);
    }
}

static void pcie_print_ltssm_trace_to_console(void *base_addr, u64 *ltssm_input, u32 ltssm_num, print_info *info)
{
    u32 i;
    char *ltssm_c = NULL;

    if (info != NULL) {
        print_sys(info->buff, &info->used_lenth, info->buff_size,
            "PCIe port[%u] link status: 0x%08x\n", 0,
            pcie_core_port_reg_rd(base_addr, MAC_REG_OFFSET, PCIe_HIPCIEC_MAC_REG_MAC_REG_LINK_INFO_REG));
        print_sys(info->buff, &info->used_lenth, info->buff_size,
            "ltssm tracer: \n");
        print_sys(info->buff, &info->used_lenth, info->buff_size,
            "trace mode: %llx\n", *ltssm_input);
        print_sys(info->buff, &info->used_lenth, info->buff_size,
            "ltssm[ii]:  63:48 47:32 31 30 29 28 27 26 25 24 23 22 21:20 19:12 11:10 9:6 5:0  ltssm\n");
        for (i = 1; i < ltssm_num; i++) {
            (void)hisi_pcie_ltssm_string_get(((u32)*(ltssm_input + i)) & LTSSM_ST_MASK, &ltssm_c);
            print_sys(info->buff, &info->used_lenth, info->buff_size,
                "ltssm[%02u]: 0x%04x %04x %x %x %x %x %x %x %x %x %x %x %x  %02x  %x  %x  %02x  %s\n",
                i, (unsigned int)(*(ltssm_input + i) >> TXDETRX_SHIFT) & TXDETRX_MASK,
                (unsigned int)(*(ltssm_input + i) >> OUTPUT2_TRAIN_BIT_MAP_SHIFT) & OUTPUT2_TRAIN_BIT_MAP_MASK,
                (unsigned int)(*(ltssm_input + i) >> SUCC_SPEED_NEGO_SHIFT) & SUCC_SPEED_NEGO_MASK,
                (unsigned int)(*(ltssm_input + i) >> CHANGE_SPEED_RECOVERY_SHIFT) & CHANGE_SPEED_RECOVERY_MASK,
                (unsigned int)(*(ltssm_input + i) >> ANY_LAN_RCV_SPEED_CHANGE_SHIFT) & ANY_LAN_RCV_SPEED_CHANGE_MASK,
                (unsigned int)(*(ltssm_input + i) >> RXL0S_TO_RECOVERY_SHIFT) & RXL0S_TO_RECOVERY_MASK,
                (unsigned int)(*(ltssm_input + i) >> ANY_DET_EIEOS_TS_SHIFT) & ANY_DET_EIEOS_TS_MASK,
                (unsigned int)(*(ltssm_input + i) >> DIRECTED_SPEED_CHANGE_SHIFT) & DIRECTED_SPEED_CHANGE_MASK,
                (unsigned int)(*(ltssm_input + i) >> ALL_PHY_RXE_RX_SKIP_SHIFT) & ALL_PHY_RXE_RX_SKIP_MASK,
                (unsigned int)(*(ltssm_input + i) >> DL_RETRAIN_SHIFT) & DL_RETRAIN_MASK,
                (unsigned int)(*(ltssm_input + i) >> RCV_EIOS_SHIFT) & RCV_EIOS_MASK,
                (unsigned int)(*(ltssm_input + i) >> ANY_CHANGE_PIPE_SHIFT) & ANY_CHANGE_PIPE_MASK,
                (unsigned int)(*(ltssm_input + i) >> RXL0S_ST_SHIFT) & RXL0S_ST_MASK,
                (unsigned int)(*(ltssm_input + i) >> OUTPUT1_TRAIN_BIT_MAP_SHIFT) & OUTPUT1_TRAIN_BIT_MAP_MASK,
                (unsigned int)(*(ltssm_input + i) >> MAC_RATE_SHIFT) & MAC_RATE_MASK,
                (unsigned int)(*(ltssm_input + i) >> DURATION_COUNTER_SHIFT) & DURATION_COUNTER_MASK,
                (unsigned int)(*(ltssm_input + i)) & LTSSM_ST_MASK,
                ltssm_c);
        }
    }
}

static int pcie_ltssm_trace_show(void *base_addr, print_info *info)
{
    u32 ltssm_num = 0;
    u64 ltssm_st_save[TRACER_DEPTH];

    (void)pcie_get_ltssm_trace(base_addr, ltssm_st_save, &ltssm_num);
    printk("ltssm_num::: %u\n", ltssm_num);
    pcie_print_ltssm_trace_to_log(base_addr, ltssm_st_save, ltssm_num);
    pcie_print_ltssm_trace_to_console(base_addr, ltssm_st_save, ltssm_num, info);

    agentdev_pcie_set_reg_ltssm_tracer_recap(base_addr, 0x3);
    return 0;
}

static ssize_t dfx_ltssm_trace_show(void *base_addr, struct device_attribute *attr, char *buf)
{
    print_info info;

    info.buff = buf;
    info.buff_size = PAGE_SIZE * 5;
    info.used_lenth = 0;

    pcie_ltssm_trace_show(base_addr, &info);
    return (int)info.used_lenth;
}

char buf[PAGE_SIZE * 5];
static ssize_t pcie_dfx_show(struct file *filp, char __user *data, size_t count, loff_t *ppos)
{
    struct pcie_dev_info *pcie_dev = filp->private_data;
    ssize_t size;

    if (!pcie_dev || !pcie_dev->base_addr) {
        printk("pcie base addr is null, pcie_dev:%p\n", pcie_dev);
        return 0;
    }

    size = dfx_ltssm_trace_show(pcie_dev->base_addr, NULL, buf);
    if (copy_to_user(data, buf, size)) {
        printk("copy ltssm to user failed\n");
    }

    return size;
}

static void pcie_get_ras_status(void __iomem *base)
{
    LOG(LOG_PRINT, "PCIE_EPF_CFGSPACE_PCIHDR_CMDSTS_REG: 0x%x", pcie_cfg_read(base, PCIE_EPF_CFGSPACE_PCIHDR_CMDSTS_REG));
    LOG(LOG_PRINT, "DEVICE_CTRL_STATUS: 0x%x", pcie_cfg_read(base, DEVICE_CTRL_STATUS));
}

static long pcie_ioctl(struct file *filp, u32 command, unsigned long arg)
{
    struct pcie_dev_info *pcie_dev = filp->private_data;
    long ret = 0;

    if (!pcie_dev || !pcie_dev->base_addr) {
        LOG(LOG_ERROR, "pcie base addr is null, pcie_dev:%p\n", pcie_dev);
        return 0;
    }

    ret = comm_ioc_parm_check(command, (void __user *)arg, PCIe_IOC_MAGIC, PCIe_IOC_MAXNR);
    if (ret) {
        return ret;
    }

    switch (command) {
        case PCIe_CMD_GET_RAS_STATUS:
            pcie_get_ras_status(pcie_dev->base_addr);
            break;
        default:
            LOG(LOG_ERROR, "PCIe cmd(%u) isn't support.", _IOC_NR(command));
            ret = -EINVAL;
    }

    return ret;
}

static s32 pcie_dfx_open(struct inode *inode, struct file *filp)
{
    struct pcie_dev_info *pcie_dev = NULL;

    pcie_dev = (struct pcie_dev_info *)container_of(inode->i_cdev, cdev_st, cdev);
    if (pcie_dev) {
        filp->private_data = pcie_dev;
    } else {
        printk("pcie file can not find");
        filp->private_data = NULL;
        return -ENODEV;
    }

    return 0;
}

static const struct file_operations g_pcie_fops = {
    .open = pcie_dfx_open,
    .read = pcie_dfx_show,
    .unlocked_ioctl = pcie_ioctl,
    .owner = THIS_MODULE,
};

static struct pcie_dev_info g_pcie_dev_info[PCIE_CORE_NUM] = {0};

#define PCIE0_DEV_NAME  "hisi_pcie0"
#define PCIE1_DEV_NAME  "hisi_pcie1"
#define PCIE_DEV_MINOR_NUMBER   0
#define PCIE_DEV_REG_NUMBER     1

static int pcie_dev_create(u32 chip_id, void *base_addr)
{
    const char *dev_name;
    s32 ret;

    dev_name = (chip_id == 0) ? PCIE0_DEV_NAME : PCIE1_DEV_NAME;

    ret = comm_init_dev(&g_pcie_dev_info[chip_id].pcie_cdev, &g_pcie_fops, dev_name);
    if (ret) {
        LOG(LOG_ERROR, "pcie ep init dev err(%d)!", ret);
        return ret;
    }

    g_pcie_dev_info[chip_id].base_addr = base_addr;

    return 0;
}

static void pcie_dev_destroy(u32 chip_id)
{
    comm_cleanup_dev(&g_pcie_dev_info[chip_id].pcie_cdev);

    return;
}

void pcie_sysfs_add_nodes(u32 chip_id, void *base_addr)
{
    pcie_dev_create(chip_id, base_addr);
}

void pcie_sysfs_remove_nodes(u32 chip_id)
{
    pcie_dev_destroy(chip_id);
}

#define PCIE_MAC_REG_LTSSM_TRACER_INPUT_REG (0x70050)
void agentdev_pcie_set_reg_ltssm_tracer_recap(void *io_base, u32 val)
{
    PCIE_MAC_REG_LTSSM_TRACER_INPUT reg_val = {0};

    reg_val.u32 = readl(io_base + PCIE_MAC_REG_LTSSM_TRACER_INPUT_REG);
    reg_val.bits.reg_ltssm_tracer_recap = 0x1;
    writel(reg_val.u32, io_base + PCIE_MAC_REG_LTSSM_TRACER_INPUT_REG);
}
