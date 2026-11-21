#include <time.h>

#include <raylib.h>

#include "colors.h"
#include "game.h"
#include "gameOver.h"
#include "screen.h"
#include "snakeBody.h"

//todo // Add the pause and main menu scenes and an ability to lose on snake touching snake (and also visible head)
int main(void) {
    SetRandomSeed(time(NULL));

    screenInit();

    char scene = 'o'; // `m` - main Menu, `g` - Game, `o` - game Over, `p` - Pause
    char direction;
    gameInit(&direction);

    SetExitKey(KEY_NULL);
    while (!WindowShouldClose()) {
        BeginDrawing();

        ClearBackground(BACKGROUND_COLOR);

        DrawRectangleLinesEx(MAIN_OUTLINE, GRID_WIDTH, COLOR);

        DrawFPS(10, 10);

        if (scene == 'g') game(&scene, &direction);
        else if (scene == 'o') gameOver(&scene, &direction);

        EndDrawing();
    }

    CloseWindow();

    snakeHead = SnakeBody_free(snakeHead);

    return 0;
}