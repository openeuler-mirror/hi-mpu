# This Makefile is a sample file, do not use in product.
AS		= $(CROSS_COMPILE)as
LD		= $(CROSS_COMPILE)ld
CC		= $(CROSS_COMPILE)gcc
CPP		= $(CC) -E
AR		= $(CROSS_COMPILE)ar
NM		= $(CROSS_COMPILE)nm

STRIP		= $(CROSS_COMPILE)strip
OBJCOPY		= $(CROSS_COMPILE)objcopy
OBJDUMP		= $(CROSS_COMPILE)objdump
RANLIB		= $(CROSS_COMPILE)ranlib

TOPDIR := $(shell pwd)

ROOT_DIR ?= $(TOPDIR)/../../../..

CFLAGS   := -I$(ROOT_DIR)/open_source/mcs/library/include \
			-I$(ROOT_DIR)/open_source/mcs/library/include/mcs \
			-I$(ROOT_DIR)/open_source/mcs/mica/micad/services/mcs_service \
			-I../common \
			-I../mcs_service \
			-I$(ROOT_DIR)/platform/securec/include \
			-I$(ROOT_DIR)/src/non_real_time/drivers/include/usr_api \

CFLAGS += -Werror -O2 -fPIC -ffunction-sections -fdata-sections -fno-common \
	-fno-common -pipe -march=armv8-a -Wall -Wstrict-prototypes -fstack-protector-strong \
	-fno-strict-aliasing -Wdate-time -Wmissing-declarations -Wmissing-prototypes\
	-Wfloat-equal -Wformat=2  -Wswitch-default -Wtrampolines -Winit-self \
	-Wundef -Wimplicit-fallthrough=2 -Wshadow

ifdef BOARD_COMPILE_TYPE
CFLAGS += -D$(BOARD_COMPILE_TYPE)
endif

TARGET := libpfp.a
SOURCE := $(wildcard *.c)
OBJS   := $(patsubst %.c,%.o,$(SOURCE))

install: $(TARGET)
	mkdir -p output/include
	mkdir -p output/lib
	install libpfp.a output/lib
	install pfp.h output/include

$(TARGET): $(OBJS)
	$(AR) cr $(TARGET) $(OBJS)
	$(RANLIB) $(TARGET)

%.o : %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -rf *.o
	rm -rf *.a

distclean: clean
	rm -rf output
