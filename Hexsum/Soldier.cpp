/*
 * Soldier.cpp
 *
 * Author: Vitor, 2015-06-08
 */

#include "Soldier.h"

#include "../Game.h"
#include "../StillAnimation.h"
#include "ArenaState.h"

Soldier::Soldier(Hex* hex, Player* player) : Unit(hex, player) {
	// No cast sheet: the attack animation is reused for the spin.
	LoadSprites("soldier", 0.01f, "attack.png");
	walkStartFrame = 25;
	hp = 3;
	attackPower = 1;
	maxAP = 4;
	ap = maxAP;
	attackType = MELEE;
	specialAbilityCost = 3;
}

void Soldier::PrepareSpecialAbility() {
	TakeAction(SPECIAL_ABILITY, nullptr);
}

void Soldier::PerformSpecialAbility(Hex* /*hex*/) {
	Sound("sounds/soldier/deadly_spin.ogg").Play();
	Game::GetInstance()->GetCurrentState().AddObject(new StillAnimation(
		location->box.x + 23, location->box.y - 25, 0, Sprite("img/effects/spin.png", 37, 0.03f), 1, true));
	SetAnimation(ATTACKING);
	// Hits every adjacent unit, allies included.
	for (int direction = 0; direction < HexGrid::DIRECTION_COUNT; direction++) {
		Hex& neighbor = ArenaState::grid->GetNeighbor(*location, direction);
		if (neighbor.unit != nullptr) {
			static_cast<Unit*>(neighbor.unit)->ReceiveDamage(1);
		}
	}
}

bool Soldier::Is(const std::string& type) const {
	return type == "Soldier";
}
