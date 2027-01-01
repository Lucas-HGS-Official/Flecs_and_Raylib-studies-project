#pragma once

#include "flecs.h"

#include "event_bus.h"


typedef struct {
    ecs_world_t *world;
    EventBus_t *event_bus;
} CollisionSysParams;


void collision_sys_update(ecs_iter_t *it);
