// src/kernel/main.c

#include <stdint.h>
#include "boot.h"

void main(BOOT_INFO* info) {
    uint32_t* framebuffer = (uint32_t*)info->FrameBufferBase;

    // clears the screen white
    for (uint64_t i = 0; i < info->FrameBufferSize / 4; i++) {
        framebuffer[i] = 0x00FFFFFF;
    }
}
