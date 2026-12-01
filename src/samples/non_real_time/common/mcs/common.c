/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2023-2023. All rights reserved.
 */

#include <stdio.h>
#include <stdlib.h>
#include "securec.h"
#include "device_resource.h"
#include "mcs_service.h"
#include "shutdown.h"
#include "common.h"

#define DATA_MAX_MSG_LENGTH (RPMSG_BUFFER_SIZE - 16)

static volatile sig_atomic_t g_process_exit = 0;

static struct client_os_inst client_os = {
    .phy_shared_mem = DT_MCS_DOMAIN_OPENAMP_SHMEM_ADDR,
    .shared_mem_size = DT_MCS_DOMAIN_OPENAMP_SHMEM_SIZE,
    .vring_size = DT_MCS_DOMAIN_OPENAMP_VRING_SIZE,
    .vdev_status_size = DT_MCS_DOMAIN_OPENAMP_VDEV_STATUS_SIZE,
};

static void process_exit(int sig)
{
    (void)sig;
    g_process_exit = 1;  // The process_exit operation is performed after the main loop exits.
}

void* data_endpoint_fill_msg(char *ept_name, char *msg, int size)
{
    if (ept_name == NULL || msg == NULL || size < 0) {
        return NULL;
    }

    int ret;
    void *buffer_addr;
    int buffer_len;
    buffer_addr = get_zero_cpy_data_addr(ept_name, &buffer_len);
    if (buffer_len < size || buffer_addr == NULL) {
        printf("get_zero_cpy_data_addr failed, buffer_len: %d, size: %d\n", buffer_len, size);
        return NULL;
    }

    ret = memcpy_s(buffer_addr, DATA_MAX_MSG_LENGTH, msg, size);
    if (ret < 0) {
        printf("Failed to copy message to buffer\r\n");
        return NULL;
    }
    return buffer_addr;
}
int data_endpoint_send_msg(char* ept_name, char *msg, int size)
{
    if (ept_name == NULL || msg == NULL || size < 0) {
        return -1;
    }

    int ret;
    void *buffer_addr;
    int buffer_len;
    buffer_addr = get_zero_cpy_data_addr(ept_name, &buffer_len);
    if (buffer_len < size || buffer_addr == NULL) {
        printf("get_zero_cpy_data_addr failed, buffer_len: %d, size: %d\n", buffer_len, size);
        return -1;
    }

    printf("console data buffer_addr: 0x%x, size: %d\n", (uint32_t)(uintptr_t)buffer_addr, size);

    ret = memcpy_s(buffer_addr, DATA_MAX_MSG_LENGTH, msg, size);
    if (ret < 0) {
        printf("Failed to copy message to buffer\r\n");
        return -1;
    }

    ret = openamp_send_message(ept_name, (void *)buffer_addr, size);
    if (ret < 0) {
        printf("Failed to send mcs data\r\n");
        return -1;
    }
    return 0;
}

int data_endpoint_init(char* ept_name, rpmsg_ept_cb cb)
{
    if (cb == NULL || ept_name == NULL) {
        return -1;
    }

    int ret = openamp_create_endpoint(ept_name, cb);
    if (ret < 0) {
        return -1;
    }

    printf("wait data endpoint ready\n");
    int usleep_master = 1;
    int tick_count = 1500000; /* 1500000us */
    while (!openamp_endpoint_ready(ept_name)) {
        if (tick_count < 0) {
            printf("The %s endpoint isn't ready\n", ept_name);
            return -1;
        }
        usleep(usleep_master);
        tick_count--;
    }

    usleep(10000); // 10000us

    ret = data_endpoint_send_msg(ept_name, "establish", strlen("establish"));
    if (ret < 0) {
        printf("Failed to send data endpoint establish\n");
        return -1;
    }
    return 0;
}

int common_mcs_service_init(void)
{
    int ret = mcs_service_init();
    if (ret) {
        printf("mcs service init failed");
        return -1;
    }

    ret = shutdown_service_init();
    if (ret) {
        printf("shutdown service init failed");
        return -1;
    }
    return 0;
}

static int check_input_params(char *cpu_id, char *target_binfile)
{
    int ret = -1;
    if (cpu_id == NULL || target_binfile == NULL) {
        printf("input params is invaild!\r\n");
        return ret;
    }

    int cpu_index = 3; /* core3 */
    if (!(strtol(cpu_id, NULL, STR_TO_DEC) == cpu_index)) {
        printf("input params cpu_id is invaild!\r\n");
        return ret;
    }

    return 0;
}

int start_client(char *cpu_id, char *target_binfile)
{
    int ret;
    ret = check_input_params(cpu_id, target_binfile);
    if (ret < 0) {
        return -1;
    }

    (void)signal(SIGINT, process_exit); /* ctrl+c signal, do process_exit before program exit */

    client_os.cpu_id = strtol(cpu_id, NULL, STR_TO_DEC);
    client_os.load_address = DT_MCS_DOMAIN_IMAGE0_ADDR;
    client_os.entry = DT_MCS_DOMAIN_IMAGE0_ADDR;
    client_os.path = target_binfile;

    printf("cpu:%d, path:%s\n", client_os.cpu_id, client_os.path);

    ret = openamp_init(&client_os);
    if (ret < 0) {
        printf("openamp init failed: %d\n", ret);
        return ret;
    }

    return 0;
}

int wait_openamp_exit(void)
{
    while (g_process_exit == 0) {
        usleep(200); /* 200us */
    }
    return 0;
}

int openamp_exit(void)
{
    openamp_deinit(&client_os);
    return 0;
}
