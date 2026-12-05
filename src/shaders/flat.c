#include <stdlib.h>

#include "shaders/flat.h"
#include "vertex.h"
#include "color.h"

static void flat_face(Shader *base, const DrawCtx *ctx, int face, const Vertex tri[3]) {
    (void)ctx; (void)tri;
    srand(face);
    ((FlatShader *)base)->color = random_color();
}

static bool flat_fragment(const Shader *self, const DrawCtx *ctx, Varying in, Vec3 *out) {
    (void)ctx; (void)in;
    *out = ((const FlatShader *)self)->color;
    return false;
}

static VertexOut flat_vertex(Shader *base, const DrawCtx *ctx, Vertex v) {
    (void)base;
    return default_vertex(ctx, v);
}

FlatShader flat_shader(Vec3 color) {
    return (FlatShader){
        .base  = {
            .interp     = INTERP_FLAT,
            .vertex     = flat_vertex,
            .fragment   = flat_fragment
        },
        .color = color,
    };
}

FlatShader flat_shader_random(void) {
    FlatShader s = flat_shader((Vec3){0, 0, 0});
    s.base.face = flat_face;
    return s;
}