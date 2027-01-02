#include "game.h"

#include <stdbool.h>
#include <stdio.h>

#include <raylib.h>
#include "flecs.h"

#include "darray.h"

#include "Position.h"
#include "Velocity.h"
#include "animation_comp.h"
#include "boxcollider_comp.h"
#include "camera_comp.h"
#include "health_comp.h"
#include "keyboardcontrol_comp.h"
#include "projectile_comp.h"
#include "projectileemitter_comp.h"
#include "rigidbody_comp.h"
#include "sprite_comp.h"
#include "transform_comp.h"

#include "Move.h"
#include "animation_system.h"
#include "camera_system.h"
#include "render_system.h"
#include "movement_system.h"
#include "collision_system.h"
#include "rendercollider_system.h"
#include "damage_system.h"
#include "keyboardcontrol_system.h"
#include "emitprojectile_system.h"
#include "projectilelife_system.h"

#include "keypressed_event.h"


struct Game_Entts_t {
    ecs_entity_t *tile_darr;
    ecs_entity_t tank;
    ecs_entity_t truck;
    ecs_entity_t chopper;
    ecs_entity_t radar;

    bool is_game_entts_initialized;
};
struct Systems_t {
    ecs_entity_t animation;
    ecs_entity_t camera;
    ecs_entity_t render;
    ecs_entity_t movement;
    ecs_entity_t collision;
    ecs_entity_t render_collider;
    ecs_entity_t keyboard_control;
    ecs_entity_t emit_projectile;
    ecs_entity_t projectile_life;

    bool is_systems_initilized;
};


Game_t *create_game(void) {
    Game_t *game = (Game_t*)MemAlloc(sizeof(Game_t));
    *game = (Game_t) {0};

    game->game_entts = (Game_Entts_t*)MemAlloc(sizeof(Game_Entts_t));
    *game->game_entts = (Game_Entts_t) {0};
    game->game_entts->is_game_entts_initialized = true;

    game->systems = (Systems_t*)MemAlloc(sizeof(Systems_t));
    *game->systems = (Systems_t) {0};
    game->systems->is_systems_initilized = true;

    game->screen_size = (Vector2) { .x=WINDOW_WIDTH, .y=WINDOW_HEIGHT };
    game->title = "raylib [core] example - basic window";

    InitWindow(game->screen_size.x, game->screen_size.y, game->title);
    SetWindowState(FLAG_WINDOW_UNDECORATED);
    SetTargetFPS(FPS);

    if (IsWindowReady()) {
        game->is_running = true;
    }

    game->world = ecs_init();
    game->assets_manager = init_assets_manager();
    game->event_bus = create_eventbus();

    return game;
}
void run_game(Game_t *game) {
    setup_game(game);
    while (game->is_running) {
        process_input(game);
        update_game(game, GetFrameTime());
        render_game(game);
    }

    return;
}
void destroy_game(Game_t *game) {
    if (game->assets_manager != NULL) {
        destroy_assets_manager(game->assets_manager);
    }
    if (game->event_bus->is_eventbus_initialized) {
        destroy_eventbus(game->event_bus);
    }
    if (game->game_entts->is_game_entts_initialized) {
        darray_free(game->game_entts->tile_darr);
        MemFree(game->game_entts);
    }
    if (game->systems->is_systems_initilized) {
        MemFree(game->systems);
    }

    ecs_fini(game->world);

    if (IsWindowReady()) {
        CloseWindow();
        MemFree(game);
    }

    return;
}


void process_input(Game_t *game) {
    if (IsKeyPressed(KEY_ESCAPE)) {
        game->is_running = false;
    }
    if (IsKeyPressed(KEY_D)) {
        game->is_debugging = !game->is_debugging;
    }
    int key_pressed = -1;
    while (key_pressed != 0) {
        key_pressed = GetKeyPressed();
        if (key_pressed == 0) { break; }
        KeyPressed_Event_t key_pressed_event = {
            .symbol=key_pressed, .player=game->game_entts->chopper };
        emit_event(game->world, game->event_bus, KEY_PRESSED_EVENT, &key_pressed_event);
    }

    return;
}
void update_game(Game_t *game, float dt) {
    event_bus_reset(game->event_bus);
    ecs_world_t *world = game->world;
    Systems_t *systems=game->systems;

//     damage_sys_subscribe(game->event_bus);
//     keyboardcontrol_sys_subscribe(game->event_bus);
//     emitprojectile_sys_subscribe(game->event_bus);
//
//     ecs_run(world, systems->movement, dt, NULL);
//     ecs_run(world, systems->animation, dt, NULL);
//     ecs_run(world, systems->camera, 0.f, NULL);
//
//     CollisionSysParams collision_param = { .world=world, .event_bus=game->event_bus };
//     ecs_run(world, systems->collision, 0.f, game->event_bus);
//     ecs_run(world, systems->emit_projectile, dt, NULL);
//     ecs_run(world, systems->projectile_life, dt, NULL);

    // ecs_run(world, systems->damage_system, 0.f, NULL);

    // TODO: Error bellow
    // systems->render_collider=ecs_system_update(world, systems->render_collider, NULL);
    // systems->render=ecs_system_update(world, systems->render, NULL);
    // systems->projectile_life=ecs_system_update(world, systems->projectile_life, NULL);
    // systems->movement=ecs_system_update(world, systems->movement, NULL);
    // systems->keyboard_control=ecs_system_update(world, systems->keyboard_control, NULL);
    // systems->animation=ecs_system_update(world, systems->animation, NULL);
    // systems->camera=ecs_system_update(world, systems->camera, NULL);
    // systems->collision=ecs_system_update(world, systems->collision, NULL);
    // systems->emit_projectile=ecs_system_update(world, systems->emit_projectile, NULL);

    ecs_progress(world, dt);

    return;
}
void render_game(Game_t *game) {
    ecs_world_t *world = game->world;
    Systems_t *systems=game->systems;

    BeginDrawing();

        ClearBackground(RAYWHITE);

        DrawText("Congrats! You created your first window!", 190, 200, 20, LIGHTGRAY);

//         RenderSysParams render_param = {
//             .camera=&game->camera, .assets_manager=game->assets_manager, };
//         ecs_run(world, systems->render, 0.f, &render_param);
//
//         RenderColliderSysParam render_collider_param = {
//             .camera=&game->camera, .is_debugging=game->is_debugging, };
//         ecs_run(world, systems->render_collider, 0.f, &render_collider_param);

    EndDrawing();

    return;
}
void setup_game(Game_t *game) {
    ecs_world_t *world = game->world;
    Systems_t *systems = game->systems;
    Game_Entts_t *entts = game->game_entts;

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_COMPONENT(world, Animation_Comp_t);
    ECS_COMPONENT(world, BoxCollider_Comp_t);
    ECS_COMPONENT(world, Camera_Comp_t);
    ECS_COMPONENT(world, Health_Comp_t);
    ECS_COMPONENT(world, KeyboardControl_Comp_t);
    ECS_COMPONENT(world, Projectile_Comp_t);
    ECS_COMPONENT(world, ProjectileEmitter_comp_t);
    ECS_COMPONENT(world, RigidBody_Comp_t);
    ECS_COMPONENT(world, Sprite_Comp_t);
    ECS_COMPONENT(world, Transform_Comp_t);

    ECS_SYSTEM(world, Move, 0, Position, Velocity);

    ECS_SYSTEM(world, animation_sys_update, 0, Sprite_Comp_t, Animation_Comp_t);
    systems->animation = ecs_id(animation_sys_update);

    ECS_SYSTEM(world, camera_sys_update, 0, Camera_Comp_t, Transform_Comp_t);
    systems->camera = ecs_id(camera_sys_update);

    ECS_SYSTEM(world, render_sys_update, 0, Transform_Comp_t, Sprite_Comp_t);
    systems->render = ecs_id(render_sys_update);

    ECS_SYSTEM(world, movement_sys_update, 0, Transform_Comp_t, RigidBody_Comp_t);
    systems->movement = ecs_id(movement_sys_update);

    ECS_SYSTEM(world, collision_sys_update, 0, Transform_Comp_t, BoxCollider_Comp_t);
    systems->collision = ecs_id(collision_sys_update);

    ECS_SYSTEM(world, rendercollider_sys_update, 0, Transform_Comp_t, BoxCollider_Comp_t);
    systems->render_collider = ecs_id(rendercollider_sys_update);

    ECS_SYSTEM(world, keyboard_control_system_update, 0, KeyboardControl_Comp_t, RigidBody_Comp_t, Sprite_Comp_t);
    systems->keyboard_control = ecs_id(keyboard_control_system_update);

    ECS_SYSTEM(world, emitprojectile_system_update, 0, Transform_Comp_t, ProjectileEmitter_comp_t);
    systems->emit_projectile = ecs_id(emitprojectile_system_update);

    ECS_SYSTEM(world, projectilelife_sys_update, 0, Projectile_Comp_t);
    systems->projectile_life = ecs_id(projectilelife_sys_update);

    // ECS_SYSTEM(world, damage_sys_update, 0, NULL);
    // systems->damage_system = ecs_id(damage_sys_update);

    // TODO:


    game_load_lvl(game, 0);

    return;
}

void game_load_lvl(Game_t *game, LEVELS_E lvl_to_load) {
    AssetsManager_t *assets_manager = game->assets_manager;
    ecs_world_t *world = game->world;
    Game_Entts_t *entts = game->game_entts;

    assets_manager_add_texture(assets_manager, "assets/images/tank-panther-right.png", TANK_PANTHER_RIGHT_TEXTURE);
    assets_manager_add_texture(assets_manager, "assets/images/truck-ford-left.png", TRUCK_FORD_LEFT_TEXTURE);
    assets_manager_add_texture(assets_manager, "assets/tilemaps/jungle.png", TILESET_TEXTURE);
    assets_manager_add_texture(assets_manager, "assets/images/chopper-spritesheet.png", CHOPPER_SPRITESHEET_TEXTURE);
    assets_manager_add_texture(assets_manager, "assets/images/radar.png", RADAR_SPRITESHEET_TEXTURE);
    assets_manager_add_texture(assets_manager, "assets/images/bullet.png", BULLET_TEXTURE);

    assets_manager_add_font(assets_manager, "assets/fonts/arial.ttf", ARIAL_FONT);
    assets_manager_add_font(assets_manager, "assets/fonts/charriot.ttf", CHARRIOT_FONT);

    ECS_COMPONENT_DECLARE(RigidBody_Comp_t);
    ECS_COMPONENT_DECLARE(Transform_Comp_t);
    ECS_COMPONENT_DECLARE(Sprite_Comp_t);
    ECS_COMPONENT_DECLARE(BoxCollider_Comp_t);
    ECS_COMPONENT_DECLARE(Health_Comp_t);
    ECS_COMPONENT_DECLARE(ProjectileEmitter_comp_t);

    entts->tank = ecs_new(world);
//
//     ecs_set(world, entts->tank, RigidBody_Comp_t, { (Vector2) { .x=10, .y=0, } });
//
//     ecs_set(world, entts->tank, Transform_Comp_t,
//         { .position.x=10, .position.y=3, .rotation=0.f, .scale=1.f, });
//
//     ecs_set(world, entts->tank, Sprite_Comp_t, {
//         .texture_id=TANK_PANTHER_RIGHT_TEXTURE, .z_index=1, .color=WHITE,
//         .rec.height=32, .rec.width=32, });
//
//     ecs_set(world, entts->tank, BoxCollider_Comp_t, { .height=32, .width=32 });
//
//     ecs_set(world, entts->tank, Health_Comp_t, { 100 });
//
//     ecs_set(world, entts->tank, ProjectileEmitter_comp_t, {
//             .is_friendly=false, .damage=10, .emitting_timer=1.f,
//             .on_screen_duration=10.f, .emitting_frequency=1.f, .velocity.x=100, });


//     entts->chopper = ecs_new(world);
//     tag_entity(&world->Tags, entts->chopper, "player");
//     ecs_set(world, entts->chopper, RIGIDBODY_COMP,
//         &(RigidBody_Comp_t) { .velocity=(Vector2) { 0 }, }
//     );
//     ecs_set(world, entts->chopper, TRANSFORM_COMP,
//         &(Transform_Comp_t) {
//             .position.x=10, .position.y=50, .rotation=0.f, .scale=1.f,
//         }
//     );
//     ecs_set(world, entts->chopper, SPRITE_COMP,
//         &(Sprite_Comp_t) {
//             .texture_id=CHOPPER_SPRITESHEET_TEXTURE, .z_index=1, .color=WHITE,
//             .rec.height=32, .rec.width=32,
//         }
//     );
//     ecs_set(world, entts->chopper, ANIMATION_COMP,
//         &(Animation_Comp_t) {
//             .num_frames=2, .frame_time=.1f, .is_looping=true, .timer=.1f,
//         }
//     );
//     ecs_set(world, entts->chopper, BOXCOLLIDER_COMP,
//         &(BoxCollider_Comp_t) { .height=32, .width=32 }
//     );
//     ecs_set(world, entts->chopper, KEYBOARDCONTROL_COMP,
//         &(KeyboardControl_Comp_t) {
//             .up_velocity.y=-80, .down_velocity.y=80,
//             .left_velocity.x=-80, .right_velocity.x=80,
//         }
//     );
//     ecs_set(world, entts->chopper, HEALTH_COMP,
//         &(Health_Comp_t) { 100 }
//     );
//     ecs_set(world, entts->chopper, PROJECTILEEMITTER_COMP,
//         &(ProjectileEmitter_comp_t) {
//             .damage=20, .emitting_frequency=0, .is_friendly=true,
//             .on_screen_duration=10.f, .velocity={ 200, 200 },
//         }
//     );
//
//
//     entts->radar = ecs_new(world);
//     ecs_set(world, entts->radar, RIGIDBODY_COMP,
//         &(RigidBody_Comp_t) { 0 }
//     );
//     ecs_set(world, entts->radar, TRANSFORM_COMP,
//         &(Transform_Comp_t) {
//             .position.x=WINDOW_WIDTH-64 - 3, .position.y=3,
//             .rotation=0.f, .scale=1.f,
//         }
//     );
//     ecs_set(world, entts->radar, SPRITE_COMP,
//         &(Sprite_Comp_t) {
//             .texture_id=RADAR_SPRITESHEET_TEXTURE, .z_index=2, .is_fixed=true,
//             .color=WHITE,
//             .rec.height=64, .rec.width=64,
//         }
//     );
//     ecs_set(world, entts->radar, ANIMATION_COMP,
//         &(Animation_Comp_t) {
//             .num_frames=8, .frame_time=.05f, .is_looping=true, .timer=.05f,
//         }
//     );
//
//
//     int tile_size = 32;
//     float tile_scale = 2.f;
//     int num_cols = 25;
//     int num_rows = 20;
//
//     char *map_file = LoadFileText("assets/tilemaps/jungle.map");
//
//     int x=0;
//     int y=0;
//     for (int i=0; y<num_rows && x<num_cols; i++) {
//         if (map_file[i] == ',') {
//             int num = 0;
//
//             num = map_file[i-2] - '0';
//             int src_rec_y = num*tile_size;
//             num = map_file[i-1] - '0';
//             int src_rec_x = num*tile_size;
//             Rectangle src_rec = {
//                 .x=src_rec_x, .y=src_rec_y,
//                 .width=tile_size, .height=tile_size,
//             };
//
//             float tile_true_size = tile_scale*tile_size;
//
//             Entity_t new_tile = ecs_new(world);
//             darray_push(entts->tile_darr, new_tile);
//             ecs_set(world, new_tile, TRANSFORM_COMP,
//                 &(Transform_Comp_t) {
//                     .position.x=x*tile_true_size, .position.y=y*tile_true_size,
//                     .rotation=0.f, .scale=tile_scale,
//                 }
//             );
//             ecs_set(world, new_tile, SPRITE_COMP,
//                 &(Sprite_Comp_t) {
//                     .texture_id=TILESET_TEXTURE, .z_index=0, .color=WHITE,
//                     .rec=src_rec,
//                 }
//             );
//
//             x++;
//             if (x>=num_cols-1) {
//                 x=0;
//                 y++;
//             }
//         }
//     }
//
//     UnloadFileText(map_file);
//
//
//     float tilemap_real_size = tile_size*tile_scale;
//     Transform_Comp_t *chopper_transform = world_get_component_of_entity(world, entts->chopper, TRANSFORM_COMP);
//     game->camera = (Camera2D) {
//         .offset.x=WINDOW_WIDTH/2.f, .offset.y=WINDOW_HEIGHT/2.f, .zoom=1.f,
//         .target.x=chopper_transform->position.x,
//         .target.y=chopper_transform->position.y,
//     };
//     ecs_set(world, entts->chopper, CAMERA_COMP,
//         &(Camera_Comp_t) {
//             .cam=&game->camera,
//
//             .min.x=WINDOW_WIDTH/2.f, .min.y=WINDOW_HEIGHT/2.f,
//
//             .max.x=(tilemap_real_size*num_cols)-WINDOW_WIDTH/2.f,
//             .max.y=(tilemap_real_size*num_rows)-WINDOW_HEIGHT/2.f,
//         }
//     );
//
//
//     entts->truck = ecs_new(world);
//     tag_entity(&world->Tags, entts->truck, "truck");
//     ecs_set(world, entts->truck, TRANSFORM_COMP,
//         &(Transform_Comp_t) { .position.x=100, .position.y=3, .scale=1.f, }
//     );
//     ecs_set(world, entts->truck, SPRITE_COMP,
//         &(Sprite_Comp_t) {
//             .color=WHITE, .texture_id=TRUCK_FORD_LEFT_TEXTURE, .z_index=2,
//             .rec.height=32, .rec.width=32,
//         }
//     );
//     ecs_set(world, entts->truck, RIGIDBODY_COMP,
//         &(RigidBody_Comp_t) { .velocity.x=-20, .velocity.y=0, }
//     );
//     ecs_set(world, entts->truck, BOXCOLLIDER_COMP,
//         &(BoxCollider_Comp_t) { .height=32, .width=32 }
//     );
//     ecs_set(world, entts->truck, HEALTH_COMP,
//         &(Health_Comp_t) { 100 }
//     );
//     ecs_set(world, entts->truck, PROJECTILEEMITTER_COMP,
//         &(ProjectileEmitter_comp_t) {
//             .is_friendly=false, .damage=10,
//             .on_screen_duration=10.f, .emitting_frequency=1.f, .velocity.x=100,
//             .emitting_timer=1.f, }
//    );

    return;
}
