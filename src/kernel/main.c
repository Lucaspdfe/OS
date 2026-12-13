// src/kernel/main.c

#include <stdint.h>
#include "arch/x64/boot.h"
#include "arch/x64/vga.h"
#include "log.h"
#include "arch/x64/com.h"

void main(BOOT_INFO* info) {
    vga_init(&info->framebuffer);
    com_init();
    clear_screen(0x00000000);

    klog("Hello, world!");
    kinfo("Hello, world!");
    kwarn("Hello, world!");
    kerror("Hello, world!");

    klog("UEFI Memory Map");

    klog("Entries: %lu", info->MemoryMapSize / info->DescriptorSize);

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

    klog("Total conventional memory: %lu entries, %lu pages, %lu bytes (%lu MiB)",
        total_conventional_entries,
        total_pages,
        total_pages * 4096,
        total_pages / 256
    );
}
