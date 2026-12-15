include $(SDK_ROOT)/Makefile.cfg

ifeq ($(HI3093_CHIP), y)
	obj-m := spi_hi3093_drv.o
	spi_hi3093_drv-objs := spi_3093/spi_hi3093.o

else
    ifneq ($(filter y,$(UBMC_FLAGS) $(GENERAL_FLAGS)),)
		obj-m := spi_ubmc_drv.o
		spi_ubmc_drv-objs := spi_3095/spi_ubmc/spi_drv.o spi_3095/spi_ubmc/spi_process.o spi_3095/spi_ubmc/spi_irq.o

	else
		obj-m := spi_hi3095_drv.o
		spi_hi3095_drv-objs := spi_3095/spi_general/spi_hi3095.o spi_3095/spi_general/spi_ctrl_ops.o

	endif

endif

MODULE_MAKE := $(shell pwd)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
