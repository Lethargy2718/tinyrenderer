#pragma once

#include "tgaimage.h"
#include "stdbool.h"

typedef struct {
    int w, h;
    float *data;
} ZBuffer;

bool zbuffer_init(ZBuffer *zb, int w, int h);
void zbuffer_free(ZBuffer *zb);
void zbuffer_to_image(const ZBuffer *zb, TGAImage *out);
void zbuffer_clear(ZBuffer *zb);

// returns true if incoming z is closer than what's stored and updates the buffer
static inline bool zbuffer_test(const ZBuffer *zb, int x, int y, float z) {
    return z > zb->data[y * zb->w + x];
}

// stores z as the new depth
static inline void zbuffer_write(ZBuffer *zb, int x, int y, float z) {
    zb->data[y * zb->w + x] = z;
}

