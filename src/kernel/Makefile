# src/kernel/Makefile

BUILD_DIR ?= build

ASM = nasm
ASFLAGS = -f elf64

CC = gcc
CFLAGS = -m64 -g -ffreestanding -nostdlib -I. -Ivendor/printf \
		 -Werror -fno-pie -fno-stack-protector -mno-red-zone -std=c99

LD = ld
LDFLAGS = -T linker.ld -nostdlib

# Source files
HEADERS_C   := $(shell find . -type f -name "*.h")
HEADERS_ASM := $(shell find . -type f -name "*.inc")

SOURCES_C   := $(shell find . -type f -name "*.c")
SOURCES_ASM := $(shell find . -type f -name "*.asm")

SOURCES_C   := $(patsubst ./%,%,$(SOURCES_C))
SOURCES_ASM := $(patsubst ./%,%,$(SOURCES_ASM))

# Object files
OBJECTS_C   := $(patsubst %.c,$(BUILD_DIR)/kernel/c/%.obj,$(SOURCES_C))
OBJECTS_ASM := $(patsubst %.asm,$(BUILD_DIR)/kernel/asm/%.obj,$(SOURCES_ASM))

OUTPUT = $(BUILD_DIR)/KERNEL.BIN

.PHONY: all kernel clean

all: kernel

kernel: $(OUTPUT)

# Link kernel
$(OUTPUT): $(OBJECTS_ASM) $(OBJECTS_C) linker.ld
	mkdir -p $(dir $@)
	$(LD) $(LDFLAGS) -Map=$(BUILD_DIR)/kernel.map -o $@ $(OBJECTS_ASM) $(OBJECTS_C)

# Compile C
$(BUILD_DIR)/kernel/c/%.obj: %.c $(HEADERS_C)
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Compile Assembly
$(BUILD_DIR)/kernel/asm/%.obj: %.asm $(HEADERS_ASM)
	mkdir -p $(dir $@)
	$(ASM) $(ASFLAGS) $< -o $@

clean:
	rm -rf $(BUILD_DIR)
