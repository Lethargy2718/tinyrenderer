#include "app/config.h"

AppConfig app_default_config(void)
{
    return (AppConfig) {
        .width = WINDOW_WIDTH,
        .height = WINDOW_HEIGHT,
        
        .camera = {
            .eye = {0, 0, 2},
            .center = {0, 0, 0},
            .up = {0, 1, 0},
            .fov = 1.0
        },

        .render = {
            .background_top = {0, 0, 0},
            .background_bottom = {
                30.0 / 255.0,
                30.0 / 255.0,
                30.0 / 255.0
            },
            .model_color = {1, 1, 1},
            .light_dir = {0, 1, 0}
        }
    };
}
