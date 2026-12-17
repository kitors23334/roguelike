#pragma once
#include "GameObject.h"
#include "Platform.h"

void HandleBallPlatformBounce(Ball& ball, const Platform& platform);
bool CheckBallPlatformCollision(const Ball& ball, const Platform& platform);
void UpdateBallWithWalls(Ball& ball, float dt);
