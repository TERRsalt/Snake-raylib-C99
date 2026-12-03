#include "gameOver.h"

#include <raylib.h>

#include "colors.h"
#include "game.h"
#include "display.h"
#include "snakeBody.h"

void gameOver(char *scene, char *direction) {
    const char *textTop = "Game Over";
    int fontSize = 80;
    int textWidth = MeasureText(textTop, fontSize);
    DrawText(textTop, (SCREEN_WIDTH - textWidth) / 2, 2 * (SCREEN_HEIGHT - fontSize) / 5, fontSize, GAME_OVER_COLOR);

    const char *textBottom = "Click [R] to restart or [Q] to quit to the main menu";
    fontSize = 40;
    textWidth = MeasureText(textBottom, fontSize);
    DrawText(textBottom, (SCREEN_WIDTH - textWidth) / 2, 3 * (SCREEN_HEIGHT - fontSize) / 5, fontSize, GAME_OVER_COLOR);

    if (IsKeyPressed(KEY_R)) {
        *scene = 'g';
        snakeHead = SnakeBody_free(snakeHead);
        gameInit(direction);
    }

    else if (IsKeyPressed(KEY_Q)) CloseWindow(); // *scene = 'm';
}