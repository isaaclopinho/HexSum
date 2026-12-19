/*
 * Text.h
 *
 *  Created on: 24/05/2015
 *      Author: Isaac
 *
 * A line of text rendered with SDL_ttf into its own texture.
 */

#ifndef TEXT_H_
#define TEXT_H_

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

#include <string>

enum TextStyle { SOLID, SHADED, BLENDED };

class Text {
private:
	TTF_Font* font;
	SDL_Texture* texture;
	std::string text;
	TextStyle style;
	int fontSize;
	SDL_Color color;

	void RemakeTexture();

public:
	SDL_Rect box;

	Text(std::string fontFile, int fontSize, TextStyle style, std::string text, SDL_Color color, int x, int y);
	~Text();

	// Owns a texture: not copyable.
	Text(const Text&) = delete;
	Text& operator=(const Text&) = delete;

	void Render(int cameraX, int cameraY);
	void SetPos(int x, int y, bool centerX, bool centerY);
	void SetText(std::string text);
	void SetColor(SDL_Color color);
	void SetStyle(TextStyle style);
	void SetFontSize(int fontSize);
	std::string GetText();
};

#endif /* TEXT_H_ */
