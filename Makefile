BUILD_DIR=build

IMG=$(BUILD_DIR)/img.raw
IMG_SIZE=64M

BOOT=$(BUILD_DIR)/BOOTX64.EFI
KERNEL=$(BUILD_DIR)/KERNEL.BIN

.PHONY: all bootloader kernel image clean
all: image

image: $(IMG)
$(IMG): $(BOOT) $(KERNEL)
	truncate -s $(IMG_SIZE) $@
	mkfs.fat -F 16 $@
	mmd -i $@ ::EFI
	mmd -i $@ ::EFI/BOOT
	mcopy -i $@ $(BOOT) ::EFI/BOOT/BOOTX64.EFI
	mcopy -i $@ $(KERNEL) ::EFI/KERNEL.BIN

kernel: $(KERNEL)
$(KERNEL): src/kernel/entry.asm
	$(MAKE) -C src/kernel/ BUILD_DIR=$(abspath $(BUILD_DIR))

bootloader: $(BOOT)
$(BOOT): $(wildcard src/boot/*.c) $(shell find src/boot/vendor/uefi-headers/Include -type f)
	$(MAKE) -C src/boot/ BUILD_DIR=$(abspath $(BUILD_DIR))

clean: 
	rm -rf $(BUILD_DIR)
