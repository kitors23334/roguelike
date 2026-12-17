#include "physics.h"
#include <algorithm>
#include <cmath>

void UpdateBallWithWalls(Ball& ball, float dt)
{
    ball.position.x += ball.ballSpeedX * dt;
    ball.position.y += ball.ballSpeedY * dt;

    // Левая и правая
    if (ball.position.x - ball.BallRadius <= 0.f) {
        ball.position.x = ball.BallRadius;
        ball.ballSpeedX *= -1.f;
    }
    else if (ball.position.x + ball.BallRadius >= SCREEN_WIDTH) {
        ball.position.x = SCREEN_WIDTH - ball.BallRadius;
        ball.ballSpeedX *= -1.f;
    }

    // Верхняя и нижняя
    if (ball.position.y - ball.BallRadius <= 0.f) {
        ball.position.y = ball.BallRadius;
        ball.ballSpeedY *= -1.f;
    }
    else if (ball.position.y + ball.BallRadius >= SCREEN_HEIGHT) {
        ball.position.y = SCREEN_HEIGHT - ball.BallRadius;
        ball.ballSpeedY *= -1.f;
    }
}

bool CheckBallPlatformCollision(const Ball& ball, const Platform& platform)
{
    float px = platform.position.x;
    float py = platform.position.y;
    float pw = platform.PlatformOb.getSize().x;
    float ph = platform.PlatformOb.getSize().y;

    float closestX = std::max(px - pw / 2.f, std::min(ball.position.x, px + pw / 2.f));
    float closestY = std::max(py - ph / 2.f, std::min(ball.position.y, py + ph / 2.f));

    float dx = ball.position.x - closestX;
    float dy = ball.position.y - closestY;

    return (dx * dx + dy * dy) <= ball.BallRadius * ball.BallRadius;
}

void HandleBallPlatformBounce(Ball& ball, const Platform& platform)
{
    float px = platform.position.x;
    float py = platform.position.y;
    float pw = platform.PlatformOb.getSize().x;
    float ph = platform.PlatformOb.getSize().y;

    float closestX = std::max(px - pw / 2.f, std::min(ball.position.x, px + pw / 2.f));
    float closestY = std::max(py - ph / 2.f, std::min(ball.position.y, py + ph / 2.f));

    float dx = ball.position.x - closestX;
    float dy = ball.position.y - closestY;

    if (platform.hasEnhancedReflection() && ball.position.y < py && std::abs(dx) <= pw / 2.f) {
        float offset = (ball.position.x - px) / (pw / 2.f);
        float magnitude = std::sqrt(ball.ballSpeedX * ball.ballSpeedX + ball.ballSpeedY * ball.ballSpeedY);
        float angle = offset * 1.05f;
        ball.ballSpeedX = magnitude * std::sin(angle);
        ball.ballSpeedY = -std::abs(magnitude * std::cos(angle));
        ball.position.y = py - ph / 2.f - ball.BallRadius;
    }
    else if (std::abs(dx) < std::abs(dy)) {
        // сверху или снизу
        ball.ballSpeedY *= -1.f;
        if (ball.position.y < py)
            ball.position.y = closestY - ball.BallRadius;
        else
            ball.position.y = closestY + ball.BallRadius;
    }
    else {
        // слева или справа
        ball.ballSpeedX *= -1.f;
        if (ball.position.x < px)
            ball.position.x = closestX - ball.BallRadius;
        else
            ball.position.x = closestX + ball.BallRadius;
    }
}
