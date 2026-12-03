#include <stdio.h>
#include <string.h>

#include "gameobject.h"

int gameobject_create(GameObject *obj, Model *model, Shader *shader) {
    if (!obj || !model || !shader) {
        fprintf(stderr, "gameobject: NULL argument in gameobject_create\n");
        return 1;
    }

    *obj = (GameObject){0};

    obj->model = model;
    obj->shader = shader;
    obj->transform = transform_identity();

    return 0;
}

void gameobject_free(GameObject *obj) {
    if (!obj) return;

    *obj = (GameObject){0};
}