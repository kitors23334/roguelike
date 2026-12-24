#include "PlayerMovementComponent.h"
#include <GameObject.h>
#include "HealthComponent.h"
#include "InputComponent.h"
#include "TransformComponent.h"
#include <cmath>

namespace XYZRoguelike
{
	PlayerMovementComponent::PlayerMovementComponent(XYZEngine::GameObject* gameObject) : Component(gameObject)
	{
	}

	void PlayerMovementComponent::Update(float deltaTime)
	{
		auto input = gameObject->GetComponent<XYZEngine::InputComponent>();
		auto health = gameObject->GetComponent<XYZEngine::HealthComponent>();
		if (!input || !health || !health->IsAlive() || deltaTime <= 0.f) return;
		float x = input->GetHorizontalAxis();
		float y = input->GetVerticalAxis();
		const float length = std::sqrt(x * x + y * y);
		if (length == 0.f) return;
		const float step = moveSpeed * deltaTime / length;
		gameObject->GetComponent<XYZEngine::TransformComponent>()->MoveBy(x * step, y * step);
	}

	void PlayerMovementComponent::Render()
	{
	}

	void PlayerMovementComponent::SetMoveSpeed(float speed)
	{
		moveSpeed = speed > 0.f ? speed : 0.f;
	}
}
