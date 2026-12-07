// src/kernel/boot.h

#ifndef BOOT_INFO_H
#define BOOT_INFO_H

#include <stdint.h>

typedef struct {
    void *MemoryMap;
    uint64_t MemoryMapSize;
    uint64_t DescriptorSize;
    uint32_t DescriptorVersion;

    // Framebuffer
    uint64_t FrameBufferBase;
    uint64_t FrameBufferSize;
    uint32_t HorizontalResolution;
    uint32_t VerticalResolution;
    uint32_t PixelsPerScanLine;
    uint32_t PixelFormat;
} BOOT_INFO;

#endif
