/*
 * Sound.cpp
 *
 * Author: Isaac, 2015-05-23
 */

#include "Sound.h"

#include "Game.h"
#include "Resources.h"

Sound::Sound(const std::string& file) {
	Open(file);
}

void Sound::Open(const std::string& file) {
	audio = Resources::GetSound(file);
}

void Sound::Play(int extraLoops) {
	if (audio == nullptr) {
		return;
	}
	track = Game::GetInstance()->AcquireSoundTrack();
	if (track == nullptr) {
		return;
	}
	MIX_SetTrackAudio(track, audio);
	SDL_PropertiesID options = SDL_CreateProperties();
	SDL_SetNumberProperty(options, MIX_PROP_PLAY_LOOPS_NUMBER, extraLoops);
	MIX_PlayTrack(track, options);
	SDL_DestroyProperties(options);
}

void Sound::Stop() {
	// The track may have been reused by another sound since we played it.
	if (track != nullptr && MIX_GetTrackAudio(track) == audio) {
		MIX_StopTrack(track, 0);
	}
}

bool Sound::IsOpen() const {
	return audio != nullptr;
}
