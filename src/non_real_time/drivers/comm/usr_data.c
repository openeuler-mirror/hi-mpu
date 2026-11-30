// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * public module usr_data external interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#include "ddr_memmap.h"
#include "usr_data.h"

#define USR_DATA_PARM_BASE (DDR_ENV_PARAM_ADDR)
#define USR_DATA_PARM_SIZE (DDR_ENV_PARAM_SIZE)

static unsigned char g_usr_env_data[USR_DATA_PARM_SIZE] = {0};

static struct usr_data_mgr g_usr_data_mgr = { 0 };

/*****************************************************************************
 函 数 名  : usr_data_checksum
 功能描述  : 用户参数区数据checksum
 输入参数  : u8 *pdata: buff地址
            u32 len：字节数
 输出参数  : 无
 返 回 值  : checksum计算值

 修改历史      :
  1.日    期   : 2020年2月6日
    修改内容   : 新生成函数

*****************************************************************************/
static u32 usr_data_checksum(u8 *pdata, u32 len)
{
    u32 sum = 0;
    u32 i;

    /* 每4个字节累加计算checksum */
    for (i = 0; i < (len / sizeof(u32)); i++) {
        sum += (*((u32 *)pdata));
        pdata += sizeof(u32);
    }

    return sum;
}

/*****************************************************************************
 函 数 名  : usr_data_init
 功能描述  : 用户参数区资源初始化函数
 输入参数  : 无
 输出参数  : 无
 返 回 值  : 0: 成功，其他：失败的错误码

 修改历史      :
  1.日    期   : 2020年2月6日
    修改内容   : 新生成函数

*****************************************************************************/
s32 usr_data_init(void)
{
    s32 ret = 0;  /* 默认返回成功，环境变量初始化失败，不影响本驱动及其依赖驱动加载 */
    u32 parm_num;
    u32 checksum;
    u32 data_len;

    if (atomic_read(&g_usr_data_mgr.init_flag)) {
        return 0;
    }

    g_usr_data_mgr.virt_base = ioremap(USR_DATA_PARM_BASE, USR_DATA_PARM_SIZE);
    if (!g_usr_data_mgr.virt_base) {
        LOG(LOG_WARN, "usr data ioremap failed!");
        return ret;
    }

    /*
     * 参数区数据校验: 即使校验失败仍然返回0, 以免驱动加载失败造成系统无法启动.
     * 各特性驱动获取数据失败, 直接使用特性自定的默认值.
     * 参数区数据结构如下:
     *  u32 parm_num,
     *  u32 data1,
     *  u32 data2,
     *  ......
     *  u32 data_n,
     *  u32 checksum
     */
    parm_num = readl(g_usr_data_mgr.virt_base);
    if ((parm_num == 0) || (parm_num > ((USR_DATA_PARM_SIZE / sizeof(u32)) - 0x2))) {
        LOG(LOG_WARN, "usr data num is inval:0x%x!", parm_num);
        goto exit;
    }

    data_len = (parm_num + 1) * sizeof(u32);
    if (data_len > USR_DATA_PARM_SIZE) {
        LOG(LOG_WARN, "usr data len is inval:0x%x!", data_len);
        goto exit;
    }

    checksum = readl(g_usr_data_mgr.virt_base + data_len);
    if (usr_data_checksum((u8 *)(uintptr_t)(g_usr_data_mgr.virt_base), data_len) != checksum) {
        LOG(LOG_WARN, "usr data checksum(0x%x) is err!", checksum);
        goto exit;
    }

    (void)memcpy_s(g_usr_env_data, USR_DATA_PARM_SIZE, g_usr_data_mgr.virt_base, USR_DATA_PARM_SIZE);

    /* init_flag只表示usr_data数据是否可用，不表示驱动模块是否加载成功 */
    atomic_set(&g_usr_data_mgr.init_flag, 1);

    return 0;

exit:
    iounmap(g_usr_data_mgr.virt_base);
    g_usr_data_mgr.virt_base = 0;

    return ret;
}

/*****************************************************************************
 函 数 名  : usr_data_exit
 功能描述  : 用户参数区资源清理函数
 输入参数  : 无
 输出参数  : 无
 返 回 值  : 0: 成功，其他：失败的错误码

 修改历史      :
  1.日    期   : 2020年2月6日
    修改内容   : 新生成函数

*****************************************************************************/
s32 usr_data_exit(void)
{
    /* 不能根据init_flag来unremap, probe的时候可能会出错但不会加载失败，此时init_flag为0 */
    atomic_set(&g_usr_data_mgr.init_flag, 0);

    if (g_usr_data_mgr.virt_base != 0) {
        iounmap(g_usr_data_mgr.virt_base);
        g_usr_data_mgr.virt_base = NULL;
    }

    return 0;
}

/*****************************************************************************
 函 数 名  : usr_data_read
 功能描述  : 获取用户参数区数据
 输入参数  : u32 data_type: 参数类型
 输出参数  : u32 val: 获取到的值
 返 回 值  : 0: 成功，其他：失败的错误码

 修改历史      :
  1.日    期   : 2020年2月6日
    修改内容   : 新生成函数

*****************************************************************************/
s32 usr_data_read(u32 data_type, u32 *val)
{
    u32 offset;

    if ((val == NULL) || (data_type >= USR_DATA_PARM_MAX)) {
        LOG(LOG_ERROR, "val is NULL or data_type[0x%x] is too large!", data_type);
        return -EINVAL;
    }

    if (atomic_read(&g_usr_data_mgr.init_flag) == 0 || (g_usr_data_mgr.virt_base == 0)) {
        LOG(LOG_ERROR, "init flag(%u) is zero or virt_base is NULL", atomic_read(&g_usr_data_mgr.init_flag));
        return -ENODEV;
    }

    offset = data_type * sizeof(u32);
    *val = readl(g_usr_env_data + offset);

    return 0;
}
EXPORT_SYMBOL(usr_data_read);
