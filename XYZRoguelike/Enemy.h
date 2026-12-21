#pragma once

#include <Vector.h>

namespace XYZEngine
{
	class GameObject;
}

namespace XYZRoguelike
{
	class Enemy
	{
	public:
		Enemy(const XYZEngine::Vector2Df& position, float searchRadius = 1000.f, float moveSpeed = 40.f);
		XYZEngine::GameObject* GetGameObject() const;

	private:
		XYZEngine::GameObject* gameObject = nullptr;
	};
}
