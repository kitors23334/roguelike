#include "Player.h"
#include "MeleeAttackComponent.h"
#include "PlayerMovementComponent.h"
#include <HealthComponent.h>
#include <ResourceSystem.h>
#include <SpriteColliderComponent.h>

namespace XYZRoguelike
{
	Player::Player()
	{
		gameObject = XYZEngine::GameWorld::Instance()->CreateGameObject("Player");
		auto health = gameObject->AddComponent<XYZEngine::HealthComponent>();
		health->SetHealthPoints(100);
		health->SetArmor(50);
		auto playerRenderer = gameObject->AddComponent<XYZEngine::SpriteRendererComponent>();

		playerRenderer->SetTexture(*XYZEngine::ResourceSystem::Instance()->GetTextureShared("ball"));
		playerRenderer->SetPixelSize(32, 32);

		gameObject->AddComponent<XYZEngine::InputComponent>();
		gameObject->AddComponent<PlayerMovementComponent>();

		auto playerCamera = gameObject->AddComponent<XYZEngine::CameraComponent>();
		playerCamera->SetWindow(&XYZEngine::RenderSystem::Instance()->GetMainWindow());
		playerCamera->SetBaseResolution(1280, 720);

		gameObject->AddComponent<XYZEngine::RigidbodyComponent>();
		gameObject->AddComponent<XYZEngine::SpriteColliderComponent>();
		auto attack = gameObject->AddComponent<MeleeAttackComponent>();
		attack->Configure("Enemy", 55.f, 15, 0.75f, false, true);
	}

	XYZEngine::GameObject* Player::GetGameObject()
	{
		return gameObject;
	}
}
