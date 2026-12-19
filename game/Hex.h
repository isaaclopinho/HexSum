/*
 * Hex.h
 *
 * One cell of the hexagonal grid, in axial coordinates (q, r).
 *
 * Author: Vitor, 2015-05-31
 */

#ifndef HEXSUM_HEX_H_
#define HEXSUM_HEX_H_

#include <string>

#include "../engine/GameObject.h"
#include "../engine/Geometry.h"
#include "../engine/Sprite.h"

class Hex {
public:
	enum Color {
		RED,
		BLUE,
		GREEN,
		PURPLE,
		BEIGE,
		YELLOW,
		DEFAULT,
		CYAN,
		ORANGE,
		LIGHT_GREEN
	};

	Hex(int q, int r);

	int GetQ() const;
	int GetR() const;
	int GetS() const;

	void Render();
	void Highlight(Color newColor);
	// Back to originalColor.
	void Unhighlight();
	void SetOriginalHeight(float newHeight);

	bool isEmpty = true;
	bool isTower = false;
	// Not owned: the unit/tower standing on this hex, if any.
	GameObject* unit = nullptr;
	GameObject* tower = nullptr;

	Color color = DEFAULT;
	Color originalColor = DEFAULT;
	// Vertical offset when drawn (negative = raised).
	float height = 0;
	float originalHeight = 0;

	Point center;
	// Clickable area.
	Rect box;

private:
	static std::string SpriteFile(Color color);

	int q;
	int r;
	Sprite sprite;
};

#endif /* HEXSUM_HEX_H_ */
