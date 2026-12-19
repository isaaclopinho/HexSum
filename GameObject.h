/*
 * GameObject.h
 *
 * Base class for every object updated and rendered by a State.
 *
 * Author: Isaac
 */

#ifndef GAMEOBJECT_H_
#define GAMEOBJECT_H_

#include <string>

#include "Geometry.h"

class GameObject {
public:
	virtual ~GameObject() = default;

	virtual void Update(float dt) = 0;
	virtual void Render() = 0;
	virtual bool IsDead() = 0;
	virtual void NotifyCollision(GameObject& other) = 0;
	virtual bool Is(const std::string& type) const = 0;

	Rect box;
	float rotation = 0;
};

#endif /* GAMEOBJECT_H_ */
