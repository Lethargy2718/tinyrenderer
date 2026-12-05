#pragma once
#include "shader.h"

typedef struct {
    Shader      base;
    Vec3        light_dir;      // world space, pointing toward the light
    Vec3        color;
    Vec3        cur_face_color;
    float       shininess;
    float       diffuse_coeff;
    float       specular_coeff;
    float       ambient;
} PhongShader;

PhongShader phong_shader(Vec3 light_dir, Vec3 color, float diffuse_coeff, float specular_coeff, float ambient, float shininess);