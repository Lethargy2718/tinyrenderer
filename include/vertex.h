#pragma once
#include "shader.h"

Vec4      default_clip(const DrawCtx *ctx, Vertex v);
Varying   default_varying(const DrawCtx *ctx, Vertex v);
VertexOut default_vertex(const DrawCtx *ctx, Vertex v);