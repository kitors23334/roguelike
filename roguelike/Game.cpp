#include "Game.h"
#include <cstdlib>

void RestartGame(GameState& state, Game& game)
{
	InitPlatform(game.platform);
	score = 0;
	Alice = (std::rand() % (20 - 1 + 1)) + 1;
	Bob = (std::rand() % (20 - 1 + 1)) + 1;
	Carol = (std::rand() % (20 - 1 + 1)) + 1;
	Dave = (std::rand() % (20 - 1 + 1)) + 1;
	Eve = (std::rand() % (20 - 1 + 1)) + 1;
	//reset ball
	game.ball.position = { SCREEN_WIDTH / 2.f, 100 };
	game.ball.resetModifiers();
	game.platform.resetModifiers();
	game.powerUps.clear();
	//reset cube
	for (int i = 0; i < state.cubeCount; ++i) {
		Brick& b = *state.bricks[i];
		InitBrick(*state.bricks[i]);
		b.isActive = true;
		b.hitCount = 0;
		UpdateColor(b);
	}
	//reset simplecube
	for (int i = 0; i < state.simplecubeCount; ++i) {
		DurableBrick& db = *state.durablebricks[i];
		InitDurableBrick(*state.durablebricks[i]);
		db.isActive = true;
		db.hitCount = 0;
		DurableUpdateColor(db);
	}
}

void InitGame(GameState& state, Game& game)
{
	game.font.loadFromFile("C:/Windows/Fonts/arial.ttf");
	game.background.setSize(sf::Vector2f(SCREEN_WIDTH, SCREEN_HEIGHT));
	game.background.setFillColor(sf::Color::Black);
	game.background.setPosition(0.f, 0.f);
	RestartGame(state, game);
}

void UpdateGame(Game& game, float deltaTime)
{
	if (isGameStarted == true)
	{
		// Handle input
		if (isTouchingRight == false)
		{
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
			{
				game.platform.direction = PlatformDirection::Right;
			}
		}
		if (isTouchingLeft == false)
		{
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
			{
				game.platform.direction = PlatformDirection::Left;
			}
		}
		isTouchingLeft = false;
		isTouchingRight = false;
		// Update player state
		switch (game.platform.direction)
		{
		case PlatformDirection::Right:
		{
			game.platform.position.x += game.platform.speed * deltaTime;
			break;
		}
		case PlatformDirection::Left:
		{
			game.platform.position.x -= game.platform.speed * deltaTime;
			break;
		}
		}
	}
}

void DrawGame(Game& game, sf::RenderWindow& window)
{
	window.draw(game.background);
	DrawPlatform(game.platform, window);
	DrawBall(game.ball, window);
}
