TARGET    := firmware
BUILD_DIR := build

#######################################
# Toolchain
#######################################
PREFIX  := arm-none-eabi-
CC      := $(PREFIX)gcc
AS      := $(PREFIX)gcc
OBJCOPY := $(PREFIX)objcopy
OBJDUMP := $(PREFIX)objdump
SIZE    := $(PREFIX)size

#######################################
# Device / CPU
#######################################
CPU  := -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16
DEFS := -DSTM32F405xx

#######################################
# Paths
#######################################
CMSIS_CORE_INC   := cmsis/Include
CMSIS_DEVICE_INC := cmsis/Device/ST/STM32F4xx/Include

INCLUDES := \
	-I$(CMSIS_CORE_INC) \
	-I$(CMSIS_DEVICE_INC) \
	-Iinc

#######################################
# Sources
#######################################
C_SOURCES   := $(wildcard src/*.c)
ASM_SOURCES := startup/startup_stm32f405xx.s

#######################################
# Flags
#######################################
CFLAGS := $(CPU) $(DEFS) $(INCLUDES) \
	-std=c11 \
	-Wall -Wextra -Wshadow -Wundef \
	-ffunction-sections -fdata-sections \
	-g3 -O0 \
	-MMD -MP \
	-DHSE_VALUE=12000000

ASFLAGS := $(CPU) $(DEFS) $(INCLUDES) \
	-x assembler-with-cpp \
	-MMD -MP

LDSCRIPT := ldscripts/STM32F405RG.ld

LDFLAGS := $(CPU) \
	-T$(LDSCRIPT) \
	--specs=nosys.specs \
	-Wl,-Map=$(BUILD_DIR)/$(TARGET).map,--gc-sections \
	-nostartfiles

#######################################
# Derived files
#######################################
C_OBJS   := $(patsubst src/%.c,   $(BUILD_DIR)/%.o, $(C_SOURCES))
ASM_OBJS := $(patsubst startup/%.s, $(BUILD_DIR)/%.o, $(ASM_SOURCES))
OBJS     := $(C_OBJS) $(ASM_OBJS)
DEPS     := $(OBJS:.o=.d)

#######################################
# Default target
#######################################
all: $(BUILD_DIR)/$(TARGET).elf $(BUILD_DIR)/$(TARGET).bin $(BUILD_DIR)/$(TARGET).hex

#######################################
# Link
#######################################
$(BUILD_DIR)/$(TARGET).elf: $(OBJS) $(LDSCRIPT)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(OBJS) $(LDFLAGS) -o $@
	$(SIZE) $@

#######################################
# Binary / hex
#######################################
$(BUILD_DIR)/$(TARGET).bin: $(BUILD_DIR)/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@

$(BUILD_DIR)/$(TARGET).hex: $(BUILD_DIR)/$(TARGET).elf
	$(OBJCOPY) -O ihex $< $@

#######################################
# Compile C
#######################################
$(BUILD_DIR)/%.o: src/%.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

#######################################
# Assemble startup
#######################################
$(BUILD_DIR)/%.o: startup/%.s
	@mkdir -p $(BUILD_DIR)
	$(AS) $(ASFLAGS) -c $< -o $@

#######################################
# Utility targets
#######################################
clean:
	rm -rf $(BUILD_DIR)

size: $(BUILD_DIR)/$(TARGET).elf
	$(SIZE) $<

disasm: $(BUILD_DIR)/$(TARGET).elf
	$(OBJDUMP) -d $< > $(BUILD_DIR)/$(TARGET).lst

flash: $(BUILD_DIR)/$(TARGET).bin
	sudo dfu-util -a 0 -s 0x08000000:leave -D $<

.PHONY: all clean size disasm flash

-include $(DEPS)
