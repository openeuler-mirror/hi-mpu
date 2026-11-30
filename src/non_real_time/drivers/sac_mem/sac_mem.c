/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2020-2023. All rights reserved.
 */

#include "comm_knl_api.h"

#define DEVICE_NAME "sac_mem"
// 内核模块
#define SAC_MSG_ADDR    (0x8dc00000)
#define SAC_RESULT_ADDR (0x8ec00000)
 
static void *shared_kernel_virt = NULL;  // 内核虚拟地址
static void *shared_kernel_virt_res = NULL;  // 内核虚拟地址
 
#define COP_MAX_SIZE            0x1000000 // 16MB
 
#define SHARED_SIZE (16 * 1024 * 1024)

static cdev_st* g_mem_cdev;

// 关键：mem_write实现
static ssize_t mem_write(struct file *filp, const char __user *buf,
                            size_t count, loff_t *f_pos) {
    if (count > COP_MAX_SIZE) {
        LOG(LOG_ERROR, "msg length must less than 64MB!\n");
        return -EFAULT;
    }

    if (copy_from_user(shared_kernel_virt, (void *)buf, count)) {
        return -EFAULT;
    }

    return count;
}

// 添加 read 功能
static ssize_t mem_read(struct file *filp, char __user *buf,
                           size_t count, loff_t *f_pos)
{
    if (count > COP_MAX_SIZE) {
        LOG(LOG_ERROR, "msg length must less than 64MB!\n");
        return -EFAULT;
    }

    // 从物理地址拷贝到用户空间
    if (copy_to_user(buf, (void *)shared_kernel_virt_res, count)) {
        LOG(LOG_ERROR, "Failed to copy to user space\n");
        return -EFAULT;
    }

    // 返回实际读取的字节数
    return count;
}

static struct file_operations g_mem_fops = {
    .owner = THIS_MODULE,
    .read = mem_read,
    .write = mem_write,
};

static int __init sac_mem_init(void) {
    int ret;

    // 映射内存
    shared_kernel_virt = ioremap_wc(SAC_MSG_ADDR, SHARED_SIZE);
    if (!shared_kernel_virt) {
        LOG(LOG_ERROR, "ioremap_wc failed for SAC_MSG_ADDR!\n");
        return -ENOMEM;
    }

    shared_kernel_virt_res = ioremap_wc(SAC_RESULT_ADDR, SHARED_SIZE);
    if (!shared_kernel_virt_res) {
        LOG(LOG_ERROR, "ioremap_wc failed for SAC_RESULT_ADDR!\n");
        iounmap(shared_kernel_virt);
        return -ENOMEM;
    }

    g_mem_cdev = (cdev_st *)kzalloc(sizeof(cdev_st), GFP_KERNEL);
    if (g_mem_cdev == NULL) {
        LOG(LOG_ERROR, "alloc g_mem_cdev failed!");
        iounmap(shared_kernel_virt);
        iounmap(shared_kernel_virt_res);
        return -ENOMEM;
    }
    
    ret = comm_init_dev(g_mem_cdev, &g_mem_fops, DEVICE_NAME);
    if (ret) {
        LOG(LOG_ERROR, "comm_init_dev failed!\n");
        iounmap(shared_kernel_virt);
        iounmap(shared_kernel_virt_res);
        kfree(g_mem_cdev);
        g_mem_cdev = NULL;
        return ret;
    }

    return 0;
}

static void __exit sac_mem_exit(void) {
    if (shared_kernel_virt) {
        iounmap(shared_kernel_virt);
    }
    if (shared_kernel_virt_res) {
        iounmap(shared_kernel_virt_res);
    }

    if (g_mem_cdev) {
        comm_cleanup_dev(g_mem_cdev);
    }
}

module_init(sac_mem_init);
module_exit(sac_mem_exit);

MODULE_AUTHOR("Hisilicon Drive Group");
MODULE_DESCRIPTION("sac memory for hiss enc/dec");
MODULE_LICENSE("GPL");