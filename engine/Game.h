/*
 * Game.h
 *
 * Owns the window, renderer and audio mixer, and runs the main loop over a
 * stack of States. Single instance, reachable through Game::GetInstance().
 *
 * Each frame: read input, run State::FixedUpdate at a fixed rate (as many
 * steps as the elapsed time needs), run State::Update once with the frame
 * time, render, then apply pending state changes.
 *
 * The game is written for a fixed logical resolution (width x height) and
 * scaled to the window, with black bars if the aspect ratio differs.
 * Built-in keys: F11 toggles fullscreen, F3 toggles the debug overlay.
 *
 * Author: Isaac
 */

#ifndef GAME_H_
#define GAME_H_

#include <SDL3/SDL.h>
#include <SDL3_mixer/SDL_mixer.h>

#include <memory>
#include <string>
#include <vector>

#include "DebugOverlay.h"
#include "State.h"

class Game {
public:
	// width x height: the logical resolution the game is drawn at.
	Game(const std::string& title, int width, int height);
	~Game();

	Game(const Game&) = delete;
	Game& operator=(const Game&) = delete;

	static Game* GetInstance();

	void Run();

	SDL_Renderer* GetRenderer() const;
	// Logical resolution.
	int GetWidth() const;
	int GetHeight() const;
	void SetFullscreen(bool fullscreen);
	bool IsFullscreen() const;
	void SetDebugOverlayVisible(bool visible);
	MIX_Mixer* GetMixer() const;
	// Track reserved for background music.
	MIX_Track* GetMusicTrack() const;
	// A free track for a sound effect (works like an SDL_mixer 2 channel).
	MIX_Track* AcquireSoundTrack();

	// Time of the current frame, in seconds (what Update receives).
	float GetDeltaTime() const;
	// Time step of FixedUpdate, in seconds.
	static constexpr float FIXED_DELTA_TIME = 1.0f / 120;

	// Pushes a state on top of the current one.
	void Push(std::unique_ptr<State> state);
	// Destroys every state in the stack and starts over with this one.
	// Both are applied at the end of the frame, never while a state is in
	// the middle of its own update.
	void ChangeState(std::unique_ptr<State> state);
	State& GetCurrentState();

private:
	// Longest frame time simulated, so a stall (e.g. dragging the window)
	// does not run a burst of fixed steps. 0.1 s = at most 12 steps.
	static constexpr float MAX_DELTA_TIME = 0.1f;
	// Frame cap used only when vsync is unavailable.
	static constexpr Uint64 MIN_FRAME_TIME_NS = SDL_NS_PER_SECOND / 120;
	// Sleep while the window is minimized, hidden or covered.
	static constexpr Uint32 INACTIVE_DELAY_MS = 50;

	void CalculateDeltaTime();
	void HandleBuiltInKeys();
	bool IsWindowInactive() const;
	void Render();
	void LimitFrameRate();
	void ApplyStackChanges();
	void ApplyPendingState();

	static Game* instance;

	SDL_Window* window = nullptr;
	SDL_Renderer* renderer = nullptr;
	MIX_Mixer* mixer = nullptr;
	MIX_Track* musicTrack = nullptr;
	std::vector<MIX_Track*> soundTracks;
	DebugOverlay debugOverlay;

	// Bottom to top; the last one is the current state.
	std::vector<std::unique_ptr<State>> states;
	// State waiting to enter the stack at the start of the next frame.
	std::unique_ptr<State> pendingState;
	// When set, the whole stack is destroyed before pendingState enters it.
	bool replaceStack = false;

	int width;
	int height;
	bool vsyncEnabled = false;
	float dt = 0;
	// Time not yet simulated by FixedUpdate.
	float accumulator = 0;
	Uint64 frameStart = 0;  // nanoseconds
};

#endif /* GAME_H_ */
