include $(SDK_ROOT)/Makefile.cfg

ifeq ($(HI3093_CHIP), y)
	obj-m := msg_scm3_drv.o
	msg_scm3_drv-objs := msg_scm3/msg_scm3.o
else
	obj-m := msg_mailbox_drv.o
	msg_mailbox_drv-objs := msg_mailbox/msg_mailbox.o
	msg_mailbox_drv-objs += msg_mailbox/msg_sar_mailbox.o
	msg_mailbox_drv-objs += msg_mailbox/msg_scmi.o

	obj-m += msg_coprocessor_drv.o
	msg_coprocessor_drv-objs := msg_coprocessor/msg_coprocessor.o
	msg_coprocessor_drv-objs += msg_coprocessor/scmi_msg.o

	obj-m += msg_sc_comm_drv.o
	msg_sc_comm_drv-objs := msg_sc_comm/msg_sc_comm.o

	EXTRA_CFLAGS += -I$(SDK_ROOT)/dfx/dfx_3095
endif

MODULE_MAKE := $(shell pwd)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean