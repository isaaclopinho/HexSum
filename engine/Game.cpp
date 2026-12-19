/*
 * Game.cpp
 *
 * Author: Isaac
 */

#include "Game.h"

#include <SDL3_ttf/SDL_ttf.h>

#include "Camera.h"
#include "InputManager.h"
#include "Resources.h"

Game* Game::instance = nullptr;

Game::Game(const std::string& title, int width, int height) : width(width), height(height) {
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

	window = SDL_CreateWindow(title.c_str(), width, height, SDL_WINDOW_RESIZABLE);
	if (window == nullptr) {
		SDL_Log("SDL_CreateWindow: %s", SDL_GetError());
	}

	renderer = SDL_CreateRenderer(window, nullptr);
	if (renderer == nullptr) {
		SDL_Log("SDL_CreateRenderer: %s", SDL_GetError());
	} else {
		// Present in step with the display refresh rate.
		vsyncEnabled = SDL_SetRenderVSync(renderer, 1);
		// Draw at the logical resolution and scale to the window.
		SDL_SetRenderLogicalPresentation(renderer, width, height, SDL_LOGICAL_PRESENTATION_LETTERBOX);
	}

	mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
	if (mixer == nullptr) {
		SDL_Log("MIX_CreateMixerDevice: %s", SDL_GetError());
	} else {
		musicTrack = MIX_CreateTrack(mixer);
	}

}

Game::~Game() {
	// States first: they may still hold textures, sounds and fonts.
	pendingState.reset();
	while (!states.empty()) {
		states.pop_back();  // top first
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

int Game::GetWidth() const {
	return width;
}

int Game::GetHeight() const {
	return height;
}

void Game::SetFullscreen(bool fullscreen) {
	SDL_SetWindowFullscreen(window, fullscreen);
}

void Game::SetDebugOverlayVisible(bool visible) {
	debugOverlay.SetVisible(visible);
}

bool Game::IsFullscreen() const {
	return (SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN) != 0;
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

void Game::Push(std::unique_ptr<State> state) {
	// Only one pending state per frame: a newer request replaces an older one.
	pendingState = std::move(state);
	replaceStack = false;
}

void Game::ChangeState(std::unique_ptr<State> state) {
	Push(std::move(state));
	replaceStack = true;
}

State& Game::GetCurrentState() {
	return *states.back();
}

void Game::ApplyPendingState() {
	if (pendingState == nullptr) {
		return;
	}
	if (replaceStack) {
		while (!states.empty()) {
			states.pop_back();
		}
	} else if (!states.empty()) {
		states.back()->Pause();
	}
	states.push_back(std::move(pendingState));
	replaceStack = false;
}

void Game::ApplyStackChanges() {
	if (!states.empty() && GetCurrentState().PopRequested()) {
		states.pop_back();
		if (!states.empty()) {
			GetCurrentState().Resume();
		}
	}
	ApplyPendingState();
}

void Game::Run() {
	ApplyPendingState();
	// Start the clock here, so loading done before Run is not counted as
	// the first frame.
	frameStart = SDL_GetTicksNS();
	accumulator = 0;

	while (!states.empty()) {
		InputManager::GetInstance().Update();
		if (GetCurrentState().QuitRequested()) {
			break;
		}
		if (IsWindowInactive()) {
			SDL_Delay(INACTIVE_DELAY_MS);
			frameStart = SDL_GetTicksNS();
			continue;
		}

		HandleBuiltInKeys();
		CalculateDeltaTime();
		debugOverlay.Update(dt);
		accumulator += dt;
		while (accumulator >= FIXED_DELTA_TIME) {
			GetCurrentState().FixedUpdate(FIXED_DELTA_TIME);
			accumulator -= FIXED_DELTA_TIME;
		}
		GetCurrentState().Update(dt);
		Camera::Update();

		Render();
		LimitFrameRate();
		ApplyStackChanges();
	}
}

void Game::HandleBuiltInKeys() {
	const InputManager& input = InputManager::GetInstance();
	if (input.KeyPress(SDLK_F11)) {
		SetFullscreen(!IsFullscreen());
	}
	if (input.KeyPress(SDLK_F3)) {
		debugOverlay.Toggle();
	}
}

void Game::CalculateDeltaTime() {
	Uint64 now = SDL_GetTicksNS();
	dt = SDL_min(static_cast<float>(now - frameStart) / SDL_NS_PER_SECOND, MAX_DELTA_TIME);
	frameStart = now;
}

bool Game::IsWindowInactive() const {
	// Rendering is skipped and vsync stops pacing the loop in these cases.
	SDL_WindowFlags flags = SDL_GetWindowFlags(window);
	return (flags & (SDL_WINDOW_MINIMIZED | SDL_WINDOW_HIDDEN | SDL_WINDOW_OCCLUDED)) != 0;
}

void Game::Render() {
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
	SDL_RenderClear(renderer);

	// Draw from the topmost opaque state up, so overlays show what is below.
	size_t first = states.size() - 1;
	while (first > 0 && states[first]->IsOverlay()) {
		first--;
	}
	for (size_t i = first; i < states.size(); i++) {
		states[i]->Render();
	}
	debugOverlay.Render(GetCurrentState());

	SDL_RenderPresent(renderer);
}

void Game::LimitFrameRate() {
	if (vsyncEnabled) {
		return;  // RenderPresent already waits for the display
	}
	Uint64 elapsed = SDL_GetTicksNS() - frameStart;
	if (elapsed < MIN_FRAME_TIME_NS) {
		SDL_DelayNS(MIN_FRAME_TIME_NS - elapsed);
	}
}
