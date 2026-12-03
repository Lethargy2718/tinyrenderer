#pragma once

#include <stdint.h>
#include "vec.h"

#define COLOR_BLACK   ((Vec3){0.0f, 0.0f, 0.0f})
#define COLOR_WHITE   ((Vec3){1.0f, 1.0f, 1.0f})
#define COLOR_RED     ((Vec3){1.0f, 0.0f, 0.0f})
#define COLOR_GREEN   ((Vec3){0.0f, 1.0f, 0.0f})
#define COLOR_BLUE    ((Vec3){0.0f, 0.0f, 1.0f})

// Colors in the renderer are linear float RGB stored in a Vec3 (x=R, y=G, z=B, 0..1).
// They are only packed into 0xAARRGGBB at the framebuffer boundary (fb_pack).

// (0..255) -> (0..1)
static inline Vec3 color_rgb8(uint8_t r, uint8_t g, uint8_t b) {
    return (Vec3){ r / 255.0f, g / 255.0f, b / 255.0f };
}

// Random linear RGB color (0..1)
Vec3 random_color(void);