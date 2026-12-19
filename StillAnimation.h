/*
 * StillAnimation.h
 *
 * A sprite animation played at a fixed position, optionally removed after
 * timeLimit seconds.
 *
 * Author: Isaac
 */

#ifndef STILLANIMATION_H_
#define STILLANIMATION_H_

#include <string>

#include "GameObject.h"
#include "Sprite.h"
#include "Timer.h"

class StillAnimation : public GameObject {
public:
	// (x, y) is the center of the animation.
	StillAnimation(float x, float y, float rotation, const Sprite& sprite, float timeLimit, bool oneTimeOnly);

	void Update(float dt) override;
	void Render() override;
	bool IsDead() override;
	void NotifyCollision(GameObject& other) override;
	bool Is(const std::string& type) const override;

private:
	Timer endTimer;
	Sprite sprite;
	float timeLimit;
	bool oneTimeOnly;
};

#endif /* STILLANIMATION_H_ */
