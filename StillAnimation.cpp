/*
 * StillAnimation.cpp
 *
 * Author: Isaac
 */

#include "StillAnimation.h"

#include "Camera.h"

StillAnimation::StillAnimation(float x, float y, float rotation, const Sprite& sprite, float timeLimit,
                               bool oneTimeOnly)
	: sprite(sprite), timeLimit(timeLimit), oneTimeOnly(oneTimeOnly) {
	box = Rect(x - this->sprite.GetWidth() / 2, y - this->sprite.GetHeight() / 2,
	           this->sprite.GetWidth(), this->sprite.GetHeight());
	this->rotation = rotation;
}

void StillAnimation::Update(float dt) {
	endTimer.Update(dt);
	sprite.Update(dt);
}

void StillAnimation::Render() {
	sprite.Render(box.x + Camera::pos.x, box.y + Camera::pos.y, rotation);
}

bool StillAnimation::IsDead() {
	return oneTimeOnly && endTimer.Get() >= timeLimit;
}

void StillAnimation::NotifyCollision(GameObject& /*other*/) {
}

bool StillAnimation::Is(const std::string& type) const {
	return type == "StillAnimation";
}
