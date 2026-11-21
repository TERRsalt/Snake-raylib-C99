#pragma once

#include <raylib.h>

extern Vector2 appleLocation;

void spawnApple(Vector2 *appleLocation);

void drawApple(const Vector2 *apple, int rowStep, int columnStep);