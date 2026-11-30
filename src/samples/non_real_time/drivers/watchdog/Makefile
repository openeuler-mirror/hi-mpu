CC = aarch64-openeuler-linux-gcc

CFLAGS = -I../../../../non_real_time/drivers/include/usr_api

TARGET_NAME = sample_watchdog

$(TARGET_NAME): sample_watchdog.c
	${CC} ${CFLAGS} -o $@ $^

all: $(TARGET_NAME)

clean:
	rm -rf ${TARGET_NAME}