#ifndef MANDELBROTSET_H
#define MANDELBROTSET_H

#include "defs.h"
#include <math.h>

static int get_burning_ship_iter(double x, double y)
{
    const int max_iter = 500;
    double zx = 0.0;
    double zy = 0.0;

    for (int iter = 0; iter < max_iter; ++iter)
    {
        double zx_squared = zx * zx;
        double zy_squared = zy * zy;
        if (zx_squared + zy_squared >= 4.0)
            return iter;

        double xtemp = zx_squared - zy_squared + x;
        zy = fabs(2 * zx * zy) + y;
        zx = xtemp;
    }

    return max_iter;
}

static bool RenderFrame(ImageState *state)
{
    double width = state->maxx - state->minx;
    double height = state->maxy - state->miny;
    if (!isfinite(width) || !isfinite(height) || width <= 0 || height <= 0)
    {
        fprintf(stderr, "Animation produced invalid image bounds\n");
        return false;
    }

    double x_step = width / state->width;
    double y_step = height / state->height;
    double cosine = cos(state->angle);
    double sine = sin(state->angle);

    for (int y = 0; y < state->height; y++)
    {
        double ny = -(state->miny + y * y_step);
        unsigned char *row = state->bmFileData.bmData + y * state->bmFileData.rowSize;
        for (int x = 0; x < state->width; x++)
        {
            double nx = state->minx + x * x_step;
            double rx = nx * cosine + ny * sine;
            double ry = -nx * sine + ny * cosine;
            row[x] = (unsigned char)get_burning_ship_iter(rx, ry);
        }
    }
    return WriteBitmapFile(state->image_count++, &state->bmFileData);
}

static bool ChangeCenter(ImageState *state, double newcx, double newcy, int steps)
{
    double cx_step = (newcx - state->cx) / steps;
    double cy_step = (newcy - state->cy) / steps;
    for (int i = 0; i < steps; i++)
    {
        state->cx += cx_step;
        state->cy += cy_step;
        state->maxx += cx_step;
        state->maxy += cy_step;
        state->minx += cx_step;
        state->miny += cy_step;
        if (!RenderFrame(state))
            return false;
    }
    return true;
}

static bool ChangeZoom(ImageState *state, double zoom, int steps)
{
    double zoom_step = pow(zoom, -1.0 / steps);
    for (int i = 0; i < steps; i++)
    {
        double half_width = (state->maxx - state->minx) / 2 * zoom_step;
        double half_height = (state->maxy - state->miny) / 2 * zoom_step;
        state->minx = state->cx - half_width;
        state->maxx = state->cx + half_width;
        state->miny = state->cy - half_height;
        state->maxy = state->cy + half_height;
        if (!RenderFrame(state))
            return false;
    }
    return true;
}

static bool ChangeRotation(ImageState *state, double angle, int steps)
{
    const double pi = 3.14159265358979323846;
    double angle_step = fmod(angle / steps, 360) * (pi / 180);
    for (int i = 0; i < steps; i++)
    {
        state->angle = fmod(state->angle + angle_step, 2 * pi);
        if (!RenderFrame(state))
            return false;
    }
    return true;
}

static bool Hold(ImageState *state, int steps)
{
    for (int i = 0; i < steps; i++)
    {
        if (!WriteBitmapFile(state->image_count++, &state->bmFileData))
            return false;
    }
    return true;
}

#endif
