#include "Game.h"
#include <cstdlib>

void RestartGame(Game& game)
{
	score = 0;
}

void InitGame(Game& game){
	game.font.loadFromFile("C:/Windows/Fonts/arial.ttf");
	game.background.setSize(sf::Vector2f(SCREEN_WIDTH, SCREEN_HEIGHT));
	game.background.setFillColor(sf::Color::Black);
	game.background.setPosition(0.f, 0.f);
	RestartGame(game);
}

void UpdateGame(Game& game, float deltaTime){
	if (isGameStarted == true){

	}
}

void DrawGame(Game& game, sf::RenderWindow& window){
	window.draw(game.background);

}
