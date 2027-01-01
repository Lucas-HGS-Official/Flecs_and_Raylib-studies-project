#pragma once

#include <raylib.h>
#include "flecs.h"

#include "assets_manager.h"


typedef struct {
    Camera2D *camera;
    AssetsManager_t *assets_manager;
} RenderSysParams;


void render_sys_update(ecs_iter_t *it);
