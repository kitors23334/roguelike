#include "MeleeAttackComponent.h"
#include "GameWorld.h"
#include "HealthComponent.h"
#include <Logger.h>
#include "RenderSystem.h"
#include "TransformComponent.h"
#include <SFML/Window/Mouse.hpp>

namespace XYZRoguelike
{
	MeleeAttackComponent::MeleeAttackComponent(XYZEngine::GameObject* gameObject) : Component(gameObject)
	{
	}

	void MeleeAttackComponent::Configure(const std::string& targetName, float range, int damage, float cooldown, bool automatic, bool destroyTargetOnDeath)
	{
		this->targetName = targetName;
		this->range = range > 0.f ? range : 0.f;
		this->damage = damage > 0 ? damage : 0;
		this->cooldown = cooldown > 0.f ? cooldown : 0.f;
		this->automatic = automatic;
		this->destroyTargetOnDeath = destroyTargetOnDeath;
	}

	void MeleeAttackComponent::Update(float deltaTime)
	{
		if (deltaTime > 0.f) remainingCooldown = remainingCooldown > deltaTime ? remainingCooldown - deltaTime : 0.f;
		bool attackRequested = automatic;
		if (!automatic)
		{
			const bool pressed = XYZEngine::RenderSystem::Instance()->GetMainWindow().hasFocus() && sf::Mouse::isButtonPressed(sf::Mouse::Left);
			attackRequested = pressed && !wasPressed;
			wasPressed = pressed;
		}

		auto health = gameObject->GetComponent<XYZEngine::HealthComponent>();
		if (!attackRequested || remainingCooldown > 0.f || !health || !health->IsAlive()) return;

		const auto position = gameObject->GetComponent<XYZEngine::TransformComponent>()->GetWorldPosition();
		XYZEngine::GameObject* target = nullptr;
		float closestDistance = range;
		for (auto candidate : XYZEngine::GameWorld::Instance()->FindGameObjectsByName(targetName))
		{
			if (candidate == gameObject) continue;
			auto targetHealth = candidate->GetComponent<XYZEngine::HealthComponent>();
			if (!targetHealth || !targetHealth->IsAlive()) continue;
			const auto targetPosition = candidate->GetComponent<XYZEngine::TransformComponent>()->GetWorldPosition();
			const float distance = (targetPosition - position).GetLength();
			if (distance <= closestDistance)
			{
				closestDistance = distance;
				target = candidate;
			}
		}

		if (!target) return;
		auto targetHealth = target->GetComponent<XYZEngine::HealthComponent>();
		const int previousHealth = targetHealth->GetHealthPoints();
		const int previousArmor = targetHealth->GetArmor();
		const bool defeated = targetHealth->TakeDamage(damage);
		const int healthDamage = previousHealth - targetHealth->GetHealthPoints();
		const int armorDamage = previousArmor - targetHealth->GetArmor();
		if (healthDamage + armorDamage > 0)
		{
			LOG_INFO(target->GetName() + " took " + std::to_string(healthDamage + armorDamage) +
				" damage from " + gameObject->GetName() + " (armor: " + std::to_string(armorDamage) +
				", HP: " + std::to_string(healthDamage) + ")");
		}
		remainingCooldown = cooldown;
		if (defeated && destroyTargetOnDeath) XYZEngine::GameWorld::Instance()->DestroyGameObject(target);
	}

	void MeleeAttackComponent::Render()
	{
	}
}
