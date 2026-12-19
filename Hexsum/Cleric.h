/*
 * Cleric.h
 *
 *  Created on: Jul 6, 2015
 *      Author: Vitor
 *
 * Support unit. Special ability: divine shield on an adjacent ally.
 */

#ifndef HEXSUM_CLERIC_H_
#define HEXSUM_CLERIC_H_

#include <string>

#include "Unit.h"

class Cleric : public Unit {
public:
	Cleric(Hex* hex, Player* player);

	bool Is(std::string type) override;
	void Update(float dt) override;
	void PrepareSpecialAbility() override;
	void PerformSpecialAbility(Hex* hex) override;
	void ShowSummonRange();
};

#endif /* HEXSUM_CLERIC_H_ */
