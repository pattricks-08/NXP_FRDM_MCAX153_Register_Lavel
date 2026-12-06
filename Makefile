# ==========================================
# FRDM-MCXA153 Bare-Metal Makefile
# ==========================================

SDK := $(HOME)/RVCE/NXP/frdm_mcxa153/mcuxsdk
DEV := $(SDK)/devices/MCX/MCXA/MCXA153

TOOLCHAIN := $(HOME)/.mcuxpressotools/arm-gnu-toolchain-14.2.rel1-x86_64-arm-none-eabi/bin

CC      := $(TOOLCHAIN)/arm-none-eabi-gcc
OBJCOPY := $(TOOLCHAIN)/arm-none-eabi-objcopy

TARGET := build/firmware

# CPU configuration
CFLAGS := -mcpu=cortex-m33+nodsp \
          -mthumb \
          -mfloat-abi=soft \
          -O0 -g \
          -ffreestanding \
          -fno-builtin \
          -ffunction-sections \
          -fdata-sections \
          -DCPU_MCXA153VLH \
          -D__START=main \
          -D__STARTUP_CLEAR_BSS

# Header directories
INCLUDES := -Iheader \
            -I$(DEV) \
            -I$(SDK)/devices/MCX/MCXA \
            -I$(SDK)/devices/MCX/MCXA/periph \
            -I$(SDK)/arch/arm/CMSIS/Core/Include

# Linker configuration
LDFLAGS := -T$(DEV)/gcc/MCXA153_flash.ld \
           -nostdlib \
           -Wl,--gc-sections \
           -Wl,-Map=$(TARGET).map

# Application source files
SOURCES := main.c

# NXP startup and system initialization
NXP_SOURCES := $(DEV)/system_MCXA153.c \
               $(DEV)/gcc/startup_MCXA153.S

.PHONY: all clean

all: $(TARGET).elf $(TARGET).bin

build:
	mkdir -p build

$(TARGET).elf: $(SOURCES) $(NXP_SOURCES) header/frdm153.h | build
	$(CC) $(CFLAGS) $(INCLUDES) $(LDFLAGS) \
	-o $@ $(SOURCES) $(NXP_SOURCES) -lgcc

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

clean:
	rm -rf build
