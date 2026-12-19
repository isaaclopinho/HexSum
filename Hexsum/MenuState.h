/*
 * MenuState.h
 *
 *  Created on: 12/06/2015
 *      Author: Isaac
 *
 * Title screen: any key goes to the king/arena selection.
 */

#ifndef HEXSUM_MENUSTATE_H_
#define HEXSUM_MENUSTATE_H_

#include "../Music.h"
#include "../Sprite.h"
#include "../State.h"

class MenuState : public State {
private:
	Sprite bg;
	Music musicMenu;

public:
	MenuState();

	void Update(float dt) override;
	void Render() override;
	void Pause() override;
	void Resume() override;
};

#endif /* HEXSUM_MENUSTATE_H_ */
