/*
 * Resources.cpp
 *
 * Author: Isaac, 2015-04-15
 */

#include "Resources.h"

#include <SDL3_image/SDL_image.h>

#include "Game.h"

std::unordered_map<std::string, SDL_Texture*> Resources::images;
std::unordered_map<std::string, MIX_Audio*> Resources::music;
std::unordered_map<std::string, MIX_Audio*> Resources::sounds;
std::unordered_map<std::string, TTF_Font*> Resources::fonts;

namespace {

// Looks file up in table, loading it with load() on a miss.
template <typename T, typename Loader>
T* GetOrLoad(std::unordered_map<std::string, T*>& table, const std::string& key, Loader load) {
	auto it = table.find(key);
	if (it != table.end()) {
		return it->second;
	}
	T* resource = load();
	if (resource == nullptr) {
		SDL_Log("Resources: cannot load '%s': %s", key.c_str(), SDL_GetError());
	}
	table.emplace(key, resource);
	return resource;
}

template <typename T, typename Destroyer>
void ClearTable(std::unordered_map<std::string, T*>& table, Destroyer destroy) {
	for (auto& entry : table) {
		if (entry.second != nullptr) {
			destroy(entry.second);
		}
	}
	table.clear();
}

bool IsAbsolute(const std::string& file) {
	return (!file.empty() && (file[0] == '/' || file[0] == '\\')) || (file.size() > 1 && file[1] == ':');
}

} // namespace

std::string Resources::Path(const std::string& file) {
	if (IsAbsolute(file)) {
		return file;
	}
	static const std::string basePath = SDL_GetBasePath() != nullptr ? SDL_GetBasePath() : "";
	return basePath + file;
}

SDL_Texture* Resources::GetImage(const std::string& file) {
	return GetOrLoad(images, file, [&] {
		return IMG_LoadTexture(Game::GetInstance()->GetRenderer(), Path(file).c_str());
	});
}

MIX_Audio* Resources::GetMusic(const std::string& file) {
	// Music is streamed (decoded while playing).
	return GetOrLoad(music, file, [&] {
		return MIX_LoadAudio(Game::GetInstance()->GetMixer(), Path(file).c_str(), false);
	});
}

MIX_Audio* Resources::GetSound(const std::string& file) {
	// Sound effects are decoded up front.
	return GetOrLoad(sounds, file, [&] {
		return MIX_LoadAudio(Game::GetInstance()->GetMixer(), Path(file).c_str(), true);
	});
}

TTF_Font* Resources::GetFont(const std::string& file, int pointSize) {
	return GetOrLoad(fonts, file + ":" + std::to_string(pointSize), [&] {
		return TTF_OpenFont(Path(file).c_str(), static_cast<float>(pointSize));
	});
}

void Resources::ClearImages() {
	ClearTable(images, SDL_DestroyTexture);
}

void Resources::ClearMusic() {
	ClearTable(music, MIX_DestroyAudio);
}

void Resources::ClearSounds() {
	ClearTable(sounds, MIX_DestroyAudio);
}

void Resources::ClearFonts() {
	ClearTable(fonts, TTF_CloseFont);
}
