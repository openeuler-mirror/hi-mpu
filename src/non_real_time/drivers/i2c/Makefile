include $(SDK_ROOT)/Makefile.cfg


ifeq ($(HI3093_CHIP), y)
	obj-m := i2c_drv.o
	i2c_drv-objs := i2c_3093/i2c.o i2c_3093/i2c_api.o i2c_3093/i2c_core.o i2c_3093/i2c_smbus_core.o i2c_3093/i2c_dw.o \
				i2c_3093/i2c_dw_master.o i2c_3093/i2c_dw_master_dma.o i2c_3093/i2c_dw_slave.o i2c_3093/i2c_slave_eeprom.o \
				i2c_3093/i2c_slave_smbus.o i2c_3093/i2c_platdrv_a55.o i2c_3093/i2c_dev.o

else
	ifeq ($(UBMC_FLAGS), y)
		obj-m := i2c_ubmc_drv.o
		i2c_ubmc_drv-objs := i2c_ubmc/i2c.o i2c_ubmc/i2c_api.o i2c_ubmc/i2c_core.o i2c_ubmc/i2c_smbus_core.o i2c_ubmc/i2c_dw.o \
						i2c_ubmc/i2c_dw_master.o i2c_ubmc/i2c_dw_slave.o i2c_ubmc/i2c_slave_eeprom.o i2c_ubmc/i2c_slave_smbus.o \
						i2c_ubmc/i2c_platdrv_a55.o i2c_ubmc/i2c_dev.o

	else
		obj-m := i2c_hi309x_drv.o
		i2c_hi309x_drv-objs := i2c_general/i2c_hi309x.o

	endif

endif

MODULE_MAKE := $(shell pwd)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
