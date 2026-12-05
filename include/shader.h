#pragma once
#include <stdbool.h>
#include "vec.h"
#include "transform.h"

typedef enum { INTERP_SMOOTH, INTERP_NOPERSPECTIVE, INTERP_FLAT } InterpMode;   // defaults to INTERP_SMOOTH when zero-initialized

typedef struct { Vec3 pos; Vec3 normal; Vec2 uv; } Vertex;

// Part of the output of the vertex shader.
// Input of the fragment shader.
// Written per-vertex, read per-fragment.
// Interpolated per-pixel in each triangle if needed during rasterization
// pos and normal are in world space.
typedef struct { Vec3 pos; Vec3 normal; Vec2 uv; Vec3 color; } Varying;

// Output of the vertex shader
typedef struct { Vec4 clip; Varying vary; } VertexOut;

typedef struct { Mat4 mvp; Mat4 model_matrix; const Camera *cam; } DrawCtx;

typedef struct Shader Shader;
struct Shader {
    InterpMode interp;

    // called before processing each face
    void (*face)(Shader *self, const DrawCtx *ctx, int face, const Vertex tri[3]);

    // object space -> clip space (no divide by w), plus varyings for the fragment stage
    VertexOut (*vertex)(Shader *self, const DrawCtx *ctx, Vertex v);

    // true = discard, false = keep (color written to *rgb)
    bool (*fragment)(const Shader *self, const DrawCtx *ctx, Varying in, Vec3 *rgb);
};

// Weighted blend of three varyings (weights in w should sum to 1)
static inline Varying varying_interp(const Varying v[3], Vec3 w) {
    Varying o;
    o.pos    = vec3_add(vec3_add(vec3_scale(v[0].pos,    w.x), vec3_scale(v[1].pos,    w.y)), vec3_scale(v[2].pos,    w.z));
    o.normal = vec3_add(vec3_add(vec3_scale(v[0].normal, w.x), vec3_scale(v[1].normal, w.y)), vec3_scale(v[2].normal, w.z));
    o.uv     = vec2_add(vec2_add(vec2_scale(v[0].uv,     w.x), vec2_scale(v[1].uv,     w.y)), vec2_scale(v[2].uv,     w.z));
    o.color  = vec3_add(vec3_add(vec3_scale(v[0].color,  w.x), vec3_scale(v[1].color,  w.y)), vec3_scale(v[2].color,  w.z));
    return o;
}