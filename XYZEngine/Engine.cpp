#include "pch.h"
#include "Engine.h"
#include "Logger.h"
#include <iostream>
#include <filesystem>
#include "GameWorld.h"
#include "RenderSystem.h"

namespace XYZEngine
{
	namespace
	{
		std::filesystem::path GetRuntimeLogPath()
		{
			std::error_code error;
			auto root = std::filesystem::current_path(error);
			if (error) root = ".";
			auto candidate = root;
			while (!candidate.empty())
			{
				if (std::filesystem::exists(candidate / "Game.sln", error))
				{
					root = candidate;
					break;
				}
				auto parent = candidate.parent_path();
				if (parent == candidate) break;
				candidate = parent;
			}

			auto directory = root / "XYZEngine";
#ifdef _WIN64
			directory /= "x64";
#endif
#ifdef _DEBUG
			directory /= "Debug";
#else
			directory /= "Release";
#endif
			directory /= "XYZEngine.tlog";
			std::filesystem::create_directories(directory, error);
			return directory / "runtime.log";
		}
	}

	Engine* Engine::Instance()
	{
		static Engine instance;
		return &instance;
	}

	Engine::Engine()
	{
		unsigned int seed = (unsigned int)time(nullptr);
		srand(seed);
		setupLogger();
	}

	void Engine::Run()
	{
		sf::Clock gameClock;
		sf::Event event;

		LOG_INFO("Program was started!");
		LOG_FILE_INFO("Engine started");
		
		while (RenderSystem::Instance()->GetMainWindow().isOpen())
		{
			sf::Time dt = gameClock.restart();
			float deltaTime = dt.asSeconds();

			while (RenderSystem::Instance()->GetMainWindow().pollEvent(event))
			{
				if (event.type == sf::Event::Closed)
				{
					RenderSystem::Instance()->GetMainWindow().close();
				}
			}

			if (!RenderSystem::Instance()->GetMainWindow().isOpen())
			{
				break;
			}

			RenderSystem::Instance()->GetMainWindow().clear();

			GameWorld::Instance()->Update(deltaTime);
			GameWorld::Instance()->FixedUpdate(deltaTime);
			GameWorld::Instance()->Render();
			GameWorld::Instance()->LateUpdate();

			RenderSystem::Instance()->GetMainWindow().display();
		}

		LOG_FILE_INFO("Engine stopped");
	}

	void Engine::setupLogger()
	{
		auto logger = std::make_shared<Logger>();
		logger->addSink(std::make_shared<ConsoleSink>());
		auto fileLogger = std::make_shared<Logger>();
		fileLogger->addSink(std::make_shared<FileSink>(GetRuntimeLogPath().string()));
		LoggerRegistry::getInstance().registerLogger("file", fileLogger);

		LoggerRegistry::getInstance().registerLogger("global", logger);
		LoggerRegistry::getInstance().setDefaultLogger(logger);
	}
}
