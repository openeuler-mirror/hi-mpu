# SPDX-License-Identifier: GPL-2.0-only
include $(SDK_ROOT)/Makefile.cfg

MODULE_MAKE := $(PWD)

obj-m = hibmc-drm.o

hibmc-drm-objs := hibmc_drm_drv.o hibmc_drm_de.o hibmc_drm_vdac.o hibmc_ttm.o hibmc_drm_i2c.o \
                      dp/dp_aux.o dp/dp_link.o dp/dp_hw.o dp/dp_serdes.o hibmc_drm_dp.o
ccflags-y += -std=gnu99 -Wno-declaration-after-statement

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
