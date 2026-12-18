#include "rgb565.h"
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <assert.h>

int main(void) {
    printf("=== Testing RGB565 Bit Packing & Unpacking ===\n");

    // 1) RGB888 and RGB565 interconversion
    uint16_t pure_red   = rgb888_to_rgb565(255, 0, 0);
    uint16_t pure_green = rgb888_to_rgb565(0, 255, 0);
    uint16_t pure_blue  = rgb888_to_rgb565(0, 0, 255);
    uint16_t white      = rgb888_to_rgb565(255, 255, 255);
    uint16_t black      = rgb888_to_rgb565(0, 0, 0);

    assert(pure_red   == 0xF800);
    assert(pure_green == 0x07E0);
    assert(pure_blue  == 0x001F);
    assert(white      == 0xFFFF);
    assert(black      == 0x0000);

    uint8_t r8, g8, b8;
    rgb565_to_rgb888(white, &r8, &g8, &b8);
    assert(r8 == 255 && g8 == 255 && b8 == 255);

    // 2) Individual color setting
    uint16_t custom = black;
    rgb565_set_red(&custom, 31);
    rgb565_set_blue(&custom, 31);
    assert(custom == (pure_red | pure_blue));

    // 3) Create a 256x256 canvas
    const uint16_t width = 256;
    const uint16_t height = 256;
    Canvas *c = canvas_create(width, height);
    assert(c != NULL);

    // Fill background with RGB gradient
    for (uint16_t y = 0; y < height; y++) {
        for (uint16_t x = 0; x < width; x++) {
            uint16_t grad = rgb888_to_rgb565((uint8_t)x, (uint8_t)y, 128);
            canvas_set_pixel(c, x, y, grad);
        }
    }

    canvas_fill_rect(c, 30, 30, 80, 80, pure_red);
    canvas_fill_rect(c, 70, 70, 80, 80, pure_green);
    canvas_fill_rect(c, 110, 110, 80, 80, pure_blue);
    canvas_fill_rect(c, 210, 210, 100, 100, white);

    assert(canvas_get_pixel(c, 35, 35) == pure_red);
    assert(canvas_get_pixel(c, 255, 255) == white);

    // 4) Test binary save and load
    const char *bin_file = "canvas_backup.bin";
    assert(canvas_save_bin(c, bin_file) == true);

    Canvas *loaded = canvas_load_bin(bin_file);
    assert(loaded != NULL);
    assert(loaded->width == width && loaded->height == height);
    assert(canvas_get_pixel(loaded, 75, 75) == pure_green);

    // 5) Export loaded canvas to PPM image
    const char *ppm_file = "output.ppm";
    assert(canvas_export_ppm(loaded, ppm_file) == true);

    // 6) Deleting canvas
    canvas_destroy(c);
    canvas_destroy(loaded);

    printf("\nOpen '%s' in an image viewer to see your canvas.\n", ppm_file);
    return 0;
}
