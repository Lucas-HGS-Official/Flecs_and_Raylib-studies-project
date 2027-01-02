#pragma once

#include "flecs.h"


typedef struct KeyPressed_Event_t {
    ecs_entity_t player;
    int symbol;
} KeyPressed_Event_t;
