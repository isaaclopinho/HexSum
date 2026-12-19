/*
 * GameObject.h
 *
 * Base class for every object updated and rendered by a State.
 *
 * Author: Isaac
 */

#ifndef GAMEOBJECT_H_
#define GAMEOBJECT_H_

#include <SDL3/SDL.h>

#include "Geometry.h"

class GameObject {
public:
	virtual ~GameObject();

	// Once per frame, with the frame time.
	virtual void Update(float /*dt*/) {}
	// At a fixed rate (Game::FIXED_DELTA_TIME): put movement and physics here.
	virtual void FixedUpdate(float /*dt*/) {}
	virtual void Render() = 0;
	// Called by State::DetectCollisions, once on each of the two objects.
	virtual void NotifyCollision(GameObject& /*other*/) {}
	// The state removes dead objects after updating them.
	virtual bool IsDead() const { return destroyed; }

	// Marks the object for removal at the end of the state's update.
	void Destroy() { destroyed = true; }

	// Type checks without strings: obj.Is<Brick>(), obj.As<Brick>().
	template <typename T>
	bool Is() const { return dynamic_cast<const T*>(this) != nullptr; }
	template <typename T>
	T* As() { return dynamic_cast<T*>(this); }

	Rect box;
	float rotation = 0;  // degrees, clockwise

	// Draw order inside a state: higher values are drawn on top.
	int zOrder = 0;

	// Collisions (State::DetectCollisions): two objects collide when each
	// one's layer is in the other's mask. Layer 0 = no collisions.
	Uint32 collisionLayer = 0;
	Uint32 collisionMask = 0xFFFFFFFF;

protected:
	bool destroyed = false;
};

#endif /* GAMEOBJECT_H_ */
