#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "vec.h"

// 0xAARRGGBB pixels, stored top-down
// y = 0 is the bottom row
typedef struct {
    int w, h;
    uint32_t *pixels;
} Framebuffer;

bool fb_init(Framebuffer *fb, int w, int h);
void fb_free(Framebuffer *fb);

static inline void fb_copy(Framebuffer *dst, const Framebuffer *src) {
    memcpy(dst->pixels, src->pixels, (size_t)src->w * src->h * sizeof(uint32_t));
}

// linear float RGB (0..1) -> packed pixel, clamped
static inline uint32_t fb_pack(Vec3 c) {
    float r = c.x < 0 ? 0 : (c.x > 1 ? 1 : c.x);
    float g = c.y < 0 ? 0 : (c.y > 1 ? 1 : c.y);
    float b = c.z < 0 ? 0 : (c.z > 1 ? 1 : c.z);
    return 0xFF000000u
         | ((uint32_t)(r * 255.0f + 0.5f) << 16)
         | ((uint32_t)(g * 255.0f + 0.5f) << 8)
         |  (uint32_t)(b * 255.0f + 0.5f);
}

// not bounds-checked
static inline void fb_put(Framebuffer *fb, int x, int y, uint32_t px) {
    fb->pixels[(size_t)(fb->h - 1 - y) * fb->w + x] = px;
}

// bounds-checked
static inline void fb_set(Framebuffer *fb, int x, int y, uint32_t px) {
    if ((unsigned)x < (unsigned)fb->w && (unsigned)y < (unsigned)fb->h)
        fb_put(fb, x, y, px);
}