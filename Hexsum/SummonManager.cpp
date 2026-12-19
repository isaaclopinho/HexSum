/*
 * SummonManager.cpp
 *
 * Author: Vitor, 2015-07-03
 */

#include "SummonManager.h"

#include "../Game.h"
#include "Archer.h"
#include "ArenaState.h"
#include "Cleric.h"
#include "Constants.h"
#include "Soldier.h"

namespace {

const char* TypeName(SummonManager::UnitType type) {
	switch (type) {
	case SummonManager::SOLDIER:
		return "Soldier";
	case SummonManager::CLERIC:
		return "Cleric";
	case SummonManager::ARCHER:
		return "Archer";
	}
	return "";
}

} // namespace

int SummonManager::GetBaseManaCost(UnitType type) {
	switch (type) {
	case SOLDIER:
		return Constants::SOLDIER_MANA_COST;
	case CLERIC:
		return Constants::CLERIC_MANA_COST;
	case ARCHER:
		return Constants::ARCHER_MANA_COST;
	}
	return 0;
}

int SummonManager::GetExtraManaCost(UnitType type, const Player* player) {
	int extraCost = 0;
	for (const Unit* unit : ArenaState::turnLogic.units) {
		if (unit->Is(TypeName(type)) && unit->owner->color == player->color) {
			extraCost++;
		}
	}
	return extraCost;
}

int SummonManager::GetManaCost(UnitType type, const Player* player) {
	return GetBaseManaCost(type) + GetExtraManaCost(type, player);
}

void SummonManager::SummonUnit(UnitType type, Hex* hex, Player* player) {
	Unit* unit = nullptr;
	switch (type) {
	case ARCHER:
		unit = new Archer(hex, player);
		break;
	case SOLDIER:
		unit = new Soldier(hex, player);
		break;
	case CLERIC:
		unit = new Cleric(hex, player);
		break;
	}
	if (unit == nullptr) {
		return;
	}
	Game::GetInstance()->GetCurrentState().AddObject(unit);
	ArenaState::turnLogic.AddUnit(unit);
}
