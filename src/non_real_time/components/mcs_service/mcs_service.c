/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2023-2023. All rights reserved.
 */

#include "log_level.h"
#include "securec.h"
#include "mcs_service_in.h"
#include "mcs_service.h"

#define SHUTDOWN_SUB_STRING "stop"
#define PFP_SUB_STRING "pfp"

typedef struct {
    uint32_t id;
    char service_name[64]; /* max length 64 */
    mcs_service_cb callback;
} mcs_service;

static mcs_service service_table[] = {
    {MCS_SERVICE_ID_SHUTDOWN, SHUTDOWN_SUB_STRING, NULL},
    {MCS_SERVICE_ID_PFP, PFP_SUB_STRING, NULL},
};

static char init_flag = 0;

static int service_endpoint_cb(struct rpmsg_endpoint *ept, void *data,
                               size_t len, uint32_t src, void *priv)
{
    if (data == NULL || len == 0) {
        log_debug(LOG_LEVEL_ERROR, "data or len invalid\n");
        return -1;
    }

    log_debug(LOG_LEVEL_INFO, "service_endpoint_cb: len = %ld\n", len);

    for (int i = 0; i < sizeof(service_table) / sizeof(service_table[0]); i++) {
        if (strncmp(service_table[i].service_name, data, strlen(service_table[i].service_name)) == 0) {
            log_debug(LOG_LEVEL_INFO, "service name: %s\n", service_table[i].service_name);
            if (service_table[i].callback != NULL) {
                service_table[i].callback(ept, data, len, src, priv);
                break;
            }
        }
    }
    return 0;
}

int mcs_service_init(void)
{
    if (init_flag) {
        return 0;
    }

    int ret = openamp_create_endpoint(MCS_SERVICE_NAME, service_endpoint_cb);
    if (ret < 0) {
        return -1;
    }

    log_debug(LOG_LEVEL_INFO, "wait mcs service endpoint ready\n");

    int usleep_master = 1;
    int tick_count = 1500000; /* 1500000us */

    while (!openamp_endpoint_ready(MCS_SERVICE_NAME)) {
        if (tick_count < 0) {
            log_debug(LOG_LEVEL_ERROR, "The %s endpoint isn't ready\n",
                      MCS_SERVICE_NAME);
            return -1;
        }
        usleep(usleep_master);
        tick_count--;
    }

    usleep(10000); /* wait 10000us to avoid the msg loss */

    ret = rpmsg_mcs_service_send_msg("establish", strlen("establish"));
    if (ret < 0) {
        log_debug(LOG_LEVEL_ERROR, "rpmsg_mcs_service_send_msg establish failed\n");
        return -1;
    }

    init_flag = 1;
    return 0;
}

int mcs_service_deinit(void)
{
    if (init_flag == 0) {
        return 0;
    }

    for (int i = 0; i < sizeof(service_table) / sizeof(service_table[0]); i++) {
        service_table[i].callback = NULL;
    }

    int ret = openamp_destroy_endpoint(MCS_SERVICE_NAME);
    if (ret < 0) {
        return -1;
    }

    init_flag = 0;
    return ret;
}

int mcs_service_register(uint32_t id, mcs_service_cb cb)
{
    if (id >= sizeof(service_table) / sizeof(service_table[0]) ||
        cb == NULL || init_flag == 0) {
        return -1;
    }

    service_table[id].callback = cb;
    return 0;
}

int mcs_service_unregister(uint32_t id)
{
    if (id >= sizeof(service_table) / sizeof(service_table[0]) || init_flag == 0) {
        return -1;
    }

    service_table[id].callback = NULL;
    return 0;
}

int rpmsg_mcs_service_send_msg(const char *msg, uint32_t size)
{
    if (msg == NULL || size == 0) {
        log_debug(LOG_LEVEL_ERROR, "Invalid msg or size\n");
        return -1;
    }

    int ret;
    void *buffer_addr;
    int buffer_len;

    buffer_addr = get_zero_cpy_data_addr(MCS_SERVICE_NAME, &buffer_len);
    if ((int)buffer_len < size || buffer_addr == NULL) {
        log_debug(LOG_LEVEL_ERROR, "get_zero_cpy_data_addr failed, buffer_len: %d, size: %d\n",
                  buffer_len, size);
        return -1;
    }

    ret = memcpy_s(buffer_addr, MCS_MAX_MSG_LENGTH, msg, size);
    if (ret < 0) {
        log_debug(LOG_LEVEL_ERROR, "Failed to copy message to buffer\n");
        return -1;
    }

    ret = openamp_send_message(MCS_SERVICE_NAME, (void *)buffer_addr, size);
    if (ret < 0) {
        log_debug(LOG_LEVEL_ERROR, "Failed to send mcs data\n");
        return -1;
    }
    return 0;
}