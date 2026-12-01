// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * cpld module sdk interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef _HARDWARE_H_
#define _HARDWARE_H_

#define SPEAR300_START_BASIC_GPIO    0xFC980000
#define VA_SPEAR300_START_BASIC_GPIO IO_ADDRESS(SPEAR300_START_BASIC_GPIO)
#define SPEAR300_SIZE_BASIC_GPIO     0x00080000

typedef int (*CPLD_INIT)(void);
typedef int (*CPLD_EXIT)(void);
typedef void (*SET_TMS)(unsigned char);
typedef void (*SET_TCK)(unsigned char);
typedef void (*SET_TDI)(unsigned char);
typedef void (*SET_TRST)(unsigned char);
typedef int (*GET_TDO)(void);

struct isp_function {
    CPLD_INIT cpld_port_init;
    CPLD_EXIT cpld_port_release;
    SET_TMS set_tms;
    SET_TCK set_tck;
    SET_TDI set_tdi;
    SET_TRST set_trst;
    GET_TDO get_tdo;
};

#define UPGRADE_MAINBOARD_CPLD     0x0
#define UPGRADE_HDD_BACKPLANE_CPLD 0x1
#define UPGRADE_JLC0_CPLD          0x2
#define UPGRADE_JLC1_CPLD          0x3
#define UPGRADE_SPI_CPLD           0x4
#define JLC_EXIT                   0x1
#define JLC_INIT                   0x0

#define SPI_UPGRADE_WR_CMD_LEN 0x4
#define SPI_UPGRADE_RD_CMD_LEN 0x3

unsigned int set_gpio_export_str(const char *file_name, char *str);
unsigned int set_gpio_gpionum_str(const char *file_name, char *str);

int isp_init(void);
void set_tms(unsigned char val);
void set_trst_by_callback(u8 value);
void set_tdi(unsigned char val);
void set_tck_by_callback(u8 value);
void set_tms_by_callback(u8 value);
void set_tdi_by_callback(u8 value);
s32 get_tdo_by_callback(void);
u8 readPort(void);
void sclock(void);

int isp_function_init(char select);
int set_tck_rate_jtag_fpga(unsigned long arg);
int set_std_tck_rate_jtag_fpga(unsigned long arg);

extern int gpio_config(unsigned int pin);
extern int gpio_write(unsigned int pin, unsigned char val);
extern int gpio_read(unsigned int pin, unsigned char *val);
extern int gpio_write_regs(unsigned int pin, unsigned char val);
extern int cpld_sleep(unsigned int us);
extern struct isp_function g_isp_functions;

#endif
