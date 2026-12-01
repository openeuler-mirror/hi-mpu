/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef __MCS_SERVICE_H__
#define __MCS_SERVICE_H__

/**
 * @brief Initialize a service
 *
 * @return 0 on success, non-zero on failure
 */
int mcs_service_init(void);

/**
 * @brief Deinitialize a service
 *
 * @return 0 on success, non-zero on failure
 */
int mcs_service_deinit(void);

#endif