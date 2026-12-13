// src/kernel/vga.c

#include "vga.h"
#include "boot.h"
#include <util/font.h>

Framebuffer* framebuffer;

int fbx, fby;
int fbx_max, fby_max;

void vga_init(Framebuffer* fb) {
    framebuffer = fb;

    fbx = 0;
    fby = 0;

    fbx_max = framebuffer->HorizontalResolution / FONT_WIDTH;
    fby_max = framebuffer->VerticalResolution / FONT_HEIGHT;
}

void put_pixel(int x, int y, uint32_t color) {
    if (x < 0 || y < 0 ||
        x >= framebuffer->HorizontalResolution ||
        y >= framebuffer->VerticalResolution)
        return;

    ((uint32_t*)framebuffer->FrameBufferBase)
        [x + (y * framebuffer->PixelsPerScanLine)] = color;
}

void draw_rect(int p1x, int p1y, int p2x, int p2y, uint32_t color) {
    for (int y = p1y; y <= p2y; y++) {
        for (int x = p1x; x <= p2x; x++) {
            put_pixel(x, y, color);
        }
    }
}

void putc_xy(int x, int y, char c, uint32_t color) {
    for (int row = 0; row < FONT_HEIGHT; row++) {
        uint8_t bits = font_glyphs[(uint8_t)c][row];

        for (int col = 0; col < FONT_WIDTH; col++) {
            if (bits & (0x80 >> col)) {
                put_pixel(x + col, y + row, color);
            }
        }
    }
}

void puts_xy(int x, int y, const char* str, uint32_t color) {
    while (*str) {
        putc_xy(x, y, *str++, color);
        x += FONT_WIDTH;
    }
}

void clear_screen(uint32_t color) {
    // Clear the screen
    for (uint64_t i = 0; i < framebuffer->FrameBufferSize / 4; i++) {
        ((uint32_t*)framebuffer->FrameBufferBase)[i] = color;
    }
}

void scroll_screen(void) {
    uint32_t* fb = (uint32_t*)framebuffer->FrameBufferBase;

    // Move every pixel up by one character row.
    for (uint32_t y = 0; y < framebuffer->VerticalResolution - FONT_HEIGHT; y++) {
        for (uint32_t x = 0; x < framebuffer->PixelsPerScanLine; x++) {
            fb[y * framebuffer->PixelsPerScanLine + x] =
                fb[(y + FONT_HEIGHT) * framebuffer->PixelsPerScanLine + x];
        }
    }

    // Clear the newly exposed bottom row.
    uint32_t bottom = framebuffer->VerticalResolution - FONT_HEIGHT;

    for (uint32_t y = bottom; y < framebuffer->VerticalResolution; y++) {
        for (uint32_t x = 0; x < framebuffer->PixelsPerScanLine; x++) {
            fb[y * framebuffer->PixelsPerScanLine + x] = 0x00000000;
        }
    }
}

void putc_color(char c, uint32_t color) {
    if (c == '\n') {
        fbx = 0;
        fby++;
    } else {
        putc_xy(
            fbx * FONT_WIDTH,
            fby * FONT_HEIGHT,
            c,
            color
        );

        fbx++;

        if (fbx >= fbx_max) {
            fbx = 0;
            fby++;
        }
    }

    if (fby >= fby_max) {
        scroll_screen();
        fby = fby_max - 1;
    }
}

void puts_color(const char* s, uint32_t color) {
    while (*s) {
        putc_color(*s++, color);
    }
}

void putc(char c) {
    putc_color(c, 0x00FFFFFF);
}

void puts(const char* s) {
    while (*s) {
        putc(*s++);
    }
}
