#ifndef GAME_H_
#define GAME_H_

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3_mixer/SDL_mixer.h>

#include "State.h"
#include "Resources.h"
#include "InputManager.h"
#include "Camera.h"
#include <iostream>
#include <memory>
#include <stack>
#include <vector>

using namespace std;

class Game {
	private:

		float dt;
		Uint64 frameStart;


		SDL_Renderer* renderer;
		SDL_Window* window;
		MIX_Mixer* mixer;
		MIX_Track* musicTrack;
		vector<MIX_Track*> soundTracks;
		State* storedState;
		static Game* instance;
		stack<unique_ptr<State>> stateStack;

		void CalculateDeltaTime();

	public:
		
		Game(string, int, int);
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
		void Push(State*);
		State& GetCurrentState();
};

#endif /* GAME_H_ */
