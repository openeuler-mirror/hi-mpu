// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * interfaces of cpld module handle gpio
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef CPLD_GPIO_H
#define CPLD_GPIO_H

#define INVALID_GPIO         0xFF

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
extern int gpio_config(unsigned int pin);
extern int gpio_write(unsigned int pin, unsigned char val);
extern int gpio_read(unsigned int pin, unsigned char *val);
extern int gpio_write_regs(unsigned int pin, unsigned char val);

s32 cpld_mainboard_support_get(void);
s32 cpld_port_init_mainboard(void);
s32 cpld_port_exit_mainboard(void);
void set_tms_mainboard(u8 value);
void set_tck_mainboard(u8 value);
void set_tdi_mainboard(u8 value);
u8 get_tdo_mainboard(void);
s32 cpld_set_update_gpio(const void __user *arg);
s32 cpld_set_reset_gpio(const void __user *arg);
s32 cpld_reset(const void __user *arg, u32 cmd);

#endif