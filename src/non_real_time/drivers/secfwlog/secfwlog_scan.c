// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * secfwlog core Driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/errno.h>
#include <linux/init.h>
#include <linux/ioctl.h>
#include <linux/jiffies.h>
#include <linux/slab.h>
#include <linux/types.h>
#include <linux/uaccess.h>
#include <linux/string.h>
#include <linux/time.h>
#include <linux/time64.h>
#include "comm_knl_api.h"

#include "dboot_ker.h"
#include "dboot_usr_api.h"
#include "secfwlog_core.h"
#include "secfwlog_scan.h"

/* BSBC/FATAL/L0 Boot/L1 Boot/L1 Service的内存区域大小 */
static u32 g_area_size[LOG_BLOCK_NUM] = { 0, 0x1000, 0x1400, 0x2800, 0x3a800 };
/* BSBC/FATAL/L0 Boot/L1 Boot/L1 Service的内存区域地址偏移 */
static u32 g_sum_base[LOG_BLOCK_NUM] = { 0, 0x3e800, 0x400, 0x1800, 0x4000 };

static char g_log_index[5][100] = {
    "BSBC       information: ",
    "Fatal      information: ",
    "L0 boot    information: ",
    "L1 boot    information: ",
    "L1 service information: "
};

static s32 write_str_to_log(secfwlog_dev_s *dev, u32 region, char *str, u32 len)
{
    s32 ret;
    /* offset 从0至日志区域大小倒数第二个，预留一个字符给'\0' */
    if (dev->offset[region] >= SINGLE_REGION_LOG_SIZE - 1) {
        LOG(LOG_ERROR, "%u offset overflow.", region);
        return -EFAULT;
    }

    ret = memcpy_s(dev->log[region] + dev->offset[region], SINGLE_REGION_LOG_SIZE - dev->offset[region] - 1, str, len);
    if (ret) {
        LOG(LOG_ERROR, "%u write str to log memcpy fail.", region);
        return -EFAULT;
    }
    dev->offset[region] += len;

    return 0;
}

static s32 trans_log_ver_format(secfwlog_dev_s *dev, u32 region, char *l1fw_ver, u32 l1fw_ver_buf_len)
{
    s32 ret;

    ret = sprintf_s(l1fw_ver, l1fw_ver_buf_len, "%u.%u.%u.%u",
                    dev->log_param[region]->l1fw_ver[0], dev->log_param[region]->l1fw_ver[1],  /* 版本号的0,1数字 */
                    dev->log_param[region]->l1fw_ver[2], dev->log_param[region]->l1fw_ver[3]); /* 版本号的2,3数字 */
    if (ret < 0) {
        LOG(LOG_ERROR, "sprintf l1_ver error");
        return ret;
    }

    return 0;
}

static s32 log_version_process(secfwlog_dev_s *dev, u32 region)
{
    char version_info[PER_LOG_MAX_LENGTH] = {0};
    char l1fw_ver[SDK_LOG_VER_LEN] = {0};
    s32 ret;

    ret = trans_log_ver_format(dev, region, l1fw_ver, ARRAY_SIZE(l1fw_ver));
    if (ret < 0) {
        LOG(LOG_ERROR, "log version process trans log ver format fail");
        return ret;
    }

    ret = sprintf_s(version_info, PER_LOG_MAX_LENGTH, "l0fw_ver:[%s]\nl1fw_ver:[%s]\n", l1fw_ver, l1fw_ver);
    if (ret < 0) {
        LOG(LOG_ERROR, "sprintf ver_info error");
        return ret;
    }

    ret = write_str_to_log(dev, region, version_info, strlen(version_info));
    if (ret) {
        LOG(LOG_ERROR, "write version to file fail.");
        return ret;
    }

    return 0;
}

static s32 write_log_level(secfwlog_dev_s *dev, u32 region, u32 area, char *log_str, u32 log_str_len)
{
    s32 ret;

    ret = sprintf_s(log_str, log_str_len, "\n\n%s", g_log_index[area]);
    if (ret < 0) {
        LOG(LOG_ERROR, "sprintf area [%u] info error", area);
        return ret;
    }

    ret = write_str_to_log(dev, region, log_str, strlen(log_str));
    if (ret) {
        LOG(LOG_ERROR, "write log level to file fail.");
        return ret;
    }

    return 0;
}

static void find_min_max_idx(secfwlog_dev_s *dev, log_status_s *log_status, u32 region, u32 log_item)
{
    u32 i;

    log_status->now_min_idx = 0;
    log_status->now_min_time = MAX_INTEGER_UL;
    log_status->now_max_idx = log_item;
    log_status->now_max_time = 0;

    for (i = 0; i < log_item; i++) {
        if (dev->log_item[region][i].log_write_flag != SECFW_LOG_WRITE_DONE ||
            dev->log_item[region][i].file_id >= FILE_ID_MAX || dev->log_item[region][i].log_level > HISS_LOG_GATE ||
            dev->log_item[region][i].code_line_num <= 0 || dev->log_item[region][i].code_line_num > CODE_LINE_MAX) {
            continue;
        }

        if (log_status->now_min_time > dev->log_item[region][i].time_record) {
            log_status->now_min_time = dev->log_item[region][i].time_record;
            log_status->now_min_idx = i;
        }
        if (log_status->now_max_time <= dev->log_item[region][i].time_record) {
            log_status->now_max_time = dev->log_item[region][i].time_record;
            log_status->now_max_idx = i;
        }
    }

    return;
}

static s32 trans_log_time(secfwlog_dev_s *dev, u64 time_record, s32 region, u32 idx, char *log_str, u32 *log_length)
{
    u64 bmc_time = dev->log_param[region]->bmc_time;
    char level_ch[] = { 'F', 'E', 'W', 'I', 'D' };
    char time[TIME_MAX_LENGTH] = { 0 };
    s64 time_stamp;
    struct tm tm;
    s32 ret;

    time_stamp = (s64)bmc_time + (s64)(time_record - dev->log_param[region]->secfw_time);

    time_stamp /= S_TRANS_TO_TICKS;

    if (time_stamp < 0) {
        ret = sprintf_s(time, TIME_MAX_LENGTH, SET_TIME_ERROR_PREFIX, bmc_time / S_TRANS_TO_TICKS);
    } else {
        time64_to_tm(time_stamp, 0, &tm);
        ret = sprintf_s(time, TIME_MAX_LENGTH, "%04d-%02d-%02d %02d:%02d:%02d",
                        tm.tm_year + TIME_YEAR_OFFSET, tm.tm_mon + TIME_MON_OFFSET, tm.tm_mday,
                        tm.tm_hour, tm.tm_min, tm.tm_sec);
    }
    if (ret < 0) {
        LOG(LOG_ERROR, "sprintf index time %u error", dev->log_item[region][idx].log_index);
        return -EINVAL;
    }
    ret = sprintf_s(log_str, PER_LOG_MAX_LENGTH, LOG_PREFIX, dev->log_item[region][idx].log_index, time,
                    level_ch[dev->log_item[region][idx].log_level]);
    if (ret < 0) {
        LOG(LOG_ERROR, "sprintf index %u error", dev->log_item[region][idx].log_index);
        return -EINVAL;
    }

    while (log_str[*log_length] != '\0') {
        (*log_length)++;
    }

    return 0;
}

static s32 fill_log_param(u32 param_index, char *log_file, char *log_str, u32 *user_val)
{
    s32 ret;

    switch (param_index) {
        case PARAM_0:
            ret = sprintf_s(log_file, LOG_CONTENT_SIZE, log_str);
            break;
        case PARAM_1:
            ret = sprintf_s(log_file, LOG_CONTENT_SIZE, log_str, user_val[PARAM_0]);
            break;
        case PARAM_2:
            ret = sprintf_s(log_file, LOG_CONTENT_SIZE, log_str, user_val[PARAM_0], user_val[PARAM_1]);
            break;
        case PARAM_3:
            ret = sprintf_s(log_file, LOG_CONTENT_SIZE, log_str, user_val[PARAM_0], user_val[PARAM_1],
                            user_val[PARAM_2]);
            break;
        case PARAM_4:
            ret = sprintf_s(log_file, LOG_CONTENT_SIZE, log_str, user_val[PARAM_0], user_val[PARAM_1],
                            user_val[PARAM_2], user_val[PARAM_3]);
            break;
        default:
            LOG(LOG_ERROR, "[error] parse index, the num(%u) invalid, write ori log", param_index);
            return -EINVAL;
    }

    if (ret <= 0) {
        LOG(LOG_ERROR, "sprintf param %u error", param_index);
    }

    return ret;
}

static s32 symbol_handling(secfwlog_dev_s *dev, u32 *idx, u32 *param_num, char *log_str, u32 *log_len)
{
    s32 ret;

    if (dev->index[*idx] == '%') {
        (*param_num)++;
        if (dev->index[*idx + 1] == 's') {
            ret = strcat_s(log_str, PER_LOG_MAX_LENGTH, UN_USED_STR);
            if (ret) {
                LOG(LOG_ERROR, "strcat string error");
                return STRCAT_ERR;
            }

            while (log_str[*log_len] != '\0') {
                (*log_len)++;
            }

            return STRING_SYMBOL;
        }
    }

    return 0;
}

static s32 keyword_check(secfwlog_dev_s *dev, u32 keyword)
{
    if (keyword >= INDEX_MAX) {
        LOG(LOG_ERROR, "keyword(%u) is over flow.", keyword);
        return -EINVAL;
    }

    if (!dev->index_table[keyword].valid) {
        return -EINVAL;
    }

    return 0;
}

static s32 parse_index(secfwlog_dev_s *dev, u32 region, u32 keyword, u32 idx, u32 *user_val, u32 user_val_len)
{
    u64 time_record = dev->log_item[region][idx].time_record;
    char log_str[PER_LOG_MAX_LENGTH] = { 0 };
    char log_file[LOG_CONTENT_SIZE] = { 0 };
    index_info_s index_val = {0};
    u32 param_index = 0;
    u32 log_length = 0;
    s32 ret = 0;
    u32 j;

    ret = trans_log_time(dev, time_record, region, idx, log_str, &log_length);
    if (ret) {
        LOG(LOG_ERROR, "trans log time fail");
        return -EFAULT;
    }

    ret = keyword_check(dev, keyword);
    if (ret) {
        return ret;
    }

    index_val = dev->index_table[keyword];
    j = index_val.offset;
    while (j < (index_val.offset + index_val.size)) {
        if ((dev->index[j] == '\\') && (dev->index[j + 1] == 'n')) {
            j += 2; /* skip 2 char */
            continue;
        }
        
        ret = symbol_handling(dev, &j, &param_index, log_str, &log_length);
        if (ret == STRCAT_ERR) {
            return -EFAULT;
        } else if (ret == STRING_SYMBOL && param_index <= user_val_len) {
            user_val[param_index - 1] = 0;
        }
        if (log_length >= (PER_LOG_MAX_LENGTH - 1)) {
            LOG(LOG_ERROR, "log length is over flow: %u.", log_length);
            return -EFAULT;
        }
        log_str[log_length++] = dev->index[j];
        j++;
    }
    log_str[log_length] = '\0';

    ret = fill_log_param(param_index, log_file, log_str, user_val);
    if (ret <= 0) {
        return ret;
    }

    ret = write_str_to_log(dev, region, log_file, strlen(log_file));
    if (ret) {
        LOG(LOG_ERROR, "write parsed log to log fail.");
        return ret;
    }

    return 0;
}

static s32 sec_write_to_log(secfwlog_dev_s *dev, u32 region, u32 idx, char *time, u32 time_str_len)
{
    u32 log_index = dev->log_item[region][idx].log_index;
    char level_ch[] = { 'F', 'E', 'W', 'I', 'D' };
    char err_print[PER_LOG_MAX_LENGTH] = {0};
    u16 file_id = dev->log_item[region][idx].file_id;
    u16 code_line_num = dev->log_item[region][idx].code_line_num;
    char level = level_ch[dev->log_item[region][idx].log_level];
    s32 ret;
    
    if (time_str_len > TIME_MAX_LENGTH) {
        LOG(LOG_ERROR, "time str len invalid: %u.", time_str_len);
        return -EINVAL;
    }

    switch (dev->log_item[region][idx].user_val_num) {
        case PARAM_0:
            ret = sprintf_s(err_print, PER_LOG_MAX_LENGTH, "\n [%u] [%s] [%c] [%x][%u]",
                            log_index, time, level, file_id, code_line_num);
            break;
        case PARAM_1:
            ret = sprintf_s(err_print, PER_LOG_MAX_LENGTH, "\n [%u] [%s] [%c] [%x][%u] 0x%08x",
                            log_index, time, level, file_id, code_line_num,
                            dev->log_item[region][idx].user_val[PARAM_0]);
            break;
        case PARAM_2:
            ret = sprintf_s(err_print, PER_LOG_MAX_LENGTH, "\n [%u] [%s] [%c] [%x][%u] 0x%08x 0x%08x",
                            log_index, time, level, file_id, code_line_num,
                            dev->log_item[region][idx].user_val[PARAM_0], dev->log_item[region][idx].user_val[PARAM_1]);
            break;
        case PARAM_3:
            ret = sprintf_s(err_print, PER_LOG_MAX_LENGTH, "\n [%u] [%s] [%c] [%x][%u] 0x%08x 0x%08x 0x%08x",
                            log_index, time, level, file_id, code_line_num,
                            dev->log_item[region][idx].user_val[PARAM_0], dev->log_item[region][idx].user_val[PARAM_1],
                            dev->log_item[region][idx].user_val[PARAM_2]);
            break;
        case PARAM_4:
            ret = sprintf_s(err_print, PER_LOG_MAX_LENGTH, "\n [%u] [%s] [%c] [%x][%u] 0x%08x 0x%08x 0x%08x 0x%08x",
                            log_index, time, level, file_id, code_line_num,
                            dev->log_item[region][idx].user_val[PARAM_0], dev->log_item[region][idx].user_val[PARAM_1],
                            dev->log_item[region][idx].user_val[PARAM_2], dev->log_item[region][idx].user_val[PARAM_3]);
            break;
        default:
            LOG(LOG_ERROR, "[error] write ori log, the num(%u) invalid, omit", dev->log_item[region][idx].user_val_num);
            return -EINVAL;
    }

    if (ret < 0) {
        LOG(LOG_ERROR, "sprintf err_print error");
        return -EINVAL;
    }

    return write_str_to_log(dev, region, err_print, strlen(err_print));
}

static s32 write_origin_msg_to_file(secfwlog_dev_s *dev, u32 region, u32 idx)
{
    u64 time_record = dev->log_item[region][idx].time_record;
    u32 log_index = dev->log_item[region][idx].log_index;
    char time[TIME_MAX_LENGTH] = { 0 };
    struct tm tm;
    s32 ret;

    time_record = dev->log_param[region]->bmc_time + (time_record - dev->log_param[region]->secfw_time);
    time_record /= S_TRANS_TO_TICKS;
    time64_to_tm(time_record, 0, &tm);
    ret = sprintf_s(time, TIME_MAX_LENGTH, "%04d-%02d-%02d %02d:%02d:%02d",
                    tm.tm_year + TIME_YEAR_OFFSET, tm.tm_mon + TIME_MON_OFFSET, tm.tm_mday,
                    tm.tm_hour, tm.tm_min, tm.tm_sec);
    if (ret < 0) {
        LOG(LOG_ERROR, "sprintf index time %u error", log_index);
        return -EINVAL;
    }

    ret = sec_write_to_log(dev, region, idx, time, ARRAY_SIZE(time));
    if (ret) {
        LOG(LOG_ERROR, "sec write to log error");
        return ret;
    }

    return 0;
}

static s32 check_parse_index_flag(secfwlog_dev_s *dev, u32 area, u32 region, u32 idx, u32 keyword)
{
    u32 user_val[PARAM_4] = {0};
    s32 ret;

    if (dev->log_item[region][idx].log_write_flag != SECFW_LOG_WRITE_DONE ||
        dev->log_item[region][idx].file_id >= FILE_ID_MAX || dev->log_item[region][idx].log_level > HISS_LOG_GATE ||
        dev->log_item[region][idx].code_line_num <= 0 || dev->log_item[region][idx].code_line_num > CODE_LINE_MAX) {
        /* log level greater than this will be ignore */
        return MSG_FORMAT_ERR;
    }

    (void)memcpy_s(user_val, sizeof(user_val), dev->log_item[region][idx].user_val, sizeof(user_val));

    ret = parse_index(dev, region, keyword, idx, user_val, ARRAY_SIZE(user_val));
    if (ret) {
        ret = FIND_MSG_ERR;
    }

    if (ret == FIND_MSG_ERR) {
        ret = write_origin_msg_to_file(dev, region, idx);
        if (ret) {
            LOG(LOG_ERROR, "write origin msg to file fail.");
        }

        return FIND_MSG_ERR;
    }

    return FIND_MSG;
}

static s32 log_data_process(secfwlog_dev_s *dev, u32 region, u32 area)
{
    u32 log_item = g_area_size[area] / sizeof(log_item_s);
    char log_str[PER_LOG_MAX_LENGTH] = {0};
    log_status_s log_status = {0};
    u16 file_id, code_line_num;
    u32 fail_sum = 0;
    u32 i, keyword;
    s32 ret;

    dev->log_item[region] = dev->log_item_base[region] + g_sum_base[area] / sizeof(log_item_s);
    ret = write_log_level(dev, region, area, log_str, ARRAY_SIZE(log_str));
    if (ret) {
        LOG(LOG_ERROR, "write log level to file fail.");
        return ret;
    }

    find_min_max_idx(dev, &log_status, region, log_item);
    for (i = log_status.now_min_idx;; i = (i + 1) % log_item) {
        /* keyword不会超过u32上限 */
        file_id = dev->log_item[region][i].file_id;
        code_line_num = dev->log_item[region][i].code_line_num;
        keyword = file_id * HASH_CODE + code_line_num;

        if (i == log_status.now_max_idx % log_item) {
            ret = check_parse_index_flag(dev, area, region, i, keyword);
            if (ret == FIND_MSG_ERR) {
                fail_sum++;
            }
            break;
        }
        ret = check_parse_index_flag(dev, area, region, i, keyword);
        if (ret == FIND_MSG_ERR) {
            fail_sum++;
        }
    }

    if (fail_sum) {
        LOG(LOG_ERROR, "region(%u) area(%u) contain %u fail msg, write ori msg to file.", region, area, fail_sum);
    }
    
    return 0;
}

s32 scan_log_info(void *secfwlog_dev)
{
    secfwlog_dev_s *dev = (secfwlog_dev_s *)secfwlog_dev;
    u32 region, area;
    s32 ret = 0;

    for (region = 0; region < LOG_FILE_NUM; region++) {
        ret = log_version_process(dev, region);
        if (ret) {
            LOG(LOG_ERROR, "log version process fail: %u.", region);
            return ret;
        }

        /* order :FATAL/L0_BOOT/L1_BOOT/L1_SERVICE，0是BSBC，不需要处理 */
        for (area = 1; area < LOG_BLOCK_NUM; area++) {
            ret = log_data_process(dev, region, area);
            if (ret) {
                LOG(LOG_ERROR, "log data process fail: %u.", region);
                return ret;
            }
        }
    }

    return ret;
}
