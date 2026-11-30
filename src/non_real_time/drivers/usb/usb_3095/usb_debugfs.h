// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: usb_debugfs.h -- Debugfs Header File for usb driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef __USB_DEBUGFS_H
#define __USB_DEBUGFS_H

#define REG_HP_SRST_ST2             0x0004
#define REG_HP_CLK_CFG              0x0018
#define REG_HP_USB_SUS_CLK_DIV      0x0040
#define REG_HP_USBC3_CTRL           0x0238
#define REG_HP_USBC2_CTRL           0x023C
#define REG_HP_USB_PMA_CTRL         0x0254

#define REG_HOST_SRST_ST0           0x0008
#define REG_HOST_CLK_CFG            0x0020
#define REG_HOST_USB_SUS_CLK_DIV    0x0040
#define REG_HOST_USBC3_CTRL         0x0238
#define REG_HOST_USBC2_CTRL         0x023C
#define REG_HOST_USB_PMA_CTRL       0x0FD4

#define REG_UHUB_USB_RAM_CFG_2      0x0000
#define REG_UHUB_USB_SUS_CLK_DIV    0x0008
#define REG_UHUB_USBC23_CTRL        0x004C
#define REG_UHUB_USBC20_CTRL        0x0050
#define REG_UHUB_USBC21_CTRL        0x0054
#define REG_UHUB_USBC22_CTRL        0x0058
#define REG_UHUB_SRST_ST            0x0074
#define REG_UHUB_CLK_CFG            0x0080
#define REG_UHUB_UTMI_CLK_SEL       0x0110

#define REG_USB_PHY_CRG0            0x0100
#define REG_USB_PHY_ANA_CFG3        0x000C
#define REG_USB_PHY_ANA_CFG4        0x0010

#define REG_BOOT_DEFINE_REGISTER1   0x000C
#define REG_SC_RESET_ST0            0x02F8
#define REG_SC_SERDES_CLKEN_CTRL0   0x0428
#define REG_SC_SERDES_CLKSTA_CTRL0  0x0430
#define REG_SC_SERDES_CLKSTA_CTRL1  0x043C

#define PCS_USB_CSR1                0x0004
#define PCS_USB_CSR3                0x000C
#define PCS_USB_CSR5                0x0014
#define PCS_USB_CSR12               0x0030
#define PCS_USB_CSR32               0x0080
#define PCS_USB_CSR33               0x0084
#define PCS_USB_CSR34               0x0088

#define HIUSBC_USBCMD                           0x00030
#define HIUSBC_PHY_DONE_STATUS                  0x1071C
#define HIUSBC_CUR_LOC_STATUS                   0x14124
#define HIUSBC_PHY_SEL_MODE                     0x10628
#define HIUSBC_LTSSM_INT                        0x38358
#define HIUSBC_U3_PORTSC                        0X00440
#define HIUSBC_U2_PORTSC                        0x00430
#define HIUSBC_CSR_HST_U2_U3_PHY_LP_EN          0x28838
#define HIUSBC_CSR_HST_POWERED_OFF_PHY_LP_EN    0x28860
#define HIUSBC_CSR_DEV_LP_CFG                   0x28A04
#define HIUSBC_U2_VBUS                          0x1062C
#define HIUSBC_U3_VBUS                          0x10630
#define HIUSBC_U3_CONTINUE_MODE                 0x10600
#define HIUSBC_USBSTS                           0x00034
#define HIUSBC_CSR_COMM_STATE                   0x28C0C
#define HIUSBC_CSR_LTSSM_SHARE_DEBUG_REG        0x38594

#define dump_register(nm)               \
{                                       \
    .name	= #nm,                      \
    .offset	= (nm),                       \
}

struct usb_debugfs {
    struct dentry    *debugfs_root;
    struct list_head regset_list;
    unsigned long ahb_clk;
};

void usb_debugfs_create_root(void);
void usb_debugfs_remove_root(void);
void usb_debugfs_init(struct usb_debugfs *ufs);
void usb_debugfs_exit(struct usb_debugfs *ufs);
#endif /* __USB_DEBUGFS_H */
