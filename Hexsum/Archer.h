/*
 * Archer.h
 *
 * Ranged unit. Special ability (Focus): +1 AP on its next turn.
 *
 * Author: Vitor, 2015-06-02
 */

#ifndef HEXSUM_ARCHER_H_
#define HEXSUM_ARCHER_H_

#include <string>

#include "Unit.h"

class Archer : public Unit {
public:
	Archer(Hex* hex, Player* player);

	void Update(float dt) override;
	void BeginTurnSetup() override;
	bool Is(const std::string& type) const override;

protected:
	void PrepareSpecialAbility() override;
	void PerformSpecialAbility(Hex* hex) override;

private:
	bool usedFocus = false;
};

#endif /* HEXSUM_ARCHER_H_ */
