#include "rgb565.h"
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>

uint16_t rgb565_pack(uint8_t r, uint8_t g, uint8_t b) {
    return (((uint16_t)(r & 0x1F) << 11) | ((uint16_t)(g & 0x3F) << 5) | (uint16_t)(b & 0x1F));
}

uint16_t rgb888_to_rgb565(uint8_t r8, uint8_t g8, uint8_t b8) {
    return rgb565_pack(r8 >> 3, g8 >> 2, b8 >> 3);
}

void rgb565_unpack(uint16_t pixel, uint8_t *r, uint8_t *g, uint8_t *b) {
    if (r == NULL || g == NULL || b == NULL) return;
    *r = (uint8_t)((pixel >> 11) & 0x1F);
    *g = (uint8_t)((pixel >> 5) & 0x3F);
    *b = (uint8_t)(pixel & 0x1F);
}

void rgb565_to_rgb888(uint16_t pixel, uint8_t *r8, uint8_t *g8, uint8_t *b8) {
    if (r8 == NULL || g8 == NULL || b8 == NULL) return;
    uint8_t r5, g6, b5;
    rgb565_unpack(pixel, &r5, &g6, &b5);

    *r8 = (uint8_t)((r5 * 255 + 15) / 31);
    *g8 = (uint8_t)((g6 * 255 + 31) / 63);
    *b8 = (uint8_t)((b5 * 255 + 15) / 31);
}

void rgb565_set_red(uint16_t *pixel, uint8_t new_r) {
    if (pixel == NULL) return;
    *pixel = (*pixel & ~(0x1FU << 11)) | ((uint16_t)(new_r & 0x1F) << 11);
}

void rgb565_set_green(uint16_t *pixel, uint8_t new_g) {
    if (pixel == NULL) return;
    *pixel = (*pixel & ~(0x3FU << 5)) | ((uint16_t)(new_g & 0x3F) << 5);
}

void rgb565_set_blue(uint16_t *pixel, uint8_t new_b) {
    if (pixel == NULL) return;
    *pixel = (*pixel & ~0x1FU) | (uint16_t)(new_b & 0x1F);
}

Canvas *canvas_create(uint16_t width, uint16_t height) {
    if (!(width > 0 && height > 0)) return NULL;
    Canvas *c = (Canvas *)malloc(sizeof(Canvas));
    uint16_t *pix = (uint16_t *)malloc((size_t)width * height * sizeof(uint16_t));
    if (c == NULL || pix == NULL) {
        free(c);
        free(pix);
        return NULL;
    }
    c->width = width;
    c->height = height;
    c->pixels = pix;
    return c;
}

void canvas_destroy(Canvas *c) {
    if (c == NULL) return;
    free(c->pixels);
    free(c);
}

void canvas_clear(Canvas *c, uint16_t color) {
    if (c == NULL || c->pixels == NULL) return;
    size_t total_pixels = (size_t)c->width * c->height;
    for (size_t i = 0; i < total_pixels; i++) {
        c->pixels[i] = color;
    }
}

void canvas_set_pixel(Canvas *c, uint16_t x, uint16_t y, uint16_t color) {
    if (c == NULL || c->pixels == NULL || x >= c->width || y >= c->height) return;
    c->pixels[(size_t)y * c->width + x] = color;
}

uint16_t canvas_get_pixel(const Canvas *c, uint16_t x, uint16_t y) {
    if (c == NULL || c->pixels == NULL || x >= c->width || y >= c->height) return 0;
    return c->pixels[(size_t)y * c->width + x];
}

void canvas_fill_rect(Canvas *c, uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color) {
    if (c == NULL || c->pixels == NULL || x >= c->width || y >= c->height) return;

    size_t end_x = (size_t)x + w;
    size_t end_y = (size_t)y + h;
    if (end_x > c->width)  end_x = c->width;   /* clip */
    if (end_y > c->height) end_y = c->height;

    for (size_t i = y; i < end_y; i++) {
        for (size_t j = x; j < end_x; j++) {
            c->pixels[i * c->width + j] = color;
        }
    }
}

bool canvas_save_bin(const Canvas *c, const char *filename) {
    if (c == NULL || c->pixels == NULL || filename == NULL) return false;

    FILE *fptr = fopen(filename, "wb");
    if (fptr == NULL) return false;

    size_t total_pixels = (size_t)c->width * c->height;
    if (fwrite(&(c->width), sizeof(uint16_t), 1, fptr) != 1 ||
        fwrite(&(c->height), sizeof(uint16_t), 1, fptr) != 1 ||
        fwrite(c->pixels, sizeof(uint16_t), total_pixels, fptr) != total_pixels) {
        fclose(fptr);
        return false;
    }

    fclose(fptr);
    return true;
}

Canvas *canvas_load_bin(const char *filename) {
    if (filename == NULL) return NULL;

    FILE *fptr = fopen(filename, "rb");
    if (fptr == NULL) return NULL;

    uint16_t width, height;
    if (fread(&width, sizeof(uint16_t), 1, fptr) != 1 ||
        fread(&height, sizeof(uint16_t), 1, fptr) != 1) {
        fclose(fptr);
        return NULL;
    }

    Canvas *c = canvas_create(width, height);
    if (c == NULL) {
        fclose(fptr);
        return NULL;
    }

    size_t total_pixels = (size_t)width * height;
    if (fread(c->pixels, sizeof(uint16_t), total_pixels, fptr) != total_pixels) {
        canvas_destroy(c);
        fclose(fptr);
        return NULL;
    }

    fclose(fptr);
    return c;
}

bool canvas_export_ppm(const Canvas *c, const char *filename) {
    if (c == NULL || c->pixels == NULL || filename == NULL) return false;

    FILE *fptr = fopen(filename, "wb");
    if (fptr == NULL) return false;

    if (fprintf(fptr, "P6\n%u %u\n255\n", c->width, c->height) < 0) {
        fclose(fptr);
        return false;
    }

    uint8_t rgb[3];
    for (uint16_t i = 0; i < c->height; i++) {
        for (uint16_t j = 0; j < c->width; j++) {
            rgb565_to_rgb888(c->pixels[(size_t)i * c->width + j], &rgb[0], &rgb[1], &rgb[2]);

            if (fwrite(rgb, sizeof(uint8_t), 3, fptr) != 3) {
                fclose(fptr);
                return false;
            }
        }
    }

    fclose(fptr);
    return true;
}
