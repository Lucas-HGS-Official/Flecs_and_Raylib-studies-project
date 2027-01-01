#include "collision_system.h"

#include <raylib.h>
#include <stdbool.h>
#include <stdint.h>

#include "collision_event.h"

#include "flecs.h"
#include "event_bus.h"
#include "game.h"

#include "transform_comp.h"
#include "boxcollider_comp.h"


void collision_sys_update(ecs_iter_t *it) {
    CollisionSysParams collision_param = *(CollisionSysParams*) it->param;
    ecs_world_t *world = collision_param.world;
    EventBus_t *event_bus = collision_param.event_bus;

    Transform_Comp_t *transform = ecs_field(it, Transform_Comp_t, 0);
    BoxCollider_Comp_t *boxcollider = ecs_field(it, BoxCollider_Comp_t, 1);

    for (int i = 0; i < it->count; i++) {
        ecs_entity_t id = it->entities[i];

        Rectangle collision_box_entt = {
            .width=boxcollider[i].width,
            .height=boxcollider[i].height,
            .x=boxcollider[i].x + transform[i].position.x,
            .y=boxcollider[i].y + transform[i].position.y,
        };

        bool is_colliding = false;

        for (int j=i+1; j < it->count; j++) {
            ecs_entity_t collided_entt = it->entities[j];

            if (id == collided_entt) {
                continue;
            }

            Transform_Comp_t *transform_collided_entt = ecs_field(it, Transform_Comp_t, 0);
            BoxCollider_Comp_t *boxcollider_collided_entt = ecs_field(it, BoxCollider_Comp_t, 1);

            Rectangle collided_box_entt = {
                .width=boxcollider_collided_entt[j].width,
                .height=boxcollider_collided_entt[j].height,
                .x=boxcollider_collided_entt[j].x + transform_collided_entt[j].position.x,
                .y=boxcollider_collided_entt[j].y + transform_collided_entt[j].position.y,
            };

            is_colliding = CheckCollisionRecs(collision_box_entt, collided_box_entt);
            if (is_colliding) {
                Collision_Event_t collision_event = {
                    .a=id,
                    .b=collided_entt,
                };

                emit_event(world, event_bus, COLLISION_EVENT, &collision_event);
            }
        }
    }
}
