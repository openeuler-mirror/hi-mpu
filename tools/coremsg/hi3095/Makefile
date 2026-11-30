# coremsg Makefile for aarch64
# 专为HiSilicon/HiBMC平台设计，使用securec安全库

# 交叉编译工具链
CC = aarch64-openeuler-linux-gcc

# 头文件和库路径
CFLAGS =
LDFLAGS =
LDLIBS =

# 依赖库路径（根据实际项目结构调整）
DEPENDENT_LIB_DIR :=

# 目标名称
TARGET_NAME = coremsg

# 源文件
SOURCES = coremsg.c
OBJECTS = $(SOURCES:.c=.o)

$(TARGET_NAME): $(SOURCES)
	@echo "Building for aarch64 architecture..."
	@echo "Compiling $(TARGET_NAME)..."
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS) $(LDLIBS)
	@echo "Build completed: $@"

all: $(TARGET_NAME)

clean:
	@echo "Cleaning build artifacts..."
	rm -rf $(TARGET_NAME) *.o
	@echo "Clean completed."

distclean: clean
	@echo "Removing installed binary..."
	rm -f /usr/bin/$(TARGET_NAME)

.PHONY: all clean distclean install

# 调试目标
debug:
	$(CC) $(CFLAGS) -g -DDEBUG -o $(TARGET_NAME)_debug $(SOURCES) $(LDFLAGS) $(LDLIBS)
	@echo "Debug version built: $(TARGET_NAME)_debug"

# 检查架构
check-arch:
	@echo "Target architecture: $$(file $(TARGET_NAME) | awk -F',' '{print $$2}')"
	@echo "Compiler version: $($(CC) --version | head -1)"

help:
	@echo "Makefile for coremsg - aarch64 Secure Firmware Communication Tool"
	@echo ""
	@echo "Usage:"
	@echo "  make          - Compile for aarch64 (default)"
	@echo "  make install  - Install to /usr/bin/"
	@echo "  make clean    - Clean build artifacts"
	@echo "  make debug    - Build debug version with symbols"
	@echo "  make check-arch - Verify target architecture"
	@echo ""
	@echo "Dependencies:"
	@echo "  - aarch64-openeuler-linux-gcc toolchain"
	@echo "  - securec library (will be built automatically if missing)"