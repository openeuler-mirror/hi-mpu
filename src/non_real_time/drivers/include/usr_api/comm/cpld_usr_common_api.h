// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * cpld user api - Common definitions
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef _CPLD_USR_COMMON_H_
#define _CPLD_USR_COMMON_H_

/* Device node definition */
#define DEV_CPLD_NAME  "/dev/cpld"
#define CPLD_IOC_MAGIC 'c'

/* CPLD loading commands */
#define CPLD_CMD_LOAD_CPLD           _IOW(CPLD_IOC_MAGIC, 0, int)  /* Start CPLD loading */
#define CPLD_CMD_RESET               _IO(CPLD_IOC_MAGIC, 1)        /* Reset required after loading */
#define CPLD_CMD_UPDATE_GPIO_CFG     _IOW(CPLD_IOC_MAGIC, 2, struct cpld_update_gpio_cfg_t) /* Configure GPIO pins for online upgrade */
#define CPLD_CMD_RESET_GPIO_CFG      _IOW(CPLD_IOC_MAGIC, 3, int)  /* Configure reset GPIO pin */
#define CPLD_CMD_UPDATE_REG_CFG      _IOW(CPLD_IOC_MAGIC, 4, struct cpld_update_reg_cfg_t) /* Configure register for JTAG simulation */
#define JLC_CMD_GET_ID               _IOW(CPLD_IOC_MAGIC, 5, unsigned int) /* Get CPLD ID */
#define JLC_CMD_SET_NUM              _IOW(CPLD_IOC_MAGIC, 6, unsigned int) /* Set CPLD number */
#define JLC_CMD_SPI_UPDATE_CFG       _IOW(CPLD_IOC_MAGIC, 7, unsigned int) /* SPI update configuration */
#define JLC_CMD_SET_BYPASS_REPLACE   _IOW(CPLD_IOC_MAGIC, 8, unsigned char) /* Set bypass replace */
#define JLC_CMD_SET_MODE             _IOW(CPLD_IOC_MAGIC, 9, unsigned int) /* Set mode */
#define JLC_CMD_BYPASS               _IOW(CPLD_IOC_MAGIC, 10, struct bypass_data_info) /* Set JTAG to BYPASS mode for link testing */

/* Maximum CPLD file length */
#define CPLD_FILE_LEN 0x300000

/* CPLD update GPIO configuration structure (common) */
struct cpld_update_gpio_cfg_t {
    unsigned char tck;  /* TCK pin */
    unsigned char tms;  /* TMS pin */
    unsigned char tdo;  /* TDO pin */
    unsigned char tdi;  /* TDI pin */
};

/* CPLD update register configuration structure (common) */
struct cpld_update_reg_cfg_t {
    /* CPLD register offset for upgrade */
    unsigned char reg_offset;
    
    /* Bit positions in the register */
    unsigned char tck_bit : 3;  /* TCK bit position */
    unsigned char tms_bit : 3;  /* TMS bit position */
    unsigned char tdo_bit : 3;  /* TDO bit position */
    unsigned char tdi_bit : 3;  /* TDI bit position */
};

/* CPLD file loading structure (common fields) */
struct load_file_t {
    unsigned int flag;          /* Loading flags: bit0=start, bit1=continue, bit2=end */
    unsigned long file_length;  /* CPLD file length (0 < length <= CPLD_FILE_LEN) */
    unsigned long block_length; /* Block length per transfer (0 < length <= CPLD_FILE_LEN) */
    unsigned long product_id;   /* CPLD product ID */
    unsigned long board_id;     /* Board ID (reserved) */
    unsigned long pcb;          /* PCB version (reserved) */
    unsigned long component_id; /* Component ID: 0=baseboard(gpio), 1=backplane, 2/3=baseboard jtag0/jtag1, 4=backplane(SPI) */
    unsigned char *data;        /* CPLD file data in VME format */
};

/* Bypass data information structure (needed by command 10) */
struct bypass_data_info {
    unsigned char upgrade_mode; /* Upgrade mode */
    unsigned char cpld_id;      /* CPLD ID */
    unsigned char buf_len;      /* Buffer length */
    unsigned char *wr_buf;      /* Write buffer */
    unsigned char *rd_buf;      /* Read buffer */
};

/* CPLD loading flags */
#define CPLD_FILE_START_LOAD_FLAG 0x1 /* Start CPLD loading flag */
#define CPLD_FILE_IN_LOAD_FLAG    0x2 /* Continue loading flag */
#define CPLD_FILE_END_LOAD_FLAG   0x4 /* End loading flag */

/* Product ID definitions */
#define LATTICE_PRODUCT_ID    0x10  /* Lattice CPLD */
#define ALTERA_PRODUCT_ID     0x20  /* Altera CPLD (JTAG) */
#define ALTERA_PRODUCT_ID_SPI 0x21  /* Altera CPLD (SPI) */

#endif /* _CPLD_USR_COMMON_H_ */