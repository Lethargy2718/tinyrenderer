#pragma once
#include <stdbool.h>
#include "framebuffer.h"

typedef struct {
    int w, h;
    float *data;
} ZBuffer;

bool zbuffer_init(ZBuffer *zb, int w, int h);
void zbuffer_free(ZBuffer *zb);
void zbuffer_clear(ZBuffer *zb);
void zbuffer_to_fb(const ZBuffer *zb, Framebuffer *out);

// returns true if z is closer than what's stored
static inline bool zbuffer_test(const ZBuffer *zb, int x, int y, float z) {
    return z > zb->data[y * zb->w + x];
}

// stores z as the new depth
static inline void zbuffer_write(ZBuffer *zb, int x, int y, float z) {
    zb->data[y * zb->w + x] = z;
}