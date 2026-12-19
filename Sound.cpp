/*
 * Sound.cpp
 *
 *  Created on: 23/05/2015
 *      Author: Isaac
 */

#include "Sound.h"
#include "Resources.h"
#include "Game.h"

Sound::Sound() : audio(NULL), track(NULL) {
}

Sound::Sound(std::string file) : audio(NULL), track(NULL) {
	Open(file);
}

void Sound::Open(std::string file){
	audio = Resources::GetSound(file);
}


void Sound::Play(int times){
	if(audio == NULL)
		return;
	track = Game::GetInstance()->AcquireSoundTrack();
	if(track == NULL)
		return;
	MIX_SetTrackAudio(track, audio);
	SDL_PropertiesID options = SDL_CreateProperties();
	SDL_SetNumberProperty(options, MIX_PROP_PLAY_LOOPS_NUMBER, times);
	MIX_PlayTrack(track, options);
	SDL_DestroyProperties(options);
}

void Sound::Stop(){
	// The track may have been reused by another sound since we played it.
	if(track != NULL && MIX_GetTrackAudio(track) == audio)
		MIX_StopTrack(track, 0);
}

bool Sound::IsOpen(){
	return audio != NULL;
}
