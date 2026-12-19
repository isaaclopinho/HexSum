/*
 * King.h
 *
 * The player's king. Gains mana from towers and summons units with it.
 * Losing the king loses the match.
 *
 * Author: Vitor, 2015-06-23
 */

#ifndef HEXSUM_KING_H_
#define HEXSUM_KING_H_

#include <string>

#include "Unit.h"

class King : public Unit {
public:
	King(Hex* hex, Player* player, int initialMana);

	void Update(float dt) override;
	void BeginTurnSetup() override;
	bool Is(const std::string& type) const override;

	int mana;

protected:
	void PrepareSpecialAbility() override;
	void PerformSpecialAbility(Hex* hex) override;

private:
	void ShowSummonRange();

	Sound summonSound;
};

#endif /* HEXSUM_KING_H_ */
