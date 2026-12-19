/*
 * Hex.cpp
 *
 * Author: Vitor, 2015-05-31
 */

#include "Hex.h"

#include <cmath>

#include "ArenaState.h"

Hex::Hex(int q, int r) : q(q), r(r) {
	sprite.SetScale(0.4f, 0.4f);
	if (q == 0 && r == 0) {
		Highlight(BEIGE);
		originalColor = BEIGE;
	} else {
		sprite.Open(SpriteFile(DEFAULT));
	}
	center.x = 640 + (q * 1.5f) * sprite.GetWidth() / 2;
	center.y = 384 + (r * 1.732f + q * 0.866f) * sprite.GetHeight() / 11.1f - sprite.GetHeight() / 5;
	box = Rect(center.x - sprite.GetWidth() / 4, center.y - 13, 50, 25);
}

std::string Hex::SpriteFile(Color color) {
	std::string folder = "img/arenas/" + ArenaState::ArenaFolder() + "/";
	switch (color) {
	case RED:
		return folder + "hex_red.png";
	case BLUE:
		return folder + "hex_blue.png";
	case GREEN:
		return folder + "hex_light_green.png";
	case PURPLE:
		return folder + "hex_purple.png";
	case BEIGE:
		return folder + "hex_beige.png";
	case YELLOW:
		return folder + "hex_yellow.png";
	case CYAN:
		return folder + "hex_cyan.png";
	case ORANGE:
		return folder + "hex_orange.png";
	case LIGHT_GREEN:
		return folder + "hex_green.png";
	case DEFAULT:
		break;
	}
	return folder + "hex.png";
}

int Hex::GetQ() const {
	return q;
}

int Hex::GetR() const {
	return r;
}

int Hex::GetS() const {
	return -q - r;
}

void Hex::Render() {
	float y = 384 + height + (r * std::sqrt(3.0f) + q * std::sqrt(3.0f) / 2.0f) * sprite.GetHeight() / 11.1f
	          - sprite.GetWidth() / 2;
	sprite.Render(center.x - sprite.GetWidth() / 2, y);
}

void Hex::Highlight(Color newColor) {
	if (color != newColor) {
		sprite.Open(SpriteFile(newColor));
		color = newColor;
	}
}

void Hex::Unhighlight() {
	sprite.Open(SpriteFile(originalColor));
	color = originalColor;
}

void Hex::SetOriginalHeight(float newHeight) {
	height = newHeight;
	originalHeight = newHeight;
}
