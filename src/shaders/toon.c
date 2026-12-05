#include <math.h>
#include "shaders/toon.h"
#include "vertex.h"

static VertexOut toon_vertex(Shader *base, const DrawCtx *ctx, Vertex v) {
    (void)base;
    return default_vertex(ctx, v);
}

static bool toon_fragment(const Shader *self, const DrawCtx *ctx, Varying in, Vec3 *out) {
    (void)ctx;
    const ToonShader *s = (const ToonShader *)self;

    Vec3  n = vec3_normalize(in.normal);
    float i = vec3_dot(n, s->light_dir);
    if (i < 0.0f) i = 0.0f;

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
        .base = { .vertex = toon_vertex, .fragment = toon_fragment },
        .light_dir = vec3_normalize(light_dir),
        .color     = color,
        .levels    = levels,
        .ambient   = 0.15f,
    };
}