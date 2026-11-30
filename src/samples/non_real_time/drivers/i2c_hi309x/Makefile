CC = aarch64-openeuler-linux-gcc

CFLAGS = -I./include
LDFLAGS = -L./lib
LDLIBS = -lsecurec

DEPENDENT_LIB_DIR := ../../../../../platform/securec/src

TARGET_NAME = sample_i2c_hi309x

$(TARGET_NAME): sample_i2c_hi309x.c
	@if [ ! -f "$(DEPENDENT_LIB_DIR)/../lib/libsecurec.so" ]; then \
		make CC=${CC} -C $(DEPENDENT_LIB_DIR); \
	fi
	cp -r $(DEPENDENT_LIB_DIR)/../lib .; \
	cp -r $(DEPENDENT_LIB_DIR)/../include .; \
	${CC} ${CFLAGS} -o $@ $^ ${LDFLAGS} ${LDLIBS}

all: $(TARGET_NAME)

clean:
	rm -rf ${TARGET_NAME}