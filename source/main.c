#include <raylib.h>

#include "screen.h"

int main(void) {
    screenInit();

    SetExitKey(KEY_NULL);
    while (!WindowShouldClose()) {
        BeginDrawing();

        ClearBackground(WHITE);

        DrawText("Snake", 50, 50, 100, BLACK);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}