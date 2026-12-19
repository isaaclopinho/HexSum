/*
 * WinState.h
 *
 *  Created on: 13/07/2015
 *      Author: Isaac
 *
 * End-of-match screen showing the winner; any key returns to the menu.
 */

#ifndef HEXSUM_WINSTATE_H_
#define HEXSUM_WINSTATE_H_

#include <memory>
#include <string>

#include "../Sprite.h"
#include "../State.h"
#include "../Text.h"

class WinState : public State {
private:
	Sprite bg;
	std::string text;
	std::unique_ptr<Text> text2;

public:
	WinState(std::string texto);

	void Update(float dt) override;
	void Render() override;
	void Pause() override;
	void Resume() override;
};

#endif /* HEXSUM_WINSTATE_H_ */
