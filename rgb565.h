#ifndef RGB565_H
#define RGB565_H

#include <stdint.h>
#include <stdbool.h>

uint16_t rgb565_pack(uint8_t r5, uint8_t g6, uint8_t b5);
uint16_t rgb888_to_rgb565(uint8_t r8, uint8_t g8, uint8_t b8);
void rgb565_unpack(uint16_t color, uint8_t *r8, uint8_t *g8, uint8_t *b8);
void rgb565_to_rgb888(uint16_t pixel, uint8_t *r8, uint8_t *g8, uint8_t *b8);
void rgb565_set_red(uint16_t *color, uint8_t r5);
void rgb565_set_green(uint16_t *color, uint8_t g6);
void rgb565_set_blue(uint16_t *color, uint8_t b5);

typedef struct {
    uint16_t width;
    uint16_t height;
    uint16_t *pixels;
} Canvas;

Canvas *canvas_create(uint16_t width, uint16_t height);
void canvas_destroy(Canvas *c);

void canvas_clear(Canvas *c, uint16_t color);
void canvas_set_pixel(Canvas *c, uint16_t x, uint16_t y, uint16_t color);
uint16_t canvas_get_pixel(const Canvas *c, uint16_t x, uint16_t y);
void canvas_fill_rect(Canvas *c, uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);

bool canvas_save_bin(const Canvas *c, const char *filename);
Canvas *canvas_load_bin(const char *filename);
bool canvas_export_ppm(const Canvas *c, const char *filename);

#endif