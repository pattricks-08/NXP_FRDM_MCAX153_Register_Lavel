
TOOLCHAIN :=
CC      := $(TOOLCHAIN)arm-none-eabi-gcc
OBJCOPY := $(TOOLCHAIN)arm-none-eabi-objcopy
SIZE    := $(TOOLCHAIN)arm-none-eabi-size

BUILD  := build
TARGET := $(BUILD)/firmware

SRCS := $(wildcard src/*.c) $(wildcard drivers/*.c) $(wildcard startup/*.c)
OBJS := $(patsubst %.c,$(BUILD)/%.o,$(SRCS))

LINKSERVER ?= /usr/local/LinkServer_26.9.130/LinkServer
DEVICE := MCXA153:FRDM-MCXA153

CFLAGS := -mcpu=cortex-m33+nodsp -mthumb -mfloat-abi=soft \
          -O0 -g -Wall -ffreestanding \
          -ffunction-sections -fdata-sections \
          -Iheader -Idrivers -MMD -MP

LDFLAGS := -T linker/linker.ld -nostdlib -Wl,--gc-sections \
           -Wl,-Map=$(TARGET).map

.PHONY: all clean flash

all: $(TARGET).elf $(TARGET).bin
	$(SIZE) $(TARGET).elf

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET).elf: $(OBJS) linker/linker.ld
	$(CC) $(CFLAGS) $(LDFLAGS) $(OBJS) -o $@

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

clean:
	rm -rf $(BUILD)

# Fill in once the manual command works (see LinkServer flash --help)
flash: all
	LinkServer flash $(DEVICE) load $(TARGET).elf

-include $(OBJS:.o=.d)

