/*
 * Game.cpp
 *
 * Author: Isaac
 */

#include "Game.h"

#include <SDL3_ttf/SDL_ttf.h>

#include "InputManager.h"
#include "Resources.h"

Game* Game::instance = nullptr;

Game::Game(const std::string& title, int width, int height) {
	if (instance != nullptr) {
		SDL_Log("Game: an instance already exists");
	}
	instance = this;

	if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_EVENTS)) {
		SDL_Log("SDL_Init: %s", SDL_GetError());
	}
	if (!TTF_Init()) {
		SDL_Log("TTF_Init: %s", SDL_GetError());
	}
	if (!MIX_Init()) {
		SDL_Log("MIX_Init: %s", SDL_GetError());
	}

	window = SDL_CreateWindow(title.c_str(), width, height, SDL_WINDOW_BORDERLESS);
	if (window == nullptr) {
		SDL_Log("SDL_CreateWindow: %s", SDL_GetError());
	} else {
		SDL_SetWindowPosition(window, 50, 0);
	}

	renderer = SDL_CreateRenderer(window, nullptr);
	if (renderer == nullptr) {
		SDL_Log("SDL_CreateRenderer: %s", SDL_GetError());
	}

	mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
	if (mixer == nullptr) {
		SDL_Log("MIX_CreateMixerDevice: %s", SDL_GetError());
	} else {
		musicTrack = MIX_CreateTrack(mixer);
	}

	frameStart = SDL_GetTicks();
}

Game::~Game() {
	// States first: they may still hold textures, sounds and fonts.
	pendingState.reset();
	while (!stateStack.empty()) {
		stateStack.pop();
	}

	Resources::ClearImages();
	Resources::ClearSounds();
	Resources::ClearMusic();
	Resources::ClearFonts();

	// Destroying the mixer also destroys all of its tracks.
	if (mixer != nullptr) {
		MIX_DestroyMixer(mixer);
	}
	MIX_Quit();
	TTF_Quit();
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();

	instance = nullptr;
}

Game* Game::GetInstance() {
	return instance;
}

SDL_Renderer* Game::GetRenderer() const {
	return renderer;
}

MIX_Mixer* Game::GetMixer() const {
	return mixer;
}

MIX_Track* Game::GetMusicTrack() const {
	return musicTrack;
}

MIX_Track* Game::AcquireSoundTrack() {
	if (mixer == nullptr) {
		return nullptr;
	}
	for (MIX_Track* track : soundTracks) {
		if (!MIX_TrackPlaying(track)) {
			return track;
		}
	}
	MIX_Track* track = MIX_CreateTrack(mixer);
	if (track != nullptr) {
		soundTracks.push_back(track);
	}
	return track;
}

float Game::GetDeltaTime() const {
	return dt;
}

void Game::Push(State* state) {
	// Only one pending state per frame: a newer request replaces an older one.
	pendingState.reset(state);
	replaceStack = false;
}

void Game::ChangeState(State* state) {
	Push(state);
	replaceStack = true;
}

State& Game::GetCurrentState() {
	return *stateStack.top();
}

void Game::ApplyPendingState() {
	if (pendingState == nullptr) {
		return;
	}
	if (replaceStack) {
		while (!stateStack.empty()) {
			stateStack.pop();
		}
	} else if (!stateStack.empty()) {
		stateStack.top()->Pause();
	}
	stateStack.push(std::move(pendingState));
	replaceStack = false;
}

void Game::Run() {
	ApplyPendingState();
	while (!stateStack.empty() && !GetCurrentState().QuitRequested()) {
		if (GetCurrentState().PopRequested()) {
			stateStack.pop();
			if (stateStack.empty()) {
				break;
			}
			stateStack.top()->Resume();
		}
		ApplyPendingState();

		CalculateDeltaTime();
		InputManager::GetInstance().Update();
		GetCurrentState().Update(dt);
		GetCurrentState().Render();
		SDL_RenderPresent(renderer);
		SDL_Delay(FRAME_DELAY_MS);
	}
}

void Game::CalculateDeltaTime() {
	Uint64 now = SDL_GetTicks();
	dt = static_cast<float>(now - frameStart) / 1000;
	frameStart = now;
}
