#pragma once

#include <stdint.h>
#include "framebuffer.h"
#include "vec.h"

// Bresenham line in framebuffer pixels (y-up). Clipped per pixel.
void draw_line(Vec3 v1, Vec3 v2, Framebuffer *fb, uint32_t color);