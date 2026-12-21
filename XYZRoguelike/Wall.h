#pragma once

#include <Vector.h>
#include <string>

namespace XYZEngine
{
	class GameObject;
}

namespace XYZRoguelike
{
	class Wall
	{
	public:
		Wall(const std::string& name, const XYZEngine::Vector2Df& center, int width, int height);
		XYZEngine::GameObject* GetGameObject() const;

	private:
		XYZEngine::GameObject* gameObject = nullptr;
	};
}
