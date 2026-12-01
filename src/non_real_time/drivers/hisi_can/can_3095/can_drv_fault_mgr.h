// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 and
 * only version 2 as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef _CAN_DRV_FAULT_MGR_H
#define _CAN_DRV_FAULT_MGR_H

/**
 * event report type
 *
 * refer to @drvfault_event.event.assertion, the value defined as below:
 * 0-resume, 1-occur, 2-one time
 */
enum event_direct {
    EVENT_DIRECT_ASSERT = 0,
    EVENT_DIRECT_DEASSERT = 1,
    EVENT_DIRECT_NOTIFY = 2
};
#endif /* _CAN_DRV_FAULT_MGR_H */
