/*
 * Music.cpp
 *
 * Author: Isaac, 2015-05-23
 */

#include "Music.h"

#include "Game.h"
#include "Resources.h"

Music::Music(const std::string& file) {
	Open(file);
}

void Music::Open(const std::string& file) {
	music = Resources::GetMusic(file);
}

void Music::Play(int extraLoops) {
	MIX_Track* track = Game::GetInstance()->GetMusicTrack();
	if (track == nullptr || music == nullptr) {
		return;
	}
	MIX_SetTrackAudio(track, music);
	SDL_PropertiesID options = SDL_CreateProperties();
	SDL_SetNumberProperty(options, MIX_PROP_PLAY_LOOPS_NUMBER, extraLoops);
	MIX_PlayTrack(track, options);
	SDL_DestroyProperties(options);
}

void Music::Stop() {
	MIX_Track* track = Game::GetInstance()->GetMusicTrack();
	if (track != nullptr) {
		MIX_StopTrack(track, 0);
	}
}

bool Music::IsOpen() const {
	return music != nullptr;
}

void Music::SetVolume(int volume) {
	MIX_Track* track = Game::GetInstance()->GetMusicTrack();
	if (track != nullptr) {
		MIX_SetTrackGain(track, volume / 128.0f);
	}
}
