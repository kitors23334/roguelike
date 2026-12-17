#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Constants.h"
#include "GameObject.h"

class GameState {
public:
    GameState(){

    }

    ~GameState() {

    }

    GameState(const GameState&) = delete;
    GameState& operator=(const GameState&) = delete;
};

class Game {
public:
    sf::Font font;
    sf::RectangleShape background;
    sf::Clock pauseCooldownf;
};

void RestartGame(Game& game);
void InitGame(Game& game);
void UpdateGame(Game& game, float deltaTime);
void DrawGame(Game& game, sf::RenderWindow& window);
