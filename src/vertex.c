#include "vertex.h"

Vec4 default_vertex(const DrawCtx *ctx, Vertex v) {
    return mat4_mul_vec4(ctx->mvp, vec3_to_vec4(v.pos, 1.0f));
}