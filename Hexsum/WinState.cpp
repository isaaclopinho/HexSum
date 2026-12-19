/*
 * WinState.cpp
 *
 *  Created on: 13/07/2015
 *      Author: Isaac
 */

#include "WinState.h"

#include "../Color.h"
#include "../Game.h"
#include "../InputManager.h"
#include "MenuState.h"

using namespace std;


WinState::WinState(string texto): bg("img/fundo_preto.jpg",1,0)  {
	text = texto;
	text2 = std::make_unique<Text>("font/mask.ttf", 80, TextStyle::BLENDED, text, Color::GetColor(255,255,255,0), 450, 330);

}

void WinState::Render(){
	bg.Render(0, 0, 0);
	text2->Render(0,0);
	RenderArray();
	RenderUIArray();
}

void WinState::Resume(){

}

void WinState::Pause(){

}

void WinState::Update(float dt){
	if (InputManager::GetInstance().KeyPress(ESCAPE_KEY) || InputManager::GetInstance().QuitRequested()) {
		quitRequested = true;
	}

	for(int i=0; i<300; i++) {
		if (InputManager::GetInstance().KeyPress(i)) {
			Game::GetInstance()->ChangeState(new MenuState());
			break;
		}
	}

	UpdateArray(dt);
	UpdateUIArray(dt);
}
