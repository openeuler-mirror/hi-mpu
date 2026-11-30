# 编译器
CC = ${CROSS_COMPILE_NAME}-gcc

# 编译选项
CFLAGS = -Wall -O2 -g -I. -I${SECURE_INC_DIR}/
LDFLAGS += -L${SECURE_LIB_DIR}/

# 链接库
LIBS = -lsecurec -lm
# 目标二进制文件
TARGET = dmidecode_bin

# 源文件
SRCS =  $(wildcard *.c) $(wildcard */*.c)


# 目标文件
OBJS = $(patsubst %.c, %.o, $(SRCS))

# 默认目标
all: $(TARGET)

# 生成目标二进制文件
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS) $(LIBS) $(LDFLAGS)

# 生成目标文件
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# 安装目标
install:
	@mkdir -p $(INSTALL_DIR)
	@cp $(TARGET) $(INSTALL_DIR)/
	@echo "install $(INSTALL_DIR)/$(TARGET)"

# 清理生成的文件
clean:
	rm -f $(OBJS) $(TARGET)

# 伪目标
.PHONY: all clean
