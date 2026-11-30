/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#include "common.h"
#include "ipc_common.h"

#define IPC_SEND_TOTAL_TIMES 2500

static int g_send_count = 0;
static int g_end_count = IPC_SEND_TOTAL_TIMES;
static unsigned long long g_data_cpy_time[IPC_SEND_TOTAL_TIMES + 1];
static unsigned long long g_enter_time[IPC_SEND_TOTAL_TIMES + 1];

static void ipc_send_received_data(char* ept_name, void *data, int data_len)
{
    (void)data;
    unsigned long long start, end;
    asm volatile("mrs %0, cntvct_el0" : "=r"(start));
    g_enter_time[g_send_count] = start;

    void* buffer_addr = data_endpoint_fill_msg(ept_name, (void *)data, data_len);
    if (buffer_addr == NULL) {
        printf("Failed to fill data\r\n");
        return;
    }

    if (g_send_count % 100 == 0) { /* print per 100 */
        printf("send count = %d\n", g_send_count);
    }
    if (data_len != 0 && ((char *)data)[0] == 'v') {
        usleep(20000);  // delay 20000us
    }

    asm volatile("mrs %0, cntvct_el0" : "=r"(end));
    if (g_send_count <= g_end_count) {
        g_data_cpy_time[g_send_count] = end - start;
    }

    if (g_send_count == g_end_count) {
        long sums_ticks = 0;
        unsigned long long max_trip = 0;
        for (int i = 1; i <= g_end_count; i++) {
            unsigned long long trip = g_enter_time[i] - g_enter_time[i - 1] - g_data_cpy_time[i - 1];
            sums_ticks += trip;
            if (trip > max_trip) {
                max_trip = trip;
                printf("openeuler  i = %d, max_trip = %llu \n", i, trip);
            }
        }
        printf("openeuler %d ticks average = %ld\n", data_len, sums_ticks / IPC_SEND_TOTAL_TIMES);
    }

    g_send_count++;

    /* End of write data for buffer */
    int ret = openamp_send_message("console", (void *)buffer_addr, data_len);
    if (ret < 0) {
        printf("Failed to send data\r\n");
        return;
    }

    return;
}

void ipc_performance_measured(char *ept_name, void *data, int data_len)
{
    if (g_send_count <= g_end_count) {
        ipc_send_received_data(ept_name, data, data_len);
    }
}