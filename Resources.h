
#ifndef RESOURCES_H_
#define RESOURCES_H_

#include "Game.h"
#include <SDL3_mixer/SDL_mixer.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <unordered_map>

using namespace std;

class Resources {
private:
	static unordered_map<string, SDL_Texture*> imageTable;
	static unordered_map<string, MIX_Audio*> musicTable;
	static unordered_map<string, MIX_Audio*> soundTable;
	static unordered_map<string, TTF_Font*> fontTable;
public:
	static void ClearImages();
	static void ClearMusic();
	static void ClearFonts();
	static void ClearSounds();

	static TTF_Font* GetFont(string file, int ptsize);
	static SDL_Texture* GetImage(string file);
	static MIX_Audio* GetMusic(string file);
	static MIX_Audio* GetSound(string file);
};

#endif /* RESOURCES_H_ */
