include $(SDK_ROOT)/Makefile.cfg

ifeq ($(HI3095_CHIP), y).
	ccflags-y += -I$(src)/pcie_3095/pcie2_comm
	ccflags-y += -I$(src)/pcie_3095/pcie2_rc

	obj-m := pcie2_rc.o

	pcie2_rc-objs := pcie_3095/pcie2_rc/pcie_rc_drv.o \
					 pcie_3095/pcie2_comm/pcie_dfx.o pcie_3095/pcie2_rc/pcie_rc_msi.o
else
	obj-m := pcie_hisi02_drv.o
	obj-m += pci_fix_drv.o

	pcie_hisi02_drv-objs := pcie_3093/pcie_host/pcie_hisi02.o pcie_3093/pcie_host/pcie_hisi_hip02.o \
	                        pcie_3093/pcie_host/pcie_framework.o
	pci_fix_drv-objs := pcie_3093/pcie_fix/pci_fix_ker.o
endif

MODULE_MAKE=$(shell pwd)

all:
	echo "${MODULE_MAKE}"
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
