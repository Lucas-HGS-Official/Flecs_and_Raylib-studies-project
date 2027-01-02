#include "emitprojectile_system.h"

#include "game.h"

#include "boxcollider_comp.h"
#include "projectileemitter_comp.h"
#include "rigidbody_comp.h"
#include "sprite_comp.h"
#include "transform_comp.h"
#include "projectile_comp.h"

#include "keypressed_event.h"


static inline void _create_projetile_on_update(ecs_world_t *world, Transform_Comp_t transform, ProjectileEmitter_comp_t emitter, ecs_entity_t id);
static inline void _create_projectile_on_keypressed_event(ecs_world_t *world, void *keypressed_event);


void emitprojectile_system_update(ecs_iter_t *it) {
    float dt = it->delta_time;
    ecs_world_t *world = it->world;

    Transform_Comp_t *transform = ecs_field(it, Transform_Comp_t, 0);
    ProjectileEmitter_comp_t *projectile_emitter = ecs_field(it, ProjectileEmitter_comp_t, 1);

    for (int i = 0; i < it->count; i++) {
        if (projectile_emitter[i].emitting_frequency==0) { continue; }
        if (projectile_emitter[i].emitting_timer <= 0) {
            projectile_emitter[i].emitting_timer = projectile_emitter[i].emitting_frequency;
            _create_projetile_on_update(world, transform[i], projectile_emitter[i], it->entities[i]);
        } else {
            projectile_emitter[i].emitting_timer -= dt;
        }
    }

    return;
}

void emitprojectile_sys_subscribe(EventBus_t *event_bus) {
    EventCallack_t keypressed_callback = { .callback=&_create_projectile_on_keypressed_event };
    subscribe_to_event(event_bus, KEY_PRESSED_EVENT, keypressed_callback);

    return;
}


static inline void _create_projetile_on_update(ecs_world_t *world, Transform_Comp_t transform, ProjectileEmitter_comp_t emitter, ecs_entity_t id) {
    ecs_entity_t projetile = ecs_new(world);

    ECS_COMPONENT_DECLARE(Sprite_Comp_t);
    ECS_COMPONENT_DECLARE(Transform_Comp_t);
    ECS_COMPONENT_DECLARE(RigidBody_Comp_t);
    ECS_COMPONENT_DECLARE(BoxCollider_Comp_t);
    ECS_COMPONENT_DECLARE(Projectile_Comp_t);

    if (ecs_has(world, id, Sprite_Comp_t)) {
        Sprite_Comp_t *sprite_p = ecs_get_mut(world, id, Sprite_Comp_t);
        Rectangle sprite_rec = sprite_p->rec;

        transform.position.x += (transform.scale * sprite_rec.width)/2;
        transform.position.y += (transform.scale * sprite_rec.height)/2;
    }

    ecs_set(world, projetile, Transform_Comp_t, {
            .position=transform.position, .rotation=0.f, .scale=1.f });

    ecs_set(world, projetile, RigidBody_Comp_t, { .velocity=emitter.velocity });

    ecs_set(world, projetile, Sprite_Comp_t, {
            .texture_id=BULLET_TEXTURE, .z_index=3, .color=WHITE,
            .rec.width=4, .rec.height=4, });

    ecs_set(world, projetile, BoxCollider_Comp_t, { .height=4, .width=4 });

    ecs_set(world, projetile, Projectile_Comp_t, {
            .damage=emitter.damage, .duration_timer=emitter.on_screen_duration,
            .is_friendly=emitter.is_friendly, .emitting_entt_id=id, });

    return;
}
static inline void _create_projectile_on_keypressed_event(ecs_world_t *world, void *keypressed_event) {
    KeyPressed_Event_t key_pressed = *(KeyPressed_Event_t*)keypressed_event;

    if (key_pressed.symbol != KEY_SPACE || key_pressed.player == 0) { return; }

    ECS_COMPONENT_DECLARE(Transform_Comp_t);
    ECS_COMPONENT_DECLARE(RigidBody_Comp_t);
    ECS_COMPONENT_DECLARE(ProjectileEmitter_comp_t);

    ecs_entity_t id = key_pressed.player;

    ProjectileEmitter_comp_t *projectile_emitter = ecs_get_mut(world, id, ProjectileEmitter_comp_t);
    Transform_Comp_t *transform = ecs_get_mut(world, id, Transform_Comp_t);
    RigidBody_Comp_t *rigidbody = ecs_get_mut(world, id, RigidBody_Comp_t);

    Vector2 projectile_velocity=projectile_emitter->velocity;
    int direction_x = 0;
    int direction_y = 0;
    if (rigidbody->velocity.x > 0) direction_x = +1; if (rigidbody->velocity.x < 0) direction_x = -1;
    if (rigidbody->velocity.y > 0) direction_y = +1; if (rigidbody->velocity.y < 0) direction_y = -1;

    projectile_velocity.x=projectile_emitter->velocity.x*direction_x;
    projectile_velocity.y=projectile_emitter->velocity.y*direction_y;

    ProjectileEmitter_comp_t projetile_emitted = *projectile_emitter;
    projetile_emitted.velocity = projectile_velocity;

    _create_projetile_on_update(world, *transform, projetile_emitted, id);

    return;
}
