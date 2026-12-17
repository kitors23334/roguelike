#pragma once

#include "Constants.h"

struct Vector2D {
    float x = 0.f;
    float y = 0.f;
};

using Position2D = Vector2D;

Position2D GetRandomPositionInScreen(float screenWidth, float screenHeight);
