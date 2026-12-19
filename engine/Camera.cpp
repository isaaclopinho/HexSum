/*
 * Camera.cpp
 *
 * Author: Isaac, 2015-04-24
 */

#include "Camera.h"

#include "Game.h"
#include "GameObject.h"

Point Camera::position(0, 0);
const GameObject* Camera::focus = nullptr;

void Camera::Follow(const GameObject* target) {
	focus = target;
}

void Camera::Unfollow() {
	focus = nullptr;
}

bool Camera::IsFollowing(const GameObject* target) {
	return focus != nullptr && focus == target;
}

void Camera::Update() {
	if (focus == nullptr) {
		return;
	}
	const Game* game = Game::GetInstance();
	Point center = focus->box.Center();
	position = Point(center.x - game->GetWidth() / 2.0f, center.y - game->GetHeight() / 2.0f);
}

Point Camera::WorldToScreen(const Point& world) {
	return world - position;
}

Point Camera::ScreenToWorld(const Point& screen) {
	return screen + position;
}

Point Camera::ToScreen(float x, float y, Space space) {
	Point point(x, y);
	return (space == Space::WORLD) ? WorldToScreen(point) : point;
}
