#include "damage_system.h"

#include <stdint.h>

#include "flecs.h"

#include "game.h"
#include "event_bus.h"

#include "health_comp.h"
#include "projectile_comp.h"

#include "collision_event.h"


static void _damage_system_on_collision(ecs_world_t *world, void *collision_event);
static inline void _player_projectile(ecs_world_t *world, ecs_entity_t player, ecs_entity_t projectile);
static inline void _enemy_projectile(ecs_world_t *world, ecs_entity_t enemy, ecs_entity_t projectile);


void damage_sys_subscribe(EventBus_t *event_bus) {
    EventCallack_t collision_callback = { .callback = &_damage_system_on_collision };
    subscribe_to_event(event_bus, COLLISION_EVENT, collision_callback);

    return;
}
void damage_sys_update(ecs_iter_t *it) {
}

static void _damage_system_on_collision(ecs_world_t *world, void *collision_event) {
    Collision_Event_t collision = *(Collision_Event_t*)collision_event;

    ECS_COMPONENT_DECLARE(Projectile_Comp_t);
    ECS_COMPONENT_DECLARE(Camera_Comp_t);
    ECS_COMPONENT_DECLARE(ProjectileEmitter_comp_t);

    ecs_entity_t a = collision.a;
    ecs_entity_t b = collision.b;

    bool is_a_projectile = ecs_has(world, a, Projectile_Comp_t);
    bool is_b_projectile = ecs_has(world, b, Projectile_Comp_t);

    bool is_a_player = ecs_has(world, a, Camera_Comp_t);
    bool is_b_player = ecs_has(world, b, Camera_Comp_t);

    bool is_a_enemy =   !ecs_has(world, a, Camera_Comp_t)
                        && ecs_has(world, a, ProjectileEmitter_comp_t);
    bool is_b_enemy =   !ecs_has(world, b, Camera_Comp_t)
                        && ecs_has(world, b, ProjectileEmitter_comp_t);

    if (is_a_player && is_b_projectile) { _player_projectile(world, a, b); }
    if (is_a_projectile && is_b_player) { _player_projectile(world, b, a); }

    if (is_a_enemy && is_b_projectile) { _enemy_projectile(world, a, b); }
    if (is_a_projectile && is_b_enemy) { _enemy_projectile(world, b, a); }

    return;
}


static inline void _player_projectile(ecs_world_t *world, ecs_entity_t player, ecs_entity_t projectile) {
    ECS_COMPONENT_DECLARE(Projectile_Comp_t);
    ECS_COMPONENT_DECLARE(Health_Comp_t);

    Projectile_Comp_t *projectile_comp = ecs_get_mut(world, projectile, Projectile_Comp_t);
    if (projectile_comp->emitting_entt_id == player) { return; }
    if (!projectile_comp->is_friendly) {
        Health_Comp_t *health_comp = ecs_get_mut(world, player, Health_Comp_t);
        *health_comp -= projectile_comp->damage;

        if (*health_comp<=0) { ecs_delete(world, player); }
        ecs_delete(world, projectile);
    }

    return;
}
static inline void _enemy_projectile(ecs_world_t *world, ecs_entity_t enemy, ecs_entity_t projectile) {
    ECS_COMPONENT_DECLARE(Projectile_Comp_t);
    ECS_COMPONENT_DECLARE(Health_Comp_t);

    Projectile_Comp_t *projectile_comp = ecs_get_mut(world, projectile, Projectile_Comp_t);
    if (projectile_comp->emitting_entt_id == enemy) { return; }
    if (projectile_comp->is_friendly) {
        Health_Comp_t *health_comp = ecs_get_mut(world, enemy, Health_Comp_t);
        *health_comp -= projectile_comp->damage;

        if (*health_comp<=0) { ecs_delete(world, enemy); }
        ecs_delete(world, projectile);
    }

    return;
}
