/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2026-2026. All rights reserved.
 * Create: 2026
 */
#ifndef WRITE_DUMP_BIN_H
#define WRITE_DUMP_BIN_H

#include <stdint.h>
#include <stdio.h>

// 生成的dmidecode解析bin文件路径
#define DMIDECODED_BIN_PATH "/var/lib/dump_dmi.bin"

// 每个type类型数据所具备的字符串个数
#define TYPE0_HW_INFO_STR_TABLE_SIZE 3
#define TYPE1_HW_INFO_STR_TABLE_SIZE 4
#define TYPE2_HW_INFO_STR_TABLE_SIZE 5
#define TYPE4_HW_INFO_STR_TABLE_SIZE 6
#define TYPE5_HW_INFO_STR_TABLE_SIZE 0
#define TYPE6_HW_INFO_STR_TABLE_SIZE 1
#define TYPE17_HW_INFO_STR_TABLE_SIZE 6
#define TYPE18_HW_INFO_STR_TABLE_SIZE 0
#define TYPE127_HW_INFO_STR_TABLE_SIZE 0

// 通用每个type类型数据所包含字符串索引常量
#define STR_NOT_SPECIFIED 0
#define STR_INDEX_1 1
#define STR_INDEX_2 2
#define STR_INDEX_3 3
#define STR_INDEX_4 4
#define STR_INDEX_5 5
#define STR_INDEX_6 6

// 通用每个type类型数据对应存储字符串数组下标
#define ARR_INDEX_0 0
#define ARR_INDEX_1 1
#define ARR_INDEX_2 2
#define ARR_INDEX_3 3
#define ARR_INDEX_4 4
#define ARR_INDEX_5 5
#define ARR_INDEX_6 6
#define ARR_INDEX_7 7
#define ARR_INDEX_8 8
#define ARR_INDEX_9 9

// 当前生成的供解析bin文件版本
#define VERSION_MAJOR 2
#define VERSION_MINOR 8
#define VERSION_BCD 0x28

// 通用常量
#define DMIDECODED_UUID_LEN 16
#define MAX_STR_PER_TYPE 16
#define MAX_STR_LEN 68
#define MAX_FMT_STORAGE 64
#define DMI_FIELD_MAX 64
#define ENTER_SIZE 31

#define FINALOFSTR 1
#define FINALOFTYPE 2

#define DMI_MODE_CALC 0
#define DMI_MODE_WRITE 1

#define DMI_SUCCESS 0
#define DMI_FAILURE (-1)

// Flash 字段标志
#define FLASH_FLAG_INVALID       0       // 两个标志位
#define FLASH_FLAG_PRESENT       1

typedef struct {
    uint8_t flag;                   //  标志位
    char value[MAX_STR_LEN];        // 拆分的值
} Flashdmidata;

// Type 0: BIOS Information
#define TYPE0 0
#define TYPE0_INDEX_TABLE_STRUCT_SIZE 24
#define HANDLE_ID_TYPE0 0x0000
#define BIOS_ADDRESS 0x0000
#define BIOS_ROM_SIZE_64K 0x00
#define BIOS_CHAR_RESERVED 0x03
#define BIOS_CHAR_EXT_2BYTES 0
#define BIOS_VER_NOT_SPECIFIED 0xFF
#define TYPE0_VENDOR "Not Specified"
#define TYPE0_VERSION "Not Specified"
#define TYPE0_RELEASE_DATA "Not Specified"

// Type 1: System Information
#define TYPE1 1
#define TYPE1_INDEX_TABLE_STRUCT_SIZE 25
#define HANDLE_ID_TYPE1 0x0100
#define WAKEUP_TYPE_UNKNOWN 0x02
#define UUID_BYTES 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF, 0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99
#define TYPE1_MANUFACTURER "Not Specified"
#define TYPE1_PRODUCT_NAME "PanGu900"
#define TYPE1_VERSION "Not Specified"
#define TYPE1_SERIAL_NUMBER "Not Specified"
#define TYPE1_SKU_NUMBER    "Not Specified"
#define TYPE1_FAMILY        "Not Specified"

// Type 2: Baseboard
#define TYPE2 2
#define TYPE2_INDEX_TABLE_STRUCT_SIZE 9
#define HANDLE_ID_TYPE2 0x0200
#define BASEBOARD_FEATURE_HOST 0x01
#define BOARD_TYPE_MOTHERBOARD 0x0A
#define TYPE2_MANUFACTURER "Not Specified"
#define TYPE2_PRODUCT_NAME "Not Specified"
#define TYPE2_VERSION "Not Specified"
#define TYPE2_SERIAL_NUMBER "Not Specified"
#define TYPE2_ASSET_TAG "Not Specified"
#define TYPE2_LOCATION_IN_CHASSIS "Not Specified"

// Type 4: Processor Information
#define TYPE4 4
#define TYPE4_INDEX_TABLE_STRUCT_SIZE 42
#define HANDLE_ID_TYPE4 0x0400
#define PROC_TYPE_UNKNOWN 0x02
#define PROC_FAMILY_ARMV8 0xFE
#define PROC_ID      0
#define PROC_VOLTAGE 0x00
#define PROC_EXT_CLK 0
#define PROC_SPEED_UNKNOWN 0
#define PROC_STATUS_UNKNOWN 0x00
#define PROC_UPGRADE_UNKNOWN 0x02
#define PROC_CACHE_NOT_PROVIDED 0xFFFF
#define PROC_CORE_COUNT_UNKNOWN 0
#define PROC_CORE_ENABLED_UNKNOWN 0
#define PROC_THREAD_COUNT_UNKNOWN 0
#define PROC_CHAR_UNKNOWN   0
#define PROC_FAMILY2_ARMV8 0x101
#define TYPE4_SOCKET_DESIGNATION "Not Specified"
#define TYPE4_PROCESSOR_MANUFACTURER "Not Specified"
#define TYPE4_PROCESSOR_VERSION "Cotex-A55"
#define TYPE4_SERIAL_NUMBER "Not Specified"
#define TYPE4_ASSET_TAG "Not Specified"
#define TYPE4_PART_NUMBER "Not Specified"

// Type 5: Memory Controller
#define TYPE5 5
#define TYPE5_INDEX_TABLE_STRUCT_SIZE 15
#define HANDLE_ID_TYPE5 0x0500
#define MEM_CTRL_ERR_DETECT_UNKNOWN 0x02
#define MEM_CTRL_ERR_CORRECT_UNKNOWN 0x02
#define MEM_CTRL_INTERLEAVE_UNKNOWN 0x02
#define MEM_CTRL_MAX_MODULE_16G 0xE
#define MEM_CTRL_SPEED_SUPPORTED 3
#define MEM_CTRL_TYPE_SUPPORTED 0x1
#define MEM_CTRL_VOLTAGE_5V 0x00
#define NUM_ASSOCIATED_SLOTS 1

// Type 6: Memory Module Information
#define TYPE6 6
#define TYPE6_INDEX_TABLE_STRUCT_SIZE 12
#define HANDLE_ID_TYPE6 0x0600
#define MEM_MOD_BANK_NONE 0xFF
#define MEM_MOD_SPD_ENABLED_UNKNOWN 0x00
#define MEM_MOD_TYPE_UNKNOWN 1
#define MEM_MOD_SIZE_256MB 0x08
#define MEM_ERR_STATUS 0x00
#define TYPE6_socket_designation "Not Specified"

// Type 17: Memory Device
#define TYPE17 17
#define TYPE17_INDEX_TABLE_STRUCT_SIZE 40
#define HANDLE_ID_TYPE17 0x1100
#define MEM_ARRAY_HANDLE_DEFAULT 0
#define MEM_ERR_INFO_NONE 0
#define MEM_WIDTH_16 16
#define MEM_TOTAL_WIDTH_16 16
#define MEM_SIZE_32GB 32768
#define MEM_FORM_FACTOR_UNKNOWN 0x02
#define MEM_DEVICE_SET_NONE 0xFF
#define MEM_TYPE_UNKNOWN 0x2
#define MEM_TYPE_DETAIL_UNKNOWN 0X2
#define MEM_SPEED_3200 3200
#define MEM_ATTR_RANK_1 0x00
#define MEM_EXTENDED_SIZE_NONE 0
#define MEM_VOLTAGE_0 0
#define MEM_OP_MODE_VOLATILE (1U << 0)
#define MEM_OP_MODE_BYTE_ACCESSIBLE (1U << 1)
#define TYPE17_Locator "Not Specified"
#define TYPE17_bank_locator "Not Specified"
#define TYPE17_MANUFACTURER_STR "Not Specified"
#define TYPE17_SERIAL_NUMBER_STR "Not Specified"
#define TYPE17_ASSET_TAG_STR "Not Specified"
#define TYPE17_PART_NUMBER_STR "Not Specified"

// Type 18: 32-bit Memory Error Information
#define TYPE18 18
#define TYPE18_INDEX_TABLE_STRUCT_SIZE 23
#define HANDLE_ID_TYPE18 0x1200
#define MEM_ERR_TYPE_UNKNOWN 0x02
#define MEM_ERR_GRAN_UNKNOWN 0x02
#define MEM_ERR_OP_UNKNOWN 0x02
#define MEM_ERR_UNKNOWN 0xFFFFFFFFU
#define MEMORY_ARRAY_ERROR_ADDR 0x80000000
#define DEVICE_ERROR_ADDR 0x80000000
#define ERROR_RESOLUTION 0x80000000

// Type 127: End-of-Table
#define TYPE127 127
#define TYPE127_INDEX_TABLE_STRUCT_SIZE 4
#define HANDLE_ID_TYPE127 0x7F00

// dmidecode SMBIOS Entry Point
#define DMI_EP_STR "_SM_"
#define DMI_EP_MIN_STR "_DMI_"
#define DMI_EP_STR_LEN 4
#define DMI_EP_MIN_LEN 5
#define EP_REVISION_DEFAULT 0
#define EP_TABLE_ADDR_DEFAULT 0x0000001F
#define EP_INTER_CHECKSUM_START 16
#define EP_INTER_CHECKSUM_END 30
#define EP_ENTRY_CHECKSUM_START 0
#define EP_ENTRY_CHECKSUM_END 30
#define SMBIOS_STR_TERMINATOR '\0'

#pragma pack(push, 1)

/*
 * SMBIOS 32-bit Entry Point Structure (入口点结构)
 * 作用: 定义SMBIOS表的入口，操作系统通过扫描物理内存0xF0000~0xFFFFF区域
 *       查找"_SM_"锚字符串来定位此结构，从而获取整个SMBIOS数据表的地址和基本信息。
 */
struct SMBIOS_EntryPoint {
    uint8_t anchor_string[4];         /* 锚字符串，固定为 "_SM_" (5F 53 4D 5F)，用于定位入口点 */
    uint8_t entry_point_checksum;     /* 入口点校验和，整个入口点结构所有字节之和应为0 */
    uint8_t entry_point_length;       /* 入口点结构总长度 (字节数)，通常为 0x1F (31) */
    uint8_t major_version;            /* SMBIOS 主版本号 (如 2 表示 SMBIOS 2.x) */
    uint8_t minor_version;            /* SMBIOS 次版本号 (如 7 表示 SMBIOS 2.7) */
    uint16_t max_structure_size;      /* 单个结构的最大长度 (字节)，用于分配解析缓冲区 */
    uint8_t entry_point_revision;     /* 入口点修订号，由规范定义的具体修订版本 */
    uint8_t formatted_area[5];        /* 格式化保留区域 (5字节)，未使用，通常为零 */
    uint8_t dmi_anchor_string[5];     /* DMI 锚字符串，固定为 "_DMI_" (5F 44 4D 49 5F) */
    uint8_t intermediate_checksum;    /* 中间校验和，从 dmi_anchor_string 到末尾所有字节之和应为0 */
    uint16_t table_length;            /* SMBIOS 数据表的总长度 (字节)，即所有结构体加字符串表的总大小 */
    uint32_t table_address;           /* SMBIOS 数据表的物理内存起始地址 (32位)（当前为人为构造bin文件，这个地址暂无作用） */
    uint16_t number_of_structures;    /* SMBIOS 数据表中的结构总数 (包括所有 Type) */
    uint8_t smbios_bcd_revision;      /* BCD 格式的 SMBIOS 版本号 (如 0x27 表示 v2.7) */
};

/*
 * DMI/SMBIOS 通用结构头 (Common Header)
 * 作用: 所有 SMBIOS 结构体的公共头部，用于标识结构类型、长度和唯一句柄。
 *       解析时先读取 header 判断 type，再按类型转换为对应的具体结构体。
 */
struct DMI_Header {
    uint8_t type;                     /* 结构类型编号 (0~127)，如 0=BIOS, 1=System, 4=Processor 等 */
    uint8_t length;                   /* 格式化区域的长度 (字节)，不含末尾的字符串表部分 */
    uint16_t handle;                  /* 结构句柄，系统内唯一标识符，用于结构间交叉引用 */
};

/*
 * Type 0 - BIOS 信息 (BIOS Information)
 * 作用: 描述系统 BIOS 的基本属性，包括厂商、版本、发布日期、ROM 大小及 BIOS 支持的特性等。
 */
struct Type0_BIOS {
    struct DMI_Header header;                 /* 通用头: type=0, length>=0x12 */
    uint8_t vendor;                           /* BIOS 厂商名称，字符串索引 (如 "American Megatrends Inc.") */
    uint8_t version;                          /* BIOS 版本号，字符串索引 (如 "F.50") */
    uint16_t address;                         /* BIOS 起始地址段 (段地址)，ROM 映射的起始段，如 0xE800 → 段地址 0xE8000 */
    uint8_t release_date;                     /* BIOS 发布日期，字符串索引，格式 "MM/DD/YYYY" 或 "MM/DD/YY" */
    uint8_t rom_size;                         /* BIOS ROM 大小，值 = (大小/64KB) - 1，如 0xFF 表示 16MB */
    uint64_t characteristics;                 /* BIOS 特性位图 (64位)，标识 BIOS 支持的功能 (如 PCI, PNP, BIOS 可升级等) */
    uint8_t  characteristics_ext_byte1;       /* 特性扩展字节1 (偏移0x12)，BIOS 特性扩展位 0~7 */
    uint8_t  characteristics_ext_byte2;       /* 特性扩展字节2 (偏移0x13)，BIOS 特性扩展位 8~15 (如支持 ACPI, UEFI 等) */
    uint8_t  bios_revision_major;             /* BIOS 修订版主版本号 (偏移0x14)，如 0xFF 表示未提供 */
    uint8_t  bios_revision_minor;             /* BIOS 修订版次版本号 (偏移0x15)，如 0xFF 表示未提供 */
    uint8_t  firmware_revision_major;         /* 固件 (EC) 修订版主版本号 (偏移0x16)，嵌入式控制器固件版本 */
    uint8_t  firmware_revision_minor;         /* 固件 (EC) 修订版次版本号 (偏移0x17)，嵌入式控制器固件版本 */
};

/*
 * Type 1 - 系统信息 (System Information)
 * 作用: 描述整个系统的整体信息，包括制造商、产品名称、序列号、UUID 等。
 */
struct Type1_System {
    struct DMI_Header header;         /* 通用头: type=1, length>=0x19 */
    uint8_t manufacturer;             /* 系统制造商，字符串索引 (如 "Dell Inc.", "Lenovo") */
    uint8_t product_name;             /* 产品名称，字符串索引 (如 "XPS 13 9310", "ThinkPad X1 Carbon") */
    uint8_t version;                  /* 产品版本号，字符串索引 (如 "1.0", "Rev 2.0") */
    uint8_t serial_number;            /* 产品序列号，字符串索引，系统唯一标识符 */
    uint8_t uuid[16];                 /* 通用唯一标识符 (UUID)，128位，用于全局唯一标识该系统 */
    uint8_t wake_up_type;             /* 唤醒类型 (枚举)，标识系统从何种低功耗状态被唤醒 (如电源开关、ACPI、LAN 等) */
};

/*
 * Type 2 - 基板/主板信息 (Baseboard / Motherboard Information)
 * 作用: 描述系统主板 (Baseboard) 的信息，包括主板厂商、型号、序列号、
 */
struct Type2_Baseboard {
    struct DMI_Header header;         /* 通用头: type=2, length>=0x0E */
    uint8_t manufacturer;             /* 主板制造商，字符串索引 (如 "ASUSTeK", "Gigabyte") */
    uint8_t product_name;             /* 主板产品名称/型号，字符串索引 (如 "ROG STRIX Z690-A") */
    uint8_t version;                  /* 主板版本号，字符串索引 (如 "Rev 1.02") */
    uint8_t serial_number;            /* 主板序列号，字符串索引 */
    uint8_t asset_tag;                /* 资产标签，字符串索引，用于资产管理系统标识 */
};

/*
 * Type 4 - 处理器信息 (Processor Information)
 * 作用: 描述系统中每个 CPU 处理器的详细信息，包括型号、速度、核心数、线程数、
 */
struct Type4_Processor {
    struct DMI_Header header;         /* 通用头: type=4, length>=0x30 (SMBIOS 3.0+) */
    uint8_t socket_designation;       /* CPU 插座名称，字符串索引 (如 "LGA1700", "AM5", "U3E1") */
    uint8_t processor_type;           /* 处理器类型 (枚举): 1=其他, 2=未知, 3=中央处理器, 4=数学处理器, 5=DSP, 6=视频处理器 */
    uint8_t processor_family;         /* 处理器系列 (枚举)，如 0xC6=Intel Core i7，旧版使用此字段 (<=0xFF) */
    uint8_t processor_manufacturer;   /* 处理器制造商，字符串索引 (如 "Intel(R) Corporation", "AMD") */
    uint64_t processor_id;            /* 处理器 ID (64位)，CPUID 指令返回的处理器标识信息 */
    uint8_t processor_version;        /* 处理器版本名称，字符串索引 (如 "Intel(R) Core(TM) i7-12700K") */
    uint8_t voltage;                  /* 处理器电压，位7=1时低7位为实际电压×10 (如 0x8B=1.1V)；位7=0时按位表示 Legacy 电压 */
    uint16_t external_clock;          /* 外部总线时钟频率 (MHz)，如 0x64=100MHz，0 表示未知 */
    uint16_t max_speed;               /* 处理器最大设计频率 (MHz)，0 表示未知 */
    uint16_t current_speed;           /* 处理器当前运行频率 (MHz)，0 表示未知 */
    uint8_t status;                   /* 处理器状态位图，低3位=CPU状态(0=未知,1=已启用,2=已禁用)，bit6=是否已安装 */
    uint8_t processor_upgrade;        /* 处理器升级/插座类型 (枚举)，如 0x30=LGA1700, 0x31=LGA1200 等 */
    // ===== SMBIOS 2.1.1+ =====
    uint16_t l1_cache_handle;           /* 0x1A: L1 缓存句柄 */
    uint16_t l2_cache_handle;           /* 0x1C: L2 缓存句柄 */
    uint16_t l3_cache_handle;           /* 0x1E: L3 缓存句柄 */
    // ===== SMBIOS 2.3+ =====
    uint8_t  serial_number;             /* 0x20: 序列号字符串索引 */
    uint8_t  asset_tag;                 /* 0x21: 资产标签字符串索引 */
    uint8_t  part_number;               /* 0x22: 零件号字符串索引 */
    // ===== SMBIOS 2.6+ =====
    uint8_t  core_count;                /* 0x23: 核心数 (若 >255 填 0xFF 并结合 2.8+ 扩展) */
    uint8_t  core_enabled;              /* 0x24: 已启用核心数 */
    uint8_t  thread_count;              /* 0x25: 线程数 */
    uint16_t processor_characteristics; /* 0x26: 处理器特征 */
    uint16_t processor_family_2;        /* 0x28: 处理器系列 2 (当 0x06 为 0xFE 时，ARMv8 填 0x0101) */
};

/*
 * Type 5 - 内存控制器信息 (Memory Controller Information)
 * 作用: 描述系统内存控制器的能力和属性。
 *       注意: 自 SMBIOS 2.1 起此结构已废弃 (Obsolete)，现代系统不再使用此类型，
 *       改用 Type 16 (Physical Memory Array) 来描述内存控制器信息。
 */
struct Type5_MemoryController {
    struct DMI_Header header;            /* 通用头: type=5, 已废弃 */
    uint8_t error_detecting_method;      /* 错误检测方法 (枚举): 0=其他, 1=未知, 2=无, 3=奇偶校验, 4=ECC 等 */
    uint8_t error_correcting_capability; /* 纠错能力位图，标识支持的纠错方式 (如单/多位 ECC) */
    uint8_t supported_interleave;        /* 支持的交错方式 (枚举): 0=其他, 1=未知, 2=单路交错, 3=四路交错 等 */
    uint8_t current_interleave;          /* 当前使用的交错方式 (枚举)，取值同 supported_interleave */
    uint8_t maximum_memory_module_size;  /* 单个内存模块最大容量，值为 2^n (n=此字段值)，单位 KB */
    uint16_t supported_speeds;           /* 支持的内存速度位图，标识支持的内存总线频率 (如 70ns, 60ns, 50ns 等) */
    uint16_t supported_memory_types;     /* 支持的内存类型位图，标识支持的内存模块类型 (如 DIP, SIMM, DIMM 等) */
    uint8_t memory_module_voltage;       /* 内存模块所需电压位图，按位标识支持的电压 (如 5V, 3.3V, 2.9V) */
    uint8_t num_associated_slots;        /* 关联的内存插槽数量，后面跟随 num_associated_slots 个 uint16_t 插槽句柄 (Type 6) */
};

/*
 * Type 6 - 内存模块信息 (Memory Module Information)
 * 作用: 描述单个内存模块 (Memory Module) 的安装信息和当前状态。
 *       注意: 自 SMBIOS 2.1 起此结构已废弃 (Obsolete)，现代系统使用
 *       Type 17 (Memory Device) 来代替此结构描述内存条信息。
 */
struct Type6_MemoryModule {
    struct DMI_Header header;         /* 通用头: type=6, 已废弃 */
    uint8_t socket_designation;       /* 内存插槽名称，字符串索引 (如 "DIMM_A1", "BANK 0") */
    uint8_t bank_connections;         /* 存储体 (Bank) 连接关系，高4位=Bank 1连接，低4位=Bank 0连接 */
    uint8_t current_speed;            /* 当前内存模块速度 (ns)，如 70 表示 70ns 存取时间 */
    uint16_t current_memory_type;     /* 当前内存类型位图，标识模块类型 (如 EDO, SDRAM, DDR 等) */
    uint8_t installed_size;           /* 已安装容量，bit7=1表示双Bank, bit7=0表示单Bank, 低7位=2^n (KB/MB) */
    uint8_t enabled_size;             /* 已启用容量，格式同 installed_size，表示系统实际使用的容量 */
    uint8_t error_status;             /* 错误状态位图: bit0=可纠正错误, bit1=不可纠正错误, bit2=错误已确认 */
};

/*
 * Type 17 - 内存设备信息 (Memory Device)
 * 作用: 描述系统中每条物理内存 (DIMM/SODIMM 等) 的详细信息，包括容量、速度、
 *       类型、制造商、序列号等。每条内存条对应一个 Type 17 结构。
 *       是获取内存信息最重要的结构之一 (dmidecode -t memory 的主要数据来源)。
 */
struct Type17_MemoryDevice {
    struct DMI_Header header;                  /* 0x00, 4 bytes  - 通用头: type=17 */
    /* --- 格式化区域 (SMBIOS 2.1+) --- */
    uint16_t memory_array_handle;      /* 0x04, WORD   - 所属物理内存阵列句柄，指向 Type 16 结构 */
    uint16_t memory_error_info_handle; /* 0x06, WORD   - 内存错误信息句柄，指向 Type 18 结构 (0xFFFF=无错误信息) */
    uint16_t total_width;              /* 0x08, WORD   - 总宽度 (位)，含 ECC 位，如 72 (64+8 ECC)，0xFFFF=未知 */
    uint16_t data_width;               /* 0x0A, WORD   - 数据宽度 (位)，不含 ECC，通常为 64，0xFFFF=未知 */
    uint16_t size;                     /* 0x0C, WORD   - 内存容量: bit15=1 单位KB, =0 单位MB; 0x7FFF=使用 extended_size; 0=未安装 */
    uint8_t  form_factor;              /* 0x0E, 1 byte - 物理尺寸 (枚举): 1=其他, 2=未知, 9=DIMM, 13=SODIMM 等 */
    uint8_t  device_set;               /* 0x0F, 1 byte - 设备集编号，同一组内存条的集合标识 (0=不属于任何集合, 0xFF=未知) */
    uint8_t  Locator;                  /* 0x10, string - 插槽位置标识，字符串索引 (如 "DIMM_A1", "Channel A") */
    uint8_t  bank_locator;             /* 0x11, string - 存储体位置标识，字符串索引 (如 "BANK 0", "NODE 1") */
    uint8_t  memory_type;              /* 0x12, 1 byte - 内存类型 (枚举): 2=未知, 7=SDRAM, 26=DDR4, 34=DDR5 等 */
    uint16_t type_detail;              /* 0x13, WORD   - 内存类型详情位图，按位标识特性 (如 Synchronous, Registered, Unbuffered 等) */
    /* --- SMBIOS 2.3+ 扩展字段 (需要 h->length >= 0x17) --- */
    uint16_t speed;                    /* 0x15, WORD   - 内存最大速度 (MT/s 或 MHz)，0=未知，0xFFFF=未知 */
    /* --- SMBIOS 2.3+ 扩展字段 (需要 h->length >= 0x1B) --- */
    uint8_t  manufacturer;             /* 0x17, string - 内存制造商，字符串索引 (如 "Samsung", "SK Hynix", "Micron") */
    uint8_t  serial_number;            /* 0x18, string - 内存序列号，字符串索引 */
    uint8_t  asset_tag;                /* 0x19, string - 资产标签，字符串索引 */
    uint8_t  part_number;              /* 0x1A, string - 部件编号，字符串索引 (如 "M378A1G44AB0-CWE") */
    /* --- SMBIOS 2.6+ 扩展字段 (需要 h->length >= 0x1C) --- */
    uint8_t  rank;               /* 0x1B, 1 byte - 内存属性，低4位=Rank 值 (如 1=单列, 2=双列)，高4位保留 */
    /* --- SMBIOS 2.7+ 扩展字段 (需要 h->length >= 0x22) --- */
    uint32_t extended_size;            /* 0x1C, DWORD  - 扩展容量 (MB)，bit31=1 表示此字段有效 (容量>32GB 时使用) */
    uint16_t configured_memory_speed;  /* 0x20, WORD   - 已配置内存速度 (MT/s)，实际运行频率，0=未知 */
    /* --- SMBIOS 2.8+ 扩展字段 (需要 h->length >= 0x28) --- */
    uint16_t minimum_voltage;           /* 0x22, WORD   - 最低电压 (mV)，如 1200=1.2V，0=未知 */
    uint16_t maximum_voltage;           /* 0x24, WORD   - 最高电压 (mV)，如 1350=1.35V，0=未知 */
    uint16_t configured_voltage;        /* 0x26, WORD   - 已配置/实际运行电压 (mV)，0=未知 */
};

/*
 * Type 18 - 32位内存错误信息 (32-bit Memory Error Information)
 * 作用: 描述内存检测到的错误信息，包括错误类型、粒度、操作及出错地址等。
 *       仅用于 32 位内存地址空间的错误报告；对于 64 位地址空间使用 Type 33。
 *       当 Type 17 的 memory_error_info_handle 指向此结构时，表示该内存条曾有错误记录。
 */
struct Type18_MemoryError32 {
    struct DMI_Header header;         /* 通用头: type=18 */
    uint8_t error_type;               /* 错误类型 (枚举): 1=其他, 2=未知, 3=OK, 4=坏数据, 5=单比特, 6=多比特 等 */
    uint8_t error_granularity;        /* 错误粒度 (枚举): 1=其他, 2=未知, 3=设备级, 4=分区级, 5=存储体级 等 */
    uint8_t error_operation;          /* 导致错误的操作 (枚举): 1=其他, 2=未知, 3=读, 4=写, 5=部分写 */
    uint32_t syndrome;                /* 错误校验码 (Vendor-specific ECC syndrome)，0x00000000=未知 */
    uint32_t memory_array_addr;       /* 错误在物理内存阵列中的地址 (32位)，0x80000000=未知 */
    uint32_t device_addr;             /* 错误在内存设备内的地址 (32位)，0x80000000=未知 */
    uint32_t resolution;              /* 错误解析/可纠正范围 (字节)，标识错误地址的精度范围，0x80000000=未知 */
};

/*
 * Type 127 - 表结束标记 (End-of-Table)
 * 作用: 标识 SMBIOS 结构表的结束。解析器遇到 type=127 的结构时 停止继续解析后续结构。每个 SMBIOS 表的末尾必须包含此结构。
 */
struct Type127_End {
    struct DMI_Header header;         /* 通用头: type=127, length=4，仅包含 4 字节的头部 */
};

/*
 * SMBIOS 格式化区域联合体 (Formatted Area Union)
 * 作用: 将各类型的 SMBIOS 结构体组织为联合体，便于通过 DMI_Header.type 字段
 *       判断类型后，以对应结构体类型来解析同一块内存中的数据。
 *       使用方式: 先读取 DMI_Header 获取 type，再按 type 选取对应的联合体成员进行解析。
 */
typedef union {
    struct Type0_BIOS t0;             /* Type 0  - BIOS 信息 */
    struct Type1_System t1;           /* Type 1  - 系统信息 */
    struct Type2_Baseboard t2;        /* Type 2  - 基板/主板信息 */
    struct Type4_Processor t4;        /* Type 4  - 处理器信息 */
    struct Type5_MemoryController t5; /* Type 5  - 内存控制器信息 (已废弃) */
    struct Type6_MemoryModule t6;     /* Type 6  - 内存模块信息 (已废弃) */
    struct Type17_MemoryDevice t17;   /* Type 17 - 内存设备信息 */
    struct Type18_MemoryError32 t18;  /* Type 18 - 32位内存错误信息 */
    struct Type127_End t127;          /* Type 127 - 表结束标记 */
} SMBIOS_FormattedArea;

#pragma pack(pop)


/* ========================================================================
 * dmidecode Type info table全局函数
 * 1. 该全局表为整个dmidecode的核心结构体，从flash中获取的硬件信息，会被解析并更新进该表：
 * 2. 该表中的信息update后，会被按照dmidecode的要求，写入dmidump.bin：
 * ======================================================================== */
typedef struct DMITypeDescriptorTable {
    uint8_t type;                   /* type类型，dmidecode类型0~44 */
    uint16_t fmt_size;              /* 固定长度字段 区域字节数 */
    int str_count;                  /* 字符串表 字符串数量 */
    uint16_t handler_id;            /* 唯一句柄标识 */

    // 回调函数 硬件信息初始化函数和flash信息更新函数
    void (*Init_Hw_Info_Type)(struct DMITypeDescriptorTable *desc);
    void (*type_hw_info_update_fun)(struct DMITypeDescriptorTable *desc);

    // flash数据存储（运行时填充）
    uint8_t fmt_storage[MAX_FMT_STORAGE]; /* formatted 区域 */
    char strings[MAX_STR_PER_TYPE][MAX_STR_LEN]; /* 字符串存储 */
    Flashdmidata fields[DMI_FIELD_MAX]; /* Flash 字段缓存 */
    int field_count; /* 实际解析出的字段个数 */
} DMITypeDescriptorTable;

typedef void (*Init_Hw_Info_Type_fn)(DMITypeDescriptorTable *desc);
typedef void (*type_hw_info_update_fun_fn)(DMITypeDescriptorTable *desc);

extern DMITypeDescriptorTable g_dmi_bin_registry[];
extern const int g_dmi_type_count;

// 外部接口 各个type字段初始化函数
void Init_Hw_Info_Type0(DMITypeDescriptorTable *desc);
void Init_Hw_Info_Type1(DMITypeDescriptorTable *desc);
void Init_Hw_Info_Type2(DMITypeDescriptorTable *desc);
void Init_Hw_Info_Type4(DMITypeDescriptorTable *desc);
void Init_Hw_Info_Type5(DMITypeDescriptorTable *desc);
void Init_Hw_Info_Type6(DMITypeDescriptorTable *desc);
void Init_Hw_Info_Type17(DMITypeDescriptorTable *desc);
void Init_Hw_Info_Type18(DMITypeDescriptorTable *desc);
void Init_Hw_Info_Type127(DMITypeDescriptorTable *desc);

// 通用的计算type字节或者写入文件函数
uint16_t Type_Data_Calc_Or_Write(FILE *f, int mode, const DMITypeDescriptorTable *desc);
// 初始化dmidecode入口点结构体
void Build_Dmi_Entry_Point(struct SMBIOS_EntryPoint *ep, uint16_t table_length, uint16_t max_structure_size,
                           uint32_t table_address, uint16_t num_structures);
// 写dmidecode解析入口点
int Write_Dmi_Entry_Point(FILE *f, const struct SMBIOS_EntryPoint *ep);
// 校验写入的dmidecode文件实际大小是否等于预期大小
int Verify_Dmi_File_Size(FILE *f, uint16_t declared_table_length);
 // 遍历注册表，调用每个type的 init 回调填入硬编码默认值
void Init_Dmi_Registry(void);
#endif