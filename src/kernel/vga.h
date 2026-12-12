// src/kernel/vga.h

#include <stdint.h>
#include "boot.h"

// coordinate-dependent draw functions
void vga_init(Framebuffer* fb);
void put_pixel(int x, int y, uint32_t color);
void draw_rect(int p1x, int p1y, int p2x, int p2y, uint32_t color);
void putc_xy(int x, int y, char c, uint32_t color);
void puts_xy(int x, int y, const char* str, uint32_t color);

void clear_screen(uint32_t color);
void putc(char c);
void puts(const char* s);
