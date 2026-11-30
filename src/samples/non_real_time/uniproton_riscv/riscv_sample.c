/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2023-2023. All rights reserved.
 */

#include <stdio.h>
#include <stdarg.h>
#include "common.h"
#include "securec.h"
#include "mcs_service.h"
#include "shutdown.h"
#include "pfp.h"
#include "ipc_common.h"
#include "openamp_module.h"

static uint8_t g_ipc_start_flag = 0;

static int data_endpoint_cb(struct rpmsg_endpoint *ept, void *data, size_t len, uint32_t src, void *priv)
{
    (void)ept;
    (void)src;
    (void)priv;
    if (g_ipc_start_flag) {
        ipc_performance_measured(DATA_ENDPOINT, data, len);
    }
    return 0;
}

static int sample_app_init(void)
{
    int ret = data_endpoint_init(DATA_ENDPOINT, data_endpoint_cb);
    if (ret < 0) {
        printf("data endpoint init failed");
        return -1;
    }

    ret = common_mcs_service_init();
    if (ret) {
        printf("mcs service init failed");
        return -1;
    }

    ret = pfp_service_init();
    if (ret) {
        printf("pfp service init failed");
        return -1;
    }

    return 0;
}

int main(int argc, char **argv)
{
    if (argc != 3) { /* force input 3 param */
        printf("The number of input parameters is incorrect!\n");
        return 0;
    }

    int opt, ret;
    char *cpu_id = NULL;
    char riscv_cpu_id = '3'; // temp: 3, not used
    char *target_binfile = NULL;

    while ((opt = getopt(argc, argv, "c:t:")) != -1) {
        switch (opt) {
            case 'c':
                cpu_id = optarg;
                break;
            case 't':
                target_binfile = optarg;
                break;
            case '?':
                printf("Unknown option: %c ", (char)opt);
            default:
                break;
        }
    }

    cpu_id = &riscv_cpu_id;

    ret = start_client(cpu_id, target_binfile);
    if (ret < 0) {
        printf("Loading from core failed!\n");
        return ret;
    }

    ret = sample_app_init();
    if (ret) {
        printf("sample app init failed!\n");
    }

    g_ipc_start_flag = 1;
    wait_openamp_exit();

    printf("shutdown client!\n");
    shutdown_client_system();
    usleep(10000); // 10000us
    mcs_service_deinit();

    printf("shutdown openamp!\n");
    openamp_exit();

    return 0;
}
