#include "screen.h"

#include "raylib.h"

static const int screenWidth = 800;
static const int screenHeight = 450;

void screenInit(void) {
    InitWindow(screenWidth, screenHeight, "Snake");

    SetTargetFPS(60);
}