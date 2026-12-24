#include "pch.h"
#include "InputComponent.h"
#include "Logger.h"

namespace XYZEngine
{
	InputComponent::InputComponent(GameObject* gameObject) : Component(gameObject) {}

	void InputComponent::Update(float deltaTime)
	{
		verticalAxis = 0.f;
		horizontalAxis = 0.f;

		if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
		{
			verticalAxis += 1.0f;
			if (!wasWPressed) LOG_INFO("Move forward");
			wasWPressed = true;
		}
		else wasWPressed = false;
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
		{
			verticalAxis -= 1.0f;
			if (!wasSPressed) LOG_INFO("Move backward");
			wasSPressed = true;
		}
		else wasSPressed = false;

		if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
		{
			horizontalAxis += 1.0f;
			if (!wasDPressed) LOG_INFO("Move right");
			wasDPressed = true;
		}
		else wasDPressed = false;
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
		{
			horizontalAxis -= 1.0f;
			if (!wasAPressed) LOG_INFO("Move left");
			wasAPressed = true;
		}
		else wasAPressed = false;
	}
	void InputComponent::Render()
	{

	}

	float InputComponent::GetHorizontalAxis() const
	{
		return horizontalAxis;
	}
	float InputComponent::GetVerticalAxis() const
	{
		return verticalAxis;
	}
}
