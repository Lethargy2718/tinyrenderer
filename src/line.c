#include "line.h"

#include <stdlib.h>

void draw_line(Vec3 v1, Vec3 v2, Framebuffer *fb, uint32_t color)
{
    int ax = (int)v1.x, ay = (int)v1.y;
    int bx = (int)v2.x, by = (int)v2.y;

    int dx = abs(bx - ax);
    int sx = (ax < bx) ? 1 : -1;

    int dy = -abs(by - ay);
    int sy = (ay < by) ? 1 : -1;

    int err = dx + dy;

    while (1)
    {
        fb_set(fb, ax, ay, color);

        if (ax == bx && ay == by)
            break;

        int e2 = 2 * err;

        if (e2 >= dy)
        {
            err += dy;
            ax += sx;
        }

        if (e2 <= dx)
        {
            err += dx;
            ay += sy;
        }
    }
}