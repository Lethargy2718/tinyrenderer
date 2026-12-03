#pragma once

#include <stdint.h>
#include "framebuffer.h"
#include "model.h"
#include "triangle.h"
#include "zbuffer.h"
#include "transform.h"
#include "shader.h"

void draw_wireframe(const Model *model, Framebuffer *fb, const Camera *cam, Mat4 model_matrix, uint32_t color);
void draw_vertices(const Model *model, Framebuffer *fb, uint32_t color, const Camera *cam, Mat4 model_matrix);
void draw_gradient_background(Framebuffer *fb, Vec3 outer, Vec3 center);
void draw_model(const Model *model, Mat4 model_matrix, const Camera *cam, Shader *shader, Framebuffer *fb, ZBuffer *zb);