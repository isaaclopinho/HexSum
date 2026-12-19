/*
 * Button.h
 *
 * Clickable UI element with a hover sprite; calls onClick when clicked.
 *
 * Author: Isaac, 2015-06-12
 */

#ifndef HEXSUM_BUTTON_H_
#define HEXSUM_BUTTON_H_

#include <functional>
#include <string>

#include "../Sprite.h"
#include "UIElement.h"

class Button : public UIElement {
public:
	Button(int x, int y, const std::string& hoverFile, const std::string& normalFile,
	       std::function<void()> onClick);

	void Update(float dt) override;
	void Render() override;
	void SetScale(float scale) override;

	void SetSprites(const std::string& hoverFile, const std::string& normalFile);

private:
	bool IsMouseOver() const;

	Sprite hoverSprite;
	Sprite normalSprite;
	std::function<void()> onClick;
};

#endif /* HEXSUM_BUTTON_H_ */
