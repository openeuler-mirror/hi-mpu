/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2023-2023. All rights reserved.
 */

#include "log_level.h"
#include "mcs_service_in.h"
#include "securec.h"
#include "shutdown.h"

#define SHUTDOWN_MAX_MSG_LENGTH 64
#define SHUTDOWN_NOTIFY_MSG "stop"

static int shutdown_service_callback(struct rpmsg_endpoint *ept, void *data, size_t len, uint32_t src, void *priv)
{
    return 0;
}

int shutdown_client_system(void)
{
    return rpmsg_mcs_service_send_msg(SHUTDOWN_NOTIFY_MSG, strlen(SHUTDOWN_NOTIFY_MSG));
}

int shutdown_service_init(void)
{
    return mcs_service_register(MCS_SERVICE_ID_SHUTDOWN, shutdown_service_callback);
}
