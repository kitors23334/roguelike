#include "Menu.h"

void NadoMenu_Start(GameState& state, Game& game, sf::RenderWindow& window)
{
	if (Menu_Start == true) // старт меню
	{
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
		{
			if (game.pauseCooldownf.getElapsedTime().asSeconds() >= pauseDelayf)
			{
				selectedIndex--;
				if (selectedIndex < 0) selectedIndex = static_cast<int>(Menu.size()) - 1;
				game.pauseCooldownf.restart();             // сбрасываем таймер
			}
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
		{
			if (game.pauseCooldownf.getElapsedTime().asSeconds() >= pauseDelayf)
			{
				selectedIndex++;
				if (selectedIndex >= static_cast<int>(Menu.size())) selectedIndex = 0;
				game.pauseCooldownf.restart();             // сбрасываем таймер
			}
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter))
		{
			// Тут вызываем нужную логику в зависимости от выбора
			if (game.pauseCooldownf.getElapsedTime().asSeconds() >= pauseDelayf)
			{
				if (selectedIndex == 1) {
					RestartGame(state, game);
					isGameStarted = true;
					Menu_Start = false;
					game.pauseCooldownf.restart();             // сбрасываем таймер
					for (int i = 0; i < state.simplecubeCount; ++i)
					{
						DurableBrick& db = *state.durablebricks[i];
						Brick& b = *state.bricks[i];
						DurableUpdateColor(db);
						UpdateColor(b);
					}
				}
				else if (selectedIndex == 2) {
					window.close();
				}
			}
		}
		for (size_t i = 0; i < Menu.size(); ++i) {
			sf::Text text(Menu[i], game.font, 25);
			text.setFillColor(sf::Color(147, 112, 219));

			float y = startY + i * itemHeight;
			// Центрируем текст по горизонтали
			sf::FloatRect textRect = text.getLocalBounds();
			text.setOrigin(textRect.width / 2.f, textRect.height / 2.f);
			text.setPosition(window.getSize().x / 2.f, y);

			// Подсветка выбранного пункта
			if (static_cast<int>(i) == selectedIndex) {
				text.setFillColor(sf::Color(106, 90, 205));
				// Можно ещё добавить обводку или рамку, если хочется
			}

			window.draw(text);
		}
	}
}

// RESTART RESTART RESTART RESTART RESTART RESTART RESTART RESTART RESTART RESTART RESTART RESTART RESTART RESTART RESTART RESTART RESTART RESTART RESTART RESTART RESTART RESTART RESTART

void NadoMenu_Restart(GameState& state, Game& game, sf::RenderWindow& window)
{
	std::vector<std::wstring> MenuRestart = {
	L"total score" + std::to_wstring(score),
	L"Enter = choose, ↕ = up/down",
	L"Restart game",
	L"EXIT"
	};
	if (Menu_Restart == true) // старт меню
	{
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
		{
			if (game.pauseCooldownf.getElapsedTime().asSeconds() >= pauseDelayf)
			{
				selectedIndex--;
				if (selectedIndex < 0) selectedIndex = static_cast<int>(MenuRestart.size()) - 1;
				game.pauseCooldownf.restart();             // сбрасываем таймер
			}
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
		{
			if (game.pauseCooldownf.getElapsedTime().asSeconds() >= pauseDelayf)
			{
				selectedIndex++;
				if (selectedIndex >= static_cast<int>(MenuRestart.size())) selectedIndex = 0;
				game.pauseCooldownf.restart();             // сбрасываем таймер
			}
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter))
		{
			// Тут вызываем нужную логику в зависимости от выбора
			if (game.pauseCooldownf.getElapsedTime().asSeconds() >= pauseDelayf)
			{
				if (selectedIndex == 2) {
					RestartGame(state, game);
					isGameStarted = true;
					Menu_Restart = false;
					reviveCount = 3;
					game.pauseCooldownf.restart();             // сбрасываем таймер
				}
				else if (selectedIndex == 3) {
					window.close();
				}
			}
		}
		for (size_t i = 0; i < MenuRestart.size(); ++i) {
			sf::Text text(MenuRestart[i], game.font, 25);
			text.setFillColor(sf::Color(147, 112, 219));

			float y = startY + i * itemHeight;
			// Центрируем текст по горизонтали
			sf::FloatRect textRect = text.getLocalBounds();
			text.setOrigin(textRect.width / 2.f, textRect.height / 2.f);
			text.setPosition(window.getSize().x / 2.f, y);

			// Подсветка выбранного пункта
			if (static_cast<int>(i) == selectedIndex) {
				text.setFillColor(sf::Color(106, 90, 205));
				// Можно ещё добавить обводку или рамку, если хочется
			}

			window.draw(text);
		}
	}
}

// death death death death death death death death death death death death death death death death death death death death death death death death death death death death death death death death death death death

void NadoMenu_death(GameState& state, Game& game, sf::RenderWindow& window)
{
	std::vector<std::wstring> MenuDeath = {
	L"Enter = choose, ↕ = up/down",
	L"revive: " + std::to_wstring(reviveCount),
	L"Restart game",
	L"EXIT"
	};
	if (Menu_death == true) // старт меню
	{
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
		{
			if (game.pauseCooldownf.getElapsedTime().asSeconds() >= pauseDelayf)
			{
				selectedIndex--;
				if (selectedIndex < 0) selectedIndex = static_cast<int>(MenuDeath.size()) - 1;
				game.pauseCooldownf.restart();             // сбрасываем таймер
			}
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
		{
			if (game.pauseCooldownf.getElapsedTime().asSeconds() >= pauseDelayf)
			{
				selectedIndex++;
				if (selectedIndex >= static_cast<int>(MenuDeath.size())) selectedIndex = 0;
				game.pauseCooldownf.restart();             // сбрасываем таймер
			}
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter))
		{
			// Тут вызываем нужную логику в зависимости от выбора
			if (game.pauseCooldownf.getElapsedTime().asSeconds() >= pauseDelayf)
			{
				if (selectedIndex == 1) {
					if (reviveCount >= 1)
					{
						LoadBricks(state);
						//reset ball
						game.ball.position = { SCREEN_WIDTH / 2.f, 100 };
						game.platform.position = { SCREEN_WIDTH / 2.f, SCREEN_HEIGHT - 100.f };
						isGameStarted = true;
						reviveCount -= 1;
						Menu_death = false;
					}
				}
				if (selectedIndex == 2) {
					RestartGame(state, game);
					isGameStarted = true;
					Menu_death = false;
					reviveCount = 3;
					isGameStarted = true;
					game.pauseCooldownf.restart();             // сбрасываем таймер
				}
				else if (selectedIndex == 3) {
					window.close();
				}
			}
		}
		for (size_t i = 0; i < MenuDeath.size(); ++i) {
			sf::Text text(MenuDeath[i], game.font, 25);
			text.setFillColor(sf::Color(147, 112, 219));

			float y = startY + i * itemHeight;
			// Центрируем текст по горизонтали
			sf::FloatRect textRect = text.getLocalBounds();
			text.setOrigin(textRect.width / 2.f, textRect.height / 2.f);
			text.setPosition(window.getSize().x / 2.f, y);

			// Подсветка выбранного пункта
			if (static_cast<int>(i) == selectedIndex) {
				text.setFillColor(sf::Color(106, 90, 205));
				// Можно ещё добавить обводку или рамку, если хочется
			}

			window.draw(text);
		}
	}
}
