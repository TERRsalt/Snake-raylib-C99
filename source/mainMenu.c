#include "mainMenu.h"

#include <raylib.h>

#include "colors.h"
#include "game.h"
#include "snakeBody.h"
#include "textInTheMiddle.h"

void mainMenu(char *scene, char *direction) {
    textInTheMiddle("Snake", "Click [Enter] to play the game", PAUSE_COLOR);

    if (IsKeyPressed(KEY_ENTER)) {
        *scene = 'g';
        snakeHead = SnakeBody_free(snakeHead);
        gameInit(direction);
    }
}