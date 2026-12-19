#include "Game.h"

#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>

#include <iostream>

using namespace std;

Game* Game::instance = NULL;


Game::Game(string title, int width, int height)
	: dt(0), frameStart(0), renderer(NULL), window(NULL), mixer(NULL), musicTrack(NULL),
	  storedState(NULL), replaceStack(false) {
	if(instance == NULL){
		this->instance = this;
	}else{
		cout << "deu ruim" << endl;
	}

	if(!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_EVENTS)){
		cout << "SDL_Init: " << SDL_GetError() << endl;
	}

	if(!TTF_Init()){
		cout << "TTF_Init: " << SDL_GetError() << endl;
	}

	if(!MIX_Init()){
		cout << "MIX_Init: " << SDL_GetError() << endl;
	}

	window = SDL_CreateWindow(title.c_str(), width, height, SDL_WINDOW_BORDERLESS);
	if(window == NULL){
		cout << "SDL_CreateWindow: " << SDL_GetError() << endl;
	}else{
		SDL_SetWindowPosition(window, 50, 0);
	}

	renderer = SDL_CreateRenderer(window, NULL);
	if(renderer == NULL){
		cout << "SDL_CreateRenderer: " << SDL_GetError() << endl;
	}

	mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, NULL);
	if(mixer == NULL){
		cout << "MIX_CreateMixerDevice: " << SDL_GetError() << endl;
	}else{
		musicTrack = MIX_CreateTrack(mixer);
	}

	frameStart = SDL_GetTicks();
}

Game::~Game(){
	if(storedState != NULL){
		delete storedState;
	}
	while(!stateStack.empty())
		stateStack.pop();

	Resources::ClearImages();
	Resources::ClearSounds();
	Resources::ClearMusic();
	Resources::ClearFonts();

	// Destroying the mixer also destroys all of its tracks.
	if(mixer != NULL)
		MIX_DestroyMixer(mixer);
	MIX_Quit();
	TTF_Quit();
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
}

SDL_Renderer* Game::GetRenderer(){
	return renderer;
}

MIX_Mixer* Game::GetMixer(){
	return mixer;
}

MIX_Track* Game::GetMusicTrack(){
	return musicTrack;
}

MIX_Track* Game::AcquireSoundTrack(){
	if(mixer == NULL)
		return NULL;
	for(MIX_Track* track : soundTracks){
		if(!MIX_TrackPlaying(track))
			return track;
	}
	MIX_Track* track = MIX_CreateTrack(mixer);
	if(track != NULL)
		soundTracks.push_back(track);
	return track;
}

Game* Game::GetInstance(){
	return instance;
}

State& Game::GetCurrentState(){
	return *stateStack.top();
}

void Game::Push(State* state){
	// Only one pending state per frame: drop one requested earlier.
	if(storedState != NULL && storedState != state)
		delete storedState;
	storedState = state;
	replaceStack = false;
}

void Game::ChangeState(State* state){
	Push(state);
	replaceStack = true;
}

void Game::Run(){
	if (storedState != NULL) {
		stateStack.emplace(storedState);
		storedState = NULL;
		replaceStack = false;
	}
	while(!stateStack.empty() && !GetCurrentState().QuitRequested()){
		// Stack changes happen here, between frames, never while a state
		// is in the middle of its own Update.
		if(GetCurrentState().PopRequested()){
			stateStack.pop();
			if(stateStack.empty())
				break;
			stateStack.top()->Resume();
		}
		if(storedState != NULL){
			if(replaceStack){
				while(!stateStack.empty())
					stateStack.pop();
			}else{
				stateStack.top()->Pause();
			}
			stateStack.emplace(storedState);
			storedState = NULL;
			replaceStack = false;
		}
		CalculateDeltaTime();
		InputManager::GetInstance().Update();
		GetCurrentState().Update(GetDeltaTime());
		GetCurrentState().Render();
		SDL_RenderPresent(renderer);
		SDL_Delay(33);
	}
}

void Game::CalculateDeltaTime(){
	Uint64 now = SDL_GetTicks();
	dt = (float)(now - frameStart)/1000;
	frameStart = now;
}

float Game::GetDeltaTime(){
	return dt;
}
