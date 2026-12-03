#pragma once
#include "shader.h"

typedef struct {
    Shader   base;
    Vec3     light_dir;     // world space, pointing toward the light
    Vec3     color;
    float    intensity[3];  // per-triangle, set in gouraud_face
} GouraudShader;

GouraudShader gouraud_shader(Vec3 light_dir, Vec3 color);