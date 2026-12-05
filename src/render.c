#include <math.h>

#include "vec.h"
#include "framebuffer.h"
#include "model.h"
#include "line.h"
#include "triangle.h"
#include "color.h"
#include "render.h"
#include "zbuffer.h"
#include "transform.h"
#include "mat.h"

#define NEAR_W 0.05f   // minimum distance in front of the camera

// object space -> screen space (x,y in pixels, z = NDC depth)
static Vec3 project(const Mat4 *mvp, const Camera *cam, Vec3 v) {
    Vec4 clip = mat4_mul_vec4(*mvp, vec3_to_vec4(v, 1.0f));                // model + view + perspective
    Vec3 ndc  = vec4_to_vec3_persp(clip);                                  // perspective divide
    Vec4 scr  = mat4_mul_vec4(cam->viewport, vec3_to_vec4(ndc, 1.0f));     // viewport
    return vec4_to_vec3(scr);
}

// fetches the i-th face's three vertices, already in framebuffer space
static Triangle get_face_screen_triangle(const Model *model, int face, const Mat4 *mvp, const Camera *cam) {
    Triangle t = {
        project(mvp, cam, model_vrt(model, face, 0)),
        project(mvp, cam, model_vrt(model, face, 1)),
        project(mvp, cam, model_vrt(model, face, 2)),
    };
    return t;
}

void draw_wireframe(const Model *model, Framebuffer *fb, const Camera *cam, Mat4 model_matrix, uint32_t c) {
    Mat4 mat = mat4_mul(cam->proj_view, model_matrix);

    for (int f = 0; f < model->nfaces; f++) {
        Triangle t = get_face_screen_triangle(model, f, &mat, cam);
        draw_line(t.v0, t.v1, fb, c);
        draw_line(t.v1, t.v2, fb, c);
        draw_line(t.v2, t.v0, fb, c);
    }
}

void draw_vertices(const Model *model, Framebuffer *fb, uint32_t vertex_color, const Camera *cam, Mat4 model_matrix) {
    Mat4 mat = mat4_mul(cam->proj_view, model_matrix);

    for (int i = 0; i < model->nverts; i++) {
        Vec3 v = project(&mat, cam, model->verts[i]);
        fb_set(fb, (int)v.x, (int)v.y, vertex_color);
    }
}

// Radial gradient
void draw_gradient_background(Framebuffer *fb, Vec3 outer, Vec3 center) {
    const int w = fb->w;
    const int h = fb->h;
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

            Vec3 c = vec3_add(vec3_scale(outer, t), vec3_scale(center, 1.0f - t));
            fb_put(fb, x, y, fb_pack(c));
        }
    }
}

void draw_model(const Model *model, Mat4 model_matrix, const Camera *cam, Shader *shader, Framebuffer *fb, ZBuffer *zb) {
    DrawCtx ctx = {
        .mvp          = mat4_mul(cam->proj_view, model_matrix),
        .model_matrix = model_matrix,
        .cam          = cam
    };

    for (int f = 0; f < model->nfaces; f++) {
        Vertex tri[3];
        for (int i = 0; i < 3; i++) {
            tri[i].pos    = model_vrt(model, f, i);
            tri[i].normal = model->norms ? model_nrm(model, f, i) : (Vec3){0, 0, 0};
            tri[i].uv     = model->uvs   ? model_uv(model, f, i)  : (Vec2){0, 0};
        }

        // Face
        if (shader->face) {
            Vertex world_tri[3];

            for (int i = 0; i < 3; i++) {
                world_tri[i] = tri[i];

                Vec4 p = mat4_mul_vec4(
                    ctx.model_matrix,
                    vec3_to_vec4(tri[i].pos, 1.0f)
                );

                world_tri[i].pos = vec4_to_vec3(p);
            }

            shader->face(shader, &ctx, f, world_tri);
        }

        // Vertex
        VertexOut out[3];
        for (int i = 0; i < 3; i++)
            out[i] = shader->vertex(shader, &ctx, tri[i]);

        // Skip triangles that reach behind (or too close to) the camera
        if (out[0].clip.w < NEAR_W || out[1].clip.w < NEAR_W || out[2].clip.w < NEAR_W)
            continue;

        // Rasterization + Fragment
        rasterize(out, &ctx, shader, zb, fb);
    }
}