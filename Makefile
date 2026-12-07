
BUILD_DIR ?= build

IMG = $(BUILD_DIR)/img.raw
IMG_SIZE = 64M

BOOT = $(BUILD_DIR)/BOOTX64.EFI
KERNEL = $(BUILD_DIR)/KERNEL.BIN

KERNEL_DEPS := $(shell find src/kernel -type f \( \
	-name "*.c" -o \
	-name "*.h" -o \
	-name "*.asm" -o \
	-name "*.inc" -o \
	-name "*.ld" -o \
	-name "Makefile" \))

BOOT_DEPS := $(shell find src/boot -type f \( \
	-name "*.c" -o \
	-name "*.h" -o \
	-name "Makefile" \))

.PHONY: all bootloader kernel image clean
all: image

# Disk image
image: $(IMG)
$(IMG): $(BOOT) $(KERNEL)
	mkdir -p $(dir $@)
	truncate -s $(IMG_SIZE) $@
	mkfs.fat -F 16 $@
	mmd -i $@ ::EFI
	mmd -i $@ ::EFI/BOOT
	mcopy -i $@ $(BOOT) ::EFI/BOOT/BOOTX64.EFI
	mcopy -i $@ $(KERNEL) ::EFI/KERNEL.BIN

# Kernel
kernel: $(KERNEL)
$(KERNEL): $(KERNEL_DEPS)
	$(MAKE) -C src/kernel/ BUILD_DIR=$(abspath $(BUILD_DIR))

# Bootloader
bootloader: $(BOOT)
$(BOOT): $(BOOT_DEPS)
	$(MAKE) -C src/boot/ BUILD_DIR=$(abspath $(BUILD_DIR))

# Clean
clean:
	rm -rf $(BUILD_DIR)
