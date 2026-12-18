# RGB565 Canvas & Binary PPM Exporter

A lightweight C library for 16-bit **RGB565** pixel manipulation, rendering, raw binary serialization, and **P6 PPM** image export.

![RGB565 Canvas Demo Output](assets/output.png)

## Overview

RGB565 packs a full color pixel into a single 16-bit unsigned integer (`uint16_t`), allocating **5 bits for Red**, **6 bits for Green**, and **5 bits for Blue** (`RRRRR GGGGGG BBBBB`). This library implements bitwise color packing/unpacking, 24-bit RGB888 conversion, a heap-allocated 2D canvas and binary file I/O.

## Features

* **Bitwise Color Manipulation:** Pack, unpack, and modify individual 5-bit and 6-bit RGB channels using bitmasks and shifts.
* **RGB888 Conversion:** Quantize 24-bit RGB888 colors down to 16-bit RGB565 and proportionally scale RGB565 channels back up to full `0–255` 8-bit values.
* **2D Framebuffer Management:** Dynamically allocate and free row-major `uint16_t` pixel buffers (`canvas_create` / `canvas_destroy`).
* **Clipped Drawing Primitives:** Set/read individual pixels and render filled rectangles (`canvas_fill_rect`).
* **Dual File Serialization:**
  * **Raw Binary (`.bin`):** Compact custom format storing `width`, `height`, and raw `uint16_t` pixel data (`canvas_save_bin` / `canvas_load_bin`).
  * **Netpbm P6 (`.ppm`):** Unpacks RGB565 pixels into standard 24-bit binary PPM images viewable in standard image viewers (`canvas_export_ppm`).

## Project Structure

```text
.
├── rgb565.h        # Public data structures and API declarations
├── rgb565.c        # Bit manipulation, canvas, and file I/O implementation
├── main.c          # Test suite and visual demo generator
└── assets/
    └── output.png  # Sample rendered output
```

## Build & Run

Compile using GCC (or Clang) with strict warning flags enabled:

```bash
gcc -Wall -Wextra -Werror main.c rgb565.c -o rgb_demo
./rgb_demo
```

Running `rgb_demo` executes unit assertions across all color and canvas functions, saves `canvas_backup.bin`, reloads it, and exports `output.ppm`.

## API Reference

### Color Operations

| Function | Description |
| :--- | :--- |
| `rgb565_pack(r, g, b)` | Packs 5-bit R, 6-bit G, and 5-bit B values into a `uint16_t`. |
| `rgb565_unpack(pixel, &r, &g, &b)` | Extracts raw 5-bit and 6-bit channel values from a pixel. |
| `rgb888_to_rgb565(r8, g8, b8)` | Converts 8-bit RGB channels (`0–255`) into RGB565. |
| `rgb565_to_rgb888(pixel, &r8, &g8, &b8)` | Scales RGB565 channels back to full 8-bit RGB (`0–255`). |
| `rgb565_set_red / green / blue` | Updates a single color channel in-place via bitmasking. |

### Canvas & File I/O

| Function | Description |
| :--- | :--- |
| `canvas_create(width, height)` | Allocates a `Canvas` struct and `width * height` pixel buffer. |
| `canvas_destroy(c)` | Frees the pixel buffer and `Canvas` struct safely. |
| `canvas_clear(c, color)` | Fills the entire framebuffer with a solid RGB565 color. |
| `canvas_set_pixel / get_pixel` | Bounds-checked single-pixel read and write operations. |
| `canvas_fill_rect(c, x, y, w, h, color)` | Draws a filled rectangle clipped to canvas boundaries. |
| `canvas_save_bin / load_bin` | Serializes and deserializes raw RGB565 canvas state. |
| `canvas_export_ppm(c, filename)` | Exports the canvas as a binary `P6` PPM image file. |
