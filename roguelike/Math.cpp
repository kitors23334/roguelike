#include "Math.h"

#include <cstdlib>

Position2D GetRandomPositionInScreen(float screenWidth, float screenHeight) {
    const int width = static_cast<int>(screenWidth);
    const int height = static_cast<int>(screenHeight) - 200;
    const float x = static_cast<float>(std::rand() % width + 1);
    const float y = static_cast<float>(std::rand() % height + 1);
    return {x, y};
}
