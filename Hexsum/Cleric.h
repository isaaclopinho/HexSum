/*
 * Cleric.h
 *
 * Support unit. Special ability: divine shield on an adjacent ally
 * (the next hit deals 1 less damage).
 *
 * Author: Vitor, 2015-07-06
 */

#ifndef HEXSUM_CLERIC_H_
#define HEXSUM_CLERIC_H_

#include <string>

#include "Unit.h"

class Cleric : public Unit {
public:
	Cleric(Hex* hex, Player* player);

	void Update(float dt) override;
	bool Is(const std::string& type) const override;

protected:
	void PrepareSpecialAbility() override;
	void PerformSpecialAbility(Hex* hex) override;

private:
	void ShowShieldRange();
};

#endif /* HEXSUM_CLERIC_H_ */
