/*
 * SummonManager.cpp
 *
 * Author: Vitor, 2015-07-03
 */

#include "SummonManager.h"

#include "../engine/Game.h"
#include "Archer.h"
#include "ArenaState.h"
#include "Cleric.h"
#include "Constants.h"
#include "Soldier.h"

namespace {

bool IsOfType(const Unit& unit, SummonManager::UnitType type) {
	switch (type) {
	case SummonManager::SOLDIER:
		return unit.Is<Soldier>();
	case SummonManager::CLERIC:
		return unit.Is<Cleric>();
	case SummonManager::ARCHER:
		return unit.Is<Archer>();
	}
	return false;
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
		if (IsOfType(*unit, type) && unit->owner->color == player->color) {
			extraCost++;
		}
	}
	return extraCost;
}

int SummonManager::GetManaCost(UnitType type, const Player* player) {
	return GetBaseManaCost(type) + GetExtraManaCost(type, player);
}

void SummonManager::SummonUnit(UnitType type, Hex* hex, Player* player) {
	State& state = Game::GetInstance()->GetCurrentState();
	Unit* unit = nullptr;
	switch (type) {
	case ARCHER:
		unit = &state.CreateObject<Archer>(hex, player);
		break;
	case SOLDIER:
		unit = &state.CreateObject<Soldier>(hex, player);
		break;
	case CLERIC:
		unit = &state.CreateObject<Cleric>(hex, player);
		break;
	}
	if (unit != nullptr) {
		ArenaState::turnLogic.AddUnit(unit);
	}
}
