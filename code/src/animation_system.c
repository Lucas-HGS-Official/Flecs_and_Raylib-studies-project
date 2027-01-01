#include "animation_system.h"

#include <raylib.h>

#include "sprite_comp.h"
#include "animation_comp.h"


void animation_sys_update(ecs_iter_t *it) {
    float dt = it->delta_time;
    // float dt = *(float *)it->param;

    Sprite_Comp_t *sprite = ecs_field(it, Sprite_Comp_t, 0);
    Animation_Comp_t *animation = ecs_field(it, Animation_Comp_t, 1);

    for (int i = 0; i < it->count; i++) {
        if (animation->current_frame >= animation->num_frames) {
            animation->current_frame = 0;
        }
        if (animation->timer < 0.f) {
            animation->timer = animation->frame_time;
            animation->current_frame++;
        }
        animation->timer -= dt;

        sprite->rec.x = sprite->rec.width * animation->current_frame;
    }

    return;
}
