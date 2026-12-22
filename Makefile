# =============================================================================
# CMSDK GPIO Driver
# ARM Cortex-M4F | ARM GNU Toolchain | Renode
#
# Author: Syed Zakria Ibrahim
# =============================================================================

# Toolchain
CC      := arm-none-eabi-gcc
OBJCOPY := arm-none-eabi-objcopy
OBJDUMP := arm-none-eabi-objdump
SIZE    := arm-none-eabi-size

# Target architecture
CPU     := cortex-m4
FPU     := fpv4-sp-d16
FLOAT   := softfp

ARCH_FLAGS := -mcpu=$(CPU) -mthumb -mfpu=$(FPU) -mfloat-abi=$(FLOAT)

# Project directories
BUILD_DIR := build
SRC_DIR   := src
STARTUP_DIR := startup
LINKER_DIR  := linker
TMP_DIR   := $(BUILD_DIR)/tmp

# Firmware output files
TARGET := cmsdk_gpio
ELF    := $(BUILD_DIR)/$(TARGET).elf
BIN    := $(BUILD_DIR)/$(TARGET).bin
HEX    := $(BUILD_DIR)/$(TARGET).hex
MAP    := $(BUILD_DIR)/$(TARGET).map

# Project-local temporary directory
export TMPDIR := $(abspath $(TMP_DIR))
export TMP    := $(abspath $(TMP_DIR))
export TEMP   := $(abspath $(TMP_DIR))

# C compiler options
CFLAGS := $(ARCH_FLAGS) \
          -std=c11 \
          -Wall -Wextra -Werror \
          -ffunction-sections \
          -fdata-sections \
          -MMD -MP \
          -Iinclude

# Assembly compiler options
ASFLAGS := $(ARCH_FLAGS)

# Linker options
LDFLAGS := $(ARCH_FLAGS) \
           -nostdlib \
           -Wl,--gc-sections \
           -Wl,--build-id=none \
           -Wl,-Map=$(MAP) \
           -T$(LINKER_DIR)/linker.ld

# Source files
C_SOURCES := \
    $(SRC_DIR)/cmsdk_gpio.c \
    $(SRC_DIR)/main.c

ASM_SOURCES := \
    $(STARTUP_DIR)/startup.s

# Object files
C_OBJECTS := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(C_SOURCES))
ASM_OBJECTS := $(patsubst $(STARTUP_DIR)/%.s,$(BUILD_DIR)/%.o,$(ASM_SOURCES))

OBJECTS := $(C_OBJECTS) $(ASM_OBJECTS)
DEPENDENCIES := $(C_OBJECTS:.o=.d)

# Default target
.DEFAULT_GOAL := all

.PHONY: all firmware elf bin hex size disassemble clean help

# Build all firmware outputs
all: firmware

firmware: $(ELF) $(BIN) $(HEX)
	@printf "\n[SUCCESS] Firmware build completed.\n"
	@printf "[OUTPUT] %s\n" "$(ELF)"
	@printf "[OUTPUT] %s\n" "$(BIN)"
	@printf "[OUTPUT] %s\n\n" "$(HEX)"

# Create build directory
$(BUILD_DIR):
	@mkdir -p $@

# Create project-local temporary directory
$(TMP_DIR): | $(BUILD_DIR)
	@mkdir -p $@

# Compile C source files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(TMP_DIR)
	@printf "[CC] %s\n" "$<"
	$(CC) $(CFLAGS) -MF $(@:.o=.d) -c $< -o $@

# Assemble startup code
$(BUILD_DIR)/%.o: $(STARTUP_DIR)/%.s | $(TMP_DIR)
	@printf "[AS] %s\n" "$<"
	$(CC) $(ASFLAGS) -c $< -o $@

# Link firmware ELF
$(ELF): $(OBJECTS) $(LINKER_DIR)/linker.ld
	@printf "\n[LD] Linking firmware...\n"
	$(CC) $(LDFLAGS) $(OBJECTS) -lgcc -o $@
	@printf "[SUCCESS] ELF generated.\n"

# Generate raw binary
$(BIN): $(ELF)
	@printf "[BIN] Generating binary image...\n"
	$(OBJCOPY) -O binary $< $@

# Generate Intel HEX
$(HEX): $(ELF)
	@printf "[HEX] Generating Intel HEX image...\n"
	$(OBJCOPY) -O ihex $< $@

# Display ELF size
size: $(ELF)
	@printf "\n[SIZE] Firmware memory usage\n"
	$(SIZE) $(ELF)

# Display firmware disassembly
disassemble: $(ELF)
	@printf "\n[DISASSEMBLY] Firmware instructions\n"
	$(OBJDUMP) -d -S $(ELF)

# Display ELF sections and memory layout
elf: $(ELF)
	@printf "\n[ELF] Firmware sections\n"
	arm-none-eabi-objdump -h $(ELF)

# Explicit output targets
bin: $(BIN)

hex: $(HEX)

# Remove generated build artifacts
clean:
	rm -rf $(BUILD_DIR)
	@printf "[CLEAN] Build artifacts removed.\n"

# Help
help:
	@printf "\nCMSDK GPIO Driver Build System\n\n"
	@printf "  make              Build ELF, BIN and HEX firmware\n"
	@printf "  make firmware     Build all firmware outputs\n"
	@printf "  make elf          Display ELF sections\n"
	@printf "  make bin          Generate binary image\n"
	@printf "  make hex          Generate Intel HEX image\n"
	@printf "  make size         Display firmware size\n"
	@printf "  make disassemble  Display firmware disassembly\n"
	@printf "  make clean        Remove generated files\n"
	@printf "  make help         Display this help\n\n"

# Include automatically generated C dependencies
-include $(DEPENDENCIES)
