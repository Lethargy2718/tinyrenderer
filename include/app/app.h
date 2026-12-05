#pragma once

#include <SDL2/SDL.h>

#include "app/config.h"

#include "framebuffer.h"
#include "zbuffer.h"
#include "transform.h"
#include "gameobject.h"
#include "shaders/flat.h"
#include "shaders/gouraud.h"
#include "shaders/toon.h"
#include "shaders/phong.h"

typedef struct {
    // SDL
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *texture;

    // Buffers
    Framebuffer framebuffer;
    Framebuffer background;
    ZBuffer zbuffer;

    // Camera
    Camera camera;
    double mouse_dx, mouse_dy;  // accumulated mouse motion this frame (while RMB held)
    int skip_mouse;             // ignore the first motion event after entering relative mode to prevent sudden large jumps

    // Models
    Model **models;
    int model_count;

    // Objects
    GameObject *objects;
    int obj_count;

    // Shaders
    FlatShader flat_shader;
    FlatShader flat_shader_random;
    GouraudShader gouraud_shader;
    ToonShader toon_shader;
    PhongShader phong_shader;

    // Application state
    int running;
    int paused;

    double total_time;

    // Configuration
    AppConfig config;

} App;

// Lifecycle
int app_init(App *app, AppConfig config);
void app_run(App *app);
void app_cleanup(App *app);