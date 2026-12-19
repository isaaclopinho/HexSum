/*
 * Tower.cpp
 *
 * Author: Vitor, 2015-07-12
 */

#include "Tower.h"

#include "Constants.h"

Tower::Tower(Hex* hex) : location(hex), sprite("img/tower/tower.png", 1, 0) {
	location->isEmpty = false;
	location->isTower = true;
	location->tower = this;
	box = Rect(location->center.x - sprite.GetWidth() / 2, location->center.y - sprite.GetHeight(),
	           sprite.GetWidth(), sprite.GetHeight());
}

void Tower::Update(float dt) {
	// Play the flag animation once, then hold its last frame.
	if (animatingFlag && flag.IsOnLastFrame()) {
		flag.SetFrame(flag.GetFrameCount() - 1);
		flag.SetFrameTime(10000);
		animatingFlag = false;
	}
	flag.Update(dt);
}

void Tower::BeCaptured(Player* player) {
	owner = player;
	animatingFlag = true;

	Hex::Color teamColor = Constants::TeamHexColor(owner->color);
	location->Highlight(teamColor);
	location->originalColor = teamColor;

	flag.Open("img/tower/flag_" + Player::ColorName(owner->color) + ".png");
	flag.SetFrameCount(37);
	flag.SetFrameTime(0.03f);
}

void Tower::Render() {
	sprite.Render(box.x + 1.5f, box.y + 10);
	if (owner != nullptr) {
		flag.Render(box.x + 27, box.y - 35);
	}
}

bool Tower::IsDead() {
	return false;
}

void Tower::NotifyCollision(GameObject& /*other*/) {
}

bool Tower::Is(const std::string& type) const {
	return type == "Tower";
}
