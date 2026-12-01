/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2023-2023. All rights reserved.
 */

#ifndef __SHUTDOWN_H__
#define __SHUTDOWN_H__

/**
* @brief Initialize a shutdown service
*
* @return 0 on success, non-zero on failure
*/
int shutdown_service_init(void);

/**
* @brief Shutdown the system
*
* @return 0 on success, non-zero on failure
*/
int shutdown_client_system(void);

#endif