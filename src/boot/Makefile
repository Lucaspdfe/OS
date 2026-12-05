# src/boot/Makefile

BUILD_DIR ?= build

CC = gcc
LD = ld

CFLAGS = -m64 \
         -mcmodel=large \
		 -ffreestanding \
         -fno-stack-protector \
         -fno-pic \
         -mno-red-zone \
         -fshort-wchar \
         -fno-ident \
         -Wall -Wextra -Werror \
		 -mabi=ms \
         -Ivendor/uefi-headers/Include

LDFLAGS = -mi386pep \
          --subsystem 10 \
          -e efi_main

SOURCES = $(wildcard *.c)
OBJECTS = $(patsubst %.c,$(BUILD_DIR)/%.o,$(SOURCES))

OUTPUT = $(BUILD_DIR)/BOOTX64.EFI

.PHONY: all bootloader clean

all: bootloader

bootloader: $(OUTPUT)

$(BUILD_DIR)/%.o: %.c
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OUTPUT): $(OBJECTS)
	$(LD) $(LDFLAGS) -o $@ $^

clean:
	rm -rf $(BUILD_DIR)