include $(SDK_ROOT)/Makefile.cfg

obj-m := uart_drv.o
obj-m += uart_core.o
ifeq ($(HI3095_CHIP), y)
	uart_drv-objs := uart_3095/hisi_uart_ker.o uart_3095/hisi_uart_ops.o
	uart_core-objs += uart_3095/hisi_uart_core.o
else
	uart_drv-objs := uart_3093/uart_ker.o
	uart_core-objs += uart_3093/uart_core.o
endif

MODULE_MAKE := $(shell pwd)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean