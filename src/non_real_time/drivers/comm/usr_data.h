// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * public module lp_subsys external interface header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef __USR_DATA_H__
#define __USR_DATA_H__
#include "comm_knl_api.h"

enum {
    PCIE1_FLAG = 1,                 /* 0x84800004: 是否启用PCIe1黑匣子功能 */
    USB_TX_PREEMPH,                 /* 0x84800008: usb TX预加重 */
    USB_TX_AMPLITUDE,               /* 0x8480000c: usb TX摆幅 */
    USB_RX_EQ,                      /* 0x84800010: usb RX均衡 */
    SGMII0_TX_PREEMPH,              /* 0x84800014: GMAC2 对应Serdes TX预加重 */
    SGMII0_TX_AMPLITUDE,            /* 0x84800018: GMAC2 对应Serdes TX摆幅 */
    SGMII0_RX_EQ,                   /* 0x8480001c: GMAC2 对应Serdes RX均衡 */
    SGMII1_TX_PREEMPH,              /* 0x84800020: GMAC3 对应Serdes TX预加重 */
    SGMII1_TX_AMPLITUDE,            /* 0x84800024: GMAC3 对应Serdes TX摆幅 */
    SGMII1_RX_EQ,                   /* 0x84800028: GMAC3 对应Serdes RX均衡 */
    DAC0_GC,
    DAC1_GC,
    DAC2_GC,
    PCIE0_TX_PREEMPH,
    PCIE0_TX_PREEMPH3P5,
    PCIE0_TX_PREEMPH6,
    PCIE0_TX_AMPLITUDEFULL,
    PCIE0_TX_AMPLITUDELOW,
    PCIE0_RX_EQ,
    PCIE1_TX_PREEMPH,
    PCIE1_TX_PREEMPH3P5,
    PCIE1_TX_PREEMPH6,
    PCIE1_TX_AMPLITUDEFULL,
    PCIE1_TX_AMPLITUDELOW,
    PCIE1_RX_EQ,
    PCIE0_MISC_BAR0_SIZE,
    PCIE0_MISC_BAR2_SIZE,
    PCIE0_MISC_BAR4_SIZE,
    PCIE1_MISC_BAR0_SIZE,
    PCIE1_MISC_BAR2_SIZE,
    PCIE1_MISC_BAR4_SIZE,
    USB_2PHY_CTRL4,
    PCIE1_BAR_ADDR_MODE,
    BMC_UART_PORT,
    RSV_DRAM_SIZE,
    SCENE_MGMT_H10_USAGE,
    SCENE_MGMT_H25_USAGE,
    SCENE_MGMT_GMAC2_MACADDR_L,
    SCENE_MGMT_GMAC2_MACADDR_H,
    SCENE_MGMT_GMAC3_MACADDR_L,
    SCENE_MGMT_GMAC3_MACADDR_H,
    SCENE_MGMT_GMAC_IO_MODE,
    DFX_LASTWORD_IS_GPIO,
    DFX_LASTWORD_GPIO_PIN,
    H10_SSC,
    H25_SSC,
    COP_BOOT_SIZE,
    DP_LANE0_TX_DEEMPH,
    DP_LANE1_TX_DEEMPH,
    SYS_MEM_ADDR,
    RTOS_MEM_ADDR,
    A55_DDR_PORT_BW_THRESHOLD,
    PWM_LIGHT_CFG,
    MMC_FORCE_TUNING,
    CPLL_HIGH_FREQ_SEL,
    CPLL_FREQ_CONFIG,
    GMAC_PHYS_ADDR,
    TRFCAB,
    TRFCPB,
    TRPAB,
    TRPPB,
    EXMBISTBITMAP,
    MARGINSWITCH,
    EYESCAN_SWITCH,
    EYESCAN_DIR,
    EYESCAN_PATTERN,
    PCIE0_PF_USAGE0,
    PCIE0_PF_USAGE1,
    PCIE1_PF_USAGE,
    GPU_BAR_TYPE,
    CAVREF,
    CAMARGINSWITCH,
    VDAC_GC,
    RETRAIN_CHECK,
    MMC_TUNING_DLY1,                /* dly1的份数，最大32,计算方式：（份数*T）/32 */
    USR_DATA_PARM_MAX,
};

extern s32 usr_data_init(void);
extern s32 usr_data_exit(void);
extern s32 usr_data_read(u32 data_type, u32 *val);

struct usr_data_mgr {
    atomic_t init_flag;
    void *virt_base;
};

#endif /* __USR_DATA_H__ */
