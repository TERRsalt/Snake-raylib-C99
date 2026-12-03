#include "pause.h"

#include <raylib.h>

#include "colors.h"
#include "points.h"
#include "textInTheMiddle.h"

void pause(char *scene, const unsigned *points) {
    displayPoints(points);

    textInTheMiddle("Pause", "Click [Escape] to return to the game", PAUSE_COLOR);

    if (IsKeyPressed(KEY_ESCAPE)) *scene = 'g';
}