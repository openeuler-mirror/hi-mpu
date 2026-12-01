// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * dfx callback framework code.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/cdev.h>
#include <linux/errno.h>
#include <linux/fs.h>
#include <linux/sysfs.h>
#include <linux/kobject.h>
#include <linux/uaccess.h>
#include <linux/fs.h>
#include <linux/proc_fs.h>
#include <linux/init.h>
#include <linux/ioctl.h>
#include "comm_knl_api.h"
#include "dfx_callback_framework.h"
#include "dfx_module_api.h"
#include "dfx_usr_api.h"
#include "dfx_pcie.h"
#include "dfx_info_record/dfx_dump_pcie.h"

static pcie_dfx_info_s g_pcie_dfx_info = {.phy_addr = {PCIE0_MAC_BASE_ADDR, PCIE1_MAC_BASE_ADDR}};
static struct pcie_ltssm_num_string g_ltssm_string_table[] = {
    {0x0,  "init"},
    {0x1,  "reset_pipe_afifo"},
    {0x2,  "detect_quiet"},
    {0x3,  "detect_active"},
    {0x4,  "detect_wait"},
    {0x5,  "detect_pwr_p0"},
    {0x6,  "poll_active"},
    {0x7,  "poll_config"},
    {0x8,  "poll_comp"},
    {0x9,  "CFG_lw_str"},
    {0xa,  "CFG_lw_acc"},
    {0xb,  "CFG_ln_wait"},
    {0xc,  "CFG_ln_acc"},
    {0xd,  "CFG_complete"},
    {0xe,  "CFG_idle1"},
    {0xf,  "CFG_idle2"},
    {0x10, "l0"},
    {0x11, "rx_l0s"},
    {0x14, "rx_l0s_entry"},
    {0x15, "rx_l0s_idle"},
    {0x16, "rx_l0s_fts"},
    {0x17, "rx_l1"},
    {0x18, "rx_l2"},
    {0x19, "tx_beacon_begin"},
    {0x1a, "tx_beacon_end"},
    {0x30, "tx_eios_st"},
    {0x31, "chg_rate_gen1"},
    {0x32, "change_power"},
    {0x33, "hot_reset"},
    {0x34, "disable_p1"},
    {0x35, "disable_p2"},
    {0x38, "LPBCK_entry"},
    {0x39, "LPBCK_active"},
    {0x3a, "LPBCK_exit"},
    {0x20, "recovery_rcvlock"},
    {0x21, "Recov_rcvcfg"},
    {0x22, "Recov_speed"},
    {0x23, "Recov_idle1"},
    {0x24, "Recov_idle2"},
    {0x25, "Recov_eq_p0"},
    {0x26, "Recov_eq_p1"},
    {0x27, "Recov_eq_p2"},
    {0x28, "Recov_eq_p3"},
    {-1,   "unknown"}
};


static long dfx_get_pcie_serdes_state(u32 cmd, unsigned long arg)
{
    dfx_pcie_mac_link_status_u pcie_link_status = {0};
    s32 ret = 0;

    switch (cmd) {
        case DFX_CMD_GET_PCIE0_STATUS:
            pcie_link_status.value = readl(g_pcie_dfx_info.virt_addr[0] + PCIE_REG_MAC_REG_LINK_INFO_REG);
            if (copy_to_user((void __user *)(uintptr_t)arg, &pcie_link_status, sizeof(dfx_pcie_mac_link_status_u))) {
                LOG(LOG_ERROR, "copy to user failed");
                ret = -EFAULT;
            }
            break;

        case DFX_CMD_GET_PCIE1_STATUS:
            pcie_link_status.value = readl(g_pcie_dfx_info.virt_addr[1] + PCIE_REG_MAC_REG_LINK_INFO_REG);
            if (copy_to_user((void __user *)(uintptr_t)arg, &pcie_link_status, sizeof(dfx_pcie_mac_link_status_u))) {
                LOG(LOG_ERROR, "copy to user failed");
                ret = -EFAULT;
            }
            break;

        default:
            LOG(LOG_ERROR, "param cmd invalid, cmd = 0x%x", _IOC_NR(cmd));
            return -EINVAL;
    }

    return ret;
}

static void dfx_read_pcie_ras_reg(void __iomem *tl_addr, void __iomem *epf_addr, dfx_pcie_ras_reg_s *pcie_ras_reg)
{
    u32 default_reg_val;
    u32 reg_val;
    u32 i;

    default_reg_val = readl(tl_addr + PCIE_TL_CFG_ACCESS_CTRL);
    for (i = 0; i < MAX_PCIE_PF_NUM; i++) {
        reg_val = readl(tl_addr + PCIE_TL_CFG_ACCESS_CTRL);
        reg_val &= ~PCIE_PF_NUM_MASK;
        reg_val |= i << PCIE_PF_NUM_SHIFT;
        writel(reg_val, tl_addr + PCIE_TL_CFG_ACCESS_CTRL);
        pcie_ras_reg[i].pcihdr_cmdsts = readl(epf_addr + PCIE_EPF_CFGSPACE_PCIHDR_CMDSTS_OFFSET);
        pcie_ras_reg[i].device_ctrl_status = readl(epf_addr + PCIE_EPF_CFGSPACE_DEVICE_CTRL_STATUS_OFFSET);
    }
    /* 还原为原来的pf number */
    writel(default_reg_val, tl_addr + PCIE_TL_CFG_ACCESS_CTRL);
}

static long dfx_get_pcie_ras_state(u32 cmd, unsigned long arg)
{
    dfx_pcie_ras_reg_s pcie_ras_reg[MAX_PCIE_PF_NUM];
    void __iomem *pcie_tl_reg_map_addr = NULL;
    void __iomem *pcie_epf_cfgspace_map_addr = NULL;
    s32 ret = 0;

    switch (cmd) {
        case DFX_CMD_GET_PCIE0_RAS:
            pcie_tl_reg_map_addr = ioremap(PCIE0_TL_REG_BASE_ADDR, PCIE_TL_REG_SIZE);
            if (!pcie_tl_reg_map_addr) {
                LOG(LOG_ERROR, "PCIe0 tl reg map failed!");
                return -EFAULT;
            }

            pcie_epf_cfgspace_map_addr = ioremap(PCIE0_EPF_CFGSPACE_BASE_ADDR, PCIE_EPF_CFGSPACE_SIZE);
            if (!pcie_epf_cfgspace_map_addr) {
                LOG(LOG_ERROR, "PCIe0 epf cfgspace map failed!");
                iounmap(pcie_tl_reg_map_addr);
                return -EFAULT;
            }
            break;

        case DFX_CMD_GET_PCIE1_RAS:
            pcie_tl_reg_map_addr = ioremap(PCIE1_TL_REG_BASE_ADDR, PCIE_TL_REG_SIZE);
            if (!pcie_tl_reg_map_addr) {
                LOG(LOG_ERROR, "PCIe1 tl reg map failed!");
                return -EFAULT;
            }

            pcie_epf_cfgspace_map_addr = ioremap(PCIE1_EPF_CFGSPACE_BASE_ADDR, PCIE_EPF_CFGSPACE_SIZE);
            if (!pcie_epf_cfgspace_map_addr) {
                LOG(LOG_ERROR, "PCIe1 epf cfgspace map failed!");
                iounmap(pcie_tl_reg_map_addr);
                return -EFAULT;
            }
            break;

        default:
            LOG(LOG_ERROR, "param cmd invalid fail cmd = 0x%x", _IOC_NR(cmd));
            return -EINVAL;
    }

    dfx_read_pcie_ras_reg(pcie_tl_reg_map_addr, pcie_epf_cfgspace_map_addr, pcie_ras_reg);
    if (copy_to_user((void __user *)(uintptr_t)arg, pcie_ras_reg, sizeof(dfx_pcie_ras_reg_s) * MAX_PCIE_PF_NUM)) {
        LOG(LOG_ERROR, "copy_to_user failed");
        ret = -EFAULT;
    }

    pcie_register_dump(NULL);
    iounmap(pcie_tl_reg_map_addr);
    iounmap(pcie_epf_cfgspace_map_addr);

    return ret;
}

static void pcie_trace_input_cap_mode(void *base_addr, u32 val)
{
    pcie_mac_reg_ltssm_tracer_input_u tracer_input;

    tracer_input.val = readl(base_addr + PCIE_MAC_REG_LTSSM_TRACER_INPUT_REG);
    tracer_input.bits.reg_ltssm_tracer_cap_mode = val;
    writel(tracer_input.val, base_addr + PCIE_MAC_REG_LTSSM_TRACER_INPUT_REG);
}

static void pcie_trace_input_recap(void *base_addr, u32 val)
{
    pcie_mac_reg_ltssm_tracer_input_u tracer_input;

    tracer_input.val = readl(base_addr + PCIE_MAC_REG_LTSSM_TRACER_INPUT_REG);
    tracer_input.bits.reg_ltssm_tracer_recap = val;
    writel(tracer_input.val, base_addr + PCIE_MAC_REG_LTSSM_TRACER_INPUT_REG);
}

static void pcie_get_sel_trace_rx_data_mode(void *base_addr, u32 *val)
{
    mac_ltssm_tracer_cfg0_u tracer_cfg0;

    tracer_cfg0.val = readl(base_addr + PCIE_REG_MAC_LTSSM_TRACER_CFG0_REG);
    *val = tracer_cfg0.bits.sel_trace_rx_data_mode;
}

static void pcie_get_ltssm_tracer_last_waddr(void *base_addr, u32 *val)
{
    mac_reg_ltssm_tracer_last_addr_u tracer_last_addr;

    tracer_last_addr.val = readl(base_addr + PCIE_REG_MAC_REG_LTSSM_TRACER_LAST_ADDR_REG);
    *val = tracer_last_addr.bits.ltssm_tracer_last_waddr;
}

static void pcie_get_ltssm_tracer_addr_rollback(void *base_addr, u32 *val)
{
    mac_reg_ltssm_tracer_last_addr_u tracer_last_addr;

    tracer_last_addr.val = readl(base_addr + PCIE_REG_MAC_REG_LTSSM_TRACER_LAST_ADDR_REG);
    *val = tracer_last_addr.bits.ltssm_tracer_addr_rollback;
}

static void pcie_get_ltssm_tracer_data_ok(void *base_addr, u32 *val)
{
    mac_reg_ltssm_tracer_output_ok_u tracer_output_ok;

    tracer_output_ok.val = readl(base_addr + PCIE_REG_MAC_REG_LTSSM_TRACER_OUTPUT_OK_REG);
    *val = tracer_output_ok.bits.ltssm_tracer_data_ok;
}

static void pcie_set_reg_ltssm_tracer_raddr(void *base_addr, u32 val)
{
    mac_reg_ltssm_traceraddr_u ltssm_traceraddr;

    ltssm_traceraddr.val = readl(base_addr + PCIE_REG_MAC_REG_LTSSM_TRACERADDR_REG);
    ltssm_traceraddr.bits.reg_ltssm_tracer_raddr = val;
    writel(ltssm_traceraddr.val, base_addr + PCIE_REG_MAC_REG_LTSSM_TRACERADDR_REG);
}

static void pcie_get_ltssm_trace_rollback(void *base_addr, u64 *ltssm_status, u32 *ltssm_num)
{
    u32 trace_addr, addr_index, value;
    u32 i = 0;
    u32 j;

    pcie_get_sel_trace_rx_data_mode(base_addr, &value);
    *ltssm_status = GetBit(value, TRACER_MODE_BIT);
    i++;

    pcie_get_ltssm_tracer_last_waddr(base_addr, &trace_addr);
    addr_index = trace_addr;

    do {
        pcie_set_reg_ltssm_tracer_raddr(base_addr, addr_index);

        for (j = 0; j < GET_LTSSM_TRACER_RETRY_CNT; j++) {
            pcie_get_ltssm_tracer_data_ok(base_addr, &value);
            if (value) {
                break;
            }
            udelay(GET_LTSSM_TRACER_RETRY_INTERVAL);
        }
        if (j >= GET_LTSSM_TRACER_RETRY_CNT) {
            return;
        }

        value = readl(base_addr + PCIE_REG_MAC_REG_LTSSM_TRACER_OUTPUT_2_REG);
        *(ltssm_status + i) = value;
        value = readl(base_addr + PCIE_REG_MAC_REG_LTSSM_TRACER_OUTPUT_1_REG);
        *(ltssm_status + i) = (*(ltssm_status + i) << TRACER_OUTPUT_2_SHIFT) | value;
        i++;

        if (addr_index == MAX_TRACER_ADDR_INDEX) {
            addr_index = 0;
        } else {
            addr_index++;
        }
    } while (addr_index != trace_addr);
    *ltssm_num = i;
}

static void pcie_get_ltssm_trace(void *base_addr, u64 *ltssm_status, u32 *ltssm_num)
{
    u32 trace_addr = 0, addr_index = 0;
    u32 temp_val;
    u32 i = 0;
    u32 j;

    pcie_get_ltssm_tracer_addr_rollback(base_addr, &temp_val);
    if (temp_val == LTSSM_TRACER_ADDR_ROLLBACK) {
        pcie_get_ltssm_trace_rollback(base_addr, ltssm_status, ltssm_num);
        return;
    }

    pcie_get_sel_trace_rx_data_mode(base_addr, &temp_val);
    *ltssm_status = GetBit(temp_val, TRACER_MODE_BIT);
    i++;

    pcie_get_ltssm_tracer_last_waddr(base_addr, &trace_addr);
    while (addr_index < trace_addr) {
        pcie_set_reg_ltssm_tracer_raddr(base_addr, addr_index);

        for (j = 0 ; j < GET_LTSSM_TRACER_RETRY_CNT; j++) {
            pcie_get_ltssm_tracer_data_ok(base_addr, &temp_val);
            if (temp_val) {
                break;
            }
            udelay(GET_LTSSM_TRACER_RETRY_INTERVAL);
        }
        if (j >= GET_LTSSM_TRACER_RETRY_CNT) {
            return;
        }

        temp_val = readl(base_addr + PCIE_REG_MAC_REG_LTSSM_TRACER_OUTPUT_2_REG);
        *(ltssm_status + i) = temp_val;
        temp_val = readl(base_addr + PCIE_REG_MAC_REG_LTSSM_TRACER_OUTPUT_1_REG);
        *(ltssm_status + i) = (*(ltssm_status + i) << TRACER_OUTPUT_2_SHIFT) | temp_val;

        i++;
        addr_index++;
    }

    *ltssm_num = i;
}

static void pcie_ltssm_string_get(u64 ltssm, char **ltssm_s)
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
}

static void pcie_print_ltssm_trace_to_console(void *base_addr, u64 *ltssm_info, u32 ltssm_num, pcie_trace_info_s *info)
{
    char *ltssm_c = NULL;
    u32 i;

    if (info != NULL) {
        print_sys(info->buf, &info->used_lenth, info->buf_size, "PCIe port link status: 0x%08x\n",
            readl(base_addr + PCIE_REG_MAC_REG_LINK_INFO_REG));
        print_sys(info->buf, &info->used_lenth, info->buf_size, "trace mode: %llx\n", *ltssm_info);
        print_sys(info->buf, &info->used_lenth, info->buf_size,
            "ii: 63:48 47:32 31 30 29 28 27 26 25 24 23 22 21:20 19:12 11:10 9:6 5:0 ltssm\n");
        for (i = 1; i < ltssm_num; i++) {
            pcie_ltssm_string_get(((u32)*(ltssm_info + i)) & LTSSM_ST_MASK, &ltssm_c);
            print_sys(info->buf, &info->used_lenth, info->buf_size,
                "%02u:0x%04x %04x %x %x %x %x %x %x %x %x %x %x %x %02x %x %x %02x %s\n",
                i, (u32)(*(ltssm_info + i) >> TXDETRX_SHIFT) & TXDETRX_MASK,
                (u32)(*(ltssm_info + i) >> OUTPUT2_TRAIN_BIT_MAP_SHIFT) & OUTPUT2_TRAIN_BIT_MAP_MASK,
                (u32)(*(ltssm_info + i) >> SUCC_SPEED_NEGO_SHIFT) & SUCC_SPEED_NEGO_MASK,
                (u32)(*(ltssm_info + i) >> CHANGE_SPEED_RECOVERY_SHIFT) & CHANGE_SPEED_RECOVERY_MASK,
                (u32)(*(ltssm_info + i) >> ANY_LAN_RCV_SPEED_CHANGE_SHIFT) & ANY_LAN_RCV_SPEED_CHANGE_MASK,
                (u32)(*(ltssm_info + i) >> RXL0S_TO_RECOVERY_SHIFT) & RXL0S_TO_RECOVERY_MASK,
                (u32)(*(ltssm_info + i) >> ANY_DET_EIEOS_TS_SHIFT) & ANY_DET_EIEOS_TS_MASK,
                (u32)(*(ltssm_info + i) >> DIRECTED_SPEED_CHANGE_SHIFT) & DIRECTED_SPEED_CHANGE_MASK,
                (u32)(*(ltssm_info + i) >> ALL_PHY_RXE_RX_SKIP_SHIFT) & ALL_PHY_RXE_RX_SKIP_MASK,
                (u32)(*(ltssm_info + i) >> DL_RETRAIN_SHIFT) & DL_RETRAIN_MASK,
                (u32)(*(ltssm_info + i) >> RCV_EIOS_SHIFT) & RCV_EIOS_MASK,
                (u32)(*(ltssm_info + i) >> ANY_CHANGE_PIPE_SHIFT) & ANY_CHANGE_PIPE_MASK,
                (u32)(*(ltssm_info + i) >> RXL0S_ST_SHIFT) & RXL0S_ST_MASK,
                (u32)(*(ltssm_info + i) >> OUTPUT1_TRAIN_BIT_MAP_SHIFT) & OUTPUT1_TRAIN_BIT_MAP_MASK,
                (u32)(*(ltssm_info + i) >> MAC_RATE_SHIFT) & MAC_RATE_MASK,
                (u32)(*(ltssm_info + i) >> DURATION_COUNTER_SHIFT) & DURATION_COUNTER_MASK,
                (u32)(*(ltssm_info + i)) & LTSSM_ST_MASK,
                ltssm_c);
        }
    }
}

static void pcie_print_ltssm_trace_to_log(void *base_addr, u64 *ltssm_info, u32 ltssm_num)
{ 
    char *ltssm_c = NULL;
    u32 index;

    LOG(LOG_PRINT, "PCIe port link status: 0x%08x", readl(base_addr + PCIE_REG_MAC_REG_LINK_INFO_REG));
    LOG(LOG_PRINT, "trace mode: %llx", *ltssm_info);
    LOG(LOG_PRINT, "ii: 63:48 47:32 31 30 29 28 27 26 25 24 23 22 21:20 19:12 11:10 9:6 5:0 ltssm");
    for (index = 1; index < ltssm_num; index++) {
        pcie_ltssm_string_get(((u32)*(ltssm_info + index)) & LTSSM_ST_MASK, &ltssm_c);
        LOG(LOG_PRINT, "%02u:0x%04x %04x %x %x %x %x %x %x %x %x %x %x %x %02x %x %x %02x %s",
            index, (u32)(*(ltssm_info + index) >> TXDETRX_SHIFT) & TXDETRX_MASK,
            (u32)(*(ltssm_info + index) >> OUTPUT2_TRAIN_BIT_MAP_SHIFT) & OUTPUT2_TRAIN_BIT_MAP_MASK,
            (u32)(*(ltssm_info + index) >> SUCC_SPEED_NEGO_SHIFT) & SUCC_SPEED_NEGO_MASK,
            (u32)(*(ltssm_info + index) >> CHANGE_SPEED_RECOVERY_SHIFT) & CHANGE_SPEED_RECOVERY_MASK,
            (u32)(*(ltssm_info + index) >> ANY_LAN_RCV_SPEED_CHANGE_SHIFT) & ANY_LAN_RCV_SPEED_CHANGE_MASK,
            (u32)(*(ltssm_info + index) >> RXL0S_TO_RECOVERY_SHIFT) & RXL0S_TO_RECOVERY_MASK,
            (u32)(*(ltssm_info + index) >> ANY_DET_EIEOS_TS_SHIFT) & ANY_DET_EIEOS_TS_MASK,
            (u32)(*(ltssm_info + index) >> DIRECTED_SPEED_CHANGE_SHIFT) & DIRECTED_SPEED_CHANGE_MASK,
            (u32)(*(ltssm_info + index) >> ALL_PHY_RXE_RX_SKIP_SHIFT) & ALL_PHY_RXE_RX_SKIP_MASK,
            (u32)(*(ltssm_info + index) >> DL_RETRAIN_SHIFT) & DL_RETRAIN_MASK,
            (u32)(*(ltssm_info + index) >> RCV_EIOS_SHIFT) & RCV_EIOS_MASK,
            (u32)(*(ltssm_info + index) >> ANY_CHANGE_PIPE_SHIFT) & ANY_CHANGE_PIPE_MASK,
            (u32)(*(ltssm_info + index) >> RXL0S_ST_SHIFT) & RXL0S_ST_MASK,
            (u32)(*(ltssm_info + index) >> OUTPUT1_TRAIN_BIT_MAP_SHIFT) & OUTPUT1_TRAIN_BIT_MAP_MASK,
            (u32)(*(ltssm_info + index) >> MAC_RATE_SHIFT) & MAC_RATE_MASK,
            (u32)(*(ltssm_info + index) >> DURATION_COUNTER_SHIFT) & DURATION_COUNTER_MASK,
            (u32)(*(ltssm_info + index)) & LTSSM_ST_MASK,
            ltssm_c);
    }
}

static void pcie_ltssm_trace_show(void *base_addr, pcie_trace_info_s *info)
{
    u64 ltssm_st_save[TRACER_DEPTH]; /* 芯片获取的最大深度为64，此定义数据为65不会出现数组越界 */
    u32 ltssm_num = 0;

    pcie_get_ltssm_trace(base_addr, ltssm_st_save, &ltssm_num);

    if (info) {
        pcie_print_ltssm_trace_to_console(base_addr, ltssm_st_save, ltssm_num, info);
    } else {
        pcie_print_ltssm_trace_to_log(base_addr, ltssm_st_save, ltssm_num);
    }

    pcie_trace_input_recap(base_addr, 0x1);
}

static u32 pcie_show_trace(u32 core_id, char *buf, u32 size)
{
    pcie_trace_info_s pcie_info = {0};

    pcie_info.buf_size = size;
    pcie_info.buf = buf;

    pcie_ltssm_trace_show(g_pcie_dfx_info.virt_addr[core_id], &pcie_info);

    return strlen(buf);
}

static long dfx_get_pcie_trace(u32 cmd, unsigned long arg)
{
    switch (cmd) {
        case DFX_CMD_GET_PCIE0_TRACE:
            pcie_ltssm_trace_show(g_pcie_dfx_info.virt_addr[PCIE0], NULL);
            break;

        case DFX_CMD_GET_PCIE1_TRACE:
            pcie_ltssm_trace_show(g_pcie_dfx_info.virt_addr[PCIE1], NULL);
            break;

        default:
            LOG(LOG_ERROR, "param cmd invalid, cmd = 0x%x", _IOC_NR(cmd));
            return -EINVAL;
    }

    return 0;
}

dfx_user_func_s g_pcie_func_table[] = {
    {DFX_CMD_GET_PCIE0_STATUS, dfx_get_pcie_serdes_state},
    {DFX_CMD_GET_PCIE1_STATUS, dfx_get_pcie_serdes_state},
    {DFX_CMD_GET_PCIE0_RAS, dfx_get_pcie_ras_state},
    {DFX_CMD_GET_PCIE1_RAS, dfx_get_pcie_ras_state},
    {DFX_CMD_GET_PCIE0_TRACE, dfx_get_pcie_trace},
    {DFX_CMD_GET_PCIE1_TRACE, dfx_get_pcie_trace},
};

static ssize_t pcie0_trace_info_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
    /* sysfs缓冲区大小为一个PAGE_SIZE */
    return pcie_show_trace(PCIE0, buf, PAGE_SIZE);
}

static ssize_t pcie1_trace_info_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
    /* sysfs缓冲区大小为一个PAGE_SIZE */
    return pcie_show_trace(PCIE1, buf, PAGE_SIZE);
}

static struct kobj_attribute pcie0_trace_attrs = __ATTR_RO(pcie0_trace_info);
static struct kobj_attribute pcie1_trace_attrs = __ATTR_RO(pcie1_trace_info);

static const struct attribute *pcie_trace_attrs[] = {
    &pcie0_trace_attrs.attr,
    &pcie1_trace_attrs.attr,
    NULL,
};

s32 dfx_pcie_init(void)
{
    u32 core_id;
    s32 ret;

    for (core_id = 0; core_id < PCIE_CORE_NUM; core_id++) {
        g_pcie_dfx_info.virt_addr[core_id] = ioremap(g_pcie_dfx_info.phy_addr[core_id], PCIE_DFX_REG_SIZE);
        if (!g_pcie_dfx_info.virt_addr[core_id]) {
            LOG(LOG_ERROR, "ioremap failed");
            ret = -EINVAL;
            goto unmap;
        }
        pcie_trace_input_cap_mode(g_pcie_dfx_info.virt_addr[core_id], 0x1);
    }

    g_pcie_dfx_info.kobj = kobject_create_and_add("pciedfx", NULL);
    if (!g_pcie_dfx_info.kobj) {
        LOG(LOG_ERROR, "kobject_create_and_add failed");
        ret = -ENOMEM;
        goto unmap;
    }
    ret = sysfs_create_files(g_pcie_dfx_info.kobj, pcie_trace_attrs);
    if (ret) {
        kobject_put(g_pcie_dfx_info.kobj);
        g_pcie_dfx_info.kobj = NULL;
        LOG(LOG_ERROR, "sysfs_create_files failed");
        goto unmap;
    }

    return dfx_core_register_user_func(g_pcie_func_table, ARRAY_SIZE(g_pcie_func_table));

unmap:
    for (core_id = 0; core_id < PCIE_CORE_NUM; core_id++) {
        if (g_pcie_dfx_info.virt_addr[core_id]) {
            iounmap(g_pcie_dfx_info.virt_addr[core_id]);
            g_pcie_dfx_info.virt_addr[core_id] = NULL;
        }
    }

    return ret;
}

void dfx_pcie_exit(void)
{
    u32 core_id;

    if (g_pcie_dfx_info.kobj) {
        sysfs_remove_files(g_pcie_dfx_info.kobj, pcie_trace_attrs);
        kobject_put(g_pcie_dfx_info.kobj);
        g_pcie_dfx_info.kobj = NULL;
    }

    for (core_id = 0; core_id < PCIE_CORE_NUM; core_id++) {
        if (g_pcie_dfx_info.virt_addr[core_id]) {
            iounmap(g_pcie_dfx_info.virt_addr[core_id]);
            g_pcie_dfx_info.virt_addr[core_id] = NULL;
        }
    }

    LOG(LOG_INFO, "pcie dfx exit success!");
}