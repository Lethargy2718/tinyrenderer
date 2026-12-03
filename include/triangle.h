#pragma once

#include "framebuffer.h"
#include "vec.h"
#include "mat.h"
#include "zbuffer.h"

#include "shader.h"

typedef struct {
    Vec3 v0;
    Vec3 v1;
    Vec3 v2;
} Triangle;

void rasterize(const Vec4 clip[3], const Shader *shader, const Mat4 *viewport, ZBuffer *zb, Framebuffer *img);