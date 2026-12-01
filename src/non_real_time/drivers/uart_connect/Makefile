include $(SDK_ROOT)/Makefile.cfg

obj-m := uart_connect_drv.o
ifeq ($(HI3095_CHIP), y)
	uart_connect_drv-objs := uart_connect_3095/uart_connect.o
else
	uart_connect_drv-objs := uart_connect_3093/uart_connect.o
endif

MODULE_MAKE := $(shell pwd)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean