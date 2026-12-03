#pragma once

#include "vec.h"

typedef struct {
    Vec3 *verts;
    int nverts;
    int *faces_vrt;
    int nfaces;
} Model;

int model_load(Model *model, const char *path);
void model_free(Model *model);

static inline Vec3 model_vrt(const Model *model, const int face, const int vertex) {
    return model->verts[model->faces_vrt[face * 3 + vertex]];
}