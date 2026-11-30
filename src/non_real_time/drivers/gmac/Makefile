include $(SDK_ROOT)/Makefile.cfg

obj-m := gmac_drv.o

ifeq ($(HI3095_CHIP), y)
	gmac_drv-objs := gmac_3095/gmac.o gmac_3095/ethtool.o gmac_3095/eth_rx.o gmac_3095/eth_tx.o \
	                 gmac_3095/gmac_hw.o gmac_3095/marvel_phy.o gmac_3095/reltek_phy.o gmac_3095/motor_comm_phy.o \
					 gmac_3095/ethtool_stats.o gmac_3095/com_phy.o gmac_3095/gmac_irq.o gmac_3095/gmac_net_device.o \
					 gmac_3095/gmac_timer.o gmac_3095/com_phy.o
else
	gmac_drv-objs := gmac_3093/gmac.o gmac_3093/ethtool.o gmac_3093/eth_rx.o gmac_3093/eth_tx.o \
					 gmac_3093/gmac_hw.o gmac_3093/marvel_phy.o gmac_3093/reltek_phy.o gmac_3093/motor_comm_phy.o
endif

MODULE_MAKE := $(shell pwd)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
