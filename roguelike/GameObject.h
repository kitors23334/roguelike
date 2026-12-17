#pragma once

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include <memory>
#include <string>
#include <vector>

#include "Bonuses.h"
#include "BlockHitCommand.h"
#include "Constants.h"
#include "Math.h"
#include "OneHitBreakCommand.h"

constexpr const char* EVT_BLOCK_DESTROYED = "block_destroyed";

class Observer {
public:
    virtual ~Observer() = default;
    virtual void onBlockDestroyed(const std::string& event, int points) = 0;
};

class Subject {
private:
    std::vector<Observer*> observers;

public:
    void subscribe(Observer* observer) {
        observers.push_back(observer);
    }

    void notify(const std::string& event, int points) {
        for (Observer* observer : observers) {
            observer->onBlockDestroyed(event, points);
        }
    }
};

class BlockCounter : public Observer {
public:
    void onBlockDestroyed(const std::string& event, int points) override {
        if (event == EVT_BLOCK_DESTROYED) {
            score += points;
        }
    }
};

inline void NotifyBlockDestroyed(int points) {
    Subject subject;
    BlockCounter counter;
    subject.subscribe(&counter);
    subject.notify(EVT_BLOCK_DESTROYED, points);
}

class BallStrategy {
public:
    virtual ~BallStrategy() = default;

    virtual bool piercesBlocks() const {
        return false;
    }

    virtual float speedMultiplier() const {
        return 1.f;
    }

    virtual sf::Color color() const {
        return sf::Color::Red;
    }
};

class FireBallStrategy final : public BallStrategy {
public:
    bool piercesBlocks() const override {
        return true;
    }

    float speedMultiplier() const override {
        return 1.5f;
    }

    sf::Color color() const override {
        return sf::Color(255, 120, 0);
    }
};

class Ball {
public:
    sf::Vector2f position;
    float ballSpeedX = 1.2f * 250.f;
    float ballSpeedY = 1.1f * 250.f;
    float BallRadius = 15.f;
    sf::CircleShape BallOb;

    void apply(PowerType type) {
        if (type == PowerType::PlatformBonus) {
            return;
        }

        if (type == PowerType::Fire) {
            activeBlockHitCommand.reset();
            activeStrategy.reset(new FireBallStrategy());
        }
        else {
            activeStrategy.reset();
            activeBlockHitCommand.reset(new OneHitBreakCommand());
        }

        effectTime = BONUS_DURATION_SECONDS;
        refresh();
    }

    void updateEffects(float deltaTime) {
        if (!activeStrategy && !activeBlockHitCommand) {
            return;
        }

        effectTime -= deltaTime;
        if (effectTime <= 0.f) {
            activeStrategy.reset();
            activeBlockHitCommand.reset();
            effectTime = 0.f;
            refresh();
        }
    }

    void resetModifiers() {
        activeStrategy.reset();
        activeBlockHitCommand.reset();
        effectTime = 0.f;
        refresh();
    }

    bool piercesBlocks() const {
        return activeStrategy && activeStrategy->piercesBlocks();
    }

    void applyBlockHit(BlockHitReceiver& receiver) const {
        if (activeBlockHitCommand) {
            activeBlockHitCommand->execute(receiver);
        }
        else {
            RegisterBlockHitCommand normalHitCommand;
            normalHitCommand.execute(receiver);
        }
    }

private:
    std::unique_ptr<BallStrategy> activeStrategy;
    std::unique_ptr<BlockHitCommand> activeBlockHitCommand;
    float effectTime = 0.f;

    void refresh() {
        const float multiplier = activeStrategy
            ? activeStrategy->speedMultiplier()
            : 1.f;

        ballSpeedX = std::copysign(1.2f * 250.f * multiplier, ballSpeedX);
        ballSpeedY = std::copysign(1.1f * 250.f * multiplier, ballSpeedY);
        if (activeStrategy) {
            BallOb.setFillColor(activeStrategy->color());
        }
        else if (activeBlockHitCommand) {
            BallOb.setFillColor(sf::Color(230, 90, 210));
        }
        else {
            BallOb.setFillColor(sf::Color::Red);
        }
    }
};

void InitBall(Ball& ball);
void DrawBall(Ball& ball, sf::RenderWindow& window);

class Brick : public BlockHitReceiver {
public:
    Position2D position;
    sf::RectangleShape BrickOb;
    bool isActive = true;
    int hitPoints = 1;
    int hitCount = 0;

    int& commandHitCount() override {
        return hitCount;
    }

    int commandHitPoints() const override {
        return hitPoints;
    }

    sf::Vector2f getDropPosition() const {
        return sf::Vector2f(position.x, position.y);
    }

    void DrawBrick(Brick& brick, sf::RenderWindow& window) {
        brick.BrickOb.setPosition(brick.position.x, brick.position.y);
        window.draw(brick.BrickOb);
    }

    bool HandleBallBrickBounce(Ball& ball, Brick& brick) {
        if (!brick.isActive) {
            return false;
        }

        const float centerX = brick.position.x;
        const float centerY = brick.position.y;
        const float halfWidth = brick.BrickOb.getSize().x / 2.f;
        const float halfHeight = brick.BrickOb.getSize().y / 2.f;
        const float closestX = std::max(centerX - halfWidth,
            std::min(ball.position.x, centerX + halfWidth));
        const float closestY = std::max(centerY - halfHeight,
            std::min(ball.position.y, centerY + halfHeight));
        const float dx = ball.position.x - closestX;
        const float dy = ball.position.y - closestY;
        const float distanceSquared = dx * dx + dy * dy;
        const float radius = ball.BallRadius;

        if (distanceSquared > radius * radius) {
            return false;
        }
        if (brick.hitCount > 0 && distanceSquared < 0.1f) {
            return false;
        }

        if (ball.piercesBlocks()) {
            brick.hitCount = brick.hitPoints;
            return true;
        }

        ball.applyBlockHit(brick);

        if (std::abs(dx) < std::abs(dy)) {
            ball.ballSpeedY *= -1.f;
            ball.position.y = ball.position.y < centerY
                ? closestY - radius
                : closestY + radius;
        }
        else {
            ball.ballSpeedX *= -1.f;
            ball.position.x = ball.position.x < centerX
                ? closestX - radius
                : closestX + radius;
        }

        return brick.hitCount >= brick.hitPoints;
    }
};

class DurableBrick : public BlockHitReceiver {
public:
    Position2D position;
    sf::RectangleShape DurableBrickOb;
    bool isActive = true;
    int hitPoints = (std::rand() % (2 - 1 + 1)) + 1;
    int hitCount = 0;

    int& commandHitCount() override {
        return hitCount;
    }

    int commandHitPoints() const override {
        return hitPoints;
    }

    sf::Vector2f getDropPosition() const {
        return sf::Vector2f(position.x, position.y);
    }

    void DrawDurableBrick(DurableBrick& brick, sf::RenderWindow& window) {
        brick.DurableBrickOb.setPosition(brick.position.x, brick.position.y);
        window.draw(brick.DurableBrickOb);
    }

    bool HandleBallDurableBrickBounce(Ball& ball, DurableBrick& brick) {
        if (!brick.isActive) {
            return false;
        }

        const float centerX = brick.position.x;
        const float centerY = brick.position.y;
        const float halfWidth = brick.DurableBrickOb.getSize().x / 2.f;
        const float halfHeight = brick.DurableBrickOb.getSize().y / 2.f;
        const float closestX = std::max(centerX - halfWidth,
            std::min(ball.position.x, centerX + halfWidth));
        const float closestY = std::max(centerY - halfHeight,
            std::min(ball.position.y, centerY + halfHeight));
        const float dx = ball.position.x - closestX;
        const float dy = ball.position.y - closestY;
        const float distanceSquared = dx * dx + dy * dy;
        const float radius = ball.BallRadius;

        if (distanceSquared > radius * radius) {
            return false;
        }
        if (brick.hitCount > 0 && distanceSquared < 0.1f) {
            return false;
        }

        if (ball.piercesBlocks()) {
            brick.hitCount = brick.hitPoints;
            return true;
        }

        ball.applyBlockHit(brick);

        if (std::abs(dx) < std::abs(dy)) {
            ball.ballSpeedY *= -1.f;
            ball.position.y = ball.position.y < centerY
                ? closestY - radius
                : closestY + radius;
        }
        else {
            ball.ballSpeedX *= -1.f;
            ball.position.x = ball.position.x < centerX
                ? closestX - radius
                : closestX + radius;
        }

        return brick.hitCount >= brick.hitPoints;
    }
};

void UpdateColor(Brick& brick);
void DurableUpdateColor(DurableBrick& durablebrick);
void InitBrick(Brick& brick);
void InitDurableBrick(DurableBrick& durablebrick);
