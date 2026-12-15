include $(SDK_ROOT)/Makefile.cfg

ifneq ($(filter y,$(UBMC_FLAGS) $(GENERAL_FLAGS)),)
	obj-m := gpio_ubmc_drv.o
	gpio_ubmc_drv-objs := gpio_ubmc/gpio_interrupt.o \
				gpio_ubmc/gpio_ker.o \
				gpio_ubmc/gpio_v2/gpio_config_v2.o

EXTRA_CFLAGS += -I$(PWD)/gpio_ubmc/  -I$(PWD)/gpio_ubmc/gpio_v2/
else
	obj-m := gpio_drv.o
	gpio_drv-objs := gpio_general/gpio_hi309x.o \
				gpio_general/gpio_pinmux_tbl_3093.o \
				gpio_general/gpio_pinmux_tbl_3095.o

endif

MODULE_MAKE := $(shell pwd)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean