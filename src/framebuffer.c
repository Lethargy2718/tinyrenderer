#include <stdlib.h>
#include "framebuffer.h"

bool fb_init(Framebuffer *fb, int w, int h) {
    fb->w = w; fb->h = h;
    fb->pixels = calloc((size_t)w * h, sizeof(uint32_t));
    return fb->pixels != NULL;
}

void fb_free(Framebuffer *fb) {
    free(fb->pixels);
    fb->pixels = NULL;
}