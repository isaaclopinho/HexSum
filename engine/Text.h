/*
 * Text.h
 *
 * A line of text rendered with SDL_ttf into its own texture.
 *
 * Author: Isaac, 2015-05-24
 */

#ifndef TEXT_H_
#define TEXT_H_

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

#include <string>

#include "Camera.h"

enum class TextStyle { SOLID, SHADED, BLENDED };

class Text {
public:
	Text(const std::string& fontFile, int fontSize, TextStyle style, const std::string& text,
	     SDL_Color color, int x, int y);
	~Text();

	// Owns a texture: not copyable.
	Text(const Text&) = delete;
	Text& operator=(const Text&) = delete;

	// Text is usually HUD, so it defaults to screen space.
	void Render(Space space = Space::SCREEN);
	void SetPos(int x, int y, bool centerX, bool centerY);
	void SetText(const std::string& text);
	void SetColor(SDL_Color color);
	void SetStyle(TextStyle style);
	void SetFontSize(int fontSize);
	const std::string& GetText() const;

	SDL_Rect box = {};

private:
	void RemakeTexture();

	std::string fontFile;
	int fontSize;
	TTF_Font* font = nullptr;
	SDL_Texture* texture = nullptr;
	std::string text;
	TextStyle style;
	SDL_Color color;
};

#endif /* TEXT_H_ */
