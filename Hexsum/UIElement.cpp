/*
 * UIElement.cpp
 *
 * Author: Isaac, 2015-06-12
 */

#include "UIElement.h"

UIElement::UIElement(float x, float y, const std::string& spriteFile) : sprite(spriteFile, 1, 0) {
	box = Rect(x - sprite.GetWidth() / 2, y - sprite.GetHeight() / 2, sprite.GetWidth(), sprite.GetHeight());
}

void UIElement::Update(float /*dt*/) {
}

void UIElement::Render() {
	sprite.Render(box.x, box.y);
}

void UIElement::SetScale(float scale) {
	sprite.SetScale(scale, scale);
}

float UIElement::GetX() const {
	return box.x;
}

float UIElement::GetY() const {
	return box.y;
}

float UIElement::GetWidth() const {
	return box.w;
}

float UIElement::GetHeight() const {
	return box.h;
}

void UIElement::SetPos(float x, float y) {
	box.x = x;
	box.y = y;
}
