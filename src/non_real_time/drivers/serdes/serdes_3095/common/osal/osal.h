// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is the common external head to Declare functions of os.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef HILINK_OSAL_H
#define HILINK_OSAL_H

#include <linux/stdarg.h>
#include "comm_knl_api.h"

#define OSAL_TO_LOWER(c) (unsigned char)((((c) >= 'A') && ((c) <= 'Z')) ? ((c) + ('a' - 'A')) : (c))

void osal_vprintf(const char *fmt, va_list ap);
void osal_printf(const char *format, ...);
long osal_stricmp(const char *psc_str1, const char *psc_str2);
void osal_us_delay(unsigned long ul_us);
void osal_usleep(unsigned int usec);
void osal_ms_delay(unsigned long ul_ms);
void osal_msleep(unsigned int usec);
unsigned int osal_readl(void *addr);
void osal_writel(unsigned int val, void *addr);

#endif /* OSAL_H_ */
