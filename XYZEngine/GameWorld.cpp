#include "pch.h"
#include "GameWorld.h"

namespace XYZEngine
{
	GameWorld* GameWorld::Instance()
	{
		static GameWorld world;
		return &world;
	}

	void GameWorld::Update(float deltaTime)
	{
		for (int i = 0; i < gameObjects.size(); i++)
		{
			gameObjects[i]->Update(deltaTime);
		}
	}
	void GameWorld::FixedUpdate(float deltaTime)
	{
		fixedCounter += deltaTime;
		if (fixedCounter > PhysicsSystem::Instance()->GetFixedDeltaTime())
		{
			fixedCounter -= PhysicsSystem::Instance()->GetFixedDeltaTime();
			PhysicsSystem::Instance()->Update();
		}
	}
	void GameWorld::Render()
	{
		for (int i = 0; i < gameObjects.size(); i++)
		{
			gameObjects[i]->Render();
		}
	}
	void GameWorld::LateUpdate()
	{
		while (!markedToDestroyGameObjects.empty())
		{
			DestroyGameObjectImmediate(markedToDestroyGameObjects.back());
		}
	}

	GameObject* GameWorld::CreateGameObject()
	{
		GameObject* newGameObject = new GameObject();
		gameObjects.push_back(newGameObject);
		return newGameObject;
	}
	GameObject* GameWorld::CreateGameObject(std::string name)
	{
		GameObject* newGameObject = new GameObject(name);
		gameObjects.push_back(newGameObject);
		return newGameObject;
	}
	GameObject* GameWorld::FindGameObjectByName(const std::string& name) const
	{
		auto gameObject = std::find_if(gameObjects.begin(), gameObjects.end(), [&name](const GameObject* candidate)
		{
			return candidate != nullptr && candidate->GetName() == name;
		});
		return gameObject == gameObjects.end() ? nullptr : *gameObject;
	}
	std::vector<GameObject*> GameWorld::FindGameObjectsByName(const std::string& name) const
	{
		std::vector<GameObject*> result;
		for (auto object : gameObjects)
		{
			if (object && object->GetName() == name) result.push_back(object);
		}
		return result;
	}
	void GameWorld::DestroyGameObject(GameObject* gameObject)
	{
		if (gameObject && std::find(gameObjects.begin(), gameObjects.end(), gameObject) != gameObjects.end() &&
			std::find(markedToDestroyGameObjects.begin(), markedToDestroyGameObjects.end(), gameObject) == markedToDestroyGameObjects.end())
		{
			markedToDestroyGameObjects.push_back(gameObject);
		}
	}
	void GameWorld::Clear()
	{
		while (!gameObjects.empty())
		{
			auto root = std::find_if(gameObjects.begin(), gameObjects.end(), [](GameObject* object)
			{
				return object && object->GetComponent<TransformComponent>()->GetParent() == nullptr;
			});
			if (root == gameObjects.end()) break;
			DestroyGameObjectImmediate(*root);
		}

		fixedCounter = 0.f;
	}

	void GameWorld::Print() const
	{
		for (auto& obj : gameObjects)
		{
			if (obj == nullptr)
			{
				continue;
			}
			if (obj->GetComponent<TransformComponent>()->GetParent() == nullptr)
			{
				obj->Print();
			}
		}
	}

	void GameWorld::DestroyGameObjectImmediate(GameObject* gameObject)
	{
		auto parent = gameObject->GetComponent<TransformComponent>()->GetParent();
		if (parent != nullptr)
		{
			parent->GetGameObject()->RemoveChild(gameObject);
		}

		for (auto transform : gameObject->GetComponentsInChildren<TransformComponent>())
		{
			GameObject* gameObjectToDelete = transform->GetGameObject();

			gameObjects.erase(std::remove_if(gameObjects.begin(), gameObjects.end(), [gameObjectToDelete](GameObject* obj) { return obj == gameObjectToDelete; }), gameObjects.end());
			markedToDestroyGameObjects.erase(std::remove_if(markedToDestroyGameObjects.begin(), markedToDestroyGameObjects.end(), [gameObjectToDelete](GameObject* obj) { return obj == gameObjectToDelete; }), markedToDestroyGameObjects.end());

			delete gameObjectToDelete;
		}
	}
}
