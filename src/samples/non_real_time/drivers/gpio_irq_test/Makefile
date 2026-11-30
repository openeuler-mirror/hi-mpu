obj-m := gpio_test_drv.o
gpio_test_drv-objs := gpio_irq_test.o

KDIR := $(KERNEL_SRC_DIR)
KERNEL_BUILD := $(KERNEL_SRC_DIR)/../../build/output/kernel_build
MODULE_MAKE := $(shell pwd)

all:
	make -j${COMPILE_PROCESS_NUM} -C $(KDIR) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules
	@rm -f *.o .*.cmd *.mod.c *.mod.c *.mod *.symvers *.order Module.symvers modules.orde


clean:
	make -j${COMPILE_PROCESS_NUM} -C $(KDIR) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean