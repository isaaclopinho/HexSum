/*
 * Resources.cpp
 *
 *  Created on: 15/04/2015
 *      Author: Isaac
 */

#include "Resources.h"

#include <iostream>

#include <SDL3_image/SDL_image.h>

#include "Game.h"

using namespace std;

unordered_map<string, SDL_Texture*> Resources::imageTable;
unordered_map<string, MIX_Audio*> Resources::musicTable;
unordered_map<string, MIX_Audio*> Resources::soundTable;
unordered_map<string, TTF_Font*> Resources::fontTable;


TTF_Font* Resources::GetFont(string file, int ptsize){
	string key = file + ":" + to_string(ptsize);
	unordered_map<string, TTF_Font*>::iterator i = fontTable.find(key);

	if(i != fontTable.end()){
		return i->second;
	}else{
		TTF_Font* font = TTF_OpenFont (file.c_str(), (float)ptsize);
		if(font == NULL)
			cout << SDL_GetError() << endl;
		fontTable.emplace(key, font);
		return font;
	}
}

SDL_Texture* Resources::GetImage(string file){
	unordered_map<string, SDL_Texture*>::iterator i = imageTable.find(file);

	if(i != imageTable.end()){
		return i->second;
	}else{
		SDL_Texture* texture = IMG_LoadTexture (Game::GetInstance()->GetRenderer(), file.c_str());
		if(texture == NULL)
			cout << SDL_GetError() << endl;
		imageTable.emplace(file, texture);
		return texture;
	}

}

MIX_Audio* Resources::GetMusic(string file){
	unordered_map<string, MIX_Audio*>::iterator i = musicTable.find(file);

	if(i != musicTable.end()){
		return i->second;
	}else{
		// Music is streamed (decoded while playing).
		MIX_Audio* music = MIX_LoadAudio (Game::GetInstance()->GetMixer(), file.c_str(), false);
		if(music == NULL)
			cout << SDL_GetError() << endl;
		musicTable.emplace(file, music);
		return music;
	}
}

MIX_Audio* Resources::GetSound(string file){
	unordered_map<string, MIX_Audio*>::iterator i = soundTable.find(file);

	if(i != soundTable.end()){
		return i->second;
	}else{
		// Sound effects are decoded up front.
		MIX_Audio* sound = MIX_LoadAudio (Game::GetInstance()->GetMixer(), file.c_str(), true);
		if(sound == NULL)
			cout << SDL_GetError() << endl;
		soundTable.emplace(file, sound);
		return sound;
	}
}

void Resources::ClearSounds(){
	while(!soundTable.empty()){
		MIX_DestroyAudio(soundTable.begin()->second);
		soundTable.erase(soundTable.begin());
	}
}

void Resources::ClearMusic(){
	while(!musicTable.empty()){
		MIX_DestroyAudio(musicTable.begin()->second);
		musicTable.erase(musicTable.begin());
	}
}


void Resources::ClearImages(){
	while(!imageTable.empty()){
		SDL_DestroyTexture(imageTable.begin()->second);
		imageTable.erase(imageTable.begin());
	}
}

void Resources::ClearFonts(){
	while(!fontTable.empty()){
		TTF_CloseFont(fontTable.begin()->second);
		fontTable.erase(fontTable.begin());
	}
}
