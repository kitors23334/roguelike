#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

#include "Constants.h"
#include "GameObject.h"
#include "Platform.h"

class GameState {
public:
    Brick** bricks;
    DurableBrick** durablebricks;
    int cubeCount;
    int simplecubeCount;

    GameState(int count, int simpleCount)
        : cubeCount(count), simplecubeCount(simpleCount) {
        bricks = new Brick*[cubeCount];
        for (int i = 0; i < cubeCount; ++i) {
            bricks[i] = new Brick();
        }

        durablebricks = new DurableBrick*[simplecubeCount];
        for (int i = 0; i < simplecubeCount; ++i) {
            durablebricks[i] = new DurableBrick();
        }
    }

    ~GameState() {
        for (int i = 0; i < cubeCount; ++i) {
            delete bricks[i];
        }
        delete[] bricks;

        for (int i = 0; i < simplecubeCount; ++i) {
            delete durablebricks[i];
        }
        delete[] durablebricks;
    }

    GameState(const GameState&) = delete;
    GameState& operator=(const GameState&) = delete;
};

class Game {
public:
    sf::Font font;
    Platform platform;
    std::vector<PowerUp> powerUps;
    Ball ball;
    sf::RectangleShape background;
    sf::Clock pauseCooldownf;
};

void RestartGame(GameState& state, Game& game);
void InitGame(GameState& state, Game& game);
void UpdateGame(Game& game, float deltaTime);
void DrawGame(Game& game, sf::RenderWindow& window);
