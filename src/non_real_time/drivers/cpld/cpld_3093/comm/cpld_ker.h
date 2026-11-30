// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * cpld linux kernel interface header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef _IPMC_CPLD_H
#define _IPMC_CPLD_H

#define DEV_CPLD_KER_NAME "cpld"

#define CPLD_IOCG_MAXNR     5
#define CPLD_FILE_LOAD_FLAG 0x7 /* Check whether the CPLD loading start, continue, and end flags are set. */

#define INVALID_GPIO         0xFF
#define JLC_MAX_CNT          2
#define JLC_TCK_DEFAULT_RATE (0x31) /* Divide by 50 */
#define WAIT_MAX_CNT         (0x10000)

/* REG_BASE_ADDR depend on HW design */
#define CPLD_REG_BASE_ADDR 0x40000000
#define CPLD_REG_SIZE      0x1000

#define BYTE_LEN           8
#define UNISCOM_DEVICE_ID  DEVICE_ID_CONSTANT

#define LB_CS1 1

/* Timer Accuracy ns */
#define TIMER_ACCURACY (10)

#define MAX_CPLD_CHAIN_NUM   6
#define MAX_UPGRADE_MODE_NUM 4
#define MAX_BYPASS_DATA_SIZE 64

struct cpld_device {
    u8 upgrade_mode;
    u8 cpld_id;
    u32 device_count;
    u32 device_id[MAX_CPLD_CHAIN_NUM];
};

struct bypass_data_info {
    u8 upgrade_mode;
    u8 cpld_id;
    u8 buf_len;
    u8 *wr_buf;
    u8 *rd_buf;
};

extern s32 cpld_write_reg(u8 reg, u8 val);
extern u8 cpld_read_reg(u8 reg);
u32 get_current_bus_id(void);
u32 cpld_is_jlc_load(void);

/*********************************************************************************
* This is the definition of the bit locations of each respective
* signal in the global variable g_siIspPins.
*
* NOTE: Users must add their own implementation here to define
*       the bit location of the signal to target their hardware.
*       The example below is for the Lattice download cable on
*       on the parallel port.
*
*********************************************************************************/
extern void __iomem *g_cpld_ioaddr;
extern void __iomem *g_jlc_base_addr[];
extern u8 g_tck_gpio;
extern u8 g_tms_gpio;
extern u8 g_tdi_gpio;
extern u8 g_tdo_gpio;
extern u16 g_hdd_update_reg_addr;
extern u8 g_hdd_tck_bit;
extern u8 g_hdd_tms_bit;
extern u8 g_hdd_tdi_bit;
extern u8 g_hdd_tdo_bit;
extern u8 g_cpld_mainboard_update_support;
extern u8 g_cpld_hdd_update_support;
extern u8 g_simulate_jtag_supported;
extern u32 g_spi_ctrl;
extern u32 g_spi_cs;

#endif /* _IPMC_CPLD_H */