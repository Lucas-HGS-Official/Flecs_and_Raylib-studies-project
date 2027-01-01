#include "render_system.h"

#include <stdio.h>

#include <raylib.h>
#include "assets_manager.h"
#include "darray.h"

#include "sprite_comp.h"
#include "transform_comp.h"


typedef struct Renderable_Entity {
    Transform_Comp_t *transform;
    Sprite_Comp_t *sprite;
} Renderable_Entity;


static int _comp_z_index(const void * elem1, const void * elem2);

void render_sys_update(ecs_iter_t *it) {
    RenderSysParams render_sys_params = *(RenderSysParams *)it->param;

    Camera2D *camera = render_sys_params.camera;
    AssetsManager_t *assets_manager = render_sys_params.assets_manager;

    Transform_Comp_t *transform = ecs_field(it, Transform_Comp_t, 0);
    Sprite_Comp_t *sprite = ecs_field(it, Sprite_Comp_t, 1);

    Renderable_Entity *render_entt_darr=NULL;

    for (int i = 0; i < it->count; i++) {
        Renderable_Entity new_render_entt = {
            .transform=&transform[i],
            .sprite=&sprite[i],
        };

        darray_push(render_entt_darr, new_render_entt);
    }

    qsort(render_entt_darr, darray_size(render_entt_darr), sizeof(Renderable_Entity), _comp_z_index);

    for (int i=0; i<darray_size(render_entt_darr); i++) {
        sprite = render_entt_darr[i].sprite;
        transform = render_entt_darr[i].transform;

        Texture2D entt_texture = assets_manager->textures_arr[sprite->texture_id];
        Rectangle entt_dest_rec = {
            .x=transform->position.x,
            .y=transform->position.y,
            .width=sprite->rec.width * transform->scale,
            .height=sprite->rec.height * transform->scale,
        };
        Rectangle entt_src_rec = sprite->rec;

        if (!sprite->is_fixed) {
            BeginMode2D(*camera);

            DrawTexturePro(entt_texture, entt_src_rec, entt_dest_rec, sprite->origin, transform->rotation, sprite->color);

            EndMode2D();
        } else {
            DrawTexturePro(entt_texture, entt_src_rec, entt_dest_rec, sprite->origin, transform->rotation, sprite->color);
        }
    }

    darray_free(render_entt_darr);

    return;
}


static int _comp_z_index(const void * elem1, const void * elem2)  {
   if (((Renderable_Entity*)elem1)->sprite == NULL || ((Renderable_Entity*)elem2)->sprite == NULL) {
       return 0;
   }

   uint32_t f = ((Renderable_Entity*)elem1)->sprite->z_index;
   uint32_t s = ((Renderable_Entity*)elem2)->sprite->z_index;

   if (f > s) return  1;
   if (f < s) return -1;
   return 0;
}
