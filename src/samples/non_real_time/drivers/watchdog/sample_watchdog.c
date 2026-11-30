/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2020-2023. All rights reserved.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>

#include "watchdog_usr_api.h"

#define DEV_WDG_NAME      "/dev/wdt"
#define DECIMAL           10
#define ARG_LEN           1    // 入参数量

int main(int argc, char **argv)
{
    int fd;
    unsigned long delay_time;
    char *endptr;

    if (argc != ARG_LEN + 1) {
        printf("Usage: %s <delay time(ms)>\n", argv[0]);
        return -1;
    }

    delay_time = strtoul(argv[1], &endptr, DECIMAL);
    printf("delay_time = %lu ms\n", delay_time);

    fd = open(DEV_WDG_NAME, O_RDWR);
    if (fd < 0) {
        printf("can't open %s\n", DEV_WDG_NAME);
        return -1;
    }

    if (ioctl(fd, WDG_CMD_DELAY_RESET, &delay_time)) {
        printf("Set delay reset time failed!\n");
    } else {
        printf("Set delay reset time Succeed!\n");
    }

    close(fd);

    return 0;
}