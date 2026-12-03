#pragma once
#include "shader.h"

typedef struct {
    Shader   base;
    Vec3     light_dir;     // world space, pointing toward the light
    Vec3     color;
    int      levels;        // number of brightness bands (3-5 looks good)
    float    ambient;       // darkest band, 0..1
    float    intensity[3];  // per-triangle
} ToonShader;

ToonShader toon_shader(Vec3 light_dir, Vec3 color, int levels);