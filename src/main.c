#include "app/app.h"

int main(void)
{
    App app = {0};

    AppConfig config = app_default_config();

    if (!app_init(&app, config)) {
        app_cleanup(&app);
        return 1;
    }

    app_run(&app);

    app_cleanup(&app);

    return 0;
}