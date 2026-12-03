#pragma once

#include "tgaimage.h"
#include "model.h"
#include "triangle.h"
#include "zbuffer.h"
#include "transform.h"
#include "shader.h"

void draw_wireframe(const Model *model, TGAImage *fb, const Camera *cam, Mat4 model_matrix, TGAColor c);
void draw_vertices(const Model *model, TGAImage *framebuffer, const TGAColor vertex_color, const Camera *cam, Mat4 model_matrix);
void draw_gradient_background(TGAImage *framebuffer, const TGAColor color1, const TGAColor color2);
void draw_model(const Model *model, Mat4 model_matrix, const Camera *cam, Shader *shader, TGAImage *fb, ZBuffer *zb);