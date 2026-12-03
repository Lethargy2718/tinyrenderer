#include "shaders/flat.h"
#include "vertex.h"
#include "color.h"

static void flat_face(Shader *base, const DrawCtx *ctx, int face, const Vertex tri[3]) {
    (void)ctx; (void)face; (void)tri;
    ((FlatShader *)base)->color = random_color();
}

static bool flat_fragment(const Shader *self, Vec3 bar, TGAColor *out) {
    (void)bar;
    *out = ((const FlatShader *)self)->color;
    return false;
}

static Vec4 flat_vertex(Shader *base, const DrawCtx *ctx, Vertex v) {
    (void)base;
    return default_vertex(ctx, v);
}

FlatShader flat_shader(TGAColor color) {
    return (FlatShader){
        .base  = { .vertex = flat_vertex, .fragment = flat_fragment },
        .color = color,
    };
}

FlatShader flat_shader_random(void) {
    FlatShader s = flat_shader(tga_color(0, 0, 0, 255, TGA_RGB));
    s.base.face = flat_face;
    return s;
}