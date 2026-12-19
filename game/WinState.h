/*
 * WinState.h
 *
 * End-of-match screen showing the winner; any key returns to the menu.
 *
 * Author: Isaac, 2015-07-13
 */

#ifndef HEXSUM_WINSTATE_H_
#define HEXSUM_WINSTATE_H_

#include <memory>
#include <string>

#include "../engine/Sprite.h"
#include "../engine/State.h"
#include "../engine/Text.h"

class WinState : public State {
public:
	explicit WinState(const std::string& winnerText);

	void Update(float dt) override;
	void Render() override;

private:
	Sprite background;
	std::unique_ptr<Text> winnerText;
};

#endif /* HEXSUM_WINSTATE_H_ */
