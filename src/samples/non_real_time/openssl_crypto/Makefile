CC = aarch64-openeuler-linux-gcc
OPENSSL_DIR := ${HOME}/hi309x_tool/toolchain/sysroots/aarch64-openeuler-linux/usr

CFLAGS = -I${OPENSSL_DIR}/include/openssl
LDFLAGS = -L${OPENSSL_DIR} -L${OPENSSL_DIR}/lib
LDLIBS = -lssl -lcrypto

TARGET_NAME = openssl_crypto

$(TARGET_NAME): openssl_crypto.c
	${CC} ${CFLAGS} -o $@ $^ ${LDFLAGS} ${LDLIBS}

all: $(TARGET_NAME)

clean:
	rm -rf ${TARGET_NAME}