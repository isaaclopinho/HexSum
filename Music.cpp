/*
 * Music.cpp
 *
 *  Created on: 23/05/2015
 *      Author: Isaac
 */

#include "Music.h"
#include "Resources.h"
#include "Game.h"

Music::Music():music(NULL) {
}

Music::Music(std::string file):music(NULL) {
	Open(file);
}

void Music::Open(std::string file){
	music = Resources::GetMusic(file);
}


void Music::Play(int times){
	MIX_Track* track = Game::GetInstance()->GetMusicTrack();
	if(track == NULL || music == NULL)
		return;
	MIX_SetTrackAudio(track, music);
	SDL_PropertiesID options = SDL_CreateProperties();
	SDL_SetNumberProperty(options, MIX_PROP_PLAY_LOOPS_NUMBER, times);
	MIX_PlayTrack(track, options);
	SDL_DestroyProperties(options);
}

void Music::Stop(){
	MIX_Track* track = Game::GetInstance()->GetMusicTrack();
	if(track != NULL)
		MIX_StopTrack(track, 0);
}

bool Music::IsOpen(){
	return music != NULL;
}

void Music::SetVolume(int volume){
	MIX_Track* track = Game::GetInstance()->GetMusicTrack();
	if(track != NULL)
		MIX_SetTrackGain(track, volume / 128.0f);
}
