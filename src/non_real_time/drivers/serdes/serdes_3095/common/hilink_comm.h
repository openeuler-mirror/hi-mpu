// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is the common define for all module.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#ifndef HILINK_COMM_H
#define HILINK_COMM_H

#define FRAMEWORK_VERSION 2.0

#define FULL_VERSION_(f, c, s) f##_##c##_##s
#define FULL_VERSION(f, c, s) FULL_VERSION_(f, c, s)
#define TOSTRING_(a) #a
#define TOSTRING(a) TOSTRING_(a)
#define GET_VERSION(f, c, s) TOSTRING(FULL_VERSION(f, c, s))

#define HILINK_ARRAY_CNT(array)   (sizeof(array) / sizeof((array)[0]))

#define BIT_(x)   (0x1U << (x))
#define GET_BIT(val, bit) (((val) >> (bit)) & 0x1)
#define SET_BIT(val, bit) ((val) |= BIT_(bit))
#define CLEAR_BIT(val, bit) ((val) &= ~BIT_(bit))
#define ABS(a, b) ((a) > (b) ? ((a) - (b)) : ((b) - (a)))
#define DEVIATION 3
#define ALMOST_EQUAL(a, b) (ABS(a, b) <= DEVIATION)

#define MASK_WIDTH(x)   (0xFFFFFFFFUL >> (32 - (x)))

/* get field value from 32-bit value */
#define SERDES_GET_FIELD(reg_val, pos, width)  (((reg_val) >> (pos)) & (MASK_WIDTH(width)))

/* set field value to 32-bit value */
#define SERDES_SET_FIELD(reg_val, pos, width, value)  do { \
    (reg_val) &= ~((MASK_WIDTH(width)) << (pos));   \
    (reg_val) |= (unsigned int)((value) & (MASK_WIDTH(width))) << (pos); \
} while (0)

#define OUTOF_RANGE(val, low, high) (((val) < (low)) || ((val) > (high)))
#define IN_RANGE(val, low, high) (((val) >= (low)) && ((val) <= (high)))

#ifndef MIN
#define MIN(a, b)       ((a) < (b) ? (a) : (b))
#endif
#ifndef MAX
#define MAX(a, b)       ((a) > (b) ? (a) : (b))
#endif
#define LIMIT(x, l, h)  ((x) < (l)) ? (l) : (((x) > (h)) ? (h) : (x))

#endif
