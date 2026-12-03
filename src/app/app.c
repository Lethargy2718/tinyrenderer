#include <stdio.h>
#include <stdint.h>
#include <string.h>

#include "app/app.h"
#include "color.h"
#include "render.h"

#define MAX_MODELS      32
#define MAX_GAMEOBJECTS 1024

static Model *app_load_model(App *app, const char *path)
{
    if (app->model_count >= MAX_MODELS)
        return NULL;

    Model *model = malloc(sizeof(Model));
    if (!model)
        return NULL;

    if (model_load(model, path)) {
        free(model);
        return NULL;
    }

    app->models[app->model_count++] = model;

    return model;
}

static GameObject *app_add_object(App *app, Model *model, Shader *shader) {
    if (app->obj_count >= MAX_GAMEOBJECTS)
        return NULL;

    GameObject *obj = &app->objects[app->obj_count];

    if (gameobject_create(obj, model, shader))
        return NULL;

    app->obj_count++;

    return obj;
}

static int init_sdl(App *app)
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return 0;
    }

    app->window = SDL_CreateWindow(
        WINDOW_TITLE,
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        app->config.width,
        app->config.height,
        0
    );

    if (!app->window) {
        SDL_Log("Window creation failed: %s", SDL_GetError());
        return 0;
    }

    app->renderer = SDL_CreateRenderer(
        app->window,
        -1,
        SDL_RENDERER_PRESENTVSYNC
    );

    if (!app->renderer) {
        SDL_Log("Renderer creation failed: %s", SDL_GetError());
        return 0;
    }

    app->texture = SDL_CreateTexture(
        app->renderer,
        SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        app->config.width,
        app->config.height
    );

    if (!app->texture) {
        SDL_Log("Texture creation failed: %s", SDL_GetError());
        return 0;
    }

    return 1;
}

static int init_buffers(App *app)
{
    int width = app->config.width;
    int height = app->config.height;

    if (!fb_init(&app->framebuffer, width, height))
        return 0;

    if (!fb_init(&app->background, width, height))
        return 0;

    if (!zbuffer_init(&app->zbuffer, width, height))
        return 0;

    draw_gradient_background(
        &app->background,
        app->config.render.background_top,
        app->config.render.background_bottom
    );

    return 1;
}

static int init_scene(App *app)
{
    AppConfig *cfg = &app->config;

    app->camera = camera_make(
        cfg->camera.eye,
        cfg->camera.center,
        cfg->camera.up,
        cfg->width,
        cfg->height,
        cfg->camera.fov
    );

    app->models = calloc(MAX_MODELS, sizeof(Model *));
    app->objects = calloc(MAX_GAMEOBJECTS, sizeof(GameObject));

    if (!app->models || !app->objects)
        return 0;

    // Models
    Model *diablo = app_load_model(app, DIABLO_MODEL);

    if (!diablo) {
        SDL_Log("Failed to load Diablo model");
        return 0;
    }

    // Shaders
    app->flat_shader = flat_shader(COLOR_RED);
    app->flat_shader_random = flat_shader_random();
    app->gouraud_shader = gouraud_shader((Vec3){0,1,0}, COLOR_GREEN);
    app->toon_shader = toon_shader((Vec3){0,-1,1}, COLOR_WHITE, 5);

    // GameObjects
    GameObject *a = app_add_object(app, diablo, &app->toon_shader.base);

    return 1;
}

int app_init(App *app, AppConfig config)
{
    memset(app, 0, sizeof(*app));

    app->config = config;

    if (!init_sdl(app))
        return 0;

    if (!init_buffers(app))
        return 0;

    if (!init_scene(app))
        return 0;

    app->running = 1;
    app->paused = 0;

    app->total_time = 0.0;

    return 1;
}

static void handle_events(App *app)
{
    SDL_Event event;

    while (SDL_PollEvent(&event)) {

        if (event.type == SDL_QUIT) {
            app->running = 0;
            continue;
        }

        if (event.type != SDL_KEYDOWN || event.key.repeat)
            continue;

        switch (event.key.keysym.sym) {

            case SDLK_ESCAPE:
                app->running = 0;
                break;

            case SDLK_SPACE:
                app->paused = !app->paused;
                break;

            default:
                break;
        }
    }
}

static void update(App *app, double dt)
{
    app->total_time += dt;
}

static void render(App *app)
{
    // Clear buffers
    fb_copy(&app->framebuffer, &app->background);
    zbuffer_clear(&app->zbuffer);

    // Draw scene
    for (int i = 0; i < app->obj_count; i++) {
        GameObject *obj = &app->objects[i];
        draw_model(obj->model, transform_matrix(&obj->transform), &app->camera, obj->shader, &app->framebuffer, &app->zbuffer);
    }


    // Upload framebuffer
    SDL_UpdateTexture(
        app->texture,
        NULL,
        app->framebuffer.pixels,
        app->framebuffer.w * (int)sizeof(uint32_t)
    );

    // Present
    SDL_RenderClear(app->renderer);
    SDL_RenderCopy(app->renderer, app->texture, NULL, NULL); // draw to SDL's internal framebuffer
    SDL_RenderPresent(app->renderer);
}

static void update_fps(App *app, double dt)
{
    static double timer = 0.0;
    static int frames = 0;

    timer += dt;
    frames++;

    if (timer >= 0.5) {
        char title[96];

        snprintf(
            title,
            sizeof(title),
            "%s | %.1f FPS",
            WINDOW_TITLE,
            frames / timer
        );

        SDL_SetWindowTitle(app->window, title);

        frames = 0;
        timer = 0.0;
    }
}

void app_run(App *app)
{
    Uint64 last = SDL_GetPerformanceCounter();

    double frequency = (double)SDL_GetPerformanceFrequency();

    while (app->running) {

        Uint64 now = SDL_GetPerformanceCounter();

        double dt = (double)(now - last) / frequency;

        last = now;

        handle_events(app);
        update(app, dt);
        render(app);
        update_fps(app, dt);
    }
}

void app_cleanup(App *app)
{
    // Destroy game objects
    for (int i = 0; i < app->obj_count; i++)
        gameobject_free(&app->objects[i]);

    free(app->objects);

    // Destroy models
    for (int i = 0; i < app->model_count; i++) {
        model_free(app->models[i]);
        free(app->models[i]);
    }

    // Free model pointer array
    free(app->models);

    fb_free(&app->framebuffer);
    fb_free(&app->background);
    zbuffer_free(&app->zbuffer);

    if (app->texture)
        SDL_DestroyTexture(app->texture);

    if (app->renderer)
        SDL_DestroyRenderer(app->renderer);

    if (app->window)
        SDL_DestroyWindow(app->window);

    SDL_Quit();

    memset(app, 0, sizeof(*app));
}