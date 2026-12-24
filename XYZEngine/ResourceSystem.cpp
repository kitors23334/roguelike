#include "pch.h"
#include "ResourceSystem.h"
#include "ResourceLoading.h"

namespace XYZEngine
{
	ResourceSystem::~ResourceSystem()
	{
		Clear();
	}

	ResourceSystem* ResourceSystem::Instance()
	{
		static ResourceSystem resourceSystem;
		return &resourceSystem;
	}

	void ResourceSystem::LoadTexture(const std::string& name, std::string sourcePath, bool isSmooth)
	{
		if (textures.find(name) != textures.end())
		{
			return;
		}

		sf::Texture* newTexture = new sf::Texture();
		CheckResourceLoad(newTexture->loadFromFile(sourcePath), sourcePath);
		newTexture->setSmooth(isSmooth);
		textures.emplace(name, newTexture);
	}
	const sf::Texture* ResourceSystem::GetTextureShared(const std::string& name) const
	{
		return textures.find(name)->second;
	}
	sf::Texture* ResourceSystem::GetTextureCopy(const std::string& name) const
	{
		return new sf::Texture(*textures.find(name)->second);
	}
	void ResourceSystem::DeleteSharedTexture(const std::string& name)
	{
		auto texturePair = textures.find(name);

		sf::Texture* deletingTexure = texturePair->second;
		textures.erase(texturePair);
		delete deletingTexure;
	}

	void ResourceSystem::LoadTextureMap(const std::string& name, std::string sourcePath, sf::Vector2u elementPixelSize, int totalElements, bool isSmooth)
	{
		if (textureMaps.find(name) != textureMaps.end())
		{
			return;
		}

		sf::Texture textureMap;
		CheckResourceLoad(textureMap.loadFromFile(sourcePath), sourcePath);
		{
			std::vector<sf::Texture*> textureMapElements;

			auto textureSize = textureMap.getSize();
			int loadedElements = 0;

			for (int y = 0; y <= textureSize.y - elementPixelSize.y; y += elementPixelSize.y)
			{
				if (loadedElements == totalElements)
				{
					break;
				}

				for (int x = 0; x <= textureSize.x - elementPixelSize.x; x += elementPixelSize.x)
				{
					if (loadedElements == totalElements)
					{
						break;
					}

					sf::Texture* newTextureMapElement = new sf::Texture();
					if (!newTextureMapElement->loadFromFile(sourcePath, sf::IntRect(x, y, elementPixelSize.x, elementPixelSize.y)))
					{
						CheckResourceLoad(false, sourcePath);
					}
					newTextureMapElement->setSmooth(isSmooth);
					textureMapElements.push_back(newTextureMapElement);
					loadedElements++;
				}
			}

			textureMaps.emplace(name, std::move(textureMapElements));
		}
	}
	const sf::Texture* ResourceSystem::GetTextureMapElementShared(const std::string& name, int elementIndex) const
	{
		auto textureMap = textureMaps.find(name);
		auto textures = textureMap->second;
		return textures[elementIndex];
	}
	sf::Texture* ResourceSystem::GetTextureMapElementCopy(const std::string& name, int elementIndex) const
	{
		auto textureMap = textureMaps.find(name);
		auto textures = textureMap->second;
		return new sf::Texture(*textures[elementIndex]);
	}
	int ResourceSystem::GetTextureMapElementsCount(const std::string& name) const
	{
		auto textureMap = textureMaps.find(name);
		auto textures = textureMap->second;
		return textures.size();
	}
	void ResourceSystem::DeleteSharedTextureMap(const std::string& name)
	{
		auto textureMap = textureMaps.find(name);
		auto deletingTextures = textureMap->second;

		for (int i = 0; i < deletingTextures.size(); i++)
		{
			delete deletingTextures[i];
		}

		textureMaps.erase(textureMap);
	}

	bool ResourceSystem::LoadSound(const std::string& name, const std::string& sourcePath)
	{
		if (sounds.find(name) != sounds.end())
		{
			return true;
		}

		auto soundBuffer = new sf::SoundBuffer();
		CheckResourceLoad(soundBuffer->loadFromFile(sourcePath), sourcePath);

		auto sound = new sf::Sound();
		sound->setBuffer(*soundBuffer);
		soundBuffers.emplace(name, soundBuffer);
		sounds.emplace(name, sound);
		return true;
	}
	const sf::SoundBuffer* ResourceSystem::GetSoundBufferShared(const std::string& name) const
	{
		auto soundBuffer = soundBuffers.find(name);
		return soundBuffer == soundBuffers.end() ? nullptr : soundBuffer->second;
	}
	sf::Sound* ResourceSystem::GetSoundShared(const std::string& name) const
	{
		auto sound = sounds.find(name);
		return sound == sounds.end() ? nullptr : sound->second;
	}
	void ResourceSystem::PlaySound(const std::string& name)
	{
		if (auto sound = GetSoundShared(name)) sound->play();
	}
	void ResourceSystem::PauseSound(const std::string& name)
	{
		if (auto sound = GetSoundShared(name)) sound->pause();
	}
	void ResourceSystem::StopSound(const std::string& name)
	{
		if (auto sound = GetSoundShared(name)) sound->stop();
	}
	void ResourceSystem::SetSoundLoop(const std::string& name, bool loop)
	{
		if (auto sound = GetSoundShared(name)) sound->setLoop(loop);
	}
	void ResourceSystem::SetSoundVolume(const std::string& name, float volume)
	{
		if (auto sound = GetSoundShared(name)) sound->setVolume(volume);
	}
	void ResourceSystem::DeleteSound(const std::string& name)
	{
		auto sound = sounds.find(name);
		if (sound != sounds.end())
		{
			sound->second->stop();
			delete sound->second;
			sounds.erase(sound);
		}

		auto soundBuffer = soundBuffers.find(name);
		if (soundBuffer != soundBuffers.end())
		{
			delete soundBuffer->second;
			soundBuffers.erase(soundBuffer);
		}
	}

	bool ResourceSystem::LoadMusic(const std::string& name, const std::string& sourcePath, bool loop)
	{
		if (music.find(name) != music.end())
		{
			return true;
		}

		auto newMusic = new sf::Music();
		CheckResourceLoad(newMusic->openFromFile(sourcePath), sourcePath);

		newMusic->setLoop(loop);
		music.emplace(name, newMusic);
		return true;
	}
	sf::Music* ResourceSystem::GetMusicShared(const std::string& name) const
	{
		auto foundMusic = music.find(name);
		return foundMusic == music.end() ? nullptr : foundMusic->second;
	}
	void ResourceSystem::PlayMusic(const std::string& name)
	{
		if (auto foundMusic = GetMusicShared(name)) foundMusic->play();
	}
	void ResourceSystem::PauseMusic(const std::string& name)
	{
		if (auto foundMusic = GetMusicShared(name)) foundMusic->pause();
	}
	void ResourceSystem::StopMusic(const std::string& name)
	{
		if (auto foundMusic = GetMusicShared(name)) foundMusic->stop();
	}
	void ResourceSystem::SetMusicLoop(const std::string& name, bool loop)
	{
		if (auto foundMusic = GetMusicShared(name)) foundMusic->setLoop(loop);
	}
	void ResourceSystem::SetMusicVolume(const std::string& name, float volume)
	{
		if (auto foundMusic = GetMusicShared(name)) foundMusic->setVolume(volume);
	}
	void ResourceSystem::DeleteMusic(const std::string& name)
	{
		auto foundMusic = music.find(name);
		if (foundMusic != music.end())
		{
			foundMusic->second->stop();
			delete foundMusic->second;
			music.erase(foundMusic);
		}
	}

	void ResourceSystem::Clear()
	{
		DeleteAllMusic();
		DeleteAllSounds();
		DeleteAllTextures();
		DeleteAllTextureMaps();
	}

	void ResourceSystem::DeleteAllTextures()
	{
		std::vector<std::string> keysToDelete;

		for (const auto& texturePair : textures)
		{
			keysToDelete.push_back(texturePair.first);
		}

		for (const auto& key : keysToDelete)
		{
			DeleteSharedTexture(key);
		}
	}
	void ResourceSystem::DeleteAllTextureMaps()
	{
		std::vector<std::string> keysToDelete;

		for (const auto& textureMapPair : textureMaps)
		{
			keysToDelete.push_back(textureMapPair.first);
		}

		for (const auto& key : keysToDelete)
		{
			DeleteSharedTextureMap(key);
		}
	}
	void ResourceSystem::DeleteAllSounds()
	{
		while (!sounds.empty())
		{
			DeleteSound(sounds.begin()->first);
		}
	}
	void ResourceSystem::DeleteAllMusic()
	{
		while (!music.empty())
		{
			DeleteMusic(music.begin()->first);
		}
	}
}
