include $(SDK_ROOT)/Makefile.cfg

obj-m := uart_sol_drv.o
ifeq ($(HI3095_CHIP), y)
	uart_sol_drv-objs := 3095_uart_sol/hisi_uart_sol.o
else
	uart_sol_drv-objs := 3093_uart_sol/sol_ker.o
endif

MODULE_MAKE := $(shell pwd)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean