#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "model.h"

#define LINE_SIZE      1024
#define MAX_FACE_VERTS 32

typedef struct { int v, t, n; } Corner;   // raw OBJ indices (1-based, 0 = absent)

// Parses one face corner: "v", "v/vt", "v//vn" or "v/vt/vn".
static int parse_corner(const char *s, Corner *c, int *used) {
    int n = 0;
    *c = (Corner){0, 0, 0};

    if (sscanf(s, " %d/%d/%d%n", &c->v, &c->t, &c->n, &n) == 3) {}
    else if (n = 0, *c = (Corner){0,0,0}, sscanf(s, " %d//%d%n", &c->v, &c->n, &n) == 2) {}
    else if (n = 0, *c = (Corner){0,0,0}, sscanf(s, " %d/%d%n",  &c->v, &c->t, &n) == 2) {}
    else if (n = 0, *c = (Corner){0,0,0}, sscanf(s, " %d%n",     &c->v, &n) == 1) {}
    else return 0;

    *used = n;
    return 1;
}

// Parses the corners of an "f" line. Returns the corner count, or -1 on error.
static int parse_face(const char *line, Corner out[MAX_FACE_VERTS]) {
    const char *p = line + 2; // skip "f "
    int count = 0, used;

    while (parse_corner(p, &out[count], &used)) {
        p += used;
        if (++count == MAX_FACE_VERTS) return -1;
    }
    return count >= 3 ? count : -1;
}

// OBJ index (1-based, negative = relative to the end) -> 0-based, or -1 if absent.
static int resolve(int idx, int count_so_far) {
    if (idx > 0) return idx - 1;
    if (idx < 0) return count_so_far + idx;
    return -1;
}

static int starts_with(const char *line, const char *prefix) {
    return strncmp(line, prefix, strlen(prefix)) == 0;
}

// Pass 1: count everything so we can allocate exactly once.
static int count_data(Model *m, const char *path) {
    FILE *fp = fopen(path, "r");
    if (!fp) {
        fprintf(stderr, "model: couldn't open '%s'\n", path);
        return 1;
    }

    char line[LINE_SIZE];
    Corner tmp[MAX_FACE_VERTS];
    int lineno = 0;

    while (fgets(line, sizeof line, fp)) {
        lineno++;
        if      (starts_with(line, "v "))  m->nverts++;
        else if (starts_with(line, "vn ")) m->nnorms++;
        else if (starts_with(line, "vt ")) m->nuvs++;
        else if (starts_with(line, "f ")) {
            int n = parse_face(line, tmp);
            if (n < 0) {
                fprintf(stderr, "model: bad face at line %d\n", lineno);
                fclose(fp);
                return 1;
            }
            m->nfaces += n - 2;   // fan triangulation
        }
    }

    fclose(fp);
    return 0;
}

static int alloc_arrays(Model *m) {
    if (m->nverts <= 0 || m->nfaces <= 0) {
        fprintf(stderr, "model: file has no vertices or faces\n");
        return 1;
    }

    m->verts     = malloc(sizeof(Vec3) * m->nverts);
    m->faces_vrt = malloc(sizeof(int) * m->nfaces * 3);
    if (!m->verts || !m->faces_vrt) goto oom;

    if (m->nnorms > 0) {
        m->norms     = malloc(sizeof(Vec3) * m->nnorms);
        m->faces_nrm = malloc(sizeof(int) * m->nfaces * 3);
        if (!m->norms || !m->faces_nrm) goto oom;
    }
    if (m->nuvs > 0) {
        m->uvs      = malloc(sizeof(Vec2) * m->nuvs);
        m->faces_uv = malloc(sizeof(int) * m->nfaces * 3);
        if (!m->uvs || !m->faces_uv) goto oom;
    }
    return 0;

oom:
    fprintf(stderr, "model: out of memory\n");
    return 1;
}

// Pass 2: fill the arrays.
static int fill_data(Model *m, const char *path) {
    FILE *fp = fopen(path, "r");
    if (!fp) {
        fprintf(stderr, "model: couldn't reopen '%s'\n", path);
        return 1;
    }

    char line[LINE_SIZE];
    Corner corners[MAX_FACE_VERTS];
    int lineno = 0;
    int nv = 0, nn = 0, nt = 0, tri = 0;

    while (fgets(line, sizeof line, fp)) {
        lineno++;

        if (starts_with(line, "v ")) {
            Vec3 v;
            if (sscanf(line + 2, "%f %f %f", &v.x, &v.y, &v.z) != 3) goto bad;
            m->verts[nv++] = v;
        }
        else if (starts_with(line, "vn ")) {
            Vec3 n;
            if (sscanf(line + 3, "%f %f %f", &n.x, &n.y, &n.z) != 3) goto bad;
            m->norms[nn++] = n;
        }
        else if (starts_with(line, "vt ")) {
            Vec2 t;
            if (sscanf(line + 3, "%f %f", &t.x, &t.y) != 2) goto bad;
            m->uvs[nt++] = t;
        }
        else if (starts_with(line, "f ")) {
            int n = parse_face(line, corners);
            if (n < 0) goto bad;

            // resolve + validate every corner once
            int vi[MAX_FACE_VERTS], ni[MAX_FACE_VERTS], ti[MAX_FACE_VERTS];
            for (int i = 0; i < n; i++) {
                vi[i] = resolve(corners[i].v, nv);
                ni[i] = resolve(corners[i].n, nn);
                ti[i] = resolve(corners[i].t, nt);

                if (vi[i] < 0 || vi[i] >= nv) goto bad;
                if (corners[i].n != 0 && (ni[i] < 0 || ni[i] >= nn)) goto bad;
                if (corners[i].t != 0 && (ti[i] < 0 || ti[i] >= nt)) goto bad;
            }

            // fan: (0, i, i+1)
            for (int i = 1; i + 1 < n; i++) {
                const int c[3] = { 0, i, i + 1 };
                for (int k = 0; k < 3; k++) {
                    int slot = tri * 3 + k;
                    m->faces_vrt[slot] = vi[c[k]];
                    if (m->faces_nrm) m->faces_nrm[slot] = ni[c[k]];
                    if (m->faces_uv)  m->faces_uv[slot]  = ti[c[k]];
                }
                tri++;
            }
        }
    }

    fclose(fp);
    return 0;

bad:
    fprintf(stderr, "model: malformed line %d in '%s'\n", lineno, path);
    fclose(fp);
    return 1;
}

int model_load(Model *m, const char *path) {
    if (!m || !path) {
        fprintf(stderr, "model: NULL argument in model_load\n");
        return 1;
    }

    *m = (Model){0};

    if (count_data(m, path) || alloc_arrays(m) || fill_data(m, path)) {
        model_free(m);
        return 1;
    }
    return 0;
}

void model_free(Model *m) {
    if (!m) return;

    free(m->verts);
    free(m->norms);
    free(m->uvs);
    free(m->faces_vrt);
    free(m->faces_nrm);
    free(m->faces_uv);
    *m = (Model){0};
}