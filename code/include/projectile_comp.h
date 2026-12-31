#pragma once

#include <stdint.h>
#include <stdbool.h>

#include "flecs.h"


typedef struct Projectile_Comp_t {
    int damage;
    ecs_entity_t emitting_entt_id;
    float duration_timer;
    bool is_friendly;
} Projectile_Comp_t;
