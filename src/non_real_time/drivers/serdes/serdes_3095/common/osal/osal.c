// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: This file redefines or repackages the system function for risc_v system.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include <linux/stdarg.h>
#include "log_api.h"
#include "osal.h"

void osal_vprintf(const char *fmt, va_list ap)
{
    kbox_log_arglist(-1, __FUNCTION__, __LINE__, fmt, ap);
}

void osal_printf(const char *format, ...)
{
    va_list arglist;

    va_start(arglist, format);
    osal_vprintf(format, arglist);
    va_end(arglist);
}

long osal_stricmp(const char *psc_str1, const char *psc_str2)
{
    unsigned char c1, c2;
    const char *p1, *p2;

    if ((psc_str1 == NULL) || (psc_str2 == NULL)) {
        return -1;
    }
    p1 = psc_str1;
    p2 = psc_str2;
    do {
        c1 = (unsigned char)(*(p1++));
        c2 = (unsigned char)(*(p2++));
        c1 = OSAL_TO_LOWER(c1);
        c2 = OSAL_TO_LOWER(c2);
        if ((c1 == '\0') || (c2 == '\0')) {
            break;
        }
    } while (c1 == c2);

    return (long)c1 - (long)c2;
}

void osal_us_delay(unsigned long ul_us)
{
    udelay((unsigned int)ul_us);
}

void osal_usleep(unsigned int usec)
{
    udelay(usec);
}

void osal_msleep(unsigned int usec)
{
    /* 1000: 1ms */
    udelay(usec * 1000);
}

void osal_ms_delay(unsigned long ul_ms)
{
    /* 1000: 1ms */
    udelay((unsigned int)(ul_ms * 1000));
}

unsigned int osal_readl(void *addr)
{
    return readl((void *)(uintptr_t)addr);
}

void osal_writel(unsigned int val, void *addr)
{
    writel(val, (void *)(uintptr_t)addr);
}
