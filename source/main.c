#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include <raylib.h>

#include "apple.h"
#include "colors.h"
#include "deltaTime.h"
#include "screen.h"
#include "snakeBody.h"

int main(void) {
    SetRandomSeed(time(NULL));

    screenInit();

    Vector2 snakeXY = {.x = 2, .y = (float)NUMBER_OF_ROWS / 2 - 1};
    snakeHead = SnakeBody_addElementToTheBack(snakeHead, snakeXY);
    snakeXY.x -= 1;
    snakeHead = SnakeBody_addElementToTheBack(snakeHead, snakeXY);
    snakeHead->direction = 'r';

    spawnApple(&appleLocation);

    printf("%f, %f\n", appleLocation.x, appleLocation.y);

    SetExitKey(KEY_NULL);
    while (!WindowShouldClose()) {
        BeginDrawing();

        ClearBackground(BACKGROUND_COLOR);

        DrawRectangleLinesEx(MAIN_OUTLINE, GRID_WIDTH, COLOR);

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

        static char direction = 'r';
        if ((IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT)) && snakeHead->direction != 'r') direction = 'l';
        else if ((IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT)) && snakeHead->direction != 'l') direction = 'r';
        else if ((IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) && snakeHead->direction != 'd') direction = 'u';
        else if ((IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) && snakeHead->direction != 'u') direction = 'd';

        if (clockTick(&deltaTime, 200)) {
            Vector2 nextXY = snakeHead->xy;
            if (direction == 'l') nextXY.x -= 1;
            else if (direction == 'r') nextXY.x += 1;
            else if (direction == 'u') nextXY.y -= 1;
            else if (direction == 'd') nextXY.y += 1;

            if (nextXY.x == appleLocation.x && nextXY.y == appleLocation.y) {
                snakeHead = SnakeBody_addElementToTheFront(snakeHead, nextXY);
                snakeHead->direction = direction;
                spawnApple(&appleLocation);
            }

            else {
                SnakeBody_changeDirection(snakeHead, direction);
                SnakeBody_move(snakeHead);
            }
        }

        SnakeBody_drawSnake(snakeHead, rowStep, columnStep);

        EndDrawing();
    }

    CloseWindow();

    snakeHead = SnakeBody_free(snakeHead);

    return 0;
}