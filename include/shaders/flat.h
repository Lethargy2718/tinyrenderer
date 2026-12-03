#pragma once
#include "shader.h"

typedef struct {
    Shader   base;
    TGAColor color;
} FlatShader;

FlatShader flat_shader(TGAColor color);
FlatShader flat_shader_random(void);