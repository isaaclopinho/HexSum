/*
 * Game.h
 *
 * Owns the window, renderer and audio mixer, and runs the main loop over a
 * stack of States. Single instance, reachable through Game::GetInstance().
 */

#ifndef GAME_H_
#define GAME_H_

#include <SDL3/SDL.h>
#include <SDL3_mixer/SDL_mixer.h>

#include <memory>
#include <stack>
#include <string>
#include <vector>

#include "Camera.h"
#include "InputManager.h"
#include "Resources.h"
#include "State.h"

class Game {
private:
	float dt;
	Uint64 frameStart;

	SDL_Renderer* renderer;
	SDL_Window* window;
	MIX_Mixer* mixer;
	MIX_Track* musicTrack;
	std::vector<MIX_Track*> soundTracks;

	static Game* instance;

	std::stack<std::unique_ptr<State>> stateStack;
	// State waiting to enter the stack at the start of the next frame.
	State* storedState;
	// When set, the whole stack is destroyed before storedState enters it.
	bool replaceStack;

	void CalculateDeltaTime();

public:
	Game(std::string title, int width, int height);
	~Game();

	void Run();

	SDL_Renderer* GetRenderer();
	MIX_Mixer* GetMixer();
	// Track reserved for background music.
	MIX_Track* GetMusicTrack();
	// A free track for a sound effect (plays like an SDL_mixer 2 channel).
	MIX_Track* AcquireSoundTrack();

	static Game* GetInstance();
	float GetDeltaTime();

	// Pushes a state on top of the current one (takes ownership).
	void Push(State* state);
	// Destroys every state in the stack and starts over with this one
	// (takes ownership). Applied at the start of the next frame.
	void ChangeState(State* state);
	State& GetCurrentState();
};

#endif /* GAME_H_ */
