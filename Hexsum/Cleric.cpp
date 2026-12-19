/*
 * Cleric.cpp
 *
 * Author: Vitor, 2015-07-06
 */

#include "Cleric.h"

#include "../Game.h"
#include "../InputManager.h"
#include "../StillAnimation.h"
#include "ArenaState.h"
#include "Constants.h"

Cleric::Cleric(Hex* hex, Player* player) : Unit(hex, player) {
	LoadSprites("cleric", 0.01f, "cast.png");
	walkStartFrame = 20;
	hp = 3;
	attackPower = 1;
	maxAP = 3;
	ap = maxAP;
	attackType = MELEE;
	specialAbilityCost = 3;
}

void Cleric::Update(float dt) {
	Unit::Update(dt);
	if (ArenaState::selectedUnit != this) {
		return;
	}
	if (InputManager::GetInstance().KeyPress(SDLK_V)) {
		ActionIntent(SPECIAL_ABILITY);
	}
	ForEachClickedHex([this](Hex& hex) {
		if (hex.color == Constants::SPECIAL_ABILITY_RANGE) {
			TakeAction(SPECIAL_ABILITY, &hex);
		}
	});
}

void Cleric::PrepareSpecialAbility() {
	ShowShieldRange();
}

void Cleric::PerformSpecialAbility(Hex* hex) {
	if (hex == nullptr || hex->unit == nullptr) {
		return;
	}
	SetAnimation(CASTING);
	Sound("sounds/cleric/shield.ogg").Play();
	Game::GetInstance()->GetCurrentState().AddObject(new StillAnimation(
		hex->center.x, hex->center.y - 85, 0, Sprite("img/effects/shield.png", 37, 0.03f), 1, true));
	static_cast<Unit*>(hex->unit)->hasDivineShield = true;
}

void Cleric::ShowShieldRange() {
	for (int direction = 0; direction < HexGrid::DIRECTION_COUNT; direction++) {
		Hex& neighbor = ArenaState::grid->GetNeighbor(*location, direction);
		if (neighbor.unit != nullptr && static_cast<Unit*>(neighbor.unit)->owner->color == owner->color) {
			neighbor.Highlight(Constants::SPECIAL_ABILITY_RANGE);
			highlightedHexes.push_back(&neighbor);
		}
	}
}

bool Cleric::Is(const std::string& type) const {
	return type == "Cleric";
}
