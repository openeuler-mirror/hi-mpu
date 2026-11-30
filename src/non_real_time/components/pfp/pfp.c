/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2023-2023. All rights reserved.
 */

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>

#ifdef HI3095A
#include <pthread.h>
#include "rpmsg_mcs_service.h"
#else
#include "openamp_module.h"
#endif

#include "log_level.h"
#include "mcs_service_in.h"
#include "securec.h"
#include "pfp_usr_api.h"
#include "pfp.h"

volatile unsigned int pfp_complete = 0;

#ifdef HI3095A
static pthread_mutex_t pfp_complete_mutex = PTHREAD_MUTEX_INITIALIZER;
#endif

#define PFP_RESTORE_SIZE 0x10000

static pthread_t g_pfp_tid;

static int pfp_restore_data(int fd)
{
    int ret;
    int restore_size = PFP_RESTORE_SIZE;

    /* data restore */
    ret = ioctl(fd, PFP_RESTORE_DATA_CMD, &restore_size);
    if (ret < 0) {
        log_debug(LOG_LEVEL_ERROR, "ioctl PFP_RESTORE_DATA_CMD fail.\n");
        return -1;
    }

    ret = rpmsg_mcs_service_send_msg(PFP_NOTIFY_RESTORE_COMPLETE_MSG, strlen(PFP_NOTIFY_RESTORE_COMPLETE_MSG));
    if (ret < 0) {
        log_debug(LOG_LEVEL_ERROR, "pfp send msg failed\r\n");
        return -1;
    }
    return 0;
}

static int pfp_notify_data_save(void)
{
    return rpmsg_mcs_service_send_msg(PFP_NOTIFY_POWER_FAIL_MSG, strlen(PFP_NOTIFY_POWER_FAIL_MSG));
}

static int pfp_store_data(int fd)
{
    int ret;
    ret = ioctl(fd, PFP_STORE_DATA_CMD, &pfp_complete); /* pfp_complete is saved size */
    if (ret < 0) {
        log_debug(LOG_LEVEL_ERROR, "ioctl PFP_STORE_DATA_CMD fail.\n");
        return -1;
    }
    return 0;
}

static int pfp_debug_time(int fd)
{
    int time[3] = {0}; /* 0: start--pre save: 1, pre save--end: 2, save size: 3 */
    char send_buffer[MCS_MAX_MSG_LENGTH];
    int ret;
    ret = ioctl(fd, PFP_GET_TIME_CMD, time);
    if (ret < 0) {
        log_debug(LOG_LEVEL_ERROR, "ioctl PFP_GET_TIME_CMD fail.\n");
        return -1;
    }

    log_debug(LOG_LEVEL_INFO, "step 5: data save success, send time info to slave.\n");

    if (memcpy_s(send_buffer, MCS_MAX_MSG_LENGTH, PFP_NOTIFY_PRINT_TIME_MSG, strlen(PFP_NOTIFY_PRINT_TIME_MSG))) {
        log_debug(LOG_LEVEL_ERROR, "Failed to copy print time msg to buffer\n");
        return -1;
    }

    if (memcpy_s(send_buffer + strlen(PFP_NOTIFY_PRINT_TIME_MSG),
        MCS_MAX_MSG_LENGTH - strlen(PFP_NOTIFY_PRINT_TIME_MSG), time, sizeof(time))) {
        log_debug(LOG_LEVEL_ERROR, "Failed to copy time info to buffer\n");
        return -1;
    }

    ret = rpmsg_mcs_service_send_msg(send_buffer, strlen(PFP_NOTIFY_PRINT_TIME_MSG) + sizeof(time));
    if (ret) {
        log_debug(LOG_LEVEL_ERROR, "Send time info failed\n");
        return -1;
    }

    return 0;
}

#ifndef HI3095A
static int pfp_service_callback(struct rpmsg_endpoint *ept, void *data, size_t len, uint32_t src, void *priv)
{
    unsigned int size = 0;
    int ret;

    if (strncmp(PFP_NOTIFY_STORE_COMPLETE_MSG, (char *)data, strlen(PFP_NOTIFY_STORE_COMPLETE_MSG)) == 0) {
        /* get data size */
        ret = memcpy_s(&size, sizeof(size), (char *)data + strlen(PFP_NOTIFY_STORE_COMPLETE_MSG), sizeof(size));
        if (ret < 0) {
            log_debug(LOG_LEVEL_ERROR, "memcpy_s size fail.\n");
            return -1;
        }
        pfp_complete = size;
        return 0;
    }

    return 0;
}
#endif

static int pfp_set_no_freeze_flag(int fd)
{
    int ret;
    /* set self no freeze flag */
    ret = ioctl(fd, PFP_SET_NO_FREEZE_CMD, NULL);
    if (ret < 0) {
        log_debug(LOG_LEVEL_ERROR, "pfp ioctl self task PFP_SET_NO_FREEZE_CMD fail.\n");
        return -1;
    }
    /* set receive task no freeze flag */
    ret = ioctl(fd, PFP_SET_NO_FREEZE_CMD, RPMSG_RECV_TASK_NAME);
    if (ret < 0) {
        log_debug(LOG_LEVEL_ERROR, "pfp ioctl recv task PFP_SET_NO_FREEZE_CMD fail.\n");
        return -1;
    }
    return 0;
}

#ifdef HI3095A
int pfp_set_complete(unsigned int complete_size)
{
    if (complete_size == 0) {
        log_debug(LOG_LEVEL_ERROR, "Invalid complete_size value\n");
        return -1;
    }

    pthread_mutex_lock(&pfp_complete_mutex);
    pfp_complete = complete_size;
    pthread_mutex_unlock(&pfp_complete_mutex);

    return 0;
}
#endif

static void *pfp_thread_entry(void *args)
{
    int fd, ret;
    int pfp_flag = 0;

    fd = open(PFP_DEVICE, O_RDWR);
    if (fd < 0) {
        log_debug(LOG_LEVEL_ERROR, "open %s failed\n", PFP_DEVICE);
        return NULL;
    }

    /* set no freeze flag */
    if (pfp_set_no_freeze_flag(fd) < 0) {
        goto release_source;
    }

    #ifndef HI3095A
    if (mcs_service_register(MCS_SERVICE_ID_PFP, pfp_service_callback)) {
        goto release_source;
    }
    #endif

    /* data restore */
    if (pfp_restore_data(fd)) {
        goto release_source;
    }

    while (1) {
        log_debug(LOG_LEVEL_INFO, "step 1: monitor power status.\n");

        /* wait power down */
        ret = ioctl(fd, PFP_WAIT_POWER_FAIL_CMD, &pfp_flag);
        if (ret < 0) {
            log_debug(LOG_LEVEL_ERROR, "ioctl PFP_WAIT_POWER_FAIL_CMD fail.\n");
            goto release_source;
        }

        if (pfp_flag == 0) { /* 0 means recv signal exit, 1: means recv power fail signal */
            log_debug(LOG_LEVEL_DEBUG, "recv other signal, now continue.\n");
            continue;
        }

        /* step 2: power fail wakeup, notify client. */
        if (pfp_notify_data_save()) {
            goto release_source;
        }

        while (pfp_complete == 0) {
            usleep(US_PER_MS);
        }

        if (pfp_store_data(fd)) {
            goto release_source;
        }

        if (pfp_debug_time(fd)) {
            goto release_source;
        }
        break;
    }

release_source:
    close(fd);
    return NULL;
}

int pfp_service_init(void)
{
    static int pfp_init_flag = 0;

    if (pfp_init_flag == 1) {
        return 0;
    }

    if (pthread_create(&g_pfp_tid, NULL, pfp_thread_entry, NULL) < 0) {
        log_debug(LOG_LEVEL_ERROR, "pfp thread create failed\n");
        return -1;
    }

    pfp_init_flag = 1;
    return 0;
}
