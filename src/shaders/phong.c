#include "shaders/phong.h"
#include "vertex.h"
#include "vec.h"
#include "model.h"

static void phong_face(Shader *base, const DrawCtx *ctx, int face, const Vertex tri[3]) {
    PhongShader *s = (PhongShader *)base;

    Vec3 normal = vec3_normalize(vec3_cross(
        vec3_sub(tri[1].pos, tri[0].pos),
        vec3_sub(tri[2].pos, tri[0].pos)
    ));

    float diffuse = fmaxf(0.0f, vec3_dot(normal, s->light_dir));

    Vec3 r = vec3_reflect(s->light_dir, normal);

    Vec3 center = vec3_scale(
        vec3_add(vec3_add(tri[0].pos, tri[1].pos), tri[2].pos),
        1.0f / 3.0f
    );

    Vec3 v = vec3_normalize(
        vec3_sub(ctx->cam->transform.position, center)
    );

    float specular = powf(
        fmaxf(0.0f, vec3_dot(r, v)),
        s->shininess
    );

    float intensity =
        s->ambient +
        s->diffuse_coeff * diffuse +
        s->specular_coeff * specular;

    s->cur_face_color = vec3_scale(s->color, intensity);
}

static Vec4 phong_vertex(Shader *base, const DrawCtx *ctx, Vertex v) {
    (void)base;
    return default_vertex(ctx, v);
}

static bool phong_fragment(const Shader *self, Vec3 bar, Vec3 *out) {
    const PhongShader *s = (const PhongShader *)self;

    *out = s->cur_face_color;

    return false;
}

PhongShader phong_shader(Vec3 light_dir, Vec3 color, float diffuse_coeff, float specular_coeff, float ambient, float shininess) {
    return (PhongShader){
        .base = {
            .face     = phong_face,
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