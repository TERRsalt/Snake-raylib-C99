#include "gameOver.h"

#include <raylib.h>

#include "colors.h"
#include "game.h"
#include "points.h"
#include "snakeBody.h"
#include "textInTheMiddle.h"

void gameOver(char *scene, char *direction, unsigned *points) {
    displayPoints(points);

    textInTheMiddle("Game Over", "Click [R] to restart or [Q] to quit to the main menu", GAME_OVER_COLOR);

    if (IsKeyPressed(KEY_R)) {
        *scene = 'g';
        snakeHead = SnakeBody_free(snakeHead);
        gameInit(direction);

        *points = 0;
    }

    else if (IsKeyPressed(KEY_Q)) {
        *scene = 'm';
        *points = 0;
    }
}