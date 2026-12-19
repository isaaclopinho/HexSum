/*
 * TurnLogic.h
 *
 *  Created on: Jun 11, 2015
 *      Author: Vitor
 *
 * Turn order: every living unit plays once per round, in summon order.
 */

#ifndef HEXSUM_TURNLOGIC_H_
#define HEXSUM_TURNLOGIC_H_

#include <vector>

class Unit;

class TurnLogic {
public:
	TurnLogic();

	void PassTurnToNextUnit();
	void RemoveUnit(Unit* unit);
	void Reset();

	// Not owned: the units live in the ArenaState object array.
	std::vector<Unit*> allUnits;
	int indice;
	int currentTurn;
};

#endif /* HEXSUM_TURNLOGIC_H_ */
