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
#include "physics.h"
#include "Save.h"


void sortLeaderboard(std::vector<std::pair<std::wstring, int>>& leaderboard)
{
	std::sort(leaderboard.begin(), leaderboard.end(),
		[](const std::pair<std::wstring, int>& a,
			const std::pair<std::wstring, int>& b) {
				return a.second > b.second;
		});
}

int main()
{

	sf::Clock clock;
	srand(static_cast<unsigned int>(time(nullptr)));
	Game game;

	GameState state(5, 5);
	//cube
	for (int i = 0; i < state.cubeCount; ++i) {
		InitBrick(*state.bricks[i]);
	}
	//simplecube
	for (int i = 0; i < state.simplecubeCount; ++i) {
		InitDurableBrick(*state.durablebricks[i]);
	}

	// Init window
	sf::RenderWindow window(sf::VideoMode(SCREEN_WIDTH, SCREEN_HEIGHT), "Apples game!");

	// Game initialization
	InitBall(game.ball);
	InitGame(state, game);

	// Init game clocks
	sf::Clock gameClock;
	float lastTime = gameClock.getElapsedTime().asSeconds();

	// Main loop
	while (window.isOpen())
	{
		float dt = clock.restart().asSeconds();
		std::vector<std::pair<std::wstring, int>> leaderboard = {
		{L"you",   score},
		{L"Alice", Alice},
		{L"Bob",   Bob},
		{L"Carol", Carol},
		{L"Dave",  Dave},
		{L"Eve",   Eve}
		};
		for (auto& pu : game.powerUps) pu.update(dt);
		game.ball.updateEffects(dt);
		game.platform.updateEffects(dt);

		// подбор платформой или вылет за нижний край
		for (auto it = game.powerUps.begin(); it != game.powerUps.end();) {
			if (it->getBounds().intersects(game.platform.PlatformOb.getGlobalBounds())) {
				if (it->type == PowerType::PlatformBonus)
					game.platform.apply(it->type);
				else
					game.ball.apply(it->type);
				it = game.powerUps.erase(it);
				continue;
			}
			if (it->getPosition().y > 600.f) { 
				it = game.powerUps.erase(it);
				continue;
			}
			++it;
		}


		// Calculate time delta
		float currentTime = gameClock.getElapsedTime().asSeconds();
		float deltaTime = currentTime - lastTime;
		lastTime = currentTime;

		// Read events
		sf::Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
			{
				window.close();
				break;
			}
			if (event.type == sf::Event::KeyPressed)
			{
				PowerType testPower;
				bool spawnTestPower = true;

				switch (event.key.code)
				{
				case sf::Keyboard::Num1:
					testPower = PowerType::Fire;
					break;
				case sf::Keyboard::Num2:
					testPower = PowerType::PlatformBonus;
					break;
				case sf::Keyboard::Num3:
					testPower = PowerType::Fragile;
					break;
				default:
					spawnTestPower = false;
					break;
				}

				if (spawnTestPower)
				{
					const sf::Vector2f spawnPosition(
						game.platform.position.x - 10.f,
						game.platform.position.y - 40.f);
					game.powerUps.emplace_back(testPower, spawnPosition);
				}
			}
		}

		sortLeaderboard(leaderboard);

		for (const auto& entry : leaderboard) {
			std::wstring line = entry.first + L" " + std::to_wstring(entry.second);
			// используйте line для вывода на экран
		}

		float halfW = game.platform.PlatformOb.getSize().x / 2.f;

		game.platform.direction = PlatformDirection::Stop;
		if ((game.platform.position.x - halfW) <= 0.f)
		{
			isTouchingLeft = true;
		}
		if ((game.platform.position.x + halfW) >= 800.f)
		{
			isTouchingRight = true;
		}

		//death
		if (isGameStarted && game.ball.position.y >= 585)
		{
			// Сохранение
			SaveManager::SaveToFile("bricks.txt", state);
			Menu_death = true;
			isGameStarted = false;
		}

		for (int i = 0; i < state.simplecubeCount; ++i)
		{
			DurableBrick& db = *state.durablebricks[i];
			Brick& b = *state.bricks[i];
			DurableUpdateColor(db);
			UpdateColor(b);
		}

		if (isGameStarted == true)
		{
			UpdateBallWithWalls(game.ball, dt);
			if (CheckBallPlatformCollision(game.ball, game.platform)) {
				HandleBallPlatformBounce(game.ball, game.platform);
			}
			//1
			for (int i = 0; i < state.cubeCount; ++i) {
				Brick& brick = *state.bricks[i];
				if (!brick.isActive) continue;

				if (brick.HandleBallBrickBounce(game.ball, brick)) {
					NotifyBlockDestroyed(brick.hitPoints);
					PowerType t;
					if (PowerUp::rollDrop(t))
						game.powerUps.emplace_back(t, brick.getDropPosition());
					brick.isActive = false;  // куб исчезает
				}
			}
			//2
			for (int i = 0; i < state.simplecubeCount; ++i) {
				DurableBrick& durablebrick = *state.durablebricks[i];
				if (!durablebrick.isActive) continue;

				if (durablebrick.HandleBallDurableBrickBounce(game.ball, durablebrick)) {
					NotifyBlockDestroyed(durablebrick.hitPoints);
					PowerType t;
					if (PowerUp::rollDrop(t))
						game.powerUps.emplace_back(t, durablebrick.getDropPosition());
					durablebrick.isActive = false;  // куб исчезает
				}
			}
		}
		UpdateGame(game, deltaTime);

		// Draw game
		window.clear();
		DrawGame(game, window);


		// draw cube
		for (int i = 0; i < state.cubeCount; ++i) {
			Brick& brick = *state.bricks[i];
			if (!brick.isActive) {
				continue;  // не рисуем
			}
			brick.DrawBrick(brick, window);
		}
		// draw simplecube
		for (int i = 0; i < state.simplecubeCount; ++i) {
			DurableBrick& durablebrick = *state.durablebricks[i];
			if (!durablebrick.isActive) {
				continue;  // не рисуем
			}
			durablebrick.DrawDurableBrick(durablebrick, window);
		}

		for (auto& pu : game.powerUps) pu.draw(window);

		NadoMenu_Start(state, game, window);
		NadoMenu_Restart(state, game, window);
		NadoMenu_death(state, game, window);


		if (Menu_Restart == true)
		{
			const float boardX = 10.f;
			float y = 40.f;

			sf::Text title("===== LEADERBOARD =====", game.font, 24);
			title.setFillColor(sf::Color(147, 112, 219));
			title.setPosition(boardX, y - 30);
			window.draw(title);

			const float lineHeight = 30.0f;
			const int maxLineLen = 28;

			for (size_t i = 0; i < leaderboard.size(); ++i) {
				std::wstring line = std::to_wstring(i + 1) + L". " + leaderboard[i].first;
				int dotsNeeded = maxLineLen - static_cast<int>(line.length());
				if (dotsNeeded < 1) dotsNeeded = 1;

				std::wstring dots(dotsNeeded, L'.');
				std::wstring fullLine = line + dots + std::to_wstring(leaderboard[i].second);

				sf::Text text(fullLine, game.font, 20);
				text.setFillColor(sf::Color(147, 112, 219));
				text.setPosition(boardX, y);
				window.draw(text);

				y += lineHeight;
			}


			sf::Text footer("=================", game.font, 24);
			footer.setFillColor(sf::Color(147, 112, 219));
			footer.setPosition(boardX, y + 10);
			window.draw(footer);
		}
		

		if (isGameStarted == true)
		{
			game.platform.PlatformOb.setOrigin(game.platform.PlatformOb.getSize().x / 2.f, game.platform.PlatformOb.getSize().y / 2.f);
			// TextR
			sf::Text TextR("<-/-> = left/right score" + std::to_string(score), game.font, 15);// score и + std::to_string(score) для теста
			TextR.setFillColor(sf::Color::White);
			TextR.setPosition(310, -3.f);
			window.draw(TextR);
		}
		//0
		int inactiveCount = 0;
		//1
		for (int i = 0; i < state.cubeCount; ++i) {
			if (!state.bricks[i]->isActive) {
				inactiveCount++;
			}
		}
		//2
		for (int i = 0; i < state.simplecubeCount; ++i) {
			if (!state.durablebricks[i]->isActive) {
				inactiveCount++;
			}
		}
		// 3
		int totalCubes = state.cubeCount + state.simplecubeCount;
		if (inactiveCount == totalCubes) {
			Menu_Restart = true;  // Вот оно — срабатывает, когда все кубы обоих типов неактивны
			isGameStarted = false;
		}
		window.display();
	}
	// Deinitialization
	return 0;
}
