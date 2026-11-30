// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: usb dfx driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/jiffies.h>
#include <linux/of_address.h>
#include <linux/bitops.h>
#include <linux/io.h>
#include <linux/slab.h>
#include "usb_common.h"
#include "log_api.h"
#include "usb_dfx.h"

#define MPI_APP_HOST_RAS_MODE                   0x7004 /* host侧ras模式 */
#define MPI_APP_HOST_HCE2INT_EN                 BIT(2)
#define MPI_APP_HOST_HSE2INT_EN                 BIT(1)
#define MPI_APP_HOST_RAS_MODE_SEL               BIT(0)

#define MPI_APP_HOST_INT_INJ_IND                0x7008 /* 中断插入指示 */
#define MPI_APP_HOST_HCE_INJ_EN                 BIT(1)
#define MPI_APP_HOST_HSE_INJ_EN                 BIT(0)

#define USB_CSR28                                0x0070
/* GEN1场景下，当TX接收到的数据异常时，编码会发生错误，但不会打断编码进程,
 * 后续数据恢复正常时，编码也会恢复正常
 */
#define GEN1_ENCODE_ERR_INT                      BIT(11)

/* GEN2场景下，当TX接收到错误同步头时，上报此中断，错误同步头仍会被发送 */
#define GEN2_SYNCHEADER_2BIT_ERR_INT             BIT(10)

/* GEN2场景下，当TX接收到错误同步头时，上报此中断，错误同步头仍会被发送 */
#define GEN2_SYNCHEADER_1BIT_ERR_INT             BIT(9)

/* GEN 1场景下，当发生解码错误时，上报此中断，此时解码不会被打断，解码错误
 * 的数据仍然会发送至MAC，同时当拍rxstatus会上报解码错误
 */
#define GEN1_DEC_ERR_INT                         BIT(8)

/* GEN 1场景下，当发生解码极性错误时，上报此中断，此时解码不会被打断，解码极
 * 性错误的数据仍然会发送至MAC，同时当拍rxstatus会上报极性错误
 */
#define GEN1_DIS_ERR_INT                         BIT(7)

/* GEN1场景下，发生Symbol lock至Symbol unlock切换时，上报此中断，此中断发生后，
 * Ebuff写侧停止写入数据，Empty模式下，PCS在Symbol重新锁定之前不会输出数据。
 * Half模式下可能会导致ebuff发生underflow从而同步复位RX
 */
#define GEN1_SYAL_ERR_INT                        BIT(6)

/* GEN2场景下，解码过程中检测到SKP有续集但是未检测到skpend即上报此中断。此中断
 * 不会打断GEN2解码，但是有可能造成后续解码错误，造成block失锁
 */
#define GEN2_NO_SKPEND_INT                       BIT(5)

/* GEN2场景下，Block失锁中断，此中断发生后，Ebuff写侧停止写入数据，Empty模式下，
 * PCS在Block重新锁定之前不会输出数据。Half模式下可能会导致ebuff发生underflow从
 * 而同步复位RX
 */
#define GEN2_BLKAL_ERR_INT                       BIT(4)

/* Ebuff overflow中断，此中断发生后，会同步复位RX */
#define EBUFF_OVERFLOW_INT                       BIT(3)

/* Ebuff underflow中断，此中断发生后，会同步复位RX */
#define EBUFF_UNDERFLOW_INT                      BIT(2)

/* PIPE RESET、速率切换，功耗切换或者对端检测时，等PMA返回时间超过TIMEOUT配置时间
 * 会上报此中断，此中断上报后，phystatus会正常返回
 */
#define PHYSTATUS_TIMEOUT_INT                    BIT(1)

/* 寄存器控制软中断 */
#define USB_PCS_SOFT_INT                         BIT(0)

#define USB_CSR29                                0x0074
#define GEN1_ENCODE_ERR_INT_SOURCE               BIT(11)
#define GEN2_SYNCHEADER_2BIT_ERR_INT_SOURCE      BIT(10)
#define GEN2_SYNCHEADER_1BIT_ERR_INT_SOURCE      BIT(9)
#define GEN1_DEC_ERR_INT_SOURCE                  BIT(8)
#define GEN1_DIS_ERR_INT_SOURCE                  BIT(7)
#define GEN1_SYAL_ERR_INT_SOURCE                 BIT(6)
#define GEN2_NO_SKPEND_INT_SOURCE                BIT(5)
#define GEN2_BLKAL_ERR_INT_SOURCE                BIT(4)
#define EBUFF_OVERFLOW_INT_SOURCE                BIT(3)
#define EBUFF_UNDERFLOW_INT_SOURCE               BIT(2)
#define PHYSTATUS_TIMEOUT_INT_SOURCE             BIT(1)
#define USB_PCS_SOFT_INT_SOURCE                  BIT(0)

#define USB_CSR30                                0x0078
#define GEN1_ENCODE_ERR_INT_MASK                 BIT(11)
#define GEN2_SYNCHEADER_2BIT_ERR_INT_MASK        BIT(10)
#define GEN2_SYNCHEADER_1BIT_ERR_INT_MASK        BIT(9)
#define GEN1_DEC_ERR_INT_MASK                    BIT(8)
#define GEN1_DIS_ERR_INT_MASK                    BIT(7)
#define GEN1_SYAL_ERR_INT_MASK                   BIT(6)
#define GEN2_NO_SKPEND_INT_MASK                  BIT(5)
#define GEN2_BLKAL_ERR_INT_MASK                  BIT(4)
#define EBUFF_OVERFLOW_INT_MASK                  BIT(3)
#define EBUFF_UNDERFLOW_INT_MASK                 BIT(2)
#define PHYSTATUS_TIMEOUT_INT_MASK               BIT(1)
#define USB_PCS_SOFT_INT_MASK                    BIT(0)

#define INT_MAP_EN                         (0x10000 + 0x0728) /* 中断映射使能配置寄存器 */
#define INR2INR_ERR_EN                     BIT(5) /* 将内部错误中断映射到usbc_inr_error使能 */
#define INR2SYS_ERR_EN                     BIT(4) /* 将内部错误中断映射到usbc_sys_error使能 */
#define SYS2SYS_ERR_EN                     BIT(3) /* 将系统错误中断映射到usbc_sys_error使能 */
#define SYS2INR_ERR_EN                     BIT(2) /* 将系统错误中断映射到usbc_inr_error使能 */
#define INR_ERR_HALT_EN                    BIT(1) /* 内部错误中断自动halt使能 */
#define SYS_ERR_HALT_EN                    BIT(0) /* 系统错误中断自动halt使能 */

/* app int */
#define INT_NUM 0
#define ERPU_DFX_ERR_1                      (0x10000 + 0x124 + INT_NUM * 0x40) /* ERPU Ring相关错误中断上报 */
#define ERPU_DFX_ERR_INT_EN                 (0x10000 + 0x128 + INT_NUM * 0x40) /* ERPU Ring错误上报中断使能 */
#define ERPU_DFX_ERR_INT_SET                (0x10000 + 0x12C + INT_NUM * 0x40) /* ERPU Ring错误上报中断SET使能 */
#define ERPU_ETRB_FIFO_FULL                 BIT(4) /* ETRB模块管理的FIFO出现full的情况 */
#define ERPU_TRBNUM_SZERR                   BIT(3) /* ER管理异常上报,分配的TRB槽位个数(host模式下segment.SIZE小于16
                                                      或者device模式下Evnetring.SIZE大于0且小于16),上报中断 */
#define DEV_ERPU_EBSZ_ZERO_ERR              BIT(2) /* ER管理异常上报,对于事件环EBSZ为0(Device模式只对主Ring),上报中断 */
#define HOST_ERPU_ERSTSZ_ZERO_ERR           BIT(1) /* ERST管理异常上报,对于事件环ERSTSZ为0(Host模式只对主Ring),上报中断 */
#define ERPU_TOPCSR_TARGET_INVALID          BIT(0) /* 请求插入Event TRB对应的Event Ring无效(存在这个ring,但是没有开启) */

#define DMA_WR_FIFO_INT                     (0x10000 + 0x43c) /* DMA写相关所有FIFO的上下溢中断寄存器 */
#define DMA_WR_FIFO_INT_EN                  (0x10000 + 0x440) /* DMA写操作所有FIFO的中断使能寄存器 */
#define DMA_WR_FIFO_INT_SET                 (0x10000 + 0x444) /* DMA写操作所有FIFO的中断置位寄存器 */
#define DMA_WCH4_RSP_FIFO_UNDERFLOW         BIT(13) /* DMA写通道4RSP同步FIFO下溢中断使能 */
#define DMA_WCH4_RSP_FIFO_OVERFLOW          BIT(12) /* DMA写通道4RSP同步FIFO上溢中断使能 */
#define DMA_WCMD_SLOT_OVERFLOW              BIT(11) /* DMA写WCMD SLOT上溢中断 */
#define DMA_WCH3_RSP_FIFO_UNDERFLOW         BIT(10) /* DMA写通道3RSP同步FIFO下溢中断 */
#define DMA_WCH3_RSP_FIFO_OVERFLOW          BIT(9)  /* DMA写通道3RSP同步FIFO上溢中断 */
#define DMA_WCH2_RSP_FIFO_UNDERFLOW         BIT(8)  /* DMA写通道2RSP同步FIFO下溢中断 */
#define DMA_WCH2_RSP_FIFO_OVERFLOW          BIT(7)  /* DMA写通道2RSP同步FIFO上溢中断 */
#define DMA_WCH1_RSP_FIFO_UNDERFLOW         BIT(6)  /* DMA写通道1RSP同步FIFO下溢中断 */
#define DMA_WCH1_RSP_FIFO_OVERFLOW          BIT(5)  /* DMA写通道1RSP同步FIFO上溢中断 */
#define DMA_WCH0_RSP_FIFO_UNDERFLOW         BIT(4)  /* DMA写通道0RSP同步FIFO下溢中断 */
#define DMA_WCH0_RSP_FIFO_OVERFLOW          BIT(3)  /* DMA写通道0RSP同步FIFO上溢中断 */
#define DMA_WRSP_ASYN_OVERFLOW              BIT(2)  /* DMA写WRSP异步FIFO上溢中断 */
#define DMA_WDATA_ASYN_OVERFLOW             BIT(1)  /* DMA写DATA异步FIFO上溢中断 */
#define DMA_WCMD_ASYN_FIFO_OVERFLOW         BIT(0)  /* DMA写CMD异步FIFO上溢中断 */

#define DMA_RD_FIFO_INT                     (0x10000 + 0x478) /* DMA读操作所有FIFO的原始中断寄存器 */
#define DMA_RD_FIFO_INT_EN                  (0x10000 + 0x47c) /* DMA读操作所有FIFO的中断使能寄存器 */
#define DMA_RD_FIFO_INT_SET                 (0x10000 + 0x480) /* DMA读操作所有FIFO的中断置位寄存器 */
#define DMA_RCH4_SYNC_DATA_FIFO_UNDERFLOW   BIT(10) /* DMA读，通道4同步数据FIFO下溢中断 */
#define DMA_RCH4_SYNC_DATA_FIFO_OVERFLOW    BIT(9)  /* DMA读，通道4同步数据FIFO上溢中断 */
#define DMA_RCH4_RCMD_SLOT_OVERFLOW         BIT(8)  /* DMA读，通道4 RCMD SLOT槽上溢中断 */
#define DMA_RCH1_RCMD_SLOT_OVERFLOW         BIT(7)  /* DMA读，通道1 RCMD SLOT槽上溢中断 */
#define DMA_RCH0_RCMD_SLOT_OVERFLOW         BIT(6)  /* DMA读，通道0 RCMD SLOT槽上溢中断 */
#define DMA_RCH0_SYNC_DATA_FIFO_UNDERFLOW   BIT(5)  /* DMA读，通道0同步数据FIFO下溢中断 */
#define DMA_RCH0_SYNC_DATA_FIFO_OVERFLOW    BIT(4)  /* DMA读，通道0同步数据FIFO上溢中断 */
#define DMA_RCH123_DATA_FIFO_UNDERFLOW      BIT(3)  /* DMA读，通道123同步数据FIFO下溢中断 */
#define DMA_RCH123_DATA_FIFO_OVERFLOW       BIT(2)  /* DMA读，通道123同步数据FIFO上溢中断 */
#define DMA_RDATA_ASYN_OVERFLOW             BIT(1)  /* DMA读，DATA异步数据FIFO上溢中断 */
#define DMA_RCMD_ASYN_OVERFLOW              BIT(0)  /* DMA读，CMD异步FIFO上溢中断 */

#define MPI_BMU_INT                         (0x10000 + 0x508) /*  MPI传输BMU原始中断寄存器 */
#define MPI_BMU_INT_EN                      (0x10000 + 0x50c) /*  MPI传输BMU中断使能寄存器 */
#define MPI_BMU_INT_SET                     (0x10000 + 0x510) /*  MPI传输BMU中断置位寄存器 */
#define MPI_BMU_ADDR_ERR                    BIT(1) /* MPI访问BMU MEM的地址超过所有MEM地址范围时，原始中断 */
#define MPI_BMU_TIMEOUT_ALERT               BIT(0) /* MPI访问BMU超时中断寄存器 */

#define XRPU_BMU_MEM_ERR_INT                (0x10000 + 0x514) /* XRPU传输BMU MEM地址错误原始中断 */
#define XRPU_BMU_MEM_ERR_INT_EN             (0x10000 + 0x518) /* XRPU传输BMU MEM地址错误中断使能寄存器 */
#define XRPU_BMU_MEM_ERR_INT_SET            (0x10000 + 0x51c) /* XRPU传输BMU MEM地址错误中断置位寄存器 */
#define EPQ_RADDR_ERR                       BIT(9) /* MASTER读EPQ MEM出现总地址错误原始中断 */
#define EPQ_WADDR_ERR                       BIT(8) /* MASTER写EPQ MEM出现总地址错误原始中断 */
#define RBUF_RADDR_ERR                      BIT(7) /* MASTER读RBUF MEM出现总地址错误原始中断 */
#define RBUF_WADDR_ERR                      BIT(6) /* MASTER写RBUF MEM出现总地址错误原始中断 */
#define WBUF_RADDR_ERR                      BIT(5) /* MASTER读WBUF MEM出现总地址错误原始中断 */
#define WBUF_WADDR_ERR                      BIT(4) /* MASTER写WBUF MEM出现总地址错误原始中断 */
#define RXFIFO_RADDR_ERR                    BIT(3) /* MASTER读RXFIFO MEM出现总地址错误原始中断 */
#define RXFIFO_WADDR_ERR                    BIT(2) /* MASTER写RXFIFO MEM出现总地址错误原始中断 */
#define TXFIFO_RADDR_ERR                    BIT(1) /* MASTER读TXFIFO MEM出现总地址错误原始中断 */
#define TXFIFO_WADDR_ERR                    BIT(0) /* MASTER写TXFIFO MEM出现总地址错误原始中断 */

#define MST_BMU_MEM_BMUID_ADDR_ERR_INT      (0x10000 + 0x524) /* MASTER传输BMU MEM时基于bmuid地址错误中断寄存器 */
#define MST_BMU_MEM_BMUID_ADDR_ERR_INT_EN   (0x10000 + 0x528) /* MASTER传输BMU MEM时基于bmuid地址错误中断使能寄存器 */
#define MST_BMU_MEM_BMUID_ADDR_ERR_INT_SET  (0x10000 + 0x52c) /* MASTER传输BMU MEM时基于bmuid地址错误中断置位寄存器 */
#define BMU_RBUF_WADDR_ERR                  BIT(3) /* MASTER写RBUF时，访问地址超处该BMUID本身大小时原始中断 */
#define BMU_RBUF_RADDR_ERR                  BIT(2) /* MASTER读RBUF时，访问地址超处该BMUID本身大小时原始中断 */
#define BMU_WBUF_WADDR_ERR                  BIT(1) /* MASTER写WBUF时，访问地址超处该BMUID本身大小时原始中断 */
#define BMU_WBUF_RADDR_ERR                  BIT(0) /* MASTER读WBUF时，访问地址超处该BMUID本身大小时原始中断 */

#define SUSPEND_MODE_EVENT_INT              (0x10000 + 0x63C) /* suspend模式hold中断事件上报 */
#define SUSPEND_MODE_EVENT_INT_EN           (0x10000 + 0x640) /* suspend模式hold中断事件上报使能 */
#define SUSPEND_MODE_EVENT_INT_SET          (0x10000 + 0x644) /* suspend模式hold中断事件置位 */
#define BME_ERR                             BIT(1) /* bme错误中断 */
#define SUSPEND_EVENT_HOLD_PULSE            BIT(0) /* host模式进入suspend模式后，端口事件上报需要在top_ctrl hold住，
                                                      同时上报中断到usbc_sys_err */

#define MPI_H_D_INT                         (0x10000 + 0x3FF4) /* HOST和Device中断 */

#define SRAM_ECC_MBIT_INT                   (0x10000 + 0x0550) /* SRAM ECC多bit错误中断寄存器 */
#define SRAM_ECC_MBIT_INT_EN                (0x10000 + 0x0554) /* SRAM ECC多bit错误中断使能寄存器 */
#define SRAM_ECC_MBIT_INT_SET               (0x10000 + 0x0558) /* SRAM ECC多bit错误中断置位寄存器 */
#define ECC_MBIT_ERR_RAM4                   BIT(4) /* ram0 ECC多bit错误 */
#define ECC_MBIT_ERR_RAM3                   BIT(3) /* ram1 ECC多bit错误 */
#define ECC_MBIT_ERR_RAM2                   BIT(2) /* ram2 ECC多bit错误 */
#define ECC_MBIT_ERR_RAM1                   BIT(1) /* ram3 ECC多bit错误 */
#define ECC_MBIT_ERR_RAM0                   BIT(0) /* ram4 ECC多bit错误 */

/* lmi_int */
#define LMI_AXI_SLVERR_INT                  (0x17000 + 0x03C) /* AXI总线SLVERR中断寄存器 */
#define LMI_AXI_SLVERR_INT_EN               (0x17000 + 0x04C) /* AXI总线SLVERR中断使能寄存器 */
#define LMI_AXI_SLVERR_INT_SET              (0x17000 + 0x05C) /* AXI总线SLVERR中断置位寄存器 */
#define CSR_LMI_RCH_SLVERR                  (0x1F << 5) /* AXI读操作，AXI总线TIMEOUT原始中断寄存器 */
#define CSR_LMI_WCH_SLVERR                  (0x1F)      /* AXI读操作，AXI总线TIMEOUT原始中断寄存器 */

#define LMI_AXI_NULL_CMD_INT                (0x17000 + 0x044) /* AXI总线NULL_CMD中断寄存器 */
#define LMI_AXI_NULL_CMD_INT_EN             (0x17000 + 0x054) /* AXI总线NULL CMD中断使能寄存器 */
#define LMI_AXI_NULL_CMD_INT_SET            (0x17000 + 0x064) /* AXI总线NULL CMD中断置位寄存器 */
#define CSR_LMI_RCH_NULL_CMD                (0x1F << 5) /* AXI读操作，AXI总线NULL_CMD原始中断寄存器 */
#define CSR_LMI_WCH_NULL_CMD                (0x1F)      /* AXI读操作，AXI总线NULL_CMD原始中断寄存器 */

#define LMI_AXI_DECERR_INT                  (0x17000 + 0x040) /* AXI总线DECERR中断寄存器 */
#define LMI_AXI_DECERR_INT_EN               (0x17000 + 0x050) /* AXI总线DECERR中断使能寄存器 */
#define LMI_AXI_DECERR_INT_SET              (0x17000 + 0x060) /* AXI总线DECERR中断置位寄存器 */
#define CSR_LMI_RCH_DECERR                  (0x1F << 5) /* AXI读操作，AXI总线DECERR原始中断寄存器 */
#define CSR_LMI_WCH_DECERR                  (0x1F)      /* AXI读操作，AXI总线DECERR原始中断寄存器 */

#define LMI_AXI_TO_INT                      (0x17000 + 0x048) /* AXI总线TO中断寄存器 */
#define LMI_AXI_TO_INT_EN                   (0x17000 + 0x058) /* AXI总线TO中断使能寄存器 */
#define LMI_AXI_TO_INT_SET                  (0x17000 + 0x068) /* AXI总线TO中断置位寄存器 */
#define CSR_LMI_RCH_TIMEOUT                 (0x1F << 5) /* AXI读操作，AXI总线SLVERR原始中断寄存器 */
#define CSR_LMI_WCH_TIMEOUT                 (0x1F)      /* AXI读操作，AXI总线SLVERR原始中断寄存器 */

#define USBC_AXI_RUSER_POISON_INT           (0x17000 + 0x090) /* AXI读表示当前的AXI读数据出现了ECC多bit错误 */
#define USBC_AXI_RUSER_POISON_INT_EN        (0x17000 + 0x094) /* 表示当前的AXI读数据出现了ECC多bit错误中断使能 */
#define USBC_AXI_RUSER_POISON_INT_SET       (0x17000 + 0x098) /* 表示当前的AXI读数据出现了ECC多bit错误中断置位 */
#define USBC_AXI_RUSER_POISON_ERR           BIT(0) /* AXI读数据错误 */

#define AMD_ERR_INT                         (0x17200 + 0x0C0) /* AMD中断寄存器 */
#define AMD_ERR_INT_EN                      (0x17200 + 0x0C4) /* AMD中断使能寄存器 */
#define AMD_ERR_INT_SET                     (0x17200 + 0x0C8) /* AMD中断置位寄存器 */
#define BID_MM                              BIT(1) /* bid不匹配错误中断使能寄存器 */
#define RID_MM                              BIT(0) /* rid不匹配错误中断使能寄存器 */

/* u3pl_int  */
#define PL_INT_SET                          (0x30000 + 0x0C30) /* PL中断置位使能寄存器 */
#define PL_INT_EN                           (0x30000 + 0x0C70) /* PL中断使能寄存器 */
#define PL_INT                              (0x30000 + 0x0CB0) /* PL中断寄存器 */
#define LOOPBACK_EXIT_ERR                   BIT(1) /* 本端为slave模式下，配置了退出loopback错误告警 */
#define PR_WPR_ABORT                        BIT(0) /* 端口状态机的Disabled/Powered-off状态下接收到PR/WPR由0跳变到1的中断告警 */

/* link_int */
#define LTSSM_INT_SET                       (0x38000 + 0x0350)
#define LTSSM_INT_EN                        (0x38000 + 0x0354)
#define LTSSM_INT                           (0x38000 + 0x0358)
/*
 * phy在一段时间内没有返回phy_status，控制器上报csr_u3_phy_status_timeout。
 * 使能该中断有助于phy相关问题定位。
 * U3 Link Sync With PHY -- phy status timeout中断告警寄存器
 */
#define CSR_U3_PHY_STATUS_TIMEOUT           BIT(0)

/* u2pl_int */
#define CSR_ULPI_INT_SET                    (0x28000 + 0x800 + 0x6D0)
#define CSR_ULPI_INT_EN                     (0x28000 + 0x800 + 0x6D4)
#define CSR_ULPI_INT                        (0x28000 + 0x800 + 0x6D8)
#define CSR_ULPI_TX_PKT_TOUT                BIT(0) /* 发包的TXCMD阶段得不到phy的响应超时告警 */

/* hub int */
#define ERR_INT_SET                         (0x14000 + 0x0008) /* 错误中断告警置位 */
#define ERR_INT_EN                          (0x14000 + 0x000C) /* 错误中断告警使能 */
#define ERR_INT                             (0x14000 + 0x0010) /* 错误中断告警指示 */
#define SEC_ERR                             BIT(4) /* 安全访问错误中断告警 */
#define ADDR_ALIGN_ERR                      BIT(3) /* 地址非4的倍数（addr[1:0] != 2'b0）中断告警 */
#define ADDR_RSVD_ERR                       BIT(2) /* 访问保留地址（addr[18] == 1）中断告警 */
#define SIZE_ERR                            BIT(1) /* size非32bit（size != 2'b10）中断告警 */
#define TIME_OUT                            BIT(0) /* timeout中断告警 */

#define LOC_INT_SET                         (0x14000 + 0x0118) /* 时钟丢失中断置位 */
#define LOC_INT_EN                          (0x14000 + 0x011C) /* 时钟丢失中断使能 */
#define LOC_INT_STATUS                      (0x14000 + 0x0120) /* 时钟丢失中断状态 */
#define CLK_PIPE_LOC                        BIT(1) /* clk_pipe时钟丢失中断告警状态 */
#define CLK_U2PHY_LOC                       BIT(0) /* clk_u2phy时钟丢失中断告警状态 */

/* 各层中断使能配置 */
#define INT_EN_CFG                          (0x10000 + 0x0720)
#define HUB_SYS_INT1_EN                     BIT(7)
#define HUB_INR_INT0_EN                     BIT(6)
#define LMI_SYS_INT1_EN                     BIT(5)
#define LMI_INR_INT0_EN                     BIT(4)
#define APP_INR_INT0_EN                     BIT(3)
#define U3PL_INR_INT0_EN                    BIT(2)
#define LINK_SYS_INT1_EN                    BIT(1)
#define U2PL_SYS_INT1_EN                    BIT(0)

/* 各层中断状态 */
#define INT_STATUS                          (0x10000 + 0x0724)
#define HUB_SYS_INT                         BIT(7)
#define HUB_INR_INT                         BIT(6)
#define LMI_SYS_INT                         BIT(5)
#define LMI_INR_INT                         BIT(4)
#define APP_INR_INT                         BIT(3)
#define U3PL_INR_INT                        BIT(2)
#define LINK_SYS_INT                        BIT(1)
#define U2PL_SYS_INT                        BIT(0)
#define MPI_APP_COM_SYS_INT_MASK    (HUB_SYS_INT | LMI_SYS_INT | LINK_SYS_INT | U2PL_SYS_INT)
#define MPI_APP_COM_INR_INT_MASK    (HUB_INR_INT | LMI_INR_INT | APP_INR_INT | U3PL_INR_INT)

#define dfx_int_group_register(a, b, c)   \
{                                         \
    .name   = #a,                         \
    .st_mask = (a),                         \
    .en_mask = (b),                         \
    .item = (c),                            \
    .item_size = ARRAY_SIZE(c),           \
}

#define dfx_int_item_register(a, b, c, d) \
{                                         \
    .name   = #a,                         \
    .err_int = (a),                         \
    .err_int_en = (b),                      \
    .err_int_set = (c),                     \
    .mask = (d),                            \
    .mask_size = ARRAY_SIZE(d),           \
}

#define dfx_int_mask_register(a)          \
{                                         \
    .name = #a,                           \
    .val  = (a),                            \
}

struct dfx_int_mask {
    const char *name;
    unsigned long val;
};

struct dfx_int_item {
    const char *name;
    unsigned long err_int;
    unsigned long err_int_en;
    unsigned long err_int_set;
    struct dfx_int_mask *mask;
    unsigned long mask_size;
};

struct dfx_int_group {
    const char *name;
    unsigned long st_mask;
    unsigned long en_mask;
    struct dfx_int_item *item;
    unsigned long item_size;
};

struct dfx_irq_desc {
    unsigned long irq_count;
    unsigned long irq_target_jiffies;
    unsigned long irq_target_count;
    struct dfx_int_group *group;
    struct dfx_int_item *item;
    struct dfx_int_mask *mask;
    struct list_head list;
};

/* usb3 pcs err int */
static struct dfx_int_mask pcs_err_int_mask[] = {
    dfx_int_mask_register(GEN1_ENCODE_ERR_INT_SOURCE),
    dfx_int_mask_register(GEN2_SYNCHEADER_2BIT_ERR_INT_SOURCE),
    dfx_int_mask_register(GEN2_SYNCHEADER_1BIT_ERR_INT_SOURCE),
    dfx_int_mask_register(GEN1_DEC_ERR_INT_SOURCE),
    dfx_int_mask_register(GEN1_DIS_ERR_INT_SOURCE),
    dfx_int_mask_register(GEN1_SYAL_ERR_INT_SOURCE),
    dfx_int_mask_register(GEN2_NO_SKPEND_INT_SOURCE),
    dfx_int_mask_register(GEN2_BLKAL_ERR_INT_SOURCE),
    dfx_int_mask_register(EBUFF_OVERFLOW_INT_SOURCE),
    dfx_int_mask_register(EBUFF_UNDERFLOW_INT_SOURCE),
    dfx_int_mask_register(PHYSTATUS_TIMEOUT_INT_SOURCE),
    dfx_int_mask_register(USB_PCS_SOFT_INT_SOURCE),
};

/* USB_CSR28: 中断状态; USB_CSR30: 中断开关; USB_CSR29: 清中断 */
static struct dfx_int_item pcs_err_int_item[] = {
    dfx_int_item_register(USB_CSR28, USB_CSR30, USB_CSR29, pcs_err_int_mask),
};

/* usb controller err int */
static struct dfx_int_mask erpu_dfx_err_int_mask[] = {
    dfx_int_mask_register(ERPU_ETRB_FIFO_FULL),
    dfx_int_mask_register(ERPU_TRBNUM_SZERR),
    dfx_int_mask_register(DEV_ERPU_EBSZ_ZERO_ERR),
    dfx_int_mask_register(HOST_ERPU_ERSTSZ_ZERO_ERR),
    dfx_int_mask_register(ERPU_TOPCSR_TARGET_INVALID),
};

static struct dfx_int_mask dma_wr_fifo_mask[] = {
    dfx_int_mask_register(DMA_WCH4_RSP_FIFO_UNDERFLOW),
    dfx_int_mask_register(DMA_WCH4_RSP_FIFO_OVERFLOW),
    dfx_int_mask_register(DMA_WCMD_SLOT_OVERFLOW),
    dfx_int_mask_register(DMA_WCH3_RSP_FIFO_UNDERFLOW),
    dfx_int_mask_register(DMA_WCH3_RSP_FIFO_OVERFLOW),
    dfx_int_mask_register(DMA_WCH2_RSP_FIFO_UNDERFLOW),
    dfx_int_mask_register(DMA_WCH2_RSP_FIFO_OVERFLOW),
    dfx_int_mask_register(DMA_WCH1_RSP_FIFO_UNDERFLOW),
    dfx_int_mask_register(DMA_WCH1_RSP_FIFO_OVERFLOW),
    dfx_int_mask_register(DMA_WCH0_RSP_FIFO_UNDERFLOW),
    dfx_int_mask_register(DMA_WCH0_RSP_FIFO_OVERFLOW),
    dfx_int_mask_register(DMA_WRSP_ASYN_OVERFLOW),
    dfx_int_mask_register(DMA_WDATA_ASYN_OVERFLOW),
    dfx_int_mask_register(DMA_WCMD_ASYN_FIFO_OVERFLOW),
};

static struct dfx_int_mask dma_rd_fifo_mask[] = {
    dfx_int_mask_register(DMA_RCH4_SYNC_DATA_FIFO_UNDERFLOW),
    dfx_int_mask_register(DMA_RCH4_SYNC_DATA_FIFO_OVERFLOW),
    dfx_int_mask_register(DMA_RCH4_RCMD_SLOT_OVERFLOW),
    dfx_int_mask_register(DMA_RCH1_RCMD_SLOT_OVERFLOW),
    dfx_int_mask_register(DMA_RCH0_RCMD_SLOT_OVERFLOW),
    dfx_int_mask_register(DMA_RCH0_SYNC_DATA_FIFO_UNDERFLOW),
    dfx_int_mask_register(DMA_RCH0_SYNC_DATA_FIFO_OVERFLOW),
    dfx_int_mask_register(DMA_RCH123_DATA_FIFO_UNDERFLOW),
    dfx_int_mask_register(DMA_RCH123_DATA_FIFO_OVERFLOW),
    dfx_int_mask_register(DMA_RDATA_ASYN_OVERFLOW),
    dfx_int_mask_register(DMA_RCMD_ASYN_OVERFLOW),
};

static struct dfx_int_mask mpi_bmu_mask[] = {
    dfx_int_mask_register(MPI_BMU_ADDR_ERR),
    dfx_int_mask_register(MPI_BMU_TIMEOUT_ALERT),
};

static struct dfx_int_mask xrpu_bmu_mem_err_mask[] = {
    dfx_int_mask_register(EPQ_RADDR_ERR),
    dfx_int_mask_register(EPQ_WADDR_ERR),
    dfx_int_mask_register(RBUF_RADDR_ERR),
    dfx_int_mask_register(RBUF_WADDR_ERR),
    dfx_int_mask_register(WBUF_RADDR_ERR),
    dfx_int_mask_register(WBUF_WADDR_ERR),
    dfx_int_mask_register(RXFIFO_RADDR_ERR),
    dfx_int_mask_register(RXFIFO_WADDR_ERR),
    dfx_int_mask_register(TXFIFO_RADDR_ERR),
    dfx_int_mask_register(TXFIFO_WADDR_ERR),
};

static struct dfx_int_mask mst_bmu_mem_bmuid_addr_err_mask[] = {
    dfx_int_mask_register(BMU_RBUF_WADDR_ERR),
    dfx_int_mask_register(BMU_RBUF_RADDR_ERR),
    dfx_int_mask_register(BMU_WBUF_WADDR_ERR),
    dfx_int_mask_register(BMU_WBUF_RADDR_ERR),
};

static struct dfx_int_mask suspend_mode_event_mask[] = {
    dfx_int_mask_register(BME_ERR),
    dfx_int_mask_register(SUSPEND_EVENT_HOLD_PULSE),
};

static struct dfx_int_mask sram_ecc_mbit_mask[] = {
    dfx_int_mask_register(ECC_MBIT_ERR_RAM4),
    dfx_int_mask_register(ECC_MBIT_ERR_RAM3),
    dfx_int_mask_register(ECC_MBIT_ERR_RAM2),
    dfx_int_mask_register(ECC_MBIT_ERR_RAM1),
    dfx_int_mask_register(ECC_MBIT_ERR_RAM0),
};

static struct dfx_int_item app_int_item[] = {
    dfx_int_item_register(ERPU_DFX_ERR_1, ERPU_DFX_ERR_INT_EN,
                          ERPU_DFX_ERR_INT_SET, erpu_dfx_err_int_mask),
    dfx_int_item_register(DMA_WR_FIFO_INT, DMA_WR_FIFO_INT_EN,
                          DMA_WR_FIFO_INT_SET, dma_wr_fifo_mask),
    dfx_int_item_register(DMA_RD_FIFO_INT, DMA_RD_FIFO_INT_EN,
                          DMA_RD_FIFO_INT_SET, dma_rd_fifo_mask),
    dfx_int_item_register(MPI_BMU_INT, MPI_BMU_INT_EN, MPI_BMU_INT_SET, mpi_bmu_mask),
    dfx_int_item_register(XRPU_BMU_MEM_ERR_INT, XRPU_BMU_MEM_ERR_INT_EN,
                          XRPU_BMU_MEM_ERR_INT_SET, xrpu_bmu_mem_err_mask),
    dfx_int_item_register(MST_BMU_MEM_BMUID_ADDR_ERR_INT, MST_BMU_MEM_BMUID_ADDR_ERR_INT_EN,
                          MST_BMU_MEM_BMUID_ADDR_ERR_INT_SET, mst_bmu_mem_bmuid_addr_err_mask),
    dfx_int_item_register(SUSPEND_MODE_EVENT_INT, SUSPEND_MODE_EVENT_INT_EN,
                          SUSPEND_MODE_EVENT_INT_SET, suspend_mode_event_mask),
    dfx_int_item_register(SRAM_ECC_MBIT_INT, SRAM_ECC_MBIT_INT_EN,
                          SRAM_ECC_MBIT_INT_SET, sram_ecc_mbit_mask),
};

static struct dfx_int_mask lmi_axi_slverr_mask[] = {
    dfx_int_mask_register(CSR_LMI_RCH_SLVERR),
    dfx_int_mask_register(CSR_LMI_WCH_SLVERR),
};

static struct dfx_int_mask lmi_axi_null_cmd_mask[] = {
    dfx_int_mask_register(CSR_LMI_RCH_NULL_CMD),
    dfx_int_mask_register(CSR_LMI_WCH_NULL_CMD),
};

static struct dfx_int_mask lmi_axi_decerr_cmd_mask[] = {
    dfx_int_mask_register(CSR_LMI_RCH_DECERR),
    dfx_int_mask_register(CSR_LMI_WCH_DECERR),
};

static struct dfx_int_mask lmi_axi_to_int_mask[] = {
    dfx_int_mask_register(CSR_LMI_RCH_TIMEOUT),
    dfx_int_mask_register(CSR_LMI_WCH_TIMEOUT),
};

static struct dfx_int_mask usbc_axi_ruser_poison_mask[] = {
    dfx_int_mask_register(USBC_AXI_RUSER_POISON_ERR),
};

static struct dfx_int_item lmi_sys_int_item[] = {
    dfx_int_item_register(LMI_AXI_SLVERR_INT, LMI_AXI_SLVERR_INT_EN,
                          LMI_AXI_SLVERR_INT_SET, lmi_axi_slverr_mask),
    dfx_int_item_register(LMI_AXI_DECERR_INT, LMI_AXI_DECERR_INT_EN,
                          LMI_AXI_DECERR_INT_SET, lmi_axi_decerr_cmd_mask),
    dfx_int_item_register(LMI_AXI_TO_INT, LMI_AXI_TO_INT_EN,
                          LMI_AXI_TO_INT_SET, lmi_axi_to_int_mask),
    dfx_int_item_register(USBC_AXI_RUSER_POISON_INT, USBC_AXI_RUSER_POISON_INT_EN,
                          USBC_AXI_RUSER_POISON_INT_SET, usbc_axi_ruser_poison_mask),
};

static struct dfx_int_item lmi_inr_int_item[] = {
    dfx_int_item_register(LMI_AXI_NULL_CMD_INT, LMI_AXI_NULL_CMD_INT_EN,
                          LMI_AXI_NULL_CMD_INT_SET, lmi_axi_null_cmd_mask),
};

static struct dfx_int_mask pl_mask[] = {
    dfx_int_mask_register(LOOPBACK_EXIT_ERR),
    dfx_int_mask_register(PR_WPR_ABORT),
};

static struct dfx_int_item u3pl_int_item[] = {
    dfx_int_item_register(PL_INT, PL_INT_EN, PL_INT_SET, pl_mask),
};

static struct dfx_int_mask ltssm_mask[] = {
    dfx_int_mask_register(CSR_U3_PHY_STATUS_TIMEOUT),
};

static struct dfx_int_item link_int_item[] = {
    dfx_int_item_register(LTSSM_INT, LTSSM_INT_EN, LTSSM_INT_SET, ltssm_mask),
};

static struct dfx_int_mask csr_ulpi_mask[] = {
    dfx_int_mask_register(CSR_ULPI_TX_PKT_TOUT),
};

static struct dfx_int_item u2pl_int_item[] = {
    dfx_int_item_register(CSR_ULPI_INT, CSR_ULPI_INT_EN, CSR_ULPI_INT_SET, csr_ulpi_mask),
};

static struct dfx_int_mask sys_err_mask[] = {
    dfx_int_mask_register(SEC_ERR),
    dfx_int_mask_register(ADDR_ALIGN_ERR),
    dfx_int_mask_register(ADDR_RSVD_ERR),
    dfx_int_mask_register(SIZE_ERR),
};

static struct dfx_int_mask inr_err_mask[] = {
    dfx_int_mask_register(TIME_OUT),
};

static struct dfx_int_mask loc_mask[] = {
    dfx_int_mask_register(CLK_PIPE_LOC),
    dfx_int_mask_register(CLK_U2PHY_LOC),
};

static struct dfx_int_item hub_sys_int_item[] = {
    dfx_int_item_register(ERR_INT, ERR_INT_EN, ERR_INT_SET, sys_err_mask),
    dfx_int_item_register(LOC_INT_STATUS, LOC_INT_EN, LOC_INT_SET, loc_mask),
};

static struct dfx_int_item hub_inr_int_item[] = {
    dfx_int_item_register(ERR_INT, ERR_INT_EN, ERR_INT_SET, inr_err_mask),
};

static struct dfx_int_group int_group[] = {
    dfx_int_group_register(HUB_SYS_INT, HUB_SYS_INT1_EN, hub_sys_int_item),
    dfx_int_group_register(HUB_INR_INT, HUB_INR_INT0_EN, hub_inr_int_item),
    dfx_int_group_register(LMI_SYS_INT, LMI_SYS_INT1_EN, lmi_sys_int_item),
    dfx_int_group_register(LMI_INR_INT, LMI_INR_INT0_EN, lmi_inr_int_item),
    dfx_int_group_register(APP_INR_INT, APP_INR_INT0_EN, app_int_item),
    dfx_int_group_register(U3PL_INR_INT, U3PL_INR_INT0_EN, u3pl_int_item),
    dfx_int_group_register(LINK_SYS_INT, LINK_SYS_INT1_EN, link_int_item),
    dfx_int_group_register(U2PL_SYS_INT, U2PL_SYS_INT1_EN, u2pl_int_item),
};

enum {
    USB_DFX_UNINITIALIZED,
    USB_DFX_INITIALIZED,
};

static void dfx_dbg_trace(struct usb_dfx *dfx, const char *fmt, ...)
{
    struct va_format vaf;
    va_list args;
    va_start(args, fmt);
    vaf.fmt = fmt;
    vaf.va = &args;
    dev_err(&dfx->pdev->dev, "%pV", &vaf); /* %pV is used for format var, don't print ptr addr */
    va_end(args);
    return;
}

static struct usb_dev_info *dfx_to_udev(struct usb_dfx *dfx)
{
    return container_of(dfx, struct usb_dev_info, dfx);
}

/* U2 pl bit err statistics */
#define DFX_EN                          (0x20000 + 0x0700) /* DFX工作使能 */
#define DFX_EN_TIMER                    (0x20000 + 0x0704) /* DFX定时统计长度 */
#define DFX_REC_BYTE_NUM                (0x20000 + 0x0708) /* 接收字节统计 */
#define DFX_SEND_BYTE_NUM               (0x20000 + 0x0710) /* 发送字节统计 */
#define DFX_REC_PKT_NUM_MASK            (0x20000 + 0x0718) /* 接收包数量统计_类型选择 */
#define DFX_REC_GOOD_PKT_NUM            (0x20000 + 0x071C) /* 总接收正确包数量统计 */
#define DFX_REC_BAD_PKT_NUM             (0x20000 + 0x0720) /* 总接收错误包数量统计 */
#define DFX_SEND_PKT_NUM_MASK           (0x20000 + 0x0724) /* 发送包统计计数类型 */
#define DFX_SEND_PKT_NUM                (0x20000 + 0x0728) /* 发送包数量统计 */
#define DFX_ERROR                       (0x20000 + 0x0744) /* 错误及历史状态上报 */

/* U3 pl bit err statistics */
#define SND_ALL_PKT_GOOD_CNT            (0x30000 + 0x0100)  /* 总共发送的正确包数量统计 */
#define SND_ALL_PKT_BAD_CNT             (0x30000 + 0x0108)  /* 总共发送的错误包数量统计 */
#define RCV_ALL_PKT_GOOD_CNT            (0x30000 + 0x0110)  /* 总共接收到的正确包数量统计 */
#define RCV_ALL_PKT_BAD_CNT             (0x30000 + 0x0118)  /* 总共接收到的错误包数量统计 */
#define RCV_ALL_PKT_DROP_CNT            (0x30000 + 0x0120)  /* 总共丢弃的包数量统计 */

static void dfx_u2_bit_err_show(struct usb_dfx *dfx, void (*show)(struct seq_file *s, const char *f, ...))
{
    show(dfx->seq_file, "U2 PL\n");

    show(dfx->seq_file, "%-32s:0x%lx\n",
         "DFX_EN", readl(dfx->regs + DFX_EN));
    show(dfx->seq_file, "%-32s:0x%lx\n",
         "DFX_EN_TIMER", readl(dfx->regs + DFX_EN_TIMER));
    show(dfx->seq_file, "%-32s:%lu\n",
         "DFX_REC_BYTE_NUM", readl(dfx->regs + DFX_REC_BYTE_NUM));
    show(dfx->seq_file, "%-32s:%lu\n",
         "DFX_SEND_BYTE_NUM", readl(dfx->regs + DFX_SEND_BYTE_NUM));
    show(dfx->seq_file, "%-32s:0x%lx\n",
         "DFX_REC_PKT_NUM_MASK", readl(dfx->regs + DFX_REC_PKT_NUM_MASK));
    show(dfx->seq_file, "%-32s:%lu\n",
         "DFX_REC_GOOD_PKT_NUM", readl(dfx->regs + DFX_REC_GOOD_PKT_NUM));
    show(dfx->seq_file, "%-32s:%lu\n",
         "DFX_REC_BAD_PKT_NUM", readl(dfx->regs + DFX_REC_BAD_PKT_NUM));
    show(dfx->seq_file, "%-32s:0x%lx\n",
         "DFX_SEND_PKT_NUM_MASK", readl(dfx->regs + DFX_SEND_PKT_NUM_MASK));
    show(dfx->seq_file, "%-32s:%lu\n",
         "DFX_SEND_PKT_NUM", readl(dfx->regs + DFX_SEND_PKT_NUM));
    show(dfx->seq_file, "%-32s:0x%lx\n",
         "DFX_ERROR", readl(dfx->regs + DFX_ERROR));

    return;
}

static void dfx_u3_bit_err_show(struct usb_dfx *dfx, void (*show)(struct seq_file *s, const char *f, ...))
{
    show(dfx->seq_file, "U3 PL\n");

    show(dfx->seq_file, "%-32s:%lu\n",
        "SND_ALL_PKT_GOOD_CNT", readl(dfx->regs + SND_ALL_PKT_GOOD_CNT));
    show(dfx->seq_file, "%-32s:%lu\n",
        "SND_ALL_PKT_BAD_CNT", readl(dfx->regs + SND_ALL_PKT_BAD_CNT));
    show(dfx->seq_file, "%-32s:%lu\n",
        "RCV_ALL_PKT_GOOD_CNT", readl(dfx->regs + RCV_ALL_PKT_GOOD_CNT));
    show(dfx->seq_file, "%-32s:%lu\n",
        "RCV_ALL_PKT_BAD_CNT", readl(dfx->regs + RCV_ALL_PKT_BAD_CNT));
    show(dfx->seq_file, "%-32s:%lu\n",
        "RCV_ALL_PKT_DROP_CNT", readl(dfx->regs + RCV_ALL_PKT_DROP_CNT));

    return;
}

void usb_dfx_bit_err_show(struct usb_dfx *dfx, void (*show)(struct seq_file *s, const char *f, ...))
{
    struct usb_dev_info *udev = dfx_to_udev(dfx);

    if (!dfx->seq_file) {
        return;
    }

    switch (udev->usb_type) {
        case USB_TYPE_U3:
            dfx_u3_bit_err_show(dfx, show);
            fallthrough;
        case USB_TYPE_U2:
            dfx_u2_bit_err_show(dfx, show);
            break;
        default:
            break;
    }
    return;
}

int usb_dfx_bit_err_en(struct usb_dfx *dfx, bool on)
{
    unsigned long val;

    if (dfx->state != USB_DFX_INITIALIZED) {
        return -ENODEV;
    }

    val = readl(dfx->regs + DFX_EN);
    val = on ? val | BIT(0) : val & ~BIT(0);
    writel(val, dfx->regs + DFX_EN);

    dfx->flags = on ? (dfx->flags | USB_DFX_FLAGS_BIT_ERR) : (dfx->flags & ~USB_DFX_FLAGS_BIT_ERR);
    return 0;
}

static void usb_xsfer_hce_hse_to_xhci(struct usb_dfx *dfx, unsigned long int_status)
{
    struct usb_dev_info *udev = dfx_to_udev(dfx);
    unsigned long inj = 0;
    unsigned long val;

    if (udev->usb_mode != USB_MODE_HOST) {
        return;
    }

    val = readl(dfx->regs + MPI_APP_HOST_RAS_MODE);
    if (val & MPI_APP_HOST_RAS_MODE_SEL) {
        if (int_status & MPI_APP_COM_SYS_INT_MASK) {
            inj |= MPI_APP_HOST_HSE_INJ_EN;
        }
        if (int_status & MPI_APP_COM_INR_INT_MASK) {
            inj |= MPI_APP_HOST_HCE_INJ_EN;
        }
        if (inj) {
            writel(inj, dfx->regs + MPI_APP_HOST_INT_INJ_IND);
        }
    }
}

#define IRQ_CNTMAX  10                     /* Maximum count value of abnormal interruptions */
#define IRQ_TIMEOUT msecs_to_jiffies(1000) /* Maximum timeout of abnormal interruptions, in milliseconds */
void usb_dfx_err_int(struct usb_dfx *dfx)
{
    struct dfx_int_group *group;
    struct dfx_int_item *item;
    struct dfx_int_mask *mask;
    struct dfx_irq_desc *desc, *tmp;
    unsigned long int_group_st;
    unsigned long int_group_en;
    unsigned long int_item_st;
    unsigned long int_item_en;
    bool unknown_intr = true;

    if (!(dfx->flags & USB_DFX_FLAGS_ERR_INT)) {
        return;
    }

    int_group_st = readl(dfx->regs + INT_STATUS);
    int_group_en = readl(dfx->regs + INT_EN_CFG);

    list_for_each_entry_safe(desc, tmp, &dfx->int_list, list) {
        group = desc->group;
        item = desc->item;
        mask = desc->mask;
        if (!(int_group_en & group->en_mask)) {
            continue;
        }

        if (!(int_group_st & group->st_mask)) {
            continue;
        }

        int_item_st = readl(dfx->regs + item->err_int);
        int_item_en = readl(dfx->regs + item->err_int_en);
        if (!(int_item_en & mask->val)) {
            continue;
        }

        if (!(int_item_st & mask->val)) {
            continue;
        }

        /* Suppressing interruption storm */
        desc->irq_count++;

        if (desc->irq_target_count == 0) {
            desc->irq_target_count = desc->irq_count + IRQ_CNTMAX;
            desc->irq_target_jiffies = get_jiffies_64() + IRQ_TIMEOUT;
        }

        usb_xsfer_hce_hse_to_xhci(dfx, int_group_st);

        dfx_dbg_trace(dfx, "Error: [%s] happened.\n", mask->name);
        if (desc->irq_count >= desc->irq_target_count) {
            if (time_before(jiffies, desc->irq_target_jiffies + IRQ_TIMEOUT)) {
                int_item_en &= ~mask->val;
                writel(int_item_en, dfx->regs + item->err_int_en);
                dfx_dbg_trace(dfx, "Disabling IRQ [%s], irq count %lu within %ums\n",
                    mask->name, desc->irq_count - desc->irq_target_count + IRQ_CNTMAX,
                    jiffies_to_msecs(IRQ_TIMEOUT));
            }
            desc->irq_target_count = 0;
        }
        writel(mask->val, dfx->regs + item->err_int);
        unknown_intr = false;
    }

    if (unlikely(unknown_intr)) {
        dfx_dbg_trace(dfx, "Received unknown error interrupt, int_group_st = 0x%lx.\n", int_group_st);
    }

    return;
}

/*
 * It is normal to encounter PCS errors during the USB link establishment
 * process, just give a notice and please ignore.
 */
void usb_dfx_pcs_err_int(struct usb_dfx *dfx)
{
    struct usb_dev_info *udev;
    struct dfx_int_item *item;
    struct dfx_int_mask *mask;
    struct dfx_irq_desc *desc, *tmp;
    unsigned long int_item_set;
    unsigned long int_item_st;
    bool unknown_intr = true;
    unsigned long val;

    if (!dfx) {
        return;
    }

    udev = dfx_to_udev(dfx);
    if (!udev->pcs) {
        return;
    }
    int_item_st = readl(udev->pcs + USB_CSR28);
    int_item_set = readl(udev->pcs + USB_CSR29);
    list_for_each_entry_safe(desc, tmp, &dfx->pcs_int_list, list) {
        item = desc->item;
        mask = desc->mask;
        if (!(int_item_st & mask->val)) {
            continue;
        }

        /* Suppressing interruption storm */
        desc->irq_count++;

        if (desc->irq_target_count == 0) {
            desc->irq_target_count = desc->irq_count + IRQ_CNTMAX;
            desc->irq_target_jiffies = jiffies + IRQ_TIMEOUT;
        }

        dfx_dbg_trace(dfx, "Warning: [%s] happened.\n", mask->name);
        if (desc->irq_count >= desc->irq_target_count) {
            if (jiffies <= desc->irq_target_jiffies + IRQ_TIMEOUT) {
                val = readl(udev->pcs + item->err_int_en);
                writel(val | mask->val, udev->pcs + item->err_int_en);
                dfx_dbg_trace(dfx, "Disabling IRQ [%s], irq count %lu within %ums\n",
                    mask->name, desc->irq_count - desc->irq_target_count + IRQ_CNTMAX,
                    jiffies_to_msecs(IRQ_TIMEOUT));
            }
            desc->irq_target_count = 0;
        }

        int_item_set &= ~mask->val;
        unknown_intr = false;
    }

    if (unlikely(unknown_intr)) {
        dfx_dbg_trace(dfx, "Received unknown error interrupt, int_item_st = 0x%lx.\n", int_item_st);
    } else {
        writel(int_item_set, udev->pcs + item->err_int_set);
    }

    return;
}

/*
 * Host controller worked on host side use the following configuration:
 *   INT_MAP_EN: inr_error -> inr_err_en; sys_err -> sys_err_en
 *   RAS mode  : non RAS mode
 *     Note: These controller work on non RAS mode so that host side still can
 *           receive HCE/HSE flag when BMC OS is abnormal.
 *
 * Host controller worked on BMC side use the following configuration:
 *   INT_MAP_EN: inr_error -> inr_err_en; sys_err -> inr_err_en
 *   RAS mode  : RAS mode
 * Device controller use the following configure:
 *   INT_MAP_EN: inr_error -> inr_err_en; sys_err -> inr_err_en
 *   Note: no need to set host ras mode.
 *
 * Because sys error interrupt reported to BMC driver depends on hsee(bit3)
 * in USBCMD(0x30) which isn't set by xhci driver.
 * So there isn't one to clear sys error interrupt source if this error
 * happened for host controller on host side. In this case, HSE flag of
 * controller always exist and it can't work as normal. User need to reset
 * host to recovery.
 *
 * Becuase driver maps all RAS errors to inr_err_en.
 * The sys error interrupt source of host controller on BMC side can be
 * cleared by BMC driver. So User can recovery controller by reloading xhci
 * driver.
 *
 * Please note that the RAS path of host controller worked on host side is set
 * during the process of pcie un-reset in fimware.
 */
static void usb_dfx_set_ras_path(struct usb_dfx *dfx, bool en)
{
    struct usb_dev_info *udev = dfx_to_udev(dfx);
    unsigned long int_map_en;
    bool work_on_host_side;
    unsigned long val;

    work_on_host_side = usb_controller_work_on_host_side(udev->pdev);
    if (work_on_host_side) {
        return;
    }

    val = readl(dfx->regs + INT_MAP_EN);
    val &= ~(INR2SYS_ERR_EN | SYS2SYS_ERR_EN);
    int_map_en = INR2INR_ERR_EN | SYS2INR_ERR_EN;
    if (en) {
        val |= int_map_en;
    } else {
        val &= ~int_map_en;
    }
    writel(val, dfx->regs + INT_MAP_EN);

    if (udev->usb_mode == USB_MODE_HOST) {
        val = MPI_APP_HOST_HCE2INT_EN | MPI_APP_HOST_HSE2INT_EN;
        val |=  MPI_APP_HOST_RAS_MODE_SEL;
        writel(val, dfx->regs + MPI_APP_HOST_RAS_MODE);
    }
}

/* Please update the changes to firmware if has new modification. */
static const char * const disable_int_sources[] = {
    /* 故障处理建议表无以下错误处理，需屏蔽 */
    "CSR_ULPI_TX_PKT_TOUT", "CLK_PIPE_LOC", "CLK_U2PHY_LOC",
    /* 故障处理建议表建议不关心 */
    "LOOPBACK_EXIT_ERR", "PR_WPR_ABORT", "EPQ_RADDR_ERR",
    /* AXI总线访问超时中断, 跟随历史芯片的处理方式——屏蔽. */
    "CSR_LMI_RCH_TIMEOUT",
};

static void usb_dfx_handle_main_int(struct usb_dfx *dfx,
                                    struct usb_dev_info *udev,
                                    bool on,
                                    bool work_on_host_side)
{
    struct dfx_int_group *group;
    struct dfx_int_item *item;
    struct dfx_int_mask *mask;
    struct dfx_irq_desc *desc, *tmp;
    unsigned long val;

    list_for_each_entry_safe(desc, tmp, &dfx->int_list, list) {
        group = desc->group;
        item = desc->item;
        mask = desc->mask;
        desc->irq_target_count = 0;
        desc->irq_target_jiffies = 0;

        /* clear the remaining error interrupt status */
        writel(mask->val, dfx->regs + item->err_int);

        if (work_on_host_side) {
            continue;
        }

        if (match_string(disable_int_sources,
                         ARRAY_SIZE(disable_int_sources),
                         mask->name) >= 0) {
            continue;
        }

        /* Do not enable this interrupt if controller doesn't support USB3 or disable U3. */
        if (!strcmp(mask->name, "CSR_U3_PHY_STATUS_TIMEOUT") && !udev->pcs) {
            continue;
        }

        val = readl(dfx->regs + INT_EN_CFG);
        val = on ? (val | group->en_mask) : (val & ~group->en_mask);
        writel(val, dfx->regs + INT_EN_CFG);

        val = readl(dfx->regs + item->err_int_en);
        val = on ? (val | mask->val) : (val & ~mask->val);
        writel(val, dfx->regs + item->err_int_en);
    }
}

static void usb_dfx_handle_pcs_int(struct usb_dfx *dfx,
                                   struct usb_dev_info *udev,
                                   bool on)
{
    struct dfx_int_item *item;
    struct dfx_int_mask *mask;
    struct dfx_irq_desc *desc, *tmp;
    unsigned long val;

    if (!udev->pcs) {
        return;
    }

    list_for_each_entry_safe(desc, tmp, &dfx->pcs_int_list, list) {
        item = desc->item;
        mask = desc->mask;

        val = readl(udev->pcs + item->err_int_en);
        val = on ? (val & ~mask->val) : (val | mask->val);
        writel(val, udev->pcs + item->err_int_en);
    }
}

int usb_dfx_err_int_en(struct usb_dfx *dfx, bool on)
{
    struct usb_dev_info *udev = dfx_to_udev(dfx);
    bool work_on_host_side;

    if (dfx->state != USB_DFX_INITIALIZED) {
        return -ENODEV;
    }

    dfx->flags = on ? (dfx->flags | USB_DFX_FLAGS_ERR_INT) :
                      (dfx->flags & ~USB_DFX_FLAGS_ERR_INT);

    /*
     * The RAS interrupt and path of USB host controller worked on host side
     * is enabled or disabled in firmware.
     */
    work_on_host_side = usb_controller_work_on_host_side(udev->pdev);
    if (!work_on_host_side) {
        usb_dfx_set_ras_path(dfx, on);
    }

    usb_dfx_handle_main_int(dfx, udev, on, work_on_host_side);
    usb_dfx_handle_pcs_int(dfx, udev, on);

    return 0;
}

void usb_dfx_err_int_show(struct usb_dfx *dfx, void (*show)(struct seq_file *s, const char *f, ...))
{
    struct usb_dev_info *udev = dfx_to_udev(dfx);
    struct dfx_int_item *item;
    struct dfx_int_mask *mask;
    struct dfx_irq_desc *desc, *tmp;
    unsigned long int_item_en;
    unsigned long int_item_st;

    if (!(dfx->flags & USB_DFX_FLAGS_ERR_INT)) {
        show(dfx->seq_file, "usb controller doesn't enable error interrupt\n");
        return;
    }

    if (dfx->seq_file) {
        show(dfx->seq_file, "%-48s %10s %8s %8s\n", "IRQ", "COUNT", "STAT", "PENDING");
    }

    list_for_each_entry_safe(desc, tmp, &dfx->int_list, list) {
        item = desc->item;
        mask = desc->mask;

        if (dfx->seq_file) {
            int_item_st = readl(dfx->regs + item->err_int);
            int_item_en = readl(dfx->regs + item->err_int_en);
            show(dfx->seq_file,
                "%-48s %10lu %8c %8c\n",
                mask->name,
                desc->irq_count,
                int_item_en & mask->val ? 'R' : 'D',
                int_item_st & mask->val ? 'P' : '-');
        }
    }

    if (!udev->pcs) {
        return;
    }
    list_for_each_entry_safe(desc, tmp, &dfx->pcs_int_list, list) {
        item = desc->item;
        mask = desc->mask;

        if (dfx->seq_file) {
            int_item_st = readl(udev->pcs + item->err_int_set);
            int_item_en = readl(udev->pcs + item->err_int_en);
            show(dfx->seq_file,
                "%-48s %10lu %8c %8c\n",
                mask->name,
                desc->irq_count,
                int_item_en & mask->val ? 'D' : 'R',
                int_item_st & mask->val ? 'P' : '-');
        }
    }
    return;
}

static void dfx_int_item_add_list(struct usb_dfx *dfx, struct dfx_int_item *item)
{
    struct dfx_int_mask *mask;
    struct dfx_irq_desc *irq_desc;
    unsigned int i;

    for (i = 0; i < item->mask_size; i++) {
        mask = &item->mask[i];
        irq_desc = kzalloc(sizeof(struct dfx_irq_desc), GFP_KERNEL);
        if (!irq_desc) {
            continue;
        }
        irq_desc->group = NULL;
        irq_desc->item = item;
        irq_desc->mask = mask;
        INIT_LIST_HEAD(&irq_desc->list);
        list_add_tail(&irq_desc->list, &dfx->pcs_int_list);
    }
    return;
}

static void dfx_int_group_add_list(struct usb_dfx *dfx, struct dfx_int_group *group)
{
    struct usb_dev_info *udev = dfx_to_udev(dfx);
    struct dfx_int_item *item;
    struct dfx_int_mask *mask;
    struct dfx_irq_desc *irq_desc;
    unsigned int i, j;
    const char *u3_bypass[] = {
        "U3PL_INR_INT",
        "LINK_SYS_INT",
    };

    if (udev->usb_type == USB_TYPE_U2) {
        if (match_string(u3_bypass, ARRAY_SIZE(u3_bypass), group->name) >= 0) {
            return;
        }
    }

    for (i = 0; i < group->item_size; i++) {
        item = &group->item[i];
        for (j = 0; j < item->mask_size; j++) {
            mask = &item->mask[j];
            irq_desc = kzalloc(sizeof(struct dfx_irq_desc), GFP_KERNEL);
            if (!irq_desc) {
                continue;
            }
            irq_desc->group = group;
            irq_desc->item = item;
            irq_desc->mask = mask;
            INIT_LIST_HEAD(&irq_desc->list);
            list_add_tail(&irq_desc->list, &dfx->int_list);
        }
    }
    return;
}

void usb_dfx_en_cfg(struct usb_dfx *dfx, bool en)
{
    struct usb_dev_info *udev = dfx_to_udev(dfx);

    /* 控制器OTG模式, APB未解复位不能配置内部寄存器 */
    if (udev->usb_mode == USB_MODE_OTG) {
        return;
    }

    if (udev->flags & USB_DFX_FLAGS_ERR_INT) {
        usb_dfx_err_int_en(dfx, en);
    }

    if (udev->flags & USB_DFX_FLAGS_BIT_ERR) {
        usb_dfx_bit_err_en(dfx, en);
    }
}

int usb_dfx_init(struct usb_dfx *dfx)
{
    struct usb_dev_info *udev = dfx_to_udev(dfx);
    struct dfx_int_group *group;
    struct resource res;
    unsigned int i;
    int ret;

    if (!udev->child_np) {
        return -ENODEV;
    }

    dfx->pdev = udev->child ? udev->child : udev->pdev;

    ret = of_address_to_resource(udev->child_np, 0, &res);
    if (ret) {
        dev_err(&dfx->pdev->dev, "Failed to get hiusbc resource.\n");
        return -ENODEV;
    }

    dfx->regs = ioremap(res.start, resource_size(&res));
    if (dfx->regs == NULL) {
        dev_err(&dfx->pdev->dev, "Failed to ioremap hiusbc res.\n");
        return -EFAULT;
    }

    /* usb controller err int */
    INIT_LIST_HEAD(&dfx->int_list);
    for (i = 0; i < ARRAY_SIZE(int_group); i++) {
        group = &int_group[i];
        if (group == NULL) {
            continue;
        }
        dfx_int_group_add_list(dfx, group);
    }

    /* usb3 pcs err int */
    INIT_LIST_HEAD(&dfx->pcs_int_list);
    if ((udev->usb_type == USB_TYPE_U3) && udev->pcs) {
        dfx_int_item_add_list(dfx, pcs_err_int_item);
    }

    dfx->state = USB_DFX_INITIALIZED;

    return 0;
}

void usb_dfx_exit(struct usb_dfx *dfx)
{
    struct dfx_irq_desc *desc, *tmp;

    if (dfx->state == USB_DFX_UNINITIALIZED) {
        return;
    }

    list_for_each_entry_safe(desc, tmp, &dfx->int_list, list) {
        list_del(&desc->list);
        kfree(desc);
    }

    list_for_each_entry_safe(desc, tmp, &dfx->pcs_int_list, list) {
        list_del(&desc->list);
        kfree(desc);
    }

    if (dfx->regs) {
        iounmap(dfx->regs);
        dfx->regs = NULL;
    }

    dfx->state = USB_DFX_UNINITIALIZED;

    return;
}
