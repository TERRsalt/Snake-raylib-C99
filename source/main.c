#include <time.h>

#include <raylib.h>

#include "colors.h"
#include "game.h"
#include "gameOver.h"
#include "pause.h"
#include "display.h"
#include "mainMenu.h"
#include "snakeBody.h"

int main(void) {
    SetRandomSeed(time(NULL));

    screenInit();

    char scene = 'm'; // 'm' - main Menu, 'g' - Game, 'p' - Pause, 'o' - game Over
    char direction;
    unsigned points = 0;
    gameInit(&direction);

    SetExitKey(KEY_NULL);
    while (!WindowShouldClose()) {
        BeginDrawing();

        ClearBackground(BACKGROUND_COLOR);

        DrawRectangleLinesEx(MAIN_OUTLINE, GRID_WIDTH, COLOR);

        if (scene == 'm') mainMenu(&scene, &direction);
        else if (scene == 'g') game(&scene, &direction, &points);
        else if (scene == 'p') pause(&scene, &points);
        else gameOver(&scene, &direction, &points);

        EndDrawing();
    }

    CloseWindow();

    snakeHead = SnakeBody_free(snakeHead);

    return 0;
}