#include "game.h"

#include <stdbool.h>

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
        KeyPressed_Event_t key_pressed_event = { .symbol=key_pressed };
        emit_event(game->world, game->event_bus, KEY_PRESSED_EVENT, &key_pressed_event);
    }

    return;
}
void update_game(Game_t *game, float dt) {
    event_bus_reset(game->event_bus);
    ecs_world_t *world = game->world;
    Systems_t *systems=game->systems;

//     damage_system_subscribe_to_events(game->event_bus);
//     keyboard_control_system_subscribe_to_events(game->event_bus);
//     emitprojectile_system_subscribe_to_events(game->event_bus);
//
    ecs_run(world, systems->movement, 0.f, &dt);
    ecs_run(world, systems->animation, 0.f, &dt);
    ecs_run(world, systems->camera, 0.f, NULL);

    CollisionSysParams collision_param = { .world=world, .event_bus=game->event_bus };
    ecs_run(world, systems->collision, 0.f, &collision_param);
//     damage_system_update(&systems[DAMAGE_SYS], game->world);
//     emit_projectile_system_update(&systems[EMITPROJECTILE_SYS], game->world, dt);
//     projectile_life_system_update(&systems[PROJECTILELIFE_SYS], game->world, dt);


    return;
}
void render_game(Game_t *game) {
    ecs_world_t *world = game->world;
    Systems_t *systems=game->systems;

    BeginDrawing();

        ClearBackground(RAYWHITE);

        DrawText("Congrats! You created your first window!", 190, 200, 20, LIGHTGRAY);

        RenderSysParams render_param = {
            .camera=&game->camera,
            .assets_manager=game->assets_manager,
        };
        ecs_run(world, systems->render, 0.f, &render_param);
        // rendercollider_system_update(&systems[RENDERCOLLIDER_SYS], &game->camera, game->world, game->is_debugging);

    EndDrawing();

    return;
}
void setup_game(Game_t *game) {
    ecs_world_t *world = game->world;
    Systems_t *systems=game->systems;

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
    // TODO:
    // systems[RENDERCOLLIDER_SYS] = init_system(2, TRANSFORM_COMP, BOXCOLLIDER_COMP);
    // log_info("render collider system initialized");
    // systems[DAMAGE_SYS] = init_system(1, BOXCOLLIDER_COMP);
    // log_info("damage system initialized");
    // systems[KEYBOARDCONTROL_SYS] = init_system(3, KEYBOARDCONTROL_COMP, RIGIDBODY_COMP, SPRITE_COMP);
    // log_info("keyboard control system initialized");
    // systems[EMITPROJECTILE_SYS] = init_system(2, PROJECTILEEMITTER_COMP, TRANSFORM_COMP);
    // log_info("emit projectile system initilized");
    // systems[PROJECTILELIFE_SYS] = init_system(1, PROJECTILE_COMP);
    // log_info("projectile life system initilized");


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

    return;
}
