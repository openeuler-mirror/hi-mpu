// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: none
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __ENV_DATA_H__
#define __ENV_DATA_H__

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
    PCIE1BAR0,
    PCIE1BAR1,
    PCIE1BAR2,
    PCIE1BAR3,
    PCIE1BAR4,
    PCIE1BAR5,
    USB_2PHY_CTRL4,
    PCIE1_BAR_ADDR_MODE,
    BMC_UART_PORT,
    RSV_DDR_SIZE,
    SCENE_MGMT_H10_USAGE,
    SCENE_MGMT_H25_USAGE,
    SCENE_MGMT_GMAC2_MACADDR_L,
    SCENE_MGMT_GMAC2_MACADDR_H,
    SCENE_MGMT_GMAC3_MACADDR_L,
    SCENE_MGMT_GMAC3_MACADDR_H,
    SCENE_MGMT_GMAC_IO_MODE,
    PCIE_PF_MISC_DISABLE,
    DFX_LASTWORD_IS_GPIO,
    DFX_LASTWORD_GPIO_PIN,
    H10_SSC,
    H25_SSC,
    COP_BOOT_SIZE,
    DP_LANE0_TX_DEEMPH,
    DP_LANE1_TX_DEEMPH,
    USR_DATA_PARM_MAX
};

extern s32 hibmc_env_read(u32 index, u32 *val);

#endif /* __ENV_DATA_H__ */