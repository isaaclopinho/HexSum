/*
 * TurnLogic.cpp
 *
 * Author: Vitor, 2015-06-11
 */

#include "TurnLogic.h"

#include <algorithm>

#include "ArenaState.h"
#include "Unit.h"

void TurnLogic::PassTurnToNextUnit() {
	currentTurn++;
	if (units.empty()) {
		return;
	}
	if (currentIndex < static_cast<int>(units.size()) - 1) {
		currentIndex++;
	} else {
		currentIndex = 0;
	}
	ArenaState::selectedUnit = units[currentIndex];
	ArenaState::selectedUnit->BeginTurnSetup();
}

void TurnLogic::AddUnit(Unit* unit) {
	units.push_back(unit);
}

void TurnLogic::RemoveUnit(Unit* unit) {
	auto it = std::find(units.begin(), units.end(), unit);
	if (it == units.end()) {
		return;
	}
	// Keep currentIndex on the unit that is playing now.
	if (it - units.begin() <= currentIndex && currentIndex > 0) {
		currentIndex--;
	}
	units.erase(it);
}

void TurnLogic::Reset() {
	units.clear();
	currentIndex = -1;
	currentTurn = 0;
}
