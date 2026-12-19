/*
 * Resources.h
 *
 *  Created on: 15/04/2015
 *      Author: Isaac
 *
 * Cache of loaded images, music, sounds and fonts, keyed by file path.
 * Everything is freed by the Clear* functions when the game shuts down.
 */

#ifndef RESOURCES_H_
#define RESOURCES_H_

#include <SDL3/SDL.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <SDL3_ttf/SDL_ttf.h>

#include <string>
#include <unordered_map>

class Resources {
private:
	static std::unordered_map<std::string, SDL_Texture*> imageTable;
	static std::unordered_map<std::string, MIX_Audio*> musicTable;
	static std::unordered_map<std::string, MIX_Audio*> soundTable;
	static std::unordered_map<std::string, TTF_Font*> fontTable;

public:
	static void ClearImages();
	static void ClearMusic();
	static void ClearFonts();
	static void ClearSounds();

	static TTF_Font* GetFont(std::string file, int ptsize);
	static SDL_Texture* GetImage(std::string file);
	static MIX_Audio* GetMusic(std::string file);
	static MIX_Audio* GetSound(std::string file);
};

#endif /* RESOURCES_H_ */
