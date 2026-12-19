/*
 * Camera.h
 *
 *  Created on: 24/04/2015
 *      Author: Isaac
 *
 * Global camera offset, optionally following a GameObject.
 */

#ifndef CAMERA_H_
#define CAMERA_H_

#include "GameObject.h"
#include "Geometry.h"

class Camera {
private:
	static GameObject* focus;

public:
	static Point pos;
	static Point speed;

	static void Follow(GameObject* newFocus);
	static void Unfollow();
	static void Update(float dt);
};

#endif /* CAMERA_H_ */
