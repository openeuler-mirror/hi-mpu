// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * pfp user api
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef __PFP_USR_API_H__
#define __PFP_USR_API_H__

#define PFP_GPIO_PIN 39

#define PFP_DEVICE "/dev/pfp"
#define PFP_MAGIC 'p'
#define PFP_WAIT_POWER_FAIL_CMD _IOR(PFP_MAGIC, 0, int)
#define PFP_RESTORE_DATA_CMD _IOR(PFP_MAGIC, 1, int)
#define PFP_STORE_DATA_CMD _IOW(PFP_MAGIC, 2, int)
#define PFP_SET_NO_FREEZE_CMD _IOW(PFP_MAGIC, 3, char *)
#define PFP_GET_TIME_CMD _IOR(PFP_MAGIC, 4, int[3])
#define IOC_MAXNR 5

#endif /* __PFP_USR_API_H__ */
