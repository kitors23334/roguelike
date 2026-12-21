#include "DeveloperLevel.h"
#include "RenderSystem.h"

namespace XYZRoguelike
{
	void DeveloperLevel::Start()
	{
		player = std::make_shared<Player>();
		const auto windowSize = RenderSystem::Instance()->GetMainWindow().getSize();
		const float halfScreenWidth = windowSize.x / 2.f;
		const float halfScreenHeight = windowSize.y / 2.f;
		constexpr int wallThickness = 10;
		constexpr float halfWallThickness = wallThickness / 2.f;

		walls = {
			std::make_shared<Wall>("Top wall", XYZEngine::Vector2Df(0.f, halfScreenHeight - halfWallThickness), static_cast<int>(windowSize.x) - 2 * wallThickness, wallThickness),
			std::make_shared<Wall>("Bottom wall", XYZEngine::Vector2Df(0.f, -halfScreenHeight + halfWallThickness), static_cast<int>(windowSize.x) - 2 * wallThickness, wallThickness),
			std::make_shared<Wall>("Left wall", XYZEngine::Vector2Df(-halfScreenWidth + halfWallThickness, 0.f), wallThickness, static_cast<int>(windowSize.y) - 2 * wallThickness),
			std::make_shared<Wall>("Right wall", XYZEngine::Vector2Df(halfScreenWidth - halfWallThickness, 0.f), wallThickness, static_cast<int>(windowSize.y) - 2 * wallThickness)
		};

		enemy = std::make_shared<Enemy>(XYZEngine::Vector2Df(480.f, 220.f), 1000.f, 40.f);
	}
	void DeveloperLevel::Restart()
	{
		Stop();
		Start();
	}
	void DeveloperLevel::Stop() 
	{
		XYZEngine::GameWorld::Instance()->Clear();
		player.reset();
		enemy.reset();
		walls.clear();
	}
}
