/*
 * Text.cpp
 *
 * Author: Isaac, 2015-05-24
 */

#include "Text.h"

#include "Color.h"
#include "Game.h"
#include "Resources.h"

Text::Text(const std::string& fontFile, int fontSize, TextStyle style, const std::string& text,
           SDL_Color color, int x, int y)
	: fontFile(fontFile), fontSize(fontSize), text(text), style(style), color(color) {
	font = Resources::GetFont(fontFile, fontSize);
	box.x = x;
	box.y = y;
	RemakeTexture();
}

Text::~Text() {
	if (texture != nullptr) {
		SDL_DestroyTexture(texture);
	}
}

void Text::RemakeTexture() {
	if (texture != nullptr) {
		SDL_DestroyTexture(texture);
		texture = nullptr;
	}
	box.w = 0;
	box.h = 0;
	if (font == nullptr) {
		return;
	}

	SDL_Surface* surface = nullptr;
	switch (style) {
	case TextStyle::SOLID:
		surface = TTF_RenderText_Solid(font, text.c_str(), 0, color);
		break;
	case TextStyle::SHADED:
		surface = TTF_RenderText_Shaded(font, text.c_str(), 0, color, Color::Make(0, 0, 0, 0));
		break;
	case TextStyle::BLENDED:
		surface = TTF_RenderText_Blended(font, text.c_str(), 0, color);
		break;
	}
	if (surface == nullptr) {
		SDL_Log("Text: %s", SDL_GetError());
		return;
	}

	texture = SDL_CreateTextureFromSurface(Game::GetInstance()->GetRenderer(), surface);
	box.w = surface->w;
	box.h = surface->h;
	SDL_DestroySurface(surface);
}

void Text::Render(Space space) {
	if (texture == nullptr) {
		return;
	}
	Point position = Camera::ToScreen(static_cast<float>(box.x), static_cast<float>(box.y), space);
	SDL_FRect source = { 0, 0, static_cast<float>(box.w), static_cast<float>(box.h) };
	SDL_FRect destination = { position.x, position.y, static_cast<float>(box.w), static_cast<float>(box.h) };
	SDL_RenderTexture(Game::GetInstance()->GetRenderer(), texture, &source, &destination);
}

void Text::SetPos(int x, int y, bool centerX, bool centerY) {
	box.x = centerX ? x - box.w / 2 : x;
	box.y = centerY ? y - box.h / 2 : y;
}

void Text::SetText(const std::string& text) {
	this->text = text;
	RemakeTexture();
}

void Text::SetColor(SDL_Color color) {
	this->color = color;
	RemakeTexture();
}

void Text::SetStyle(TextStyle style) {
	this->style = style;
	RemakeTexture();
}

void Text::SetFontSize(int fontSize) {
	this->fontSize = fontSize;
	font = Resources::GetFont(fontFile, fontSize);
	RemakeTexture();
}

const std::string& Text::GetText() const {
	return text;
}
