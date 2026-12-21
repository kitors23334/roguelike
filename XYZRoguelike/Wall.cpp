#include "Wall.h"
#include "GameWorld.h"
#include "RigidbodyComponent.h"
#include "SpriteColliderComponent.h"
#include "SpriteRendererComponent.h"
#include "TransformComponent.h"

namespace XYZRoguelike
{
	namespace
	{
		sf::Texture& GetWallTexture()
		{
			static sf::Texture texture;
			static bool initialized = false;
			if (!initialized)
			{
				sf::Image image;
				image.create(1, 1, sf::Color(220, 220, 220));
				initialized = texture.loadFromImage(image);
			}
			return texture;
		}
	}

	Wall::Wall(const std::string& name, const XYZEngine::Vector2Df& center, int width, int height)
	{
		gameObject = XYZEngine::GameWorld::Instance()->CreateGameObject(name);
		gameObject->GetComponent<XYZEngine::TransformComponent>()->SetWorldPosition(center);

		auto renderer = gameObject->AddComponent<XYZEngine::SpriteRendererComponent>();
		renderer->SetTexture(GetWallTexture());
		renderer->SetPixelSize(width, height);

		auto rigidbody = gameObject->AddComponent<XYZEngine::RigidbodyComponent>();
		rigidbody->SetKinematic(true);
		gameObject->AddComponent<XYZEngine::SpriteColliderComponent>();
	}

	XYZEngine::GameObject* Wall::GetGameObject() const
	{
		return gameObject;
	}
}
