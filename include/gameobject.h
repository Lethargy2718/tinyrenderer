#pragma once

#include "model.h"
#include "transform.h"
#include "shader.h"

typedef struct {
    Model *model;
    Transform transform;
    Shader *shader;
} GameObject;

int gameobject_create(GameObject *obj, Model *model, Shader *shader);
void gameobject_free(GameObject *obj);