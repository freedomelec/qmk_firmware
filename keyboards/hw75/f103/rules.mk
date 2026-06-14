SRC += matrix.c

# 强制设置 Flash 起始地址
FLASH_START_ADDR = 0x08004000

# === 优化选项 ===
CONSOLE_ENABLE = yes

# === 编译选项 ===
OPT = s
PRINT_SIZE_INFO = yes
BUILD_VERBOSE = yes
CREATE_MAP = yes

# === 保留的 Cortex 优化 ===
OPT_DEFS += -DCORTEX_ENABLE_WFI_IDLE=TRUE

