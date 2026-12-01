include $(SDK_ROOT)/Makefile.cfg

obj-m := sfc0_drv.o

ifeq ($(HI3095_CHIP), y)
sfc0_drv-objs := ../3095_sfccom/sfc350.o \
                 ../3095_sfccom/sfc351_godbox.o \
                 ../3095_sfccom/spi351_ids.o \
                 ../3095_sfccom/sfc0_core.o \
                 ../3095_sfccom/sfc351_spi_ids.o \
                 ../3095_sfccom/spi_flash_devices_ops.o \
                 ../3095_sfccom/sfc_api.o \
                 ../3095_sfccom/sfc_osadp.o \
                 ../3095_sfccom/sfc_sys_func.o
else
sfc0_drv-objs := ../3093_sfccom/sfc350.o \
                 ../3093_sfccom/sfc351_godbox.o \
                 ../3093_sfccom/spi351_ids.o \
                 ../3093_sfccom/sfc0_core.o \
                 ../3093_sfccom/sfc351_spi_ids.o \
                 ../3093_sfccom/spi_flash_devices_ops.o \
                 ../3093_sfccom/sfc_api.o \
                 ../3093_sfccom/sfc_osadp.o \
                 ../3093_sfccom/sfc_sys_func.o
endif

EXTRA_CFLAGS += -DSFC0_COMPILE
EXTRA_CFLAGS += -I..
MODULE_MAKE := $(PWD)/sfc0

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
