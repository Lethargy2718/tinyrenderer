#pragma once
#include <stdbool.h>
#include "vec.h"
#include "tgaimage.h"
#include "transform.h"

typedef struct { Vec3 pos; Vec3 normal; Vec2 uv; } Vertex;
typedef struct { Mat4 mvp; Mat4 model_matrix; } DrawCtx;

typedef struct Shader Shader;
struct Shader {
    // called before processing each face
    void (*face)(Shader *self, const DrawCtx *ctx, int face, const Vertex tri[3]);

    // object space -> clip space (no divide by w)
    Vec4 (*vertex)(Shader *self, const DrawCtx *ctx, Vertex v);

    // true = discard, false = keep (color written to *out)
    bool (*fragment)(const Shader *self, Vec3 bar, TGAColor *out);
};