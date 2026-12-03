#include "game.h"

#include <stdio.h>

#include <raylib.h>

#include "apple.h"
#include "colors.h"
#include "clock.h"
#include "display.h"
#include "snakeBody.h"

static void changeDirection(char *direction, const char whatDirection, int *shouldMoveNow) {
    if (*direction != whatDirection) *shouldMoveNow = 1;
    *direction = whatDirection;
}

static void snakeMoving(char *scene, const char *direction, unsigned *points) {
    Vector2 nextXY = snakeHead->xy;
    if (*direction == 'l') nextXY.x -= 1;
    else if (*direction == 'r') nextXY.x += 1;
    else if (*direction == 'u') nextXY.y -= 1;
    else if (*direction == 'd') nextXY.y += 1;

    if (!(nextXY.x >= 0 && nextXY.x < (float)NUMBER_OF_COLUMNS) || !(nextXY.y >= 0 && nextXY.y < (float)NUMBER_OF_ROWS)
            || SnakeBody_checkIfTheSnakeBodyIsCollidingWithRect(snakeHead->previous, nextXY))
        *scene = 'o';

    else if (nextXY.x == appleLocation.x && nextXY.y == appleLocation.y) {
        snakeHead = SnakeBody_addElementToTheFront(snakeHead, nextXY);
        snakeHead->direction = *direction;

        spawnApple(&appleLocation);
        (*points)++;
    }

    else {
        SnakeBody_changeDirection(snakeHead, *direction);
        SnakeBody_move(snakeHead);
    }
}

void game(char *scene, char *direction, const unsigned *points) {
    // Displaying points

    //todo // Add the points to the game over screen and restart them after a loose
    char pointsString[16];
    snprintf(pointsString, 16, "Points: %u", *points);
    DrawText(pointsString, 40, 2, 40, COLOR);

    // Drawing the grid

    const int rowStep = (int)(MAIN_OUTLINE.height + GRID_WIDTH) / NUMBER_OF_ROWS;
    for (int row = 1; row < NUMBER_OF_ROWS; row++) {
        const float rowY = MAIN_OUTLINE.y + (float)(row * rowStep) + 1;
        const Vector2 startPosition = {.x = MAIN_OUTLINE.x + GRID_WIDTH, .y = rowY};
        const Vector2 endPosition = {.x = MAIN_OUTLINE.x + MAIN_OUTLINE.width - GRID_WIDTH, .y = rowY};
        DrawLineEx(startPosition, endPosition, GRID_WIDTH, SECONDARY_COLOR);
    }
    const int columnStep = (int)(MAIN_OUTLINE.width + GRID_WIDTH) / NUMBER_OF_COLUMNS;
    for (int column = 1; column < NUMBER_OF_COLUMNS; column++) {
        const float columnX = MAIN_OUTLINE.x + (float)(column * columnStep) + 1;
        const Vector2 startPosition = {.x = columnX, .y = MAIN_OUTLINE.y + GRID_WIDTH};
        const Vector2 endPosition = {.x = columnX, .y = MAIN_OUTLINE.y + MAIN_OUTLINE.height - GRID_WIDTH};
        DrawLineEx(startPosition, endPosition, GRID_WIDTH, SECONDARY_COLOR);
    }

    // Drawing the apple

    drawApple(&appleLocation, rowStep, columnStep);

    // Drawing the snake

    static int shouldMoveNow = 0;
    if ((IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT)) && snakeHead->direction != 'r')
        changeDirection(direction, 'l', &shouldMoveNow);
    else if ((IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT)) && snakeHead->direction != 'l')
        changeDirection(direction, 'r', &shouldMoveNow);
    else if ((IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) && snakeHead->direction != 'd')
        changeDirection(direction, 'u', &shouldMoveNow);
    else if ((IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) && snakeHead->direction != 'u')
        changeDirection(direction, 'd', &shouldMoveNow);

    const int timeInMs = 200;
    const float timeInFrameTimeDividedByTwo = (float)timeInMs / 2000;
    if (shouldMoveNow) {
        snakeMoving(scene, direction, points);
        deltaTime -= timeInFrameTimeDividedByTwo;
        shouldMoveNow = 0;
    }
    if (clockTick(&deltaTime, timeInMs)) snakeMoving(scene, direction, points);

    SnakeBody_drawSnake(snakeHead, rowStep, columnStep);

    // Pause menu

    if (IsKeyPressed(KEY_ESCAPE)) *scene = 'p';
}

void gameInit(char *direction) {
    Vector2 snakeXY = {.x = 2, .y = (float)NUMBER_OF_ROWS / 2 - 1};
    snakeHead = SnakeBody_addElementToTheBack(snakeHead, snakeXY);

    snakeXY.x -= 1;
    snakeHead = SnakeBody_addElementToTheBack(snakeHead, snakeXY);

    snakeHead->direction = 'r';
    *direction = 'r';

    spawnApple(&appleLocation);
}