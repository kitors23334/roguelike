#pragma once

#include "Component.h"

namespace XYZRoguelike
{
	class PlayerMovementComponent : public XYZEngine::Component
	{
	public:
		PlayerMovementComponent(XYZEngine::GameObject* gameObject);
		void Update(float deltaTime) override;
		void Render() override;
		void SetMoveSpeed(float speed);

	private:
		float moveSpeed = 140.f;
	};
}
