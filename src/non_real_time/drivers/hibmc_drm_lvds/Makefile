# SPDX-License-Identifier: GPL-2.0-only
include $(SDK_ROOT)/Makefile.cfg

MODULE_MAKE := $(PWD)

obj-m = hibmc-drm-lvds.o

hibmc-drm-lvds-objs := hibmc_drm_drv.o hibmc_drm_de.o hibmc_drm_lvds.o hibmc_ttm.o lvds/lvds_drv.o lvds/lvds_hal.o

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
