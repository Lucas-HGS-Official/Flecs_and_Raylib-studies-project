#include "movement_system.h"

#include <stdint.h>

#include "flecs.h"

#include "rigidbody_comp.h"
#include "transform_comp.h"


void movement_sys_update(ecs_iter_t *it) {
    float dt = *(float *)it->param;

    Transform_Comp_t *transform = ecs_field(it, Transform_Comp_t, 0);
    RigidBody_Comp_t *rigidbody = ecs_field(it, RigidBody_Comp_t, 1);

    for (int i = 0; i < it->count; i++) {
        transform->position.x += rigidbody->velocity.x * dt;
        transform->position.y += rigidbody->velocity.y * dt;
    }

    return;
}
