/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: Block Transfer pcie Driver.
 * Create: 2024-10-28
 */
#ifndef PCIE_BT_H
#define PCIE_BT_H

#define PCIE_BTC_MAX 2

#define BTC_WRITE 0x0
#define BTC_READ  0x1

#define HISI_BTC_READ_DONE  0xa5  /* 读完状态值 */
#define HISI_BTC_WRITE_DONE 0x5a  /* 写完状态值 */
#define HISI_BTC_SMS_ATN    0x3c  /* sms消息上报 */
#define HISI_BTC_DATA_SIZE  256

/* 硬件要求大于120ns, 拉B2H reset管脚会产生H2B复位中断，GPIO要求电平保持至少6us才不会被滤毛刺 */
#define HISI_BTC_B2H_RESET_KEEP_TIME 6
/* 硬件要求大于120ns, 此处使用1us留点余量 */
#define HISI_BTC_B2H_IRQ_KEEP_TIME   1

#define HISI_BTC_H2B_CTRL_OFFSET 0
#define HISI_BTC_B2H_CTRL_OFFSET 0x4
#define HISI_BTC_H2B_DATA_OFFSET 0x100
#define HISI_BTC_B2H_DATA_OFFSET 0x200

#define HISI_BTC_B2H_INT_PIN_A  109
#define HISI_BTC_B2H_INT_PIN_B  110
#define HISI_BTC_H2B_INT_PIN    107
#define HISI_BTC_B2H_RESET_PIN  111
#define HISI_BTC_H2B_RESET_PIN  108

#define BTC_PULL_UP   1
#define BTC_PULL_DOWN 0

#define BTC_B2H_NEED_RESET    1
#define BTC_B2H_NO_NEED_RESET 0

s32 pcie_bt_init(bt_dev_s *bt_dev);
void pcie_bt_deinit(bt_dev_s *bt_dev);

#endif