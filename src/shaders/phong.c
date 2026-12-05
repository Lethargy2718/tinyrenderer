#include <math.h>

#include "shaders/phong.h"
#include "vertex.h"
#include "vec.h"

static VertexOut phong_vertex(Shader *base, const DrawCtx *ctx, Vertex v) {
    (void)base;
    return default_vertex(ctx, v);
}

// per-pixel lighting from the interpolated normal
static bool phong_fragment(const Shader *self, const DrawCtx *ctx, Varying in, Vec3 *out) {
    const PhongShader *s = (const PhongShader *)self;

    Vec3 n = vec3_normalize(in.normal);
    Vec3 l = s->light_dir;
    Vec3 v = vec3_normalize(vec3_sub(ctx->cam->transform.position, in.pos));    // fragment -> camera

    float diffuse = fmaxf(0.0f, vec3_dot(n, l));

    float specular = 0.0f;
    if (diffuse > 0.0f) {   // no highlight on the dark side
        Vec3 r = vec3_reflect(l, n);
        specular = powf(fmaxf(0.0f, vec3_dot(r, v)), s->shininess);
    }

    float intensity =
        s->ambient +
        s->diffuse_coeff * diffuse +
        s->specular_coeff * specular;

    *out = vec3_scale(s->color, intensity);
    return false;
}

PhongShader phong_shader(Vec3 light_dir, Vec3 color, float diffuse_coeff, float specular_coeff, float ambient, float shininess) {
    return (PhongShader){
        .base = {
            .interp   = INTERP_SMOOTH,
            .vertex   = phong_vertex,
            .fragment = phong_fragment,
        },
        .light_dir      = vec3_normalize(light_dir),
        .color          = color,
        .diffuse_coeff  = diffuse_coeff,
        .specular_coeff = specular_coeff,
        .ambient        = ambient,
        .shininess      = shininess
    };
}