include $(SDK_ROOT)/Makefile.cfg

obj-m := dfx_drv.o
ifeq ($(HI3095_CHIP), y)
	dfx_drv-objs := dfx_3095/dfx_core.o dfx_3095/dfx_callback_framework.o \
					dfx_3095/dfx_info_record/dfx_dump_adapter.o \
					dfx_3095/dfx_info_record/dfx_dump_axi.o \
					dfx_3095/dfx_lastword_record/dfx_lastword_adapter.o \
					dfx_3095/dfx_misc_func/dfx_misc_sysctl.o dfx_3095/dfx_misc_func/dfx_misc_gmac.o \
					dfx_3095/dfx_misc_func/dfx_misc_vce.o \
					dfx_3095/dfx_info_record/dfx_dump_pcie.o \
					dfx_3095/dfx_info_record/dfx_dump_ddr.o \
				    dfx_3095/dfx_info_record/dfx_dump_disp.o \
				    dfx_3095/dfx_info_record/dfx_dump_env.o \
					dfx_3095/dfx_ddr/dfx_ddr.o \
					dfx_3095/dfx_pcie/dfx_pcie.o
	EXTRA_CFLAGS += -I$(PWD)/dfx_3095
else
	dfx_drv-objs := dfx_3093/dfx_ker.o \
					dfx_3093/dfx_serdes.o \
					dfx_3093/dfx_lastword.o
	EXTRA_CFLAGS += -I$(PWD)/dfx_3093
endif

EXTRA_CFLAGS += -I$(PWD)/../gpio/gpio_ubmc -I$(PWD)/../gpio/gpio_ubmc/gpio_v2/

MODULE_MAKE=$(PWD)

all:
	make -j${COMPILE_PROCESS_NUM} -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules
clean:
	make -j${COMPILE_PROCESS_NUM} -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
