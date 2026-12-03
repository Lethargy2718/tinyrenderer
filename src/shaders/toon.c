#include <math.h>
#include "shaders/toon.h"
#include "vertex.h"

static void toon_face(Shader *base, const DrawCtx *ctx, int face, const Vertex tri[3]) {
    (void)face;
    ToonShader *s = (ToonShader *)base;

    for (int i = 0; i < 3; i++) {
        Vec4 n4 = mat4_mul_vec4(ctx->model_matrix, vec3_to_vec4(tri[i].normal, 0.0f));
        Vec3 n  = vec3_normalize(vec4_to_vec3(n4));
        float d = vec3_dot(n, s->light_dir);
        s->intensity[i] = d > 0.0f ? d : 0.0f;
    }
}

static Vec4 toon_vertex(Shader *base, const DrawCtx *ctx, Vertex v) {
    (void)base;
    return default_vertex(ctx, v);
}

static bool toon_fragment(const Shader *self, Vec3 bar, Vec3 *out) {
    const ToonShader *s = (const ToonShader *)self;

    float i = bar.x * s->intensity[0] + bar.y * s->intensity[1] + bar.z * s->intensity[2];

    // snap to a band: 0 .. levels-1
    int band = (int)floorf(i * s->levels);
    if (band >= s->levels) band = s->levels - 1;

    float shade = s->ambient + (1.0f - s->ambient) * band / (float)(s->levels - 1);

    *out = vec3_scale(s->color, shade);
    return false;
}

ToonShader toon_shader(Vec3 light_dir, Vec3 color, int levels) {
    if (levels < 2) levels = 2;   // avoids dividing by zero above
    return (ToonShader){
        .base = { .face = toon_face, .vertex = toon_vertex, .fragment = toon_fragment },
        .light_dir = vec3_normalize(light_dir),
        .color     = color,
        .levels    = levels,
        .ambient   = 0.15f,
    };
}