#pragma once

#include "Component.h"
#include <string>

namespace XYZRoguelike
{
	class MeleeAttackComponent : public XYZEngine::Component
	{
	public:
		MeleeAttackComponent(XYZEngine::GameObject* gameObject);
		void Update(float deltaTime) override;
		void Render() override;

		void Configure(const std::string& targetName, float range, int damage, float cooldown, bool automatic, bool destroyTargetOnDeath);

	private:
		std::string targetName = "Enemy";
		float range = 52.f;
		int damage = 15;
		float cooldown = 0.5f;
		float remainingCooldown = 0.f;
		bool automatic = false;
		bool destroyTargetOnDeath = false;
		bool wasPressed = false;
	};
}
