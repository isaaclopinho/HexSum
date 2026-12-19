/*
 * UIElement.h
 *
 * Base class for HUD and menu elements: a sprite centered on a position.
 *
 * Author: Isaac, 2015-06-12
 */

#ifndef HEXSUM_UIELEMENT_H_
#define HEXSUM_UIELEMENT_H_

#include <string>

#include "../Geometry.h"
#include "../Sprite.h"

class UIElement {
public:
	// (x, y) is the center of the element.
	UIElement(float x, float y, const std::string& spriteFile);
	virtual ~UIElement() = default;

	virtual void Update(float dt);
	virtual void Render();
	virtual void SetScale(float scale);

	float GetX() const;
	float GetY() const;
	float GetWidth() const;
	float GetHeight() const;
	// Moves the top-left corner.
	void SetPos(float x, float y);

protected:
	Sprite sprite;
	Rect box;
};

#endif /* HEXSUM_UIELEMENT_H_ */
