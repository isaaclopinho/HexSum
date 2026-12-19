/*
 * Camera.h
 *
 * Global camera offset, optionally following a GameObject.
 *
 * Author: Isaac, 2015-04-24
 */

#ifndef CAMERA_H_
#define CAMERA_H_

#include "GameObject.h"
#include "Geometry.h"

class Camera {
public:
	static Point pos;
	static Point speed;

	static void Follow(GameObject* newFocus);
	static void Unfollow();
	static void Update(float dt);

private:
	static GameObject* focus;
};

#endif /* CAMERA_H_ */
