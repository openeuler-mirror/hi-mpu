/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2023-2023. All rights reserved.
 */

#ifndef __COMMON_H__
#define __COMMON_H__
#include "openamp_module.h"

#define DATA_ENDPOINT "console"

int start_client(char *cpu_id, char *target_binfile);

int wait_openamp_exit(void);

int openamp_exit(void);

int data_endpoint_init(char* ept_name, rpmsg_ept_cb cb);

void* data_endpoint_fill_msg(char *ept_name, char *msg, int size);

int data_endpoint_send_msg(char* ept_name, char *msg, int size);

int common_mcs_service_init(void);
#endif