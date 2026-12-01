// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * cpld usr api interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef _CPLD_USR_API_H_
#define _CPLD_USR_API_H_

#include "comm/cpld_usr_common_api.h"

/* Maximum number of commands (new version supports more commands) */
#define CPLD_CMD_MAX_NR 16

/* Maximum CPLD chain number (new feature) */
#define MAX_CPLD_CHAIN_NUM   6

/* Extended commands (new features only available in new version) */
#define JLC_CMD_SET_RESET_MODE       _IOW(CPLD_IOC_MAGIC, 11, unsigned int) /* Set reset mode */
#define JLC_CMD_SET_CLOCKGATE_MODE   _IOW(CPLD_IOC_MAGIC, 12, unsigned int) /* Set clock gate mode */
#define JLC_CMD_SET_TCK_FREQ         _IOW(CPLD_IOC_MAGIC, 13, unsigned int) /* Set TCK frequency */
#define JLC_CMD_SET_TDO_DLY          _IOW(CPLD_IOC_MAGIC, 14, unsigned int) /* Set TDO delay */
#define JLC_CMD_SET_USE_MODE         _IOW(CPLD_IOC_MAGIC, 15, unsigned int) /* Set use mode */
#define JLC_CMD_SET_TMS_AUTO         _IOW(CPLD_IOC_MAGIC, 16, unsigned int) /* Set TMS auto mode */

/* CPLD device information structure (new feature) */
struct cpld_device {
    unsigned char upgrade_mode; /* Upgrade mode */
    unsigned char cpld_id;      /* CPLD ID */
    unsigned int device_count;  /* Device count */
    unsigned int device_id[MAX_CPLD_CHAIN_NUM]; /* Device IDs in chain */
};

#endif
