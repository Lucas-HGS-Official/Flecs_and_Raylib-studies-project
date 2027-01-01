#include "game.h"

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

#include "keypressed_event.h"


struct Game_Entts_t {
    ecs_entity_t *tile_darr;
    ecs_entity_t tank;
    ecs_entity_t truck;
    ecs_entity_t chopper;
    ecs_entity_t radar;

    bool is_game_entts_initialized;
};


Game_t *create_game(void) {
    Game_t *game = (Game_t*)MemAlloc(sizeof(Game_t));
    *game = (Game_t) {0};

    game->game_entts = (Game_Entts_t*)MemAlloc(sizeof(Game_Entts_t));
    *game->game_entts = (Game_Entts_t) {0};
    game->game_entts->is_game_entts_initialized = true;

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

    return;
}
void render_game(Game_t *game) {
    BeginDrawing();

        ClearBackground(RAYWHITE);

        DrawText("Congrats! You created your first window!", 190, 200, 20, LIGHTGRAY);

    EndDrawing();

    return;
}
void setup_game(Game_t *game) {
    ecs_world_t *world = game->world;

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

    return;
}

void game_load_lvl(Game_t *game, LEVELS_E lvl_to_load) {

    return;
}
