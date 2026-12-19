/*
 * Constants.h
 *
 *  Created on: Jun 5, 2015
 *      Author: Vitor
 *
 * Gameplay constants: highlight colors and mana costs.
 */

#ifndef HEXSUM_CONSTANTS_H_
#define HEXSUM_CONSTANTS_H_

#include "Hex.h"

class Constants {
public:
	class HexLayout {
	public:
		float f0 = 1.5;
		float f1 = 0;
		float f2 = 0.866;
		float f3 = 1.732;
	};

	static const Hex::Cor MOVE_RANGE = Hex::VERDECLARO;
	static const Hex::Cor ATTACK_RANGE = Hex::AMARELO;
	static const Hex::Cor ATTACK_UNIT = Hex::LARANJA;
	static const Hex::Cor SPECIAL_ABILITY_RANGE = Hex::CIANO;
	static const int manaInicial = 3;
	static const int custoManaSoldier = 4;
	static const int custoManaArcher = 3;
	static const int custoManaCleric = 5;
};

#endif /* HEXSUM_CONSTANTS_H_ */
