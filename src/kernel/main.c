// src/kernel/main.c

#include <stdint.h>
#include "boot.h"
#include "vga.h"

static void print_dec(uint64_t value) {
    char buffer[21];
    int i = 0;

    if (value == 0) {
        puts("0");
        return;
    }

    while (value > 0) {
        buffer[i++] = '0' + (value % 10);
        value /= 10;
    }

    while (i > 0) {
        putc(buffer[--i]);
    }
}

void main(BOOT_INFO* info) {
    vga_init(&info->framebuffer);
    clear_screen(0x00000000);

    puts("UEFI Memory Map\n");
    puts("==============================\n\n");

    puts("Entries: ");
    print_dec(info->MemoryMapSize / info->DescriptorSize);
    puts("\n");

    uint8_t* map = (uint8_t*)info->MemoryMap;

    uint64_t count = info->MemoryMapSize / info->DescriptorSize;
    uint64_t total_pages = 0;
    uint64_t total_conventional_entries = 0;

    for (uint64_t i = 0; i < count; i++) {
        EFI_MEMORY_DESCRIPTOR* desc =
            (EFI_MEMORY_DESCRIPTOR*)(map + i * info->DescriptorSize);
        if (desc->Type == 7) { // if conventional memory
            total_pages += desc->NumberOfPages;
            total_conventional_entries++;
        }
    }

    puts("Total conventional memory: ");
    print_dec(total_conventional_entries);
    puts(" entries, ");
    print_dec(total_pages);
    puts(" pages, ");
    print_dec(total_pages * 4096);
    puts(" bytes (");
    print_dec(total_pages / 256);
    puts(" MiB)\n");
}
