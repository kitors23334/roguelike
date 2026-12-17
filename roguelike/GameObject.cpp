#include "GameObject.h"

void UpdateColor(Brick& brick) {
    int remaining = brick.hitPoints - brick.hitCount;
    if (remaining >= 3)
        brick.BrickOb.setFillColor(sf::Color::Yellow);
    else if (remaining == 2)
        brick.BrickOb.setFillColor(sf::Color::Blue);
    else
        brick.BrickOb.setFillColor(sf::Color::Green);
}

void DurableUpdateColor(DurableBrick& durablebrick) {
    int remaining = durablebrick.hitPoints - durablebrick.hitCount;
    if (remaining >= 3)
        durablebrick.DurableBrickOb.setFillColor(sf::Color::Yellow);
    else if (remaining == 2)
        durablebrick.DurableBrickOb.setFillColor(sf::Color::Blue);
    else
        durablebrick.DurableBrickOb.setFillColor(sf::Color::Green);
}

void InitBall(Ball& ball)
{
    // Init player state
    ball.position = { SCREEN_WIDTH / 2.f, 100 };

    // init player sprite
    ball.BallOb.setRadius(ball.BallRadius);
    ball.BallOb.setOrigin(ball.BallOb.getRadius(), ball.BallOb.getRadius());
    ball.resetModifiers();
}

void DrawBall(Ball& ball, sf::RenderWindow& window)
{
    ball.BallOb.setPosition(ball.position.x, ball.position.y);
    window.draw(ball.BallOb);
}

void InitBrick(Brick& brick) {
    Position2D randomPos = GetRandomPositionInScreen(SCREEN_WIDTH, SCREEN_HEIGHT);

    brick.position.x = randomPos.x;
    brick.position.y = randomPos.y;

    brick.BrickOb.setSize(sf::Vector2f(40.f, 40.f));
    brick.BrickOb.setOrigin(brick.BrickOb.getSize() / 2.f);
}

void InitDurableBrick(DurableBrick& durablebrick) {
    Position2D simplerandomPos = GetRandomPositionInScreen(SCREEN_WIDTH, SCREEN_HEIGHT);

    durablebrick.position.x = simplerandomPos.x;
    durablebrick.position.y = simplerandomPos.y;

    durablebrick.DurableBrickOb.setSize(sf::Vector2f(40.f, 40.f));
    durablebrick.DurableBrickOb.setOrigin(durablebrick.DurableBrickOb.getSize() / 2.f);
}

