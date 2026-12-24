#pragma once

#include "Component.h"

namespace XYZRoguelike
{
	class PlayerSearchComponent : public XYZEngine::Component
	{
	public:
		PlayerSearchComponent(XYZEngine::GameObject* gameObject, float searchRadius = 1000.f, float moveSpeed = 40.f);

		void Update(float deltaTime) override;
		void Render() override;

		XYZEngine::GameObject* GetPlayer() const;
		bool IsPlayerFound() const;
		void SetSearchRadius(float radius);
		float GetSearchRadius() const;
		void SetMoveSpeed(float speed);
		float GetMoveSpeed() const;
		void SetStoppingDistance(float distance);

	private:
		float searchRadius;
		float moveSpeed;
		float stoppingDistance = 40.f;
		XYZEngine::GameObject* player = nullptr;
	};
}
