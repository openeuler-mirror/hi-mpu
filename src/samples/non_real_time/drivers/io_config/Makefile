CC = aarch64-openeuler-linux-gcc

CFLAGS = -I../../../../non_real_time/drivers/include/usr_api

TARGET_NAME = io_config_test

$(TARGET_NAME): io_config_test.c
	${CC} ${CFLAGS} -o $@ $^

all: $(TARGET_NAME)

clean:
	rm -rf ${TARGET_NAME}