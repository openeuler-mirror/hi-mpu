/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2023-2023. All rights reserved.
 */

#ifndef __PFP_USER_H__
#define __PFP_USER_H__

#define PFP_NOTIFY_INIT "pfp notify init"
#define PFP_NOTIFY_POWER_FAIL_MSG "pfp notify power fail"
#define PFP_NOTIFY_STORE_COMPLETE_MSG "pfp notify store complete"
#define PFP_NOTIFY_RESTORE_COMPLETE_MSG "pfp notify restore complete"
#define PFP_NOTIFY_PRINT_TIME_MSG "pfp notify print time"
#define RPMSG_RECV_TASK_NAME "rp_recv_task"

#define US_PER_MS 1000

/**
 * @brief Initialize the pfp service.
 *
 * @return 0 on success, -1 on failure.
 */
int pfp_service_init(void);

#ifdef HI3095A
/**
 * @brief 设置 pfp_complete 的值
 * @param complete_size 要设置的值
 * @return int
 *     - 0：成功
 *     - -1：失败（参数无效）
 */
int pfp_set_complete(unsigned int complete_size);
#endif

#endif