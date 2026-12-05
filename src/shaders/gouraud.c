#include "shaders/gouraud.h"
#include "vertex.h"

// per-vertex lighting: computed in the vertex stage, interpolated by the rasterizer
static VertexOut gouraud_vertex(Shader *base, const DrawCtx *ctx, Vertex v) {
    const GouraudShader *s = (const GouraudShader *)base;
    VertexOut o = default_vertex(ctx, v);

    float d = vec3_dot(o.vary.normal, s->light_dir);
    o.vary.color = vec3_scale(s->color, d > 0.0f ? d : 0.0f);
    return o;
}

static bool gouraud_fragment(const Shader *self, const DrawCtx *ctx, Varying in, Vec3 *out) {
    (void)self; (void)ctx;
    *out = in.color;
    return false;
}

GouraudShader gouraud_shader(Vec3 light_dir, Vec3 color) {
    return (GouraudShader){
        .base = {
            .vertex     = gouraud_vertex,
            .fragment   = gouraud_fragment,
        },
        .light_dir = vec3_normalize(light_dir),
        .color     = color,
    };
}