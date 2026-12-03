#include "display.h"

#include <raylib.h>

#define MAIN_OUTLINE_X 40
#define MAIN_OUTLINE_Y 40
#define GAME_SCREEN_WIDTH 1280
#define GAME_SCREEN_HEIGHT 720

const int NUMBER_OF_ROWS = 18;
const int NUMBER_OF_COLUMNS = 32;

const float GRID_WIDTH = 2.0f;
static const int REAL_GAME_SCREEN_WIDTH = GAME_SCREEN_WIDTH + (float)(NUMBER_OF_COLUMNS + 1) * GRID_WIDTH;
static const int REAL_GAME_SCREEN_HEIGHT = GAME_SCREEN_HEIGHT + (float)(NUMBER_OF_ROWS + 1) * GRID_WIDTH;

const Rectangle MAIN_OUTLINE = {.x = MAIN_OUTLINE_X, .y = MAIN_OUTLINE_Y,
        .width = (float)REAL_GAME_SCREEN_WIDTH, .height = (float)REAL_GAME_SCREEN_HEIGHT};

const int SCREEN_WIDTH = REAL_GAME_SCREEN_WIDTH + MAIN_OUTLINE_X * 2;
const int SCREEN_HEIGHT = REAL_GAME_SCREEN_HEIGHT + MAIN_OUTLINE_Y * 2;

void screenInit(void) {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Snake");

    SetTargetFPS(60);
}