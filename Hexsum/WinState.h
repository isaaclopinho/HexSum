/*
 * WinState.h
 *
 *  Created on: 13/07/2015
 *      Author: Isaac
 */

#ifndef HEXSUM_WINSTATE_H_
#define HEXSUM_WINSTATE_H_
#include "../State.h"
#include "SelectState.h"
#include "Image.h"
#include "Button.h"
#include "../Sprite.h"
#include "../Music.h"
#include "../InputManager.h"
#include "../Sound.h"
#include "../Text.h"

class WinState: public State {
private:
	Sprite bg;
	std::string text;
	Text* text2;
public:
	WinState(std::string texto);

	void Update(float dt);
	void Render();
	void Pause();
	void Resume();
};

#endif /* HEXSUM_WINSTATE_H_ */
