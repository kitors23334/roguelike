#include "PlayerSearchComponent.h"
#include "GameWorld.h"
#include "TransformComponent.h"
#include "HealthComponent.h"
#include <Vector.h>

namespace XYZRoguelike
{
	PlayerSearchComponent::PlayerSearchComponent(XYZEngine::GameObject* gameObject, float searchRadius, float moveSpeed)
		: XYZEngine::Component(gameObject), searchRadius(searchRadius), moveSpeed(moveSpeed)
	{
	}

	void PlayerSearchComponent::Update(float deltaTime)
	{
		player = XYZEngine::GameWorld::Instance()->FindGameObjectByName("Player");
		if (player == nullptr)
		{
			return;
		}
		auto ownHealth = gameObject->GetComponent<XYZEngine::HealthComponent>();
		auto playerHealth = player->GetComponent<XYZEngine::HealthComponent>();
		if (!ownHealth || !ownHealth->IsAlive() || !playerHealth || !playerHealth->IsAlive())
		{
			player = nullptr;
			return;
		}

		const auto enemyPosition = gameObject->GetComponent<XYZEngine::TransformComponent>()->GetWorldPosition();
		const auto playerPosition = player->GetComponent<XYZEngine::TransformComponent>()->GetWorldPosition();
		const auto distance = (enemyPosition - playerPosition).GetLength();
		if (distance > searchRadius)
		{
			player = nullptr;
			return;
		}

		if (distance > stoppingDistance && deltaTime > 0.f && moveSpeed > 0.f)
		{
			const float requestedStep = moveSpeed * deltaTime;
			const float available = distance - stoppingDistance;
			const float step = requestedStep < available ? requestedStep : available;
			const auto direction = (playerPosition - enemyPosition) * (step / distance);
			gameObject->GetComponent<XYZEngine::TransformComponent>()->MoveBy(direction);
		}
	}

	void PlayerSearchComponent::Render()
	{
	}

	XYZEngine::GameObject* PlayerSearchComponent::GetPlayer() const
	{
		return player;
	}

	bool PlayerSearchComponent::IsPlayerFound() const
	{
		return player != nullptr;
	}

	void PlayerSearchComponent::SetSearchRadius(float radius) { searchRadius = radius > 0.f ? radius : 0.f; }
	float PlayerSearchComponent::GetSearchRadius() const { return searchRadius; }
	void PlayerSearchComponent::SetMoveSpeed(float speed) { moveSpeed = speed > 0.f ? speed : 0.f; }
	float PlayerSearchComponent::GetMoveSpeed() const { return moveSpeed; }
	void PlayerSearchComponent::SetStoppingDistance(float distance) { stoppingDistance = distance > 0.f ? distance : 0.f; }
}
