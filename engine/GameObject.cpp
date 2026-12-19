/*
 * GameObject.cpp
 *
 * Author: Isaac
 */

#include "GameObject.h"

#include "Camera.h"

GameObject::~GameObject() {
	// Never leave the camera following a deleted object.
	if (Camera::IsFollowing(this)) {
		Camera::Unfollow();
	}
}
