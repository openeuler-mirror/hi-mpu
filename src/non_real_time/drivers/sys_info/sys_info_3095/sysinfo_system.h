// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * system interface header files
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef __SYSINFO_SYSTEM_H__
#define __SYSINFO_SYSTEM_H__

// 区分V5单板类型
#define V5_PRODUCT 5

#define OSCA_PLATFORM   0x4
#define PANGEA_PLATFORM 0x5
#define HPS_PLATFORM    0x8
#define RH_PLATFORM     0x1

#define OSCA_SGCA 0x40
#define OSCA_GRUB 0x53
#define OSCA_MSMA 0x18
#define OSCA_XCUH 0x17

#define RH_HGSA 0xd
#define RH_HGSB 0xe
#define RH_HGSC 0xf

#define HPS_PBIA 0x5b

#define SC_DAC_EN_MASK (0x7 << 9)
#define VGA_DAC_OFF 0
#define VGA_DAC_ON  1

// 盘古平台只比较高5bit,后3bit用于其它用途
#define PANGEA_BOARD_ID_MASK            0xf8
#define PANGEA_BOARD_ID_SHIFT           3
#define PANGEA_CONTROLLER_BOARD         0x0
#define PANGEA_MANAGEMENT_BOARD_3U      0x1
#define PANGEA_MANAGEMENT_BOARD_6U      0x2
#define PANGEA_FAN_BOARD                0x3
#define PANGEA_CONTROLLER_ONE_P_BOARD   0x4 /* PANGEA 3U单P控制板(Ivy) */
#define PANGEA_CONTROLLER_H_BOARD       0x5 /* 3U/6U双P控制板(Haswell) */
#define PANGEA_CONTROLLER_H_ONE_P_BOARD 0x6 /* 3U单P控制板(Haswell) */

s32 sys_info_init_board_info(void);

s32 sys_info_cmd_set_vga_config(u32 cmd, unsigned long arg);
s32 sys_info_cmd_get_reset_type(u32 cmd, unsigned long arg);
s32 sys_info_cmd_get_tartup_time(u32 cmd, unsigned long arg);
s32 sys_info_cmd_clean_tartup_time(u32 cmd, unsigned long arg);
s32 sys_info_cmd_get_system_type(u32 cmd, unsigned long arg);
s32 sys_info_cmd_get_product_type(u32 cmd, unsigned long arg);
s32 sys_info_cmd_get_system_jiffies(u32 cmd, unsigned long arg);
s32 sys_info_cmd_get_version(u32 cmd, unsigned long arg);
s32 sys_info_cmd_get_board_cfg_info(u32 cmd, unsigned long arg);
s32 sys_info_cmd_get_pcie0_ddr(u32 cmd, unsigned long arg);
s32 sys_info_cmd_get_pcie1_ddr(u32 cmd, unsigned long arg);
s32 sys_info_cmd_get_app_reserved_ddr(u32 cmd, unsigned long arg);
s32 sys_info_cmd_get_rsvmem_free_support(u32 cmd, unsigned long arg);
s32 sys_info_cmd_set_vga_config(u32 cmd, unsigned long arg);
s32 sys_info_cmd_get_ddr_test_ret(u32 cmd, unsigned long arg);
s32 sys_info_cmd_get_chip_version(u32 cmd, unsigned long arg);

#endif  // __SYSINFO_SYSTEM_H__
