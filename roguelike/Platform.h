#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include "Constants.h"
#include "Math.h"
#include "Bonuses.h"

enum class PlatformDirection { Stop = 0, Right, Left };
class PlatformStrategy {
public:
    virtual ~PlatformStrategy() = default;
    virtual float lengthMultiplier() const = 0;
    virtual float speedMultiplier() const = 0;
    virtual sf::Color color() const = 0;
    virtual bool enhancedReflection() const = 0;
};
class EnhancedPlatformStrategy final : public PlatformStrategy {
public:
    float lengthMultiplier() const override { return 1.5f; }
    float speedMultiplier() const override { return 1.5f; }
    sf::Color color() const override { return sf::Color::Cyan; }
    bool enhancedReflection() const override { return true; }
};
class Platform {
public:
    Position2D position;
    float speed = 500.f;
    PlatformDirection direction = PlatformDirection::Right;
    sf::RectangleShape PlatformOb;

    void apply(PowerType type) {
        if (type != PowerType::PlatformBonus) return;
        if (!activeStrategy) { baseSize = PlatformOb.getSize(); baseSpeed = speed; }
        activeStrategy.reset(new EnhancedPlatformStrategy());
        effectTime = BONUS_DURATION_SECONDS;
        PlatformOb.setSize({baseSize.x * activeStrategy->lengthMultiplier(), baseSize.y});
        PlatformOb.setFillColor(activeStrategy->color());
        speed = baseSpeed * activeStrategy->speedMultiplier();
    }
    void updateEffects(float dt) {
        if (!activeStrategy) return;
        effectTime -= dt;
        if (effectTime <= 0.f) resetModifiers();
    }
    void resetModifiers() {
        if (activeStrategy) { PlatformOb.setSize(baseSize); speed = baseSpeed; }
        activeStrategy.reset(); effectTime = 0.f;
        PlatformOb.setFillColor(sf::Color::White);
    }
    bool hasEnhancedReflection() const { return activeStrategy && activeStrategy->enhancedReflection(); }
private:
    sf::Vector2f baseSize;
    float baseSpeed = 500.f;
    float effectTime = 0.f;
    std::unique_ptr<PlatformStrategy> activeStrategy;
};
void InitPlatform(Platform& platform);
void DrawPlatform(Platform& platform, sf::RenderWindow& window);
