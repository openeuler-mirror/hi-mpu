CC = aarch64-openeuler-linux-gcc

CFLAGS = -I./include
LDFLAGS = -L./lib
LDLIBS = -lsecurec

DEPENDENT_LIB_DIR := ../../../../platform/securec/src

TARGET_NAME = coprocessor_sac

$(TARGET_NAME): coprocessor_sac.c
	@if [ ! -f "$(DEPENDENT_LIB_DIR)/../lib/libsecurec.a" ]; then \
		make CC=${CC} -C $(DEPENDENT_LIB_DIR); \
	fi
	cp -r $(DEPENDENT_LIB_DIR)/../lib .; \
	cp -r $(DEPENDENT_LIB_DIR)/../include .; \
	${CC} ${CFLAGS} -o $@ $^ ${LDFLAGS} ${LDLIBS}

all: $(TARGET_NAME)

clean:
	rm -rf ${TARGET_NAME}