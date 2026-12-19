/*
 * SummonManager.h
 *
 * Creates the units a king summons and computes their mana cost.
 *
 * Author: Vitor, 2015-07-03
 */

#ifndef HEXSUM_SUMMONMANAGER_H_
#define HEXSUM_SUMMONMANAGER_H_

#include "Hex.h"
#include "Player.h"

class SummonManager {
public:
	enum UnitType {
		SOLDIER,
		CLERIC,
		ARCHER
	};

	static void SummonUnit(UnitType type, Hex* hex, Player* player);
	static int GetBaseManaCost(UnitType type);
	// One extra mana for every unit of this type the player already has.
	static int GetExtraManaCost(UnitType type, const Player* player);
	static int GetManaCost(UnitType type, const Player* player);
};

#endif /* HEXSUM_SUMMONMANAGER_H_ */
