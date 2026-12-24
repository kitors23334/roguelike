#include "pch.h"
#include "HealthComponent.h"

namespace XYZEngine
{
	HealthComponent::HealthComponent(GameObject* gameObject) : Component(gameObject)
	{
	}

	void HealthComponent::Update(float deltaTime)
	{
	}

	void HealthComponent::Render()
	{
	}

	int HealthComponent::GetHealthPoints() const
	{
		return healthPoints;
	}

	int HealthComponent::GetArmor() const
	{
		return armor;
	}

	void HealthComponent::SetHealthPoints(int healthPoints)
	{
		this->healthPoints = healthPoints > 0 ? healthPoints : 0;
	}

	void HealthComponent::SetArmor(int armor)
	{
		this->armor = armor > 0 ? armor : 0;
	}

	bool HealthComponent::TakeDamage(int damage)
	{
		if (damage <= 0 || !IsAlive()) return false;
		const int absorbed = damage < armor ? damage : armor;
		armor -= absorbed;
		damage -= absorbed;
		healthPoints = damage >= healthPoints ? 0 : healthPoints - damage;
		return !IsAlive();
	}

	bool HealthComponent::IsAlive() const
	{
		return healthPoints > 0;
	}
}
