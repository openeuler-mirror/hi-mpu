MODULE_MAKE := $(shell pwd)

ifeq ($(UBMC_FLAGS), y)
    MAKE_DIR := serdes_ubmc
else
    MAKE_DIR := serdes_3095
endif

all:
	# make -C ${MODULE_MAKE}/${MAKE_DIR} clean
	make -C ${MODULE_MAKE}/${MAKE_DIR}
	cp ${MODULE_MAKE}/${MAKE_DIR}/Module.symvers ${MODULE_MAKE}

clean:
	make -C ${MODULE_MAKE}/${MAKE_DIR} clean