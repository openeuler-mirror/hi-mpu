// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: sgpio module sdk interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef __SGPIO_USR_API_H__
#define __SGPIO_USR_API_H__

#define SGPIO_DEV_NAME "/dev/sgpio"

#define SGPIO_CMD_MAGIC 's'

#define SGPIO_CMD_INIT_CFG                        _IOW(SGPIO_CMD_MAGIC, 0, sgpio_init_cfg_s) /* 初始化SGPIO配置 */
#define SGPIO_CMD_ENABLE                          _IOW(SGPIO_CMD_MAGIC, 1, sgpio_enable_s) /* 激活或去激活SGPIO */
#define SGPIO_CMD_GET_INDATA_GP                   _IOWR(SGPIO_CMD_MAGIC, 2, sgpio_data_s) /* 获取SPGIO pin数据 */
/* 根据用户传的port，设置SPGIO pin数据并获取SPGIO pin数据 */
#define SGPIO_CMD_GET_INDATA_GP_BY_PORT           _IOWR(SGPIO_CMD_MAGIC, 3, sgpio_data_by_port_s)
#define SGPIO_CMD_SET_INTERRUPT_DETECT            _IOW(SGPIO_CMD_MAGIC, 4, sgpio_interrupt_dect_s) /* SPGIO中断使能配置 */
/* 根据用户传的port配置SPGIO中断使能 */
#define SGPIO_CMD_SET_INTERRUPT_DETECT_BY_PORT    _IOW(SGPIO_CMD_MAGIC, 5, sgpio_interrupt_dect_by_port_s)
#define SGPIO_CMD_GET_INT_EVENT                   _IOWR(SGPIO_CMD_MAGIC, 6, sgpio_int_s)  /* 获取中断状态 */
#define SGPIO_CMD_RESET                           _IOW(SGPIO_CMD_MAGIC, 7, u32)   /* 复位SGPIO */
/* 根据用户传的port，设置SPGIO pin数据 */
#define SGPIO_CMD_SET_DATA_BY_PORT                _IOWR(SGPIO_CMD_MAGIC, 8, sgpio_data_by_port_s)
#define SGPIO_CMD_SET_DATA_GP                     _IOWR(SGPIO_CMD_MAGIC, 9, sgpio_data_s) /* 设置SPGIO pin数据 */
#define SGPIO_CMD_MAXNR 9

#define SGPIO_MAX_DEV_NUM 2 /* 最大支持两个SGPIO */
#define SGPIO_PORT_NUM_MIN 1
/* SGPIO频率freq范围1k~1M，分频参数计算公式：(100M/freq) * 1/2 - 1 */
#define SGPIO_CLK_DIV_MAX  0xc34f
#define SGPIO_CLK_DIV_MIN  0x31
#define SGPIO_MAX_PORT_NUM 32
#define SGPIO_NO_INVERSE 0
#define SGPIO_INVERSE 1

typedef struct {
    u32 id; /* SGPIO id */
    u32 timeout;       /* 超时时间，值范围:[0,0xffffffff];0xffffffff表示不超时，永远等待,直到中断产生 */
    u32 value;         /* 获取到的事件值，0:没有中断产生，1:产生中断 */
    u8 data_out[SGPIO_MAX_PORT_NUM]; /* 获取详细的每个port是否有中断发生，0:没有中断产生，1:产生中断 */
    u8 rsv0;           /* 保留 */
    u8 rsv1;           /* 保留 */
} sgpio_int_s;

typedef struct {
    u32 id; /* SGPIO id */
    u32 sgpio_clk_div; /* SGPMCK分频参数 */
    u32 sgpio_pin_num; /* 配置SGPIO pin个数, 支持配置为1到10, 分别对应1到10bytes */
    u32 sgpio_load_inverse; /* 配置SGPMLD是否取反，0不取反，1取反 */
    u32 sgpio_clk_inverse; /* 配置SGPMCK是否取反，0不取反，1取反 */
} sgpio_init_cfg_s;

typedef struct {
    u32 id; /* SGPIO id */
    u32 enable; /* 0:disable gpio; 1:enable gpio */
} sgpio_enable_s;

typedef struct {
    u32 id; /* SGPIO id */
    u8 data_in[SGPIO_MAX_PORT_NUM];
    u8 data_out[SGPIO_MAX_PORT_NUM];
} sgpio_data_s;

typedef struct {
    u32 id; /* SGPIO id */
    u32 port; /* SGPIO port number */
    u8 data_out;
    u8 data_in;
    u8 rsv0;           /* 保留 */
    u8 rsv1;           /* 保留 */
} sgpio_data_by_port_s;

typedef struct {
    u32 id; /* SGPIO id */
    u8 int_enable[SGPIO_MAX_PORT_NUM]; /* 0：关闭中断 1：使能中断 */
    u8 int_sens_type1[SGPIO_MAX_PORT_NUM]; /* sgpio port中断检测类型配置类型1: 0，边沿触发 1，电平触发 */
    u8 int_sens_type2[SGPIO_MAX_PORT_NUM]; /* sgpio port中断检测类型配置类型2: 0，下降沿触发或者低电平触发 1，上升沿触发或者高电平触发 */
} sgpio_interrupt_dect_s;

typedef struct {
    u32 id; /* SGPIO id */
    u32 port; /* SGPIO port number:0~9  */
    u8 int_enable; /* 0：关闭中断 1：使能中断 */
    u8 int_sens_type1; /* sgpio port中断检测类型配置类型1: 0，边沿触发 1，电平触发 */
    u8 int_sens_type2; /* sgpio port中断检测类型配置类型2: 0，下降沿触发或者低电平触发 1，上升沿触发或者高电平触发 */
    u8 rsv0;           /* 保留 */
} sgpio_interrupt_dect_by_port_s;

#endif // __SGPIO_USR_API_H__