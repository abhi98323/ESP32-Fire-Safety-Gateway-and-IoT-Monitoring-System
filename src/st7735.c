#include "st7735.h"
#include "config.h"
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <ctype.h>
#include "driver/spi_master.h"
#include "driver/gpio.h"
#include "esp_heap_caps.h"
#include "esp_attr.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static spi_device_handle_t spi;
static uint16_t *fb;

// DC pin: 0 = command, 1 = data (set just before each SPI transaction)
static void IRAM_ATTR pre_cb(spi_transaction_t *t) {
    gpio_set_level(TFT_DC, (int)(intptr_t)t->user);
}

static void tx(const void *data, int len, int is_data) {
    if (len <= 0) return;
    spi_transaction_t t;
    memset(&t, 0, sizeof(t));
    t.length = (size_t)len * 8;
    t.tx_buffer = data;
    t.user = (void *)(intptr_t)is_data;
    spi_device_polling_transmit(spi, &t);
}
static void cmd(uint8_t c, const uint8_t *d, int n) {
    tx(&c, 1, 0);
    if (n) tx(d, n, 1);
}
#define CMD(c, ...) do { const uint8_t _d[] = {__VA_ARGS__}; cmd(c, _d, sizeof(_d)); } while (0)
#define DELAY(ms)   vTaskDelay(pdMS_TO_TICKS(ms))

bool st7735_init(void) {
    gpio_config_t io = {
        .pin_bit_mask = (1ULL << TFT_DC) | (1ULL << TFT_RST),
        .mode = GPIO_MODE_OUTPUT,
    };
    gpio_config(&io);

    spi_bus_config_t bus = {
        .mosi_io_num = TFT_MOSI, .miso_io_num = -1, .sclk_io_num = TFT_SCK,
        .quadwp_io_num = -1, .quadhd_io_num = -1,
        .max_transfer_sz = TFT_W * TFT_H * 2,
    };
    if (spi_bus_initialize(SPI3_HOST, &bus, SPI_DMA_CH_AUTO) != ESP_OK) return false;

    spi_device_interface_config_t dev = {
        .clock_speed_hz = 20 * 1000 * 1000, .mode = 0,
        .spics_io_num = TFT_CS, .queue_size = 2, .pre_cb = pre_cb,
    };
    if (spi_bus_add_device(SPI3_HOST, &dev, &spi) != ESP_OK) return false;

    fb = heap_caps_malloc(TFT_W * TFT_H * 2, MALLOC_CAP_DMA);
    if (!fb) return false;

    gpio_set_level(TFT_RST, 0); DELAY(20);
    gpio_set_level(TFT_RST, 1); DELAY(150);

    cmd(0x01, NULL, 0); DELAY(150);                // software reset
    cmd(0x11, NULL, 0); DELAY(150);                // sleep out
    CMD(0xB1, 0x01, 0x2C, 0x2D);                   // frame rate control
    CMD(0xB2, 0x01, 0x2C, 0x2D);
    CMD(0xB3, 0x01, 0x2C, 0x2D, 0x01, 0x2C, 0x2D);
    CMD(0xB4, 0x07);                               // inversion control
    CMD(0xC0, 0xA2, 0x02, 0x84);                   // power control
    CMD(0xC1, 0xC5);
    CMD(0xC2, 0x0A, 0x00);
    CMD(0xC3, 0x8A, 0x2A);
    CMD(0xC4, 0x8A, 0xEE);
    CMD(0xC5, 0x0E);                               // VCOM
    cmd(0x20, NULL, 0);                            // inversion off
    CMD(0x36, TFT_MADCTL);                         // rotation + color order
    CMD(0x3A, 0x05);                               // 16-bit color
    CMD(0xE0, 0x02, 0x1C, 0x07, 0x12, 0x37, 0x32, 0x29, 0x2D, 0x29, 0x25, 0x2B, 0x39, 0x00, 0x01, 0x03, 0x10);
    CMD(0xE1, 0x03, 0x1D, 0x07, 0x06, 0x2E, 0x2C, 0x29, 0x2D, 0x2E, 0x2E, 0x37, 0x3F, 0x00, 0x00, 0x02, 0x10);
    cmd(0x13, NULL, 0); DELAY(10);                 // normal display mode
    cmd(0x29, NULL, 0); DELAY(100);                // display on

    gfx_clear(C_BLACK);
    st7735_flush();
    return true;
}

void st7735_flush(void) {
    if (!fb) return;
    CMD(0x2A, 0x00, 0x00, (TFT_W - 1) >> 8, (TFT_W - 1) & 0xFF);   // column range
    CMD(0x2B, 0x00, 0x00, (TFT_H - 1) >> 8, (TFT_H - 1) & 0xFF);   // row range
    cmd(0x2C, NULL, 0);                                             // memory write
    tx(fb, TFT_W * TFT_H * 2, 1);
}

// ---------- drawing (colors are native RGB565, stored byte-swapped for SPI) ----------
static inline void px(int x, int y, uint16_t c) {
    if (x < 0 || y < 0 || x >= TFT_W || y >= TFT_H) return;
    fb[y * TFT_W + x] = __builtin_bswap16(c);
}
void gfx_clear(uint16_t c) { if (fb) for (int i = 0; i < TFT_W * TFT_H; i++) fb[i] = __builtin_bswap16(c); }
void gfx_fill_rect(int x, int y, int w, int h, uint16_t c) {
    if (!fb) return;
    for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) px(x + i, y + j, c);
}
void gfx_hline(int x, int y, int w, uint16_t c) { gfx_fill_rect(x, y, w, 1, c); }
void gfx_rect(int x, int y, int w, int h, uint16_t c) {
    gfx_fill_rect(x, y, w, 1, c);          gfx_fill_rect(x, y + h - 1, w, 1, c);
    gfx_fill_rect(x, y, 1, h, c);          gfx_fill_rect(x + w - 1, y, 1, h, c);
}
void gfx_line(int x0, int y0, int x1, int y1, uint16_t c) {   // Bresenham
    int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
    int dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
    int err = dx + dy;
    for (;;) {
        px(x0, y0, c);
        if (x0 == x1 && y0 == y1) break;
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

// 5x7 font, columns, LSB = top row. Uppercase letters, digits and a few symbols only.
static const char FONT_CHARS[] = " %-./0123456789:ABCDEFGHIJKLMNOPQRSTUVWXYZ!";
static const uint8_t FONT[][5] = {
    {0x00,0x00,0x00,0x00,0x00}, {0x23,0x13,0x08,0x64,0x62}, {0x08,0x08,0x08,0x08,0x08},
    {0x00,0x60,0x60,0x00,0x00}, {0x20,0x10,0x08,0x04,0x02},
    {0x3E,0x51,0x49,0x45,0x3E}, {0x00,0x42,0x7F,0x40,0x00}, {0x42,0x61,0x51,0x49,0x46},
    {0x21,0x41,0x45,0x4B,0x31}, {0x18,0x14,0x12,0x7F,0x10}, {0x27,0x45,0x45,0x45,0x39},
    {0x3C,0x4A,0x49,0x49,0x30}, {0x01,0x71,0x09,0x05,0x03}, {0x36,0x49,0x49,0x49,0x36},
    {0x06,0x49,0x49,0x29,0x1E},
    {0x00,0x36,0x36,0x00,0x00},
    {0x7E,0x11,0x11,0x11,0x7E}, {0x7F,0x49,0x49,0x49,0x36}, {0x3E,0x41,0x41,0x41,0x22},
    {0x7F,0x41,0x41,0x22,0x1C}, {0x7F,0x49,0x49,0x49,0x41}, {0x7F,0x09,0x09,0x09,0x01},
    {0x3E,0x41,0x49,0x49,0x7A}, {0x7F,0x08,0x08,0x08,0x7F}, {0x00,0x41,0x7F,0x41,0x00},
    {0x20,0x40,0x41,0x3F,0x01}, {0x7F,0x08,0x14,0x22,0x41}, {0x7F,0x40,0x40,0x40,0x40},
    {0x7F,0x02,0x0C,0x02,0x7F}, {0x7F,0x04,0x08,0x10,0x7F}, {0x3E,0x41,0x41,0x41,0x3E},
    {0x7F,0x09,0x09,0x09,0x06}, {0x3E,0x41,0x51,0x21,0x5E}, {0x7F,0x09,0x19,0x29,0x46},
    {0x46,0x49,0x49,0x49,0x31}, {0x01,0x01,0x7F,0x01,0x01}, {0x3F,0x40,0x40,0x40,0x3F},
    {0x1F,0x20,0x40,0x20,0x1F}, {0x3F,0x40,0x38,0x40,0x3F}, {0x63,0x14,0x08,0x14,0x63},
    {0x07,0x08,0x70,0x08,0x07}, {0x61,0x51,0x49,0x45,0x43},
    {0x00,0x00,0x5F,0x00,0x00},
};

void gfx_text(int x, int y, int size, uint16_t c, const char *s) {
    for (; *s; s++) {
        const char *p = strchr(FONT_CHARS, toupper((unsigned char)*s));
        int idx = p ? (int)(p - FONT_CHARS) : 0;
        for (int col = 0; col < 5; col++) {
            uint8_t bits = FONT[idx][col];
            for (int row = 0; row < 7; row++)
                if (bits & (1 << row)) gfx_fill_rect(x + col * size, y + row * size, size, size, c);
        }
        x += 6 * size;
    }
}
void gfx_printf(int x, int y, int size, uint16_t c, const char *fmt, ...) {
    char buf[64];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    gfx_text(x, y, size, c, buf);
}