#include "keyboardcontrol_system.h"

#include "flecs.h"

#include "keyboardcontrol_comp.h"
#include "rigidbody_comp.h"
#include "sprite_comp.h"

#include "keypressed_event.h"


ECS_SYSTEM_DECLARE(keyboard_control_system_update);


static inline void _on_key_pressed(ecs_world_t *world, void *keypressed_event);


void keyboard_control_system_update(ecs_iter_t *it) {
    int key = *(int*)it->param;

    KeyboardControl_Comp_t *keyboard_control = ecs_field(it, KeyboardControl_Comp_t, 0);
    RigidBody_Comp_t *rigidbody = ecs_field(it, RigidBody_Comp_t, 1);
    Sprite_Comp_t *sprite = ecs_field(it, Sprite_Comp_t, 2);

    for (int i=0; i < it->count; i++) {
        switch (key) {
            case KEY_UP:
                rigidbody[i].velocity = keyboard_control[i].up_velocity;
                sprite[i].rec.y = sprite[i].rec.height * 0;
                break;

            case KEY_DOWN:
                rigidbody[i].velocity = keyboard_control[i].down_velocity;
                sprite[i].rec.y = sprite[i].rec.height * 2;
                break;

            case KEY_RIGHT:
                rigidbody[i].velocity = keyboard_control[i].right_velocity;
                sprite[i].rec.y = sprite[i].rec.height * 1;
                break;

            case KEY_LEFT:
                rigidbody[i].velocity = keyboard_control[i].left_velocity;
                sprite[i].rec.y = sprite[i].rec.height * 3;
                break;
        }
    }

    return;
}

void keyboardcontrol_sys_subscribe(EventBus_t *event_bus) {
}

static void _keyboardcontrol_system_on_key_pressed(ecs_world_t *world, void *keypressed_event) {
    KeyPressed_Event_t key_pressed = *(KeyPressed_Event_t*)keypressed_event;
    ecs_run(world, ecs_id(keyboard_control_system_update), 0.f, &key_pressed.symbol);

    return;
}
