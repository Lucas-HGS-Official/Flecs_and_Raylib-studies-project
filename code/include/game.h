#pragma once

#include <raylib.h>
#include "flecs_no_addons.h"


static const int WINDOW_WIDTH = 800;
static const int WINDOW_HEIGHT = 600;

static const int FPS = 60;


typedef enum LEVELS_E {
    FIRST_LVL,

    NUM_LVLS,
} LEVELS_E ;


typedef struct Game_t {
    ecs_world_t *world;
    // Game_Entts_t *game_entts;
    // AssetsManager_t *assets_manager;
    // EventBus_t *event_bus;
    char *title;
    bool is_running;
    bool is_debugging;
    Vector2 screen_size;
    Camera2D camera;
} Game_t;


Game_t *create_game(void);
void run_game(Game_t *game);
void destroy_game(Game_t *game);

void process_input(Game_t *game);
void update_game(Game_t *game, float dt);
void render_game(Game_t *game);
void setup_game(Game_t *game);

void game_load_lvl(Game_t *game, LEVELS_E lvl_to_load);
