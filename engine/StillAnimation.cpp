/*
 * StillAnimation.cpp
 *
 * Author: Isaac
 */

#include "StillAnimation.h"

StillAnimation::StillAnimation(float x, float y, float rotation, const Sprite& sprite, float timeLimit,
                               bool oneTimeOnly)
	: sprite(sprite), timeLimit(timeLimit), oneTimeOnly(oneTimeOnly) {
	box = Rect(x - this->sprite.GetWidth() / 2, y - this->sprite.GetHeight() / 2,
	           static_cast<float>(this->sprite.GetWidth()), static_cast<float>(this->sprite.GetHeight()));
	this->rotation = rotation;
}

void StillAnimation::Update(float dt) {
	endTimer.Update(dt);
	sprite.Update(dt);
}

void StillAnimation::Render() {
	sprite.Render(box.x, box.y, rotation);
}

bool StillAnimation::IsDead() const {
	return destroyed || (oneTimeOnly && endTimer.Get() >= timeLimit);
}
