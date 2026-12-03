#include "pause.h"

#include <raylib.h>

#include "colors.h"
#include "display.h"

void pause(char *scene) {
    const char *textTop = "Pause Menu";
    int fontSize = 80;
    int textWidth = MeasureText(textTop, fontSize);
    DrawText(textTop, (SCREEN_WIDTH - textWidth) / 2, 2 * (SCREEN_HEIGHT - fontSize) / 5, fontSize, PAUSE_COLOR);

    const char *textBottom = "Click [Escape] to return to the game";
    fontSize = 40;
    textWidth = MeasureText(textBottom, fontSize);
    DrawText(textBottom, (SCREEN_WIDTH - textWidth) / 2, 3 * (SCREEN_HEIGHT - fontSize) / 5, fontSize, PAUSE_COLOR);

    if (IsKeyPressed(KEY_ESCAPE)) *scene = 'g';
}