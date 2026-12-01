/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef __MCS_SERVICE_IN_H__
#define __MCS_SERVICE_IN_H__

#include <stdlib.h>
#include <stdint.h>
#include "openamp_module.h"

/* marco */
#define MCS_SERVICE_ID_SHUTDOWN 0
#define MCS_SERVICE_ID_PFP 1

#define MCS_SERVICE_NAME "mcs_service"
#define MCS_MAX_MSG_LENGTH 64

/* service callback function */
typedef int (*mcs_service_cb)(struct rpmsg_endpoint *ept, void *data, size_t len, uint32_t src, void *priv);

/**
 * @brief Register a service
 *
 * @param id The ID of the service
 * @param cb The callback function for the service
 * @return 0 on success, non-zero on failure
 */
int mcs_service_register(uint32_t id, mcs_service_cb cb);

/**
 * @brief Unregister a service
 *
 * @param id The ID of the service
 * @return 0 on success, non-zero on failure
 */
int mcs_service_unregister(uint32_t id);

/**
* @brief Send a message
*
* @param msg The message to be sent
* @param size The size of the message
* @return int Return value, 0 means success, other values mean failure
*/
int rpmsg_mcs_service_send_msg(const char *msg, uint32_t size);
#endif