/*
 * Archer.cpp
 *
 * Author: Vitor, 2015-06-02
 */

#include "Archer.h"

#include "../Game.h"
#include "../InputManager.h"
#include "../StillAnimation.h"
#include "ArenaState.h"

Archer::Archer(Hex* hex, Player* player) : Unit(hex, player) {
	attackSound.Open("sounds/archer/attack.ogg");
	// No cast sheet: the attack animation is reused for Focus.
	LoadSprites("archer", 0.01f, "attack.png");
	hp = 2;
	attackPower = 1;
	maxAP = 3;
	ap = maxAP;
	attackType = RANGED;
	specialAbilityCost = 2;
}

void Archer::Update(float dt) {
	Unit::Update(dt);
	if (ArenaState::selectedUnit == this && InputManager::GetInstance().KeyPress(SDLK_V)) {
		ActionIntent(SPECIAL_ABILITY);
	}
}

void Archer::BeginTurnSetup() {
	Unit::BeginTurnSetup();
	if (usedFocus) {
		ap++;
		usedFocus = false;
	}
}

void Archer::PrepareSpecialAbility() {
	TakeAction(SPECIAL_ABILITY, nullptr);
}

void Archer::PerformSpecialAbility(Hex* /*hex*/) {
	SetAnimation(CASTING);
	usedFocus = true;
	Game::GetInstance()->GetCurrentState().AddObject(new StillAnimation(
		location->center.x, location->center.y - 85, 0, Sprite("img/effects/focus.png", 37, 0.03f), 1, true));
}

bool Archer::Is(const std::string& type) const {
	return type == "Archer";
}
