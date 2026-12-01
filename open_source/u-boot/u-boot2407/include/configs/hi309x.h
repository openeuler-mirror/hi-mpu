/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2018-2019. All rights reserved.
 * Description: Hi309x uboot header file for platform definations
 * Create: 2018-05-10
 */
#ifndef __HI309x_H
#define __HI309x_H

#if defined(CONFIG_TARGET_HI309x)
#include <linux/sizes.h>
#include <config_distro_bootcmd.h>
#include "hi309x_memmap.h"

#ifdef CONFIG_HI3095

#define USE_SPI1_SFC_PIN 1
#define CONFIG_ENV_OVERWRITE
#define UBOOT_COPY_ADDR (0x0)
//#define UBOOT_COPY_SIZE (0x80000)
#define UBOOT_COPY_SIZE (800*1024)

/* Use simple spin table for multi-core booting */
#define CONFIG_ARMV8_MULTIENTRY 1
#define CONFIG_SYS_INIT_SP_ADDR (CONFIG_SYS_SRAM_BASE + 0x1FF00)
/* Generic Interrupt Controller Definitions */
#define CONFIG_GICV3
#define GICD_BASE 0x1A000000
#define GICR_BASE 0x1A040000

//hi309x_euler.S add
#define RW_EXCLUSIVE_REG 0x1895021c
#define SRAM_WR_BACK_REG 0x188003bc
#define SRAM_INIT_REG 0x18800264
#define INIT_CORE1_SP_ADDR 0x1801c000
#define INIT_CORE2_SP_ADDR 0x18018000
#define INIT_CORE3_SP_ADDR 0x18014000


/* Command line configuration */
#define CONFIG_MTD_PARTITIONS

/* Initial environment variables */
#define BOOT_TARGET_DEVICES(func) func(DHCP, dhcp, na)

#ifdef CONFIG_PLATFORM_MODE_ASIC_NOATF
    #define HIBMC_JUMPMODE "0"
    #define HI1712_DTB_LOAD "ext4load private_device 0:0 ${dtb_load_addr} /boot/hi1712_asic_noatf.dtb"
#else
    #define HIBMC_JUMPMODE "1"
    #ifdef CONFIG_PLATFORM_MODE_ASIC
        #define HI1712_DTB_LOAD "ext4load private_device 0:0 ${dtb_load_addr} /boot/hi1712_asic.dtb"
    #else
        #define HI1712_DTB_LOAD "ext4load private_device 0:0 ${dtb_load_addr} /boot/hi1712_fpga.dtb"
    #endif
#endif

#ifdef CONFIG_HI3095_FASTBOOT
    #define UIMAGE_VERIFY "no"
    #define QUIET_BOOT "y"
#else
    #define UIMAGE_VERIFY "yes"
    #define QUIET_BOOT "n"
#endif

// #define CONFIG_BOOTDELAY BOOTDELAY_TIMES
#define CONFIG_EXTRA_ENV_TEXT                                                                                 \
    "verify=" UIMAGE_VERIFY "\0"                                                                                  \
    "quiet_boot=" QUIET_BOOT "\0"                                                                                  \
    "packet_load_addr=0x87100000\0"                                                                               \
    "packet_size=0x7c00000\0"                                                                                     \
    "uboot_flash_addr=0x0\0"                                                                                      \
    "uboot_size=0x100000\0"                                                                                       \
    "ext4_img_flash_addr=0x400000\0"                                                                              \
    "ext4_img_size=0x1b00000\0"                                                                                   \
    "initrd_size=0x3600000\0"                                                                                     \
    "uboot_load_addr=0x87100000\0"                                                                                \
    "dtb_load_addr=0x98400000\0"                                                                                  \
    "kernel_load_addr=0x98480000\0"                                                                               \
    "ext4_img_load_addr=0x8cb80000\0"                                                                             \
    "initrd_load_addr=0x9d280000\0"                                                                               \
    "fitimage_load_addr=0x8cb80000\0"                                                                             \
    "hibmc_jump_mode=" HIBMC_JUMPMODE "\0"                                                                        \
    "platform_type=1\0"                                                                                           \
    "load_ext4_kernel=ext4load private_device 0:0 ${kernel_load_addr} /boot/uImage\0"                             \
    "load_ext4_dtb=ext4load private_device 0:0 ${dtb_load_addr} /boot/hi1711_asic.dtb\0"                          \
    "load_ext4_dtb2=" HI1712_DTB_LOAD "\0"                                                                        \
    "load_ext4_initrd=ext4load private_device 0:0 ${initrd_load_addr} /boot/initrd_boot.cpio.gz\0"                \
    "run_linux=bootm ${kernel_load_addr} ${initrd_load_addr}:${initrd_size} ${dtb_load_addr}\0"                   \
    "hi309x_linux=run load_ext4_kernel;run load_ext4_dtb2;run load_ext4_initrd;run run_linux\0" \
    "hibmc_sfc_fitimage_boot=bootm ${fitimage_load_addr}\0"                                                       \
    "tftp_packet=tftpboot ${packet_load_addr} hibmc_flash_ext4.bin\0"                                             \
    "tftp_uboot=tftpboot ${uboot_load_addr} u-boot.bin\0"                                                         \
    "tftp_ext4_img=tftpboot ${ext4_img_load_addr} hibmc_ext4fs.img\0"                                             \
    "tftpwrite_packet=if test ${serverip} = \"\";then echo Need to config IP;else run tftp_packet; \
    run write_packet; fi\0" \
    "tftpwrite_ext4_img=if test ${serverip} = \"\";then echo Need to config IP;else run tftp_ext4_img; \
    run write_ext4_img; fi\0" \
    "tftpwrite_uboot=if test ${serverip} = \"\";then echo Need to config IP;else run tftp_uboot; \
    run write_uboot; fi\0" \
    "fdt_high=0xffffffffffffffff\0" \
    "initrd_high=0xffffffffffffffff\0" \
    "tftp_network_boot=tftp ${dtb_load_addr} hibmc.dtb; \
    tftp ${kernel_load_addr} uImage; \
    tftp ${initrd_load_addr} initrd_boot.cpio.gz; \
    bootm ${kernel_load_addr} ${initrd_load_addr} : ${initrd_size} ${dtb_load_addr}\0" \
    BOOTENV

#define EMMC_PART_TABLE_OFFSET 0x2000  // user区分区表大小，0开始偏移
/* No enviroment args saving */
#define CONFIG_ENV_SECT_SIZE 0x200
#define CONFIG_ENV_OFFSET EMMC_PART_TABLE_OFFSET

#define TOTAL_OFFSET_EMMC_USER (CONFIG_ENV_OFFSET + CONFIG_ENV_SIZE)


#define CMD_ENV

#define EMMC_BIN_UPDATE_ADDR (0x200000 / 512)
// 1 Block = 512 Byte
#define USER_BIN_BLOCK_NUM 20480
/* MON Command Prompt */
// #define CONFIG_SYS_CBSIZE 512 /* Console I/O Buffer Size */
// #define CONFIG_SYS_PBSIZE (CONFIG_SYS_CBSIZE + sizeof(CONFIG_SYS_PROMPT) + 16)
#define CONFIG_SYS_BARGSIZE CONFIG_SYS_CBSIZE
#define CONFIG_SYS_MAXARGS 64 /* max command args */


#else
#define USE_SPI1_SFC_PIN 1
#define CONFIG_ENV_OVERWRITE
#define UBOOT_COPY_ADDR (0x0)
#define UBOOT_COPY_SIZE (0x80000)

/* Use simple spin table for multi-core booting */
#define CONFIG_ARMV8_MULTIENTRY 1
#define CONFIG_SYS_INIT_SP_ADDR (CONFIG_SYS_SRAM_BASE + 0x1FF00)
/* Generic Interrupt Controller Definitions */
#define CONFIG_GICV3
#define GICD_BASE 0x24000000
#define GICR_BASE 0x24040000

//hi309x_euler.S add
#define RW_EXCLUSIVE_REG 0x874021c
#define SRAM_WR_BACK_REG 0x0871d3bc
#define SRAM_INIT_REG 0x0871d264
#define INIT_CORE1_SP_ADDR 0x8110000
#define INIT_CORE2_SP_ADDR 0x810f800
#define INIT_CORE3_SP_ADDR 0x810f000

/* Command line configuration */
#define CONFIG_MTD_PARTITIONS

/* Initial environment variables */
#define BOOT_TARGET_DEVICES(func) func(DHCP, dhcp, na)

#define CONFIG_EXTRA_ENV_TEXT                                                                                 \
    "boot_kernel_media=0\0"                                                                                       \
    "part2_user_offset=0\0"                                                                                       \
    "packet_load_addr=0x87200000\0"                                                                               \
    "packet_size=0x7c00000\0"                                                                                     \
    "uboot_flash_addr=0x0\0"                                                                                      \
    "uboot_size=0x100000\0"                                                                                       \
    "ext4_img_flash_addr=0x400000\0"                                                                              \
    "ext4_img_size=0x1b00000\0"                                                                                   \
    "initrd_size=0x2400000\0"                                                                                      \
    "uboot_load_addr=0x87200000\0"                                                                                \
    "dtb_load_addr=0x87400000\0"                                                                                  \
    "kernel_load_addr=0x87480000\0"                                                                               \
    "ext4_img_load_addr=0x88680000\0"                                                                             \
    "initrd_load_addr=0xa1480000\0"                                                                               \
    "fitimage_load_addr=0x88680000\0"                                                                             \
    "load_ext4_kernel=ext4load private_device 0:0 ${kernel_load_addr} /boot/uImage\0"                            \
    "load_ext4_dtb=ext4load private_device 0:0 ${dtb_load_addr} /boot/hi1711_asic.dtb\0"                         \
    "load_ext4_initrd=ext4load private_device 0:0 ${initrd_load_addr} /boot/initrd_boot.cpio.gz\0"               \
    "run_linux=bootm ${kernel_load_addr} ${initrd_load_addr}:${initrd_size} ${dtb_load_addr}\0"                   \
    "hi309x_baremetal=run_all_cores\0"                                                                            \
    "hi309x_linux=run load_ext4_kernel;run load_ext4_dtb;run load_ext4_initrd;run run_linux\0"                    \
    "hi309x_sfc_fitimage_boot=bootm ${fitimage_load_addr}\0"                                                      \
    "tftp_packet=tftpboot ${packet_load_addr} Hi3093_flash_ext4.bin\0"                                            \
    "tftp_uboot=tftpboot ${uboot_load_addr} u-boot.bin\0"                                                         \
    "tftp_ext4_img=tftpboot ${ext4_img_load_addr} Hi3093_ext4fs.img\0"                                            \
    "tftpwrite_packet=if test ${serverip} = \"\";then echo Need to config IP;else run tftp_packet; \
    run write_packet; fi\0" \
    "tftpwrite_ext4_img=if test ${serverip} = \"\";then echo Need to config IP;else run tftp_ext4_img; \
    run write_ext4_img; fi\0" \
    "tftpwrite_uboot=if test ${serverip} = \"\";then echo Need to config IP;else run tftp_uboot; \
    run write_uboot; fi\0" \
    "fdt_high=0xffffffffffffffff\0" \
    "initrd_high=0xffffffffffffffff\0" \
    "tftp_network_boot=tftp ${dtb_load_addr} hi3093.dtb; \
    tftp ${kernel_load_addr} uImage; \
    tftp ${initrd_load_addr} initrd_boot.cpio.gz; \
    bootm ${kernel_load_addr} ${initrd_load_addr} : ${initrd_size} ${dtb_load_addr}\0" \
    BOOTENV

#define EMMC_PART_TABLE_OFFSET 0x2000  // user区分区表大小，0开始偏移
/* No enviroment args saving */
#define CONFIG_ENV_SECT_SIZE 0x200
#define CONFIG_ENV_OFFSET EMMC_PART_TABLE_OFFSET

#define TOTAL_OFFSET_EMMC_USER (CONFIG_ENV_OFFSET + CONFIG_ENV_SIZE)

#define CMD_ENV

#define EMMC_BIN_UPDATE_ADDR (0x200000 / 512)
// 1 Block = 512 Byte
#define USER_BIN_BLOCK_NUM 20480
/* MON Command Prompt */
#define CONFIG_SYS_CBSIZE 512 /* Console I/O Buffer Size */
#define CONFIG_SYS_PBSIZE (CONFIG_SYS_CBSIZE + sizeof(CONFIG_SYS_PROMPT) + 16)
#define CONFIG_SYS_BARGSIZE CONFIG_SYS_CBSIZE
#define CONFIG_SYS_MAXARGS 64 /* max command args */

#endif //#ifndef CONFIG_HI3095
#endif // #if defined(CONFIG_TARGET_HI309x)

#endif /* __HI309x_H */
