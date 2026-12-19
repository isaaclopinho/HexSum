/*
 * King.cpp
 *
 * Author: Vitor, 2015-06-23
 */

#include "King.h"

#include "../InputManager.h"
#include "ArenaState.h"
#include "Constants.h"
#include "SummonManager.h"

King::King(Hex* hex, Player* player, int initialMana)
	: Unit(hex, player), mana(initialMana), summonSound("sounds/general/summon_unit_3.ogg") {
	owner->king = this;
	moveSound.Open("sounds/king/walk.ogg");
	LoadSprites("king", 0.03f, "cast.png");

	// Each king color has its own stats.
	switch (player->color) {
	case Player::BLUE:
		hp = 4;
		attackPower = 1;
		maxAP = 3;
		specialAbilityCost = 2;
		break;
	case Player::RED:
		hp = 6;
		attackPower = 2;
		maxAP = 2;
		specialAbilityCost = 2;
		break;
	case Player::GREEN:
		hp = 3;
		attackPower = 2;
		maxAP = 3;
		specialAbilityCost = 2;
		break;
	case Player::PURPLE:
		hp = 4;
		attackPower = 1;
		maxAP = 3;
		specialAbilityCost = 1;
		break;
	}
	ap = maxAP;
	attackType = MELEE;
}

void King::BeginTurnSetup() {
	Unit::BeginTurnSetup();
	for (const Tower* tower : ArenaState::towers) {
		if (tower->owner != nullptr && tower->owner->color == owner->color) {
			mana++;
		}
	}
}

void King::Update(float dt) {
	Unit::Update(dt);
	if (ArenaState::selectedUnit != this) {
		return;
	}
	if (InputManager::GetInstance().KeyPress(SDLK_V)) {
		ActionIntent(SPECIAL_ABILITY);
	}
	ForEachClickedHex([this](Hex& hex) {
		if (hex.color == Constants::SPECIAL_ABILITY_RANGE &&
		    mana >= SummonManager::GetManaCost(ArenaState::selectedSummon, owner)) {
			TakeAction(SPECIAL_ABILITY, &hex);
		}
	});
}

void King::PrepareSpecialAbility() {
	ShowSummonRange();
}

void King::PerformSpecialAbility(Hex* hex) {
	summonSound.Play();
	SetAnimation(CASTING);
	mana -= SummonManager::GetManaCost(ArenaState::selectedSummon, owner);
	SummonManager::SummonUnit(ArenaState::selectedSummon, hex, owner);
}

void King::ShowSummonRange() {
	for (int direction = 0; direction < HexGrid::DIRECTION_COUNT; direction++) {
		Hex& neighbor = ArenaState::grid->GetNeighbor(*location, direction);
		if (neighbor.isEmpty) {
			neighbor.Highlight(Constants::SPECIAL_ABILITY_RANGE);
			highlightedHexes.push_back(&neighbor);
		}
	}
}

bool King::Is(const std::string& type) const {
	return type == "King";
}
