#include "shaders/gouraud.h"
#include "vertex.h"

// per-vertex lighting, computed once per triangle
static void gouraud_face(Shader *base, const DrawCtx *ctx, int face, const Vertex tri[3]) {
    (void)face;
    GouraudShader *s = (GouraudShader *)base;

    for (int i = 0; i < 3; i++) {
        // normal -> world space (w = 0 ignores translation)
        Vec4 n4 = mat4_mul_vec4(ctx->model_matrix, vec3_to_vec4(tri[i].normal, 0.0f));
        Vec3 n  = vec3_normalize(vec4_to_vec3(n4));

        float d = vec3_dot(n, s->light_dir);
        s->intensity[i] = d > 0.0f ? d : 0.0f;
    }
}

static Vec4 gouraud_vertex(Shader *base, const DrawCtx *ctx, Vertex v) {
    (void)base;
    return default_vertex(ctx, v);
}

static bool gouraud_fragment(const Shader *self, Vec3 bar, Vec3 *out) {
    const GouraudShader *s = (const GouraudShader *)self;

    float i = bar.x * s->intensity[0]
            + bar.y * s->intensity[1]
            + bar.z * s->intensity[2];

    *out = vec3_scale(s->color, i);
    return false;
}

GouraudShader gouraud_shader(Vec3 light_dir, Vec3 color) {
    return (GouraudShader){
        .base = {
            .face     = gouraud_face,
            .vertex   = gouraud_vertex,
            .fragment = gouraud_fragment,
        },
        .light_dir = vec3_normalize(light_dir),
        .color     = color,
    };
}