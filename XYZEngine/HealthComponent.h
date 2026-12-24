#pragma once

#include "Component.h"

namespace XYZEngine
{
	class HealthComponent : public Component
	{
	public:
		HealthComponent(GameObject* gameObject);

		void Update(float deltaTime) override;
		void Render() override;

		int GetHealthPoints() const;
		int GetArmor() const;
		void SetHealthPoints(int healthPoints);
		void SetArmor(int armor);
		bool TakeDamage(int damage);
		bool IsAlive() const;

	private:
		int healthPoints = 100;
		int armor = 0;
	};
}
