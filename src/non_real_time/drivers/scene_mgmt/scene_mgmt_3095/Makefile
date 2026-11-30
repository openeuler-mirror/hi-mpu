include $(SDK_ROOT)/Makefile.cfg

MODULE_MAKE := $(shell pwd)

EXTRA_CFLAGS += -I$(KERNEL_PATH)/msg_mailbox

obj-m := scene_mgmt_drv.o
scene_mgmt_drv-objs := scene_mgmt.o
scene_mgmt_drv-objs += scene_mgmt_gmac.o
scene_mgmt_drv-objs += scene_mgmt_uhub.o
scene_mgmt_drv-objs += scene_mgmt_sata.o
scene_mgmt_drv-objs += scene_mgmt_gpu.o
scene_mgmt_drv-objs += scene_mgmt_irq.o
scene_mgmt_drv-objs += scene_mgmt_misc.o
scene_mgmt_drv-objs += scene_mgmt_wq.o
scene_mgmt_drv-objs += scene_mgmt_serdes.o
scene_mgmt_drv-objs += scene_mgmt_sgpio.o

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean