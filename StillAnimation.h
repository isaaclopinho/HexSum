/*
 * StillAnimation.h
 *
 * A sprite animation played at a fixed position, optionally removed after
 * timeLimit seconds.
 */

#ifndef STILLANIMATION_H_
#define STILLANIMATION_H_

#include <string>

#include "GameObject.h"
#include "Sprite.h"
#include "Timer.h"

class StillAnimation : public GameObject {
private:
	Timer endTimer;

	Sprite sp;
	float timeLimit;
	bool oneTimeOnly;

public:
	StillAnimation(float x, float y, float rotation, Sprite sprite, float timeLimit, bool ends);
	~StillAnimation() override;

	void Update(float dt) override;
	void Render() override;
	bool IsDead() override;
	void NotifyCollision(GameObject& other) override;
	bool Is(std::string type) override;
};

#endif /* STILLANIMATION_H_ */
