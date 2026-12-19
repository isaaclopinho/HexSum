/*
 * Button.h
 *
 *  Created on: 12/06/2015
 *      Author: Isaac
 *
 * Clickable UI element with hover sprite; calls a function on click.
 */

#ifndef HEXSUM_BUTTON_H_
#define HEXSUM_BUTTON_H_

#include <string>

#include "../Sprite.h"
#include "UIElement.h"

class Button : public UIElement {
private:
	Sprite spMouseOver;
	Sprite spMouseOut;
	void (*function)();

public:
	Button(int x, int y, std::string mouseOver, std::string mouseOut, void (*function)());

	void Update(float dt) override;
	void Render() override;
	void SetScale(float scale) override;

	void OnClick();
	void SetSP(std::string over, std::string out);
};

#endif /* HEXSUM_BUTTON_H_ */
