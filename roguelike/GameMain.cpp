// ©2023, XYZ School. All rights reserved.
// Authored by Aleksandr Rybalka (polterageist@gmail.com)

#include <SFML/Graphics.hpp>
#include "Constants.h"
#include "Game.h"
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <string>
#include "Menu.h"

int main()
{
	sf::Clock clock;
	srand(static_cast<unsigned int>(time(nullptr)));
	Game game;
	InitGame(game);

	// Init window
	sf::RenderWindow window(sf::VideoMode(SCREEN_WIDTH, SCREEN_HEIGHT), "Apples game!");

	// Init game clocks
	sf::Clock gameClock;
	float lastTime = gameClock.getElapsedTime().asSeconds();

	// Main loop
	while (window.isOpen())
	{
		float dt = clock.restart().asSeconds();

		// Calculate time delta
		float currentTime = gameClock.getElapsedTime().asSeconds();
		float deltaTime = currentTime - lastTime;
		lastTime = currentTime;

		// Read events
		sf::Event event;
		while (window.pollEvent(event)){
			if (event.type == sf::Event::Closed){
				window.close();
				break;
			}
		}

		if (isGameStarted == true){

		}
		UpdateGame(game, deltaTime);

		// Draw game
		window.clear();
		DrawGame(game, window);

		NadoMenu_Start(game, window);
		NadoMenu_Restart(game, window);


		if (isGameStarted == true)
		{
			// TextR
			sf::Text TextR("<-/-> = left/right score" + std::to_string(score), game.font, 15);// score и + std::to_string(score) для теста
			TextR.setFillColor(sf::Color::White);
			TextR.setPosition(310, -3.f);
			window.draw(TextR);
		}
		window.display();
	}
	// Deinitialization
	return 0;
}
