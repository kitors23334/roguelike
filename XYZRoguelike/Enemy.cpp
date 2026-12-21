#include "Enemy.h"
#include "GameWorld.h"
#include "PlayerSearchComponent.h"
#include "ResourceSystem.h"
#include "RigidbodyComponent.h"
#include "SpriteColliderComponent.h"
#include "SpriteRendererComponent.h"
#include "TransformComponent.h"

namespace XYZRoguelike
{
	Enemy::Enemy(const XYZEngine::Vector2Df& position, float searchRadius, float moveSpeed)
	{
		gameObject = XYZEngine::GameWorld::Instance()->CreateGameObject("Enemy");
		gameObject->GetComponent<XYZEngine::TransformComponent>()->SetWorldPosition(position);

		auto renderer = gameObject->AddComponent<XYZEngine::SpriteRendererComponent>();
		if (auto texture = XYZEngine::ResourceSystem::Instance()->GetTextureShared("ball"))
		{
			renderer->SetTexture(*texture);
			renderer->SetPixelSize(32, 32);
			renderer->SetColor(sf::Color::Red);
		}

		gameObject->AddComponent<XYZEngine::RigidbodyComponent>();
		gameObject->AddComponent<XYZEngine::SpriteColliderComponent>();
		auto search = gameObject->AddComponent<PlayerSearchComponent>();
		search->SetSearchRadius(searchRadius);
		search->SetMoveSpeed(moveSpeed);
	}

	XYZEngine::GameObject* Enemy::GetGameObject() const
	{
		return gameObject;
	}
}
