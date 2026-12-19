/*
 * Game.h
 *
 * Owns the window, renderer and audio mixer, and runs the main loop over a
 * stack of States. Single instance, reachable through Game::GetInstance().
 *
 * Author: Isaac
 */

#ifndef GAME_H_
#define GAME_H_

#include <SDL3/SDL.h>
#include <SDL3_mixer/SDL_mixer.h>

#include <memory>
#include <stack>
#include <string>
#include <vector>

#include "State.h"

class Game {
public:
	Game(const std::string& title, int width, int height);
	~Game();

	Game(const Game&) = delete;
	Game& operator=(const Game&) = delete;

	static Game* GetInstance();

	void Run();

	SDL_Renderer* GetRenderer() const;
	MIX_Mixer* GetMixer() const;
	// Track reserved for background music.
	MIX_Track* GetMusicTrack() const;
	// A free track for a sound effect (works like an SDL_mixer 2 channel).
	MIX_Track* AcquireSoundTrack();

	float GetDeltaTime() const;

	// Pushes a state on top of the current one (takes ownership).
	void Push(State* state);
	// Destroys every state in the stack and starts over with this one
	// (takes ownership).
	// Both are applied at the start of the next frame, never while a state
	// is in the middle of its own Update.
	void ChangeState(State* state);
	State& GetCurrentState();

private:
	static constexpr Uint32 FRAME_DELAY_MS = 33;

	void CalculateDeltaTime();
	void ApplyPendingState();

	static Game* instance;

	SDL_Window* window = nullptr;
	SDL_Renderer* renderer = nullptr;
	MIX_Mixer* mixer = nullptr;
	MIX_Track* musicTrack = nullptr;
	std::vector<MIX_Track*> soundTracks;

	std::stack<std::unique_ptr<State>> stateStack;
	// State waiting to enter the stack at the start of the next frame.
	std::unique_ptr<State> pendingState;
	// When set, the whole stack is destroyed before pendingState enters it.
	bool replaceStack = false;

	float dt = 0;
	Uint64 frameStart = 0;
};

#endif /* GAME_H_ */
