#include "game.h"

#include <raylib.h>


Game_t *create_game(void) {
    Game_t *game = (Game_t*)MemAlloc(sizeof(Game_t));
    *game = (Game_t) {0};

    game->world = ecs_init();

    game->screen_size = (Vector2) { .x=WINDOW_WIDTH, .y=WINDOW_HEIGHT };
    game->title = "raylib [core] example - basic window";

    InitWindow((int)game->screen_size.x, (int)game->screen_size.y, game->title);
    SetWindowState(FLAG_WINDOW_UNDECORATED);
    SetTargetFPS(FPS);

    if (IsWindowReady()) {
        game->is_running = true;
    }

    return game;
}
void run_game(Game_t *game) {

    // while (!WindowShouldClose()) {
        // process_input(game);
        // update_game(game, GetFrameTime());
        // render_game(game);
    // }
    while (!WindowShouldClose())    // Detect window close button or ESC key
        {
            // Update
            //----------------------------------------------------------------------------------
            // TODO: Update your variables here
            //----------------------------------------------------------------------------------

            // Draw
            //----------------------------------------------------------------------------------
            BeginDrawing();

                ClearBackground(RAYWHITE);

                DrawText("Congrats! You created your first window!", 190, 200, 20, LIGHTGRAY);

            EndDrawing();
            //----------------------------------------------------------------------------------
        }

    return;
}
void destroy_game(Game_t *game) {
    ecs_fini(game->world);

    if (IsWindowReady()) {
        CloseWindow();
        MemFree(game);
    }

    return;
}
