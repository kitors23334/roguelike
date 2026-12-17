#include "Platform.h"
#include "Game.h"
void InitPlatform(Platform& platform) {
    platform.position = {SCREEN_WIDTH / 2.f, SCREEN_HEIGHT - 100.f};
    platform.direction = PlatformDirection::Stop;
    platform.PlatformOb.setSize({100.f,20.f});
    platform.PlatformOb.setOrigin(platform.PlatformOb.getSize().x/2.f,platform.PlatformOb.getSize().y/2.f);
    platform.PlatformOb.setFillColor(sf::Color::White);
    platform.resetModifiers();
}
void DrawPlatform(Platform& platform, sf::RenderWindow& window) {
    platform.PlatformOb.setPosition(platform.position.x,platform.position.y);
    window.draw(platform.PlatformOb);
}
