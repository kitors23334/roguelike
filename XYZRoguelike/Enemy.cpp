#include "Enemy.h"
#include "MeleeAttackComponent.h"
#include "GameWorld.h"
#include <HealthComponent.h>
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
		auto health = gameObject->AddComponent<XYZEngine::HealthComponent>();
		health->SetHealthPoints(60);
		health->SetArmor(20);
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
		search->SetStoppingDistance(46.f);
		auto attack = gameObject->AddComponent<MeleeAttackComponent>();
		attack->Configure("Player", 48.f, 8, 1.f, true, false);
	}

	XYZEngine::GameObject* Enemy::GetGameObject() const
	{
		return gameObject;
	}
}
