#include <math.h>

#include "vec.h"
#include "tgaimage.h"
#include "model.h"
#include "line.h"
#include "triangle.h"
#include "color.h"
#include "render.h"
#include "zbuffer.h"
#include "transform.h"

// object space -> screen space (x,y in pixels, z = NDC depth)
static Vec3 project(const Mat4 *mvp, const Camera *cam, Vec3 v) {
    Vec4 clip = mat4_mul_vec4(*mvp, vec3_to_vec4(v, 1.0f));                // model + view + perspective
    Vec3 ndc  = vec4_to_vec3_persp(clip);                                  // perspective divide
    Vec4 scr  = mat4_mul_vec4(cam->viewport, vec3_to_vec4(ndc, 1.0f));     // viewport
    return vec4_to_vec3(scr);
}

// fetches the i-th face's three vertices, already in framebuffer space
static Triangle get_face_screen_triangle(const Model *model, int face, const Mat4 *mvp, const Camera *cam) {
    int base = face * 3;
    Triangle t = {
        project(mvp, cam, model_vrt(model, base, 0)),
        project(mvp, cam, model_vrt(model, base, 1)),
        project(mvp, cam, model_vrt(model, base, 2)),
    };
    return t;
}

void draw_wireframe(const Model *model, TGAImage *fb, const Camera *cam, Mat4 model_matrix, TGAColor c) {
    Mat4 mat = mat4_mul(cam->proj_view, model_matrix);

    for (int f = 0; f < model->nfaces; f++) {
        Triangle t = get_face_screen_triangle(model, f, &mat, cam);
        draw_line(t.v0, t.v1, fb, c);
        draw_line(t.v1, t.v2, fb, c);
        draw_line(t.v2, t.v0, fb, c);
    }
}

void draw_vertices(const Model *model, TGAImage *framebuffer, const TGAColor vertex_color, const Camera *cam, Mat4 model_matrix) {
    Mat4 mat = mat4_mul(cam->proj_view, model_matrix);

    for (int i = 0; i < model->nverts; i++) {
        Vec3 v = project(&mat, cam, model->verts[i]);
        tga_set(framebuffer, (int)v.x, (int)v.y, vertex_color);
    }
}

// Radial gradient: color2 at the center, color1 at the corners.
void draw_gradient_background(TGAImage *framebuffer, TGAColor color1, TGAColor color2) {
    const int w = framebuffer->w;
    const int h = framebuffer->h;
    if (w <= 0 || h <= 0) return;

    const float cx = w * 0.5f;
    const float cy = h * 0.5f;
    const float max_dist = sqrtf(cx * cx + cy * cy);

    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            float dx = (x + 0.5f) - cx;
            float dy = (y + 0.5f) - cy;
            float t  = sqrtf(sqrtf(dx * dx + dy * dy) / max_dist);
            if (t > 1.0f) t = 1.0f;

            uint8_t c[3];
            for (int i = 0; i < 3; i++)
                c[i] = (uint8_t)(color1.bgra[i] * t + color2.bgra[i] * (1.0f - t) + 0.5f);

            tga_set(framebuffer, x, y, tga_color(c[0], c[1], c[2], 255, TGA_RGB));
        }
    }
}

void draw_model(const Model *model, Mat4 model_matrix, const Camera *cam, Shader *shader, TGAImage *fb, ZBuffer *zb) {
    DrawCtx ctx = {
        .mvp          = mat4_mul(cam->proj_view, model_matrix),
        .model_matrix = model_matrix,
    };

    for (int f = 0; f < model->nfaces; f++) {
        Vertex tri[3];
        for (int i = 0; i < 3; i++) {
            tri[i].pos    = model_vrt(model, f, i);
            tri[i].normal = model->norms ? model_nrm(model, f, i) : (Vec3){0, 0, 0};
            tri[i].uv     = model->uvs   ? model_uv(model, f, i)  : (Vec2){0, 0};
        }

        if (shader->face) shader->face(shader, &ctx, f, tri);

        Vec4 clip[3];
        for (int i = 0; i < 3; i++)
            clip[i] = shader->vertex(shader, &ctx, tri[i]);

        rasterize(clip, shader, &cam->viewport, zb, fb);
    }
}