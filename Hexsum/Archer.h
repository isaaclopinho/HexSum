/*
 * Archer.h
 *
 *  Created on: Jun 2, 2015
 *      Author: Vitor
 *
 * Ranged unit. Special ability (Focus): +1 AP on the next turn.
 */

#ifndef HEXSUM_ARCHER_H_
#define HEXSUM_ARCHER_H_

#include <string>

#include "Unit.h"

class Archer : public Unit {
public:
	Archer(Hex* hex, Player* player);

	bool Is(std::string type) override;
	void BeginTurnSetup() override;
	void Update(float dt) override;
	void PrepareSpecialAbility() override;
	void PerformSpecialAbility(Hex* hex) override;

private:
	bool usedFocus;
};

#endif /* HEXSUM_ARCHER_H_ */
