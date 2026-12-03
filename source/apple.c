#include "apple.h"

#include <raylib.h>

#include "colors.h"
#include "display.h"
#include "snakeBody.h"

Vector2 appleLocation;

void spawnApple(Vector2 *apple) {
    const float randomRow = (float)GetRandomValue(0, NUMBER_OF_COLUMNS - 1);
    const float randomColumn = (float)GetRandomValue(0, NUMBER_OF_ROWS - 1);
    Vector2 randomXY = {.x = randomRow, .y = randomColumn};

    while (SnakeBody_checkIfTheSnakeBodyIsCollidingWithRect(snakeHead, randomXY)) {
        randomXY.x = (float)GetRandomValue(0, NUMBER_OF_COLUMNS - 1);
        randomXY.y = (float)GetRandomValue(0, NUMBER_OF_ROWS - 1);
    }

    apple->x = randomRow;
    apple->y = randomColumn;
}

void drawApple(const Vector2 *apple, const int rowStep, const int columnStep) {
    DrawRectangle(rowStep * ((int)apple->x + 1), columnStep * ((int)apple->y + 1),
            40, 40, APPLE_COLOR);
}