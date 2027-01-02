#include "rendercollider_system.h"

#include <raylib.h>
#include <stdbool.h>
#include <stdint.h>

#include "flecs.h"
#include "transform_comp.h"
#include "boxcollider_comp.h"

void rendercollider_sys_update(ecs_iter_t *it) {
    RenderColliderSysParam param = *(RenderColliderSysParam*)it->param;

    Camera2D *camera = param.camera;
    bool is_debugging = param.is_debugging;

    if (!is_debugging) { return; }

    Transform_Comp_t *transform = ecs_field(it, Transform_Comp_t, 0);
    BoxCollider_Comp_t *boxcollider = ecs_field(it, BoxCollider_Comp_t, 1);

    for (int i = 0; i < it->count; i++) {
        Rectangle collision_box_entt = {
            .width=boxcollider[i].width,
            .height=boxcollider[i].height,
            .x=boxcollider[i].x + transform[i].position.x,
            .y=boxcollider[i].y + transform[i].position.y,
        };

        BeginMode2D(*camera);
            DrawRectangleLinesEx(collision_box_entt, 1.f, YELLOW);
        EndMode2D();
    }
}
