/*
 * Soldier.h
 *
 * Melee unit. Special ability: spin attack hitting every adjacent unit.
 *
 * Author: Vitor, 2015-06-08
 */

#ifndef HEXSUM_SOLDIER_H_
#define HEXSUM_SOLDIER_H_

#include <string>

#include "Unit.h"

class Soldier : public Unit {
public:
	Soldier(Hex* hex, Player* player);

	bool Is(const std::string& type) const override;

protected:
	void PrepareSpecialAbility() override;
	void PerformSpecialAbility(Hex* hex) override;
};

#endif /* HEXSUM_SOLDIER_H_ */
