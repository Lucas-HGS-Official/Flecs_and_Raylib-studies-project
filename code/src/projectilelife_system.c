#include "projectilelife_system.h"

#include <raylib.h>
#include <stdint.h>

#include "flecs.h"

#include "projectile_comp.h"


void projectilelife_sys_update(ecs_iter_t *it) {
    ecs_world_t *world = it->world;
    float dt = it->delta_time;

    Projectile_Comp_t *projetile = ecs_field(it, Projectile_Comp_t, 0);
    for (int i = 0; i < it->count; i++) {
        if (projetile[i].duration_timer <= 0) {
            ecs_delete(world, it->entities[i]);
        } else {
            projetile[i].duration_timer -= dt;
        }
    }
    return;
}
