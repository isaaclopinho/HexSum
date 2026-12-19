/*
 * TurnLogic.cpp
 *
 *  Created on: Jun 11, 2015
 *      Author: Vitor
 */
#include "TurnLogic.h"
#include <algorithm>
#include "ArenaState.h"
#include "Unit.h"

#include <iostream>

TurnLogic::TurnLogic() {
	indice=-1;
	currentTurn=0;
}
void TurnLogic::PassTurnToNextUnit() {
	currentTurn++;
	std::cout<<currentTurn<<std::endl;
	if (allUnits.empty())
		return;
	if (indice < (int) allUnits.size() - 1)
		indice++;
	else
		indice=0;
	ArenaState::selectedUnit = allUnits[indice];
	ArenaState::selectedUnit->BeginTurnSetup();
}
void TurnLogic::RemoveUnit(Unit* unit) {
	auto it = std::find(allUnits.begin(), allUnits.end(), unit);
	if (it == allUnits.end())
		return;
	// Keep indice on the unit that is playing now.
	if (it - allUnits.begin() <= indice && indice > 0)
		indice--;
	allUnits.erase(it);
}
void TurnLogic::Reset() {
	allUnits.clear();
	indice=-1;
	currentTurn=0;
}
