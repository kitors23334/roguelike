#pragma once
#include <SFML/Graphics.hpp>
#include <cstdlib>

enum class PowerType { Fire, Fragile, PlatformBonus };
constexpr float BONUS_DURATION_SECONDS = 8.f;

class PowerUp {
public:
    sf::RectangleShape shape;
    PowerType type;

    PowerUp(PowerType t, sf::Vector2f pos) : type(t) {
        shape.setSize({20.f, 20.f});
        shape.setPosition(pos);
        switch (t) {
        case PowerType::Fire: shape.setFillColor(sf::Color(255, 120, 0)); break;
        case PowerType::Fragile: shape.setFillColor(sf::Color(230, 90, 210)); break;
        case PowerType::PlatformBonus: shape.setFillColor(sf::Color::Cyan); break;
        }
    }
    void update(float dt) { shape.move(0.f, 150.f * dt); }
    void draw(sf::RenderWindow& window) { window.draw(shape); }
    sf::FloatRect getBounds() const { return shape.getGlobalBounds(); }
    sf::Vector2f getPosition() const { return shape.getPosition(); }
    static bool rollDrop(PowerType& out) {
        if (std::rand() % 100 >= 10) return false;
        out = static_cast<PowerType>(std::rand() % 3);
        return true;
    }
};
