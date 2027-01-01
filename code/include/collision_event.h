#pragma once

#include <stdarg.h>
#include <stdint.h>

#include "flecs.h"


typedef struct Collision_Event_t {
    ecs_entity_t a;
    ecs_entity_t b;
} Collision_Event_t;
