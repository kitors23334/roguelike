// ©2023, XYZ School. All rights reserved.
// Authored by Aleksandr Rybalka (polterageist@gmail.com)

#include <SFML/Graphics.hpp>
#include "Player.h"
#include "Engine.h"
#include "Logger.h"
#include "ResourceSystem.h"
#include "DeveloperLevel.h"
#include "Matrix2D.h"

using namespace XYZRoguelike;

int main()
{
	auto engine = XYZEngine::Engine::Instance();
	LOG_FILE_INFO("Program started");
	XYZEngine::RenderSystem::Instance()->SetMainWindow(new sf::RenderWindow(sf::VideoMode(1280, 720), "XYZRoguelike"));

	auto resources = XYZEngine::ResourceSystem::Instance();
	resources->LoadTexture("ball", "Resources/Textures/ball.png");
	if (resources->LoadMusic("background", "Resources/Sounds/background.ogg", true))
	{
		resources->SetMusicVolume("background", 50.f);
		resources->PlayMusic("background");
	}

	auto developerLevel = std::make_shared<DeveloperLevel>();
	developerLevel->Start();

	engine->Run();
	LOG_FILE_INFO("Program stopped");

	return 0;
}
