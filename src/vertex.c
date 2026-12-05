#include "vertex.h"

Vec4 default_clip(const DrawCtx *ctx, Vertex v) {
    return mat4_mul_vec4(ctx->mvp, vec3_to_vec4(v.pos, 1.0f));
}

Varying default_varying(const DrawCtx *ctx, Vertex v) {
    Vec4 p = mat4_mul_vec4(ctx->model_matrix, vec3_to_vec4(v.pos,    1.0f));
    Vec4 n = mat4_mul_vec4(ctx->model_matrix, vec3_to_vec4(v.normal, 0.0f)); // w = 0 so normals don't get translated
    return (Varying){
        .pos    = vec4_to_vec3(p),
        .normal = vec3_normalize(vec4_to_vec3(n)),
        .uv     = v.uv,
        .color  = { 1.0f, 1.0f, 1.0f },
    };
}

VertexOut default_vertex(const DrawCtx *ctx, Vertex v) {
    return (VertexOut){
        .clip = default_clip(ctx, v),
        .vary = default_varying(ctx, v)
    };
}