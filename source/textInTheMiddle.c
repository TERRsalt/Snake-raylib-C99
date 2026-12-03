#include "textInTheMiddle.h"

#include <raylib.h>

#include "display.h"

void textInTheMiddle(const char *textOnTop, const char *textOnTheBottom, const Color color) {
    const char *textTop = textOnTop;
    int fontSize = 80;
    int textWidth = MeasureText(textTop, fontSize);
    DrawText(textTop, (SCREEN_WIDTH - textWidth) / 2, 2 * (SCREEN_HEIGHT - fontSize) / 5, fontSize, color);

    const char *textBottom = textOnTheBottom;
    fontSize = 40;
    textWidth = MeasureText(textBottom, fontSize);
    DrawText(textBottom, (SCREEN_WIDTH - textWidth) / 2, 3 * (SCREEN_HEIGHT - fontSize) / 5, fontSize, color);
}