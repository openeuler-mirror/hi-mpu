/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2023-2023. All rights reserved.
 */

#ifndef __LOG_LEVEL_H__
#define __LOG_LEVEL_H__

#define COMPONENTS_LOG_DEBUG

#define LOG_LEVEL_NONE 0
#define LOG_LEVEL_ERROR 1
#define LOG_LEVEL_INFO 2
#define LOG_LEVEL_DEBUG 3
#define LOG_LEVEL_VERBOSE 4

#ifdef LOG_DEBUG
#define LOG_DEFAULT_LOG_LEVEL LOG_LEVEL_DEBUG
#else
#define LOG_DEFAULT_LOG_LEVEL LOG_LEVEL_ERROR
#endif

#ifdef COMPONENTS_LOG_DEBUG
#define log_debug(level, fmt, args...)    \
    if (level <= LOG_DEFAULT_LOG_LEVEL) { \
        printf(fmt, ##args);              \
    }
#else
#define log_debug(level, fmt, args...)
#endif

#endif