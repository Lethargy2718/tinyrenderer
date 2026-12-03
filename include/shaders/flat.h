#pragma once
#include "shader.h"

typedef struct {
    Shader   base;
    Vec3     color;
} FlatShader;

FlatShader flat_shader(Vec3 color);
FlatShader flat_shader_random(void);