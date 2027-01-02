#pragma once

#include <stdbool.h>

#include <raylib.h>
#include "flecs.h"


typedef struct {
    Camera2D *camera;
    bool is_debugging;
} RenderColliderSysParam;


void rendercollider_sys_update(ecs_iter_t *it);
