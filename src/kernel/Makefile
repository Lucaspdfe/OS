# src/kernel/Makefile

BUILD_DIR ?= build

ASM = nasm
ASFLAGS = -f bin

OUTPUT = $(BUILD_DIR)/KERNEL.BIN

.PHONY: all kernel clean
all: kernel

kernel: $(OUTPUT)
$(OUTPUT): entry.asm
	mkdir -p $(BUILD_DIR)
	$(ASM) $(ASFLAGS) $< -o $@

clean:
	rm -rf $(BUILD_DIR)
