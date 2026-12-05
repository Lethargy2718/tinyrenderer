#include <math.h>

#include "triangle.h"
#include "vec.h"
#include "mat.h"
#include "framebuffer.h"

#define MIN3(a, b, c) ((a) < (b) ? ((a) < (c) ? (a) : (c)) : ((b) < (c) ? (b) : (c)))
#define MAX3(a, b, c) ((a) > (b) ? ((a) > (c) ? (a) : (c)) : ((b) > (c) ? (b) : (c)))

// Rasterizes a clip-space triangle (post perspective matrix) through the AABB method
void rasterize(const VertexOut v[3], const DrawCtx *ctx, const Shader *shader, ZBuffer *zb, Framebuffer *fb) {

    // clip space -> screen space
    Vec3    s[3];
    float   inv_w[3];
    Varying vary[3];
    for (int i = 0; i < 3; i++) {
        Vec3 ndc = vec4_to_vec3_persp(v[i].clip);                                           // divide by w
        s[i] = vec4_to_vec3(mat4_mul_vec4(ctx->cam->viewport, vec3_to_vec4(ndc, 1.0f)));    // viewport (pixel coordinates)
        inv_w[i] = 1.0f / v[i].clip.w;
        vary[i]  = v[i].vary;
    }

    Mat3 ABC = {{
        { s[0].x, s[0].y, 1.0f },
        { s[1].x, s[1].y, 1.0f },
        { s[2].x, s[2].y, 1.0f },
    }};

    if (mat3_det(ABC) < 1.0f) return;   // backface or sub-pixel

    Mat3 inv;
    if (!mat3_inverse(ABC, &inv)) return;
    Mat3 invT = mat3_transpose(inv);    // once per triangle

    // NOTE: uses macros to potentially become branchless instructions
    int minX = (int)floorf(MIN3(s[0].x, s[1].x, s[2].x));
    int maxX = (int)ceilf (MAX3(s[0].x, s[1].x, s[2].x));
    int minY = (int)floorf(MIN3(s[0].y, s[1].y, s[2].y));
    int maxY = (int)ceilf (MAX3(s[0].y, s[1].y, s[2].y));

    if (minX < 0) minX = 0;
    if (minY < 0) minY = 0;
    if (maxX > fb->w - 1) maxX = fb->w - 1;
    if (maxY > fb->h - 1) maxY = fb->h - 1;

    const Vec3 dbar = mat3_mul_vec3(invT, (Vec3){ 1.0f, 0.0f, 0.0f });

    const InterpMode interp = shader->interp;

    #pragma omp parallel for if((maxY - minY) > 1024)
    for (int y = minY; y <= maxY; y++) {
        Vec3 bar = mat3_mul_vec3(invT, (Vec3){ minX + 0.5f, y + 0.5f, 1.0f });

        for (int x = minX; x <= maxX; x++, bar.x += dbar.x, bar.y += dbar.y, bar.z += dbar.z) {
            if (bar.x < 0 || bar.y < 0 || bar.z < 0) continue;   // outside triangle

            float z = bar.x * s[0].z + bar.y * s[1].z + bar.z * s[2].z;

            if (!zbuffer_test(zb, x, y, z)) continue;            // behind something: skip before the shader runs


            Varying in;
            switch (interp) {
                case INTERP_SMOOTH:
                default: {
                    // perspective-correct weights for the varyings
                    Vec3 pc = { bar.x * inv_w[0], bar.y * inv_w[1], bar.z * inv_w[2] };
                    pc = vec3_scale(pc, 1.0f / (pc.x + pc.y + pc.z));
                    in = varying_interp(vary, pc);
                    break;
                }
                case INTERP_NOPERSPECTIVE:
                    in = varying_interp(vary, bar);
                    break;
                case INTERP_FLAT:
                    in = vary[0];   // provoking vertex: first (OpenGL defaults to last)
                    break;
            }

            Vec3 rgb;
            if (shader->fragment(shader, ctx, in, &rgb)) continue;   // discarded by shader

            zbuffer_write(zb, x, y, z);                          // update depth
            fb_put(fb, x, y, fb_pack(rgb));
        }
    }
}