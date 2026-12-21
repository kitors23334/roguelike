#pragma once

#include <map>
#include <string>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

namespace XYZEngine
{
	class ResourceSystem
	{
	public:
		static ResourceSystem* Instance();

		void LoadTexture(const std::string& name, std::string sourcePath, bool isSmooth = true);
		const sf::Texture* GetTextureShared(const std::string& name) const;
		sf::Texture* GetTextureCopy(const std::string& name) const;
		void DeleteSharedTexture(const std::string& name);

		void LoadTextureMap(const std::string& name, std::string sourcePath, sf::Vector2u elementPixelSize, int totalElements, bool isSmooth = true);
		const sf::Texture* GetTextureMapElementShared(const std::string& name, int elementIndex) const;
		sf::Texture* GetTextureMapElementCopy(const std::string& name, int elementIndex) const;
		int GetTextureMapElementsCount(const std::string& name) const;
		void DeleteSharedTextureMap(const std::string& name);

		bool LoadSound(const std::string& name, const std::string& sourcePath);
		const sf::SoundBuffer* GetSoundBufferShared(const std::string& name) const;
		sf::Sound* GetSoundShared(const std::string& name) const;
		void PlaySound(const std::string& name);
		void PauseSound(const std::string& name);
		void StopSound(const std::string& name);
		void SetSoundLoop(const std::string& name, bool loop);
		void SetSoundVolume(const std::string& name, float volume);
		void DeleteSound(const std::string& name);

		bool LoadMusic(const std::string& name, const std::string& sourcePath, bool loop = false);
		sf::Music* GetMusicShared(const std::string& name) const;
		void PlayMusic(const std::string& name);
		void PauseMusic(const std::string& name);
		void StopMusic(const std::string& name);
		void SetMusicLoop(const std::string& name, bool loop);
		void SetMusicVolume(const std::string& name, float volume);
		void DeleteMusic(const std::string& name);

		void Clear();

	private:
		std::map<std::string, sf::Texture*> textures;
		std::map<std::string, std::vector<sf::Texture*>> textureMaps;
		std::map<std::string, sf::SoundBuffer*> soundBuffers;
		std::map<std::string, sf::Sound*> sounds;
		std::map<std::string, sf::Music*> music;

		ResourceSystem() {}
		~ResourceSystem();

		ResourceSystem(ResourceSystem const&) = delete;
		ResourceSystem& operator= (ResourceSystem const&) = delete;

		void DeleteAllTextures();
		void DeleteAllTextureMaps();
		void DeleteAllSounds();
		void DeleteAllMusic();
	};
}
