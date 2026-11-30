include $(SDK_ROOT)/Makefile.cfg

MODULE_MAKE := $(shell pwd)

EXTRA_CFLAGS += -I$(SDK_ROOT)/dfx/dfx_3095

obj-m := scene_mgmt_drv.o
scene_mgmt_drv-objs := scene_mgmt.o
scene_mgmt_drv-objs += scene_mgmt_gmac_dump.o
scene_mgmt_drv-objs += scene_mgmt_sata_dump.o
scene_mgmt_drv-objs += scene_mgmt_uhub_dump.o
scene_mgmt_drv-objs += scene_mgmt_irq.o
scene_mgmt_drv-objs += scene_mgmt_misc.o
scene_mgmt_drv-objs += scene_mgmt_serdes.o
scene_mgmt_drv-objs += scene_mgmt_host_rst.o
scene_mgmt_drv-objs += scene_mgmt_mdio.o

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean