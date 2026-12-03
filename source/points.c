#include "points.h"

#include <stdio.h>

#include <raylib.h>

#include "colors.h"

void displayPoints(const unsigned *points) {
    char pointsString[16];
    snprintf(pointsString, 16, "Points: %u", *points);
    DrawText(pointsString, 40, 2, 40, COLOR);
}