/*
 * MenuState.h
 *
 * Title screen: any key goes to the king and arena selection.
 *
 * Author: Isaac, 2015-06-12
 */

#ifndef HEXSUM_MENUSTATE_H_
#define HEXSUM_MENUSTATE_H_

#include "../engine/Music.h"
#include "../engine/Sprite.h"
#include "../engine/State.h"

class MenuState : public State {
public:
	MenuState();

	void Update(float dt) override;
	void Render() override;

private:
	Sprite background;
	Music music;
};

#endif /* HEXSUM_MENUSTATE_H_ */
