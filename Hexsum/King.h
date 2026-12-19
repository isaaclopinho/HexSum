/*
 * King.h
 *
 *  Created on: Jun 23, 2015
 *      Author: Vitor
 *
 * The player's king. Gains mana from towers and summons units with it.
 */

#ifndef HEXSUM_KING_H_
#define HEXSUM_KING_H_

#include <memory>
#include <string>

#include "SummonManager.h"
#include "Unit.h"

class King : public Unit {
public:
	King(Hex* hex, Player* player, int initialMana);

	void BeginTurnSetup() override;
	bool Is(std::string type) override;
	void Update(float dt) override;
	void PrepareSpecialAbility() override;
	void PerformSpecialAbility(Hex* hex) override;
	void ShowSummonRange();

	int mana;
	std::unique_ptr<SummonManager> summonManager;

private:
	Sound sound_invocacao;
};

#endif /* HEXSUM_KING_H_ */
