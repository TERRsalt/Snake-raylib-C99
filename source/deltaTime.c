#include "deltaTime.h"

#include <raylib.h>

float deltaTime = 0.0f;

int clockTick(float *deltaT, const int timeInMs) {
    *deltaT += GetFrameTime();

    const float time = (float)timeInMs / 1000;
    if (*deltaT >= time) {
        *deltaT -= time;
        return 1;
    }

    return 0;
}