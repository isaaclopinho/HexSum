/*
 * UIElement.h
 *
 *  Created on: 12/06/2015
 *      Author: Isaac
 *
 * Base class for HUD/menu elements: a sprite centered on a position.
 */

#ifndef HEXSUM_UIELEMENT_H_
#define HEXSUM_UIELEMENT_H_

#include <string>

#include "../GameObject.h"
#include "../Sprite.h"

class UIElement {
protected:
	Sprite sp;
	Rect box;

public:
	UIElement(float x, float y, std::string str);
	// Deleted through UIElement pointers (State::UIArray): must be virtual.
	virtual ~UIElement() = default;

	void SetSprite(std::string sp);
	Sprite GetSprite();

	float GetX();
	float GetY();
	float GetHeight();
	float GetWidth();

	void SetPos(float x, float y);
	virtual void SetScale(float scale);
	virtual void Update(float dt);
	virtual void Render();
	bool IsDead();
	void NotifyCollision(GameObject& other);
	bool Is(std::string type);
};

#endif /* HEXSUM_UIELEMENT_H_ */
