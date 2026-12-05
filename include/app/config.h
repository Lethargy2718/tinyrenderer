#pragma once

#include "vec.h"

// Window
#define WINDOW_TITLE "Software Renderer"
#define WINDOW_WIDTH  1200
#define WINDOW_HEIGHT 1200

// Models
#define DIABLO_MODEL "../assets/models/diablo3_pose.obj"

// Camera configuration
typedef struct {
    Vec3 eye;
    Vec3 center;
    Vec3 up;
    double fov;
} CameraConfig;

// Rendering configuration
typedef struct {
    Vec3 background_top;
    Vec3 background_bottom;
    Vec3 model_color;
    Vec3 light_dir;
} RenderConfig;

// Application configuration
typedef struct {
    int width;
    int height;

    CameraConfig camera;
    RenderConfig render;
} AppConfig;

AppConfig app_default_config(void);