#include <raylib.h>

#include "colors.h"
#include "deltaTime.h"
#include "screen.h"
#include "snakeBody.h"

int main(void) {
    screenInit();

    snakeHead = SnakeBody_addElement(snakeHead, 3, NUMBER_OF_ROWS / 2 - 1);
    snakeHead->direction = 'r';
    snakeHead = SnakeBody_addElement(snakeHead, 2, NUMBER_OF_ROWS / 2 - 1);
    snakeHead = SnakeBody_addElement(snakeHead, 1, NUMBER_OF_ROWS / 2 - 1);
    SnakeBody_print(snakeHead);

    SetExitKey(KEY_NULL);
    while (!WindowShouldClose()) {
        BeginDrawing();

        ClearBackground(BACKGROUND_COLOR);

        DrawRectangleLinesEx(MAIN_OUTLINE, GRID_WIDTH, COLOR);

        // Drawing the grid

        const int rowStep = (int)(MAIN_OUTLINE.height + GRID_WIDTH) / NUMBER_OF_ROWS;
        for (int row = 1; row < NUMBER_OF_ROWS; row++) {
            const float rowY = MAIN_OUTLINE.y + (float)(row * rowStep);
            const Vector2 startPosition = {.x = MAIN_OUTLINE.x + GRID_WIDTH, .y = rowY};
            const Vector2 endPosition = {.x = MAIN_OUTLINE.x + MAIN_OUTLINE.width - GRID_WIDTH, .y = rowY};
            DrawLineEx(startPosition, endPosition, GRID_WIDTH, SECONDARY_COLOR);
        }
        const int columnStep = (int)(MAIN_OUTLINE.width + GRID_WIDTH) / NUMBER_OF_COLUMNS;
        for (int column = 1; column < NUMBER_OF_COLUMNS; column++) {
            const float columnX = MAIN_OUTLINE.x + (float)(column * columnStep);
            const Vector2 startPosition = {.x = columnX, .y = MAIN_OUTLINE.y + GRID_WIDTH};
            const Vector2 endPosition = {.x = columnX, .y = MAIN_OUTLINE.y + MAIN_OUTLINE.height - GRID_WIDTH};
            DrawLineEx(startPosition, endPosition, GRID_WIDTH, SECONDARY_COLOR);
        }

        // Drawing the snake

        if (clockTick(&deltaTime, 500)) {
            //TODO // Add the direction by a keyboard presses
            SnakeBody_changeDirection(snakeHead, 'u');
            SnakeBody_move(snakeHead);
        }

        SnakeBody_drawSnake(snakeHead, rowStep, columnStep);

        EndDrawing();
    }

    CloseWindow();

    snakeHead = SnakeBody_free(snakeHead);

    return 0;
}