/*
 * TurnLogic.h
 *
 * Turn order: every living unit plays once per round, in summon order.
 *
 * Author: Vitor, 2015-06-11
 */

#ifndef HEXSUM_TURNLOGIC_H_
#define HEXSUM_TURNLOGIC_H_

#include <vector>

class Unit;

class TurnLogic {
public:
	void PassTurnToNextUnit();
	void AddUnit(Unit* unit);
	void RemoveUnit(Unit* unit);
	void Reset();

	// Not owned: the units live in the ArenaState object list.
	std::vector<Unit*> units;
	// Index in units of the unit playing now.
	int currentIndex = -1;
	int currentTurn = 0;
};

#endif /* HEXSUM_TURNLOGIC_H_ */
