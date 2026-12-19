/*
 * Button.cpp
 *
 * Author: Isaac, 2015-06-12
 */

#include "Button.h"

#include "InputManager.h"

Button::Button(int x, int y, const std::string& hoverFile, const std::string& normalFile,
               std::function<void()> onClick)
	: UIElement(static_cast<float>(x), static_cast<float>(y), normalFile), hoverSprite(hoverFile, 1, 0), normalSprite(normalFile, 1, 0),
	  onClick(std::move(onClick)) {
}

bool Button::IsMouseOver() const {
	const InputManager& input = InputManager::GetInstance();
	return box.Contains(static_cast<float>(input.GetMouseX()), static_cast<float>(input.GetMouseY()));
}

void Button::Update(float /*dt*/) {
	bool mouseOver = IsMouseOver();
	sprite = mouseOver ? hoverSprite : normalSprite;

	if (mouseOver && InputManager::GetInstance().MousePress(LEFT_MOUSE_BUTTON) && onClick) {
		onClick();
	}
}

void Button::Render() {
	sprite.Render(box.x, box.y, 0, Space::SCREEN);
}

void Button::SetScale(float scale) {
	normalSprite.SetScale(scale, scale);
	hoverSprite.SetScale(scale, scale);
	box.w *= scale;
	box.h *= scale;
}

void Button::SetSprites(const std::string& hoverFile, const std::string& normalFile) {
	hoverSprite.Open(hoverFile);
	normalSprite.Open(normalFile);
}
