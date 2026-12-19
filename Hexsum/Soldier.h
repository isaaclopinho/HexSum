/*
 * Soldier.h
 *
 *  Created on: Jun 8, 2015
 *      Author: Vitor
 *
 * Melee unit. Special ability: spin attack hitting every adjacent unit.
 */

#ifndef HEXSUM_SOLDIER_H_
#define HEXSUM_SOLDIER_H_

#include <string>

#include "Unit.h"

class Soldier : public Unit {
public:
	Soldier(Hex* hex, Player* player);

	void BeginTurnSetup() override;
	bool Is(std::string type) override;
	void PrepareSpecialAbility() override;
	void PerformSpecialAbility(Hex* hex) override;
};

#endif /* HEXSUM_SOLDIER_H_ */
