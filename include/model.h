#pragma once

#include "vec.h"

typedef struct {
    Vec3 *verts;
    Vec3 *norms;
    Vec2 *uvs;
    int nverts, nnorms, nuvs;

    // 3 entrizes per triangle; faces_nrm / faces_uv are NULL when the
    // matching data is missing. Individual entries are -1 if a corner omits them.
    int *faces_vrt;
    int *faces_nrm;
    int *faces_uv;
    int nfaces;
} Model;

int  model_load(Model *model, const char *path);
void model_free(Model *model);

static inline Vec3 model_vrt(const Model *m, int face, int vertex) {
    return m->verts[m->faces_vrt[face * 3 + vertex]];
}

/* Only call these if m->norms / m->uvs are non-NULL */

static inline Vec3 model_nrm(const Model *m, int face, int vertex) {
    return m->norms[m->faces_nrm[face * 3 + vertex]];
}

static inline Vec2 model_uv(const Model *m, int face, int vertex) {
    return m->uvs[m->faces_uv[face * 3 + vertex]];
}