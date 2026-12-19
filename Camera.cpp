/*
 * Camera.cpp
 *
 * Author: Isaac, 2015-04-24
 */

#include "Camera.h"

Point Camera::pos(0, 0);
Point Camera::speed(1000, 1000);
GameObject* Camera::focus = nullptr;

void Camera::Follow(GameObject* newFocus) {
	focus = newFocus;
}

void Camera::Unfollow() {
	focus = nullptr;
}

void Camera::Update(float /*dt*/) {
	if (focus != nullptr) {
		pos.x = 512 - focus->box.x - focus->box.w / 2;
		pos.y = 300 - focus->box.y - focus->box.h / 2;
	}
}
