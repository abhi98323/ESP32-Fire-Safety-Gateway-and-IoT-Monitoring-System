#pragma once
#include <stdint.h>
#include <stdbool.h>

#define C_BLACK   0x0000
#define C_WHITE   0xFFFF
#define C_RED     0xF800
#define C_GREEN   0x07E0
#define C_ORANGE  0xFD20
#define C_CYAN    0x07FF
#define C_GREY    0x8410
#define C_DKGREY  0x4208

bool st7735_init(void);
void st7735_flush(void);                       // send the frame buffer to the screen
void gfx_clear(uint16_t c);
void gfx_fill_rect(int x, int y, int w, int h, uint16_t c);
void gfx_rect(int x, int y, int w, int h, uint16_t c);
void gfx_hline(int x, int y, int w, uint16_t c);
void gfx_line(int x0, int y0, int x1, int y1, uint16_t c);
void gfx_text(int x, int y, int size, uint16_t c, const char *s);   // uppercase font
void gfx_printf(int x, int y, int size, uint16_t c, const char *fmt, ...);