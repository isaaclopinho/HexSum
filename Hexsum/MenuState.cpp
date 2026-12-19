/*
 * MenuState.cpp
 *
 *  Created on: 12/06/2015
 *      Author: Isaac
 */

#include "MenuState.h"

#include "../Game.h"
#include "../InputManager.h"
#include "SelectState.h"

using namespace std;

MenuState::MenuState() : bg("img/fundo.png",1,0){
	if (!musicMenu.IsOpen()) {
		musicMenu.Open("music/Menu_musica.mp3");
		musicMenu.Play(-1);
		musicMenu.SetVolume(80);
	}

}

void MenuState::Render(){
	bg.Render(0, 0, 0);
	RenderArray();
	RenderUIArray();
}

void MenuState::Resume(){

}

void MenuState::Pause(){

}

void MenuState::Update(float dt){
	if (InputManager::GetInstance().KeyPress(ESCAPE_KEY) || InputManager::GetInstance().QuitRequested()) {
		quitRequested = true;
	}

	for(int i=0; i<300; i++) {
		if (InputManager::GetInstance().KeyPress(i)) {
			Game::GetInstance()->Push(new SelectState());
			break;
		}
	}

	UpdateArray(dt);
	UpdateUIArray(dt);
}
