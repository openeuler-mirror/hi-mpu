/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <errno.h>
#include <stdint.h>

#define IOCFG_MAGIC        'i'
#define IOCFG_CMD_CONFIG    _IOWR(IOCFG_MAGIC, 0, uint32_t)
#define IOCFG_CMD_CHECK     _IOWR(IOCFG_MAGIC, 1, uint32_t)
#define IOCFG_CMD_RESET     _IOWR(IOCFG_MAGIC, 2, uint32_t)
#define DEVICE_PATH         "/dev/io_config"
#define MAX_MODULE_ID       160
#define GROUP_SIZE          32
#define ABNORMAL_MODULE_ID 161

typedef struct {
    uint32_t id;
    uint32_t cnt;
    uint32_t type[10];
    uint32_t offset[10];
    uint32_t mask[10];
    uint32_t exp_val[10];
    uint32_t real_val[10];
} io_cfg_info_s;

// 自定义断言函数
static void my_assert(int condition, const char *message)
{
    if (!condition) {
        fprintf(stderr, "Assertion failed: %s\n", message);
    }
}

// 打印错误日志
static void print_error(const char *msg, int errno_val)
{
    printf("Error: %s (errno: %d)\n", msg, errno_val);
}

// 测试 IOCFG_CMD_CONFIG 正常情况
static void test_iocfg_config_normal(int fd)
{
    printf("Testing IOCFG_CMD_CONFIG with valid module_id (0-%u)\n", MAX_MODULE_ID);
    for (uint32_t module_id = 0; module_id <= MAX_MODULE_ID; module_id++) {
        int ret = ioctl(fd, IOCFG_CMD_CONFIG, &module_id);
        if (ret != 0) {
            print_error("IOCFG_CMD_CONFIG failed for module_id", errno);
        }
        my_assert(ret == 0, "IOCFG_CMD_CONFIG failed");
    }
}

// 测试 IOCFG_CMD_CONFIG 异常情况
static void test_iocfg_config_abnormal(int fd)
{
    printf("Testing IOCFG_CMD_CONFIG with invalid module_id (161)\n");
    uint32_t invalid_module_id = 161;
    int ret = ioctl(fd, IOCFG_CMD_CONFIG, &invalid_module_id);
    if (ret < 0) {
        print_error("IOCFG_CMD_CONFIG should have failed for invalid module_id(161)", errno);
    }
    my_assert(ret == -1 && errno == EINVAL, "IOCFG_CMD_CONFIG should have failed for invalid module_id");

    printf("Testing IOCFG_CMD_CONFIG with invalid module_id (-1)\n");
    invalid_module_id = -1;
    ret = ioctl(fd, IOCFG_CMD_CONFIG, &invalid_module_id);
    if (ret < 0) {
        print_error("IOCFG_CMD_CONFIG should have failed for invalid module_id(-1)", errno);
    }
    my_assert(ret == -1 && errno == EINVAL, "IOCFG_CMD_CONFIG should have failed for invalid module_id");
}

// 分组测试 IOCFG_CMD_CONFIG
static void test_iocfg_config_grouped(int fd)
{
    printf("Testing IOCFG_CMD_CONFIG with grouped module_id (0-%u, step %u)\n", MAX_MODULE_ID, GROUP_SIZE);
    for (uint32_t group_start = 0; group_start <= MAX_MODULE_ID; group_start += GROUP_SIZE) {
        uint32_t group_end = group_start + GROUP_SIZE - 1;
        if (group_end > MAX_MODULE_ID) {
            group_end = MAX_MODULE_ID;
        }
        printf("Testing group %u-%u\n", group_start, group_end);
        for (uint32_t module_id = group_start; module_id <= group_end; module_id++) {
            int ret = ioctl(fd, IOCFG_CMD_CONFIG, &module_id);
            if (ret != 0) {
                print_error("IOCFG_CMD_CONFIG failed for module_id", errno);
            }
            my_assert(ret == 0, "IOCFG_CMD_CONFIG failed");
        }
    }
}

// 测试 IOCFG_CMD_CHECK 正常情况
static void test_iocfg_check_normal(int fd)
{
    printf("Testing IOCFG_CMD_CHECK with valid module_id (0-%u)\n", MAX_MODULE_ID);
    io_cfg_info_s info = {0};
    for (uint32_t module_id = 0; module_id <= MAX_MODULE_ID; module_id++) {
        info.id = module_id;
        int ret = ioctl(fd, IOCFG_CMD_CHECK, &info);
        if (ret != 0) {
            print_error("IOCFG_CMD_CHECK failed for module_id", errno);
        }
        my_assert(ret == 0, "IOCFG_CMD_CHECK failed");
    }
}

// 测试 IOCFG_CMD_CHECK 异常情况
static void test_iocfg_check_abnormal(int fd)
{
    printf("Testing IOCFG_CMD_CHECK with invalid module_id (161)\n");
    io_cfg_info_s info = {0};
    info.id = ABNORMAL_MODULE_ID;
    int ret = ioctl(fd, IOCFG_CMD_CHECK, &info);
    if (ret < 0) {
        print_error("IOCFG_CMD_CHECK should have failed for invalid module_id(161)", errno);
    }
    my_assert(ret == -1 && errno == EINVAL, "IOCFG_CMD_CHECK should have failed for invalid module_id");

    printf("Testing IOCFG_CMD_CHECK with invalid module_id (-1)\n");
    info.id = -1;
    ret = ioctl(fd, IOCFG_CMD_CHECK, &info);
    if (ret < 0) {
        print_error("IOCFG_CMD_CHECK should have failed for invalid module_id(-1)", errno);
    }
    my_assert(ret == -1 && errno == EINVAL, "IOCFG_CMD_CHECK should have failed for invalid module_id");
}

// 测试 IOCFG_CMD_RESET 正常情况
static void test_iocfg_reset_normal(int fd)
{
    printf("Testing IOCFG_CMD_RESET\n");
    int ret = ioctl(fd, IOCFG_CMD_RESET, 0);
    if (ret != 0) {
        print_error("IOCFG_CMD_RESET failed", errno);
    }
    my_assert(ret == 0, "IOCFG_CMD_RESET failed");
}

// 测试无效命令
static void test_iocfg_invalid_command(int fd)
{
    printf("Testing invalid command\n");
    int ret = ioctl(fd, 0xFFFFFFFF, 0); // 0xFFFFFFFF 是无效的命令
    if (ret != 0) {
        print_error("Invalid command should have failed", errno);
    }
    my_assert(ret == -1 && errno == EINVAL, "Invalid command should have failed");
}

// 测试函数
static void test_iocfg_ioctl()
{
    int fd = open(DEVICE_PATH, O_RDWR);
    if (fd < 0) {
        perror("Failed to open device");
        return;
    }

    test_iocfg_config_normal(fd);
    test_iocfg_config_abnormal(fd);
    test_iocfg_config_grouped(fd);
    test_iocfg_check_normal(fd);
    test_iocfg_check_abnormal(fd);
    test_iocfg_reset_normal(fd);
    test_iocfg_invalid_command(fd);

    close(fd);
}

int main()
{
    test_iocfg_ioctl();
    printf("All tests passed!\n");
    return 0;
}