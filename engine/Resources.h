/*
 * Resources.h
 *
 * Cache of loaded images, music, sounds and fonts, keyed by file path.
 * Everything is freed by the Clear* functions when the game shuts down.
 *
 * Relative paths are resolved against the executable's folder, so the game
 * finds its assets whatever the working directory is.
 *
 * Author: Isaac, 2015-04-15
 */

#ifndef RESOURCES_H_
#define RESOURCES_H_

#include <SDL3/SDL.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <SDL3_ttf/SDL_ttf.h>

#include <string>
#include <unordered_map>

class Resources {
public:
	// Each Get* returns nullptr (and logs the reason) if the file cannot be loaded.
	static SDL_Texture* GetImage(const std::string& file);
	static MIX_Audio* GetMusic(const std::string& file);
	static MIX_Audio* GetSound(const std::string& file);
	static TTF_Font* GetFont(const std::string& file, int pointSize);

	// Absolute path of an asset given relative to the executable's folder.
	static std::string Path(const std::string& file);

	static void ClearImages();
	static void ClearMusic();
	static void ClearSounds();
	static void ClearFonts();

private:
	static std::unordered_map<std::string, SDL_Texture*> images;
	static std::unordered_map<std::string, MIX_Audio*> music;
	static std::unordered_map<std::string, MIX_Audio*> sounds;
	static std::unordered_map<std::string, TTF_Font*> fonts;
};

#endif /* RESOURCES_H_ */
