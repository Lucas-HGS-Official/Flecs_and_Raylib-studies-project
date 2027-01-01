#include "camera_system.h"

#include "camera_comp.h"
#include "transform_comp.h"


void camera_sys_update(ecs_iter_t *it) {
    Camera_Comp_t *camera = ecs_field(it, Camera_Comp_t, 0);
    Transform_Comp_t *transform = ecs_field(it, Transform_Comp_t, 1);

    for (int i = 0; i < it->count; i++) {
        Vector2 *cam_target = &camera->cam->target;

        *cam_target = transform->position;
        cam_target->x=Clamp(cam_target->x, camera->min.x, camera->max.x);
        cam_target->y=Clamp(cam_target->y, camera->min.y, camera->max.y);
    }

    return;
}
