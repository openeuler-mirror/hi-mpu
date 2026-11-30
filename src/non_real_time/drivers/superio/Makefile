include $(SDK_ROOT)/Makefile.cfg

ccflags-y += -I$(SDK_ROOT)/superio/bt/bt_new/ -I$(SDK_ROOT)/dfx/dfx_3095/
ccflags-y += -I$(SDK_ROOT)/gpio/gpio_ubmc -I$(SDK_ROOT)/gpio/gpio_ubmc/gpio_v2/

obj-m := bt_drv_new.o
bt_drv_new-objs := bt/bt_new/bt_core.o bt/bt_new/bt_protocol_adapter.o bt/bt_new/physic_bt_comm.o bt/bt_new/ucmi/ucmi_bt.o bt/bt_new/ucmi/ucmi_bus.o bt/bt_new/espi_lpc/espi_lpc_bt.o \
				   bt/bt_new/pcie/pcie_bt.o bt/bt_new/localbus/localbus_bt.o

obj-m += kcs_drv.o
kcs_drv-objs := kcs/hisi_kcs.o kcs/hisi_kcs_hw.o

obj-m += p80_drv.o
p80_drv-objs := p80/hisi_p80.o

obj-m += wdi_drv.o
wdi_drv-objs := wdi/hisi_wdi.o

MODULE_MAKE := $(PWD)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
